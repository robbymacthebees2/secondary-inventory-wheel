#!/usr/bin/env python3
"""Add a root and two ear joints to the supplied static Bunny Hood COLLADA mesh."""

import argparse
import copy
import xml.etree.ElementTree as ET
from pathlib import Path

COLLADA = "http://www.collada.org/2005/11/COLLADASchema"
ET.register_namespace("", COLLADA)


def tag(name):
    return f"{{{COLLADA}}}{name}"


def add_source(parent, source_id, array_tag, values, count, stride, param, value_type):
    source = ET.SubElement(parent, tag("source"), {"id": source_id})
    array = ET.SubElement(
        source, tag(array_tag), {"id": f"{source_id}-array", "count": str(len(values))}
    )
    array.text = " ".join(str(value) for value in values)
    common = ET.SubElement(source, tag("technique_common"))
    accessor = ET.SubElement(
        common,
        tag("accessor"),
        {"source": f"#{source_id}-array", "count": str(count), "stride": str(stride)},
    )
    ET.SubElement(accessor, tag("param"), {"name": param, "type": value_type})


def translation_matrix(x, y, z):
    return [
        "1", "0", "0", "0",
        "0", "1", "0", "0",
        "0", "0", "1", "0",
        str(-x), str(-y), str(-z), "1",
    ]


def build_rig(source_path, output_path):
    tree = ET.parse(source_path)
    root = tree.getroot()
    namespace = {"c": COLLADA}

    mesh = root.find(".//c:library_geometries/c:geometry/c:mesh", namespace)
    if mesh is None:
        raise ValueError("Source COLLADA file has no mesh")

    position_source = mesh.find("c:source[@id='geom-017AD52B-pos']", namespace)
    triangles = mesh.find("c:triangles", namespace)
    vertices = mesh.find("c:vertices", namespace)
    instance = root.find(".//c:visual_scene/c:node/c:instance_geometry", namespace)
    if position_source is None or triangles is None or vertices is None or instance is None:
        raise ValueError("Source COLLADA mesh structure is not the expected Bunny Hood export")

    position_array = position_source.find("c:float_array", namespace)
    triangle_indices = triangles.find("c:p", namespace)
    if position_array is None or triangle_indices is None:
        raise ValueError("Source COLLADA mesh is missing positions or triangle indices")

    coordinates = [float(value) for value in position_array.text.split()]
    if len(coordinates) % 3:
        raise ValueError("Position array length is not divisible by three")
    points = [coordinates[i : i + 3] for i in range(0, len(coordinates), 3)]

    indices = [int(value) for value in triangle_indices.text.split()]
    if len(indices) % 3 or any(index < 0 or index >= len(points) for index in indices):
        raise ValueError("Triangle indices are invalid")

    root_joint = "HoodRoot"
    left_joint = "LeftEar"
    right_joint = "RightEar"
    left_pivot = (-18.71, 17.63, 3.47)
    right_pivot = (18.71, 17.63, 3.47)

    joint_indices = []
    for x, y, _ in points:
        if y > 15.0 and x < 0.0:
            joint_indices.append(1)
        elif y > 15.0 and x > 0.0:
            joint_indices.append(2)
        else:
            joint_indices.append(0)
    if 1 not in joint_indices or 2 not in joint_indices:
        raise ValueError("Could not identify vertices for both ears")

    triangles.set("count", str(len(indices) // 3))
    for input_node in list(triangles.findall("c:input", namespace)):
        if input_node.get("semantic") == "COLOR":
            triangles.remove(input_node)
        elif input_node.get("semantic") == "VERTEX":
            input_node.set("offset", "0")
        elif input_node.get("semantic") == "TEXCOORD":
            input_node.set("offset", "1")
    triangle_indices.text = " ".join(
        str(value) for index in indices for value in (index, index)
    )

    color_source = mesh.find("c:source[@id='geom-017AD52B-colors']", namespace)
    if color_source is not None:
        mesh.remove(color_source)

    geometry = root.find(".//c:library_geometries/c:geometry", namespace)
    geometry_id = geometry.get("id")
    controller_id = "bunny-hood-skin"
    library = root.find("c:library_controllers", namespace)
    if library is None:
        library = ET.Element(tag("library_controllers"))
        visual_scenes = root.find("c:library_visual_scenes", namespace)
        root.insert(list(root).index(visual_scenes), library)

    controller = ET.SubElement(library, tag("controller"), {"id": controller_id})
    skin = ET.SubElement(controller, tag("skin"), {"source": f"#{geometry_id}"})
    bind_shape = ET.SubElement(skin, tag("bind_shape_matrix"))
    bind_shape.text = "1 0 0 0 0 1 0 0 0 0 1 0 0 0 0 1"

    joint_names = [root_joint, left_joint, right_joint]
    add_source(
        skin, "bunny-joints", "Name_array", joint_names, 3, 1, "JOINT", "Name"
    )
    bind_matrices = (
        translation_matrix(0.0, 0.0, 0.0)
        + translation_matrix(*left_pivot)
        + translation_matrix(*right_pivot)
    )
    add_source(
        skin,
        "bunny-bindposes",
        "float_array",
        bind_matrices,
        3,
        16,
        "TRANSFORM",
        "float4x4",
    )
    add_source(
        skin, "bunny-weights", "float_array", ["1"], 1, 1, "WEIGHT", "float"
    )

    joints = ET.SubElement(skin, tag("joints"))
    ET.SubElement(joints, tag("input"), {"semantic": "JOINT", "source": "#bunny-joints"})
    ET.SubElement(
        joints,
        tag("input"),
        {"semantic": "INV_BIND_MATRIX", "source": "#bunny-bindposes"},
    )

    vertex_weights = ET.SubElement(skin, tag("vertex_weights"), {"count": str(len(points))})
    ET.SubElement(
        vertex_weights, tag("input"), {"semantic": "JOINT", "source": "#bunny-joints", "offset": "0"}
    )
    ET.SubElement(
        vertex_weights,
        tag("input"),
        {"semantic": "WEIGHT", "source": "#bunny-weights", "offset": "1"},
    )
    vcount = ET.SubElement(vertex_weights, tag("vcount"))
    vcount.text = " ".join("1" for _ in points)
    v = ET.SubElement(vertex_weights, tag("v"))
    v.text = " ".join(
        str(value) for joint_index in joint_indices for value in (joint_index, 0)
    )

    scene_node = root.find(".//c:library_visual_scenes/c:visual_scene/c:node", namespace)
    if scene_node is None:
        raise ValueError("Source COLLADA file has no visual-scene node")
    scene_node.clear()
    scene_node.attrib.update(
        {"id": "skeleton_root", "name": "skeleton_root", "type": "NODE"}
    )
    hood_root = ET.SubElement(
        scene_node,
        tag("node"),
        {"id": root_joint, "name": root_joint, "sid": root_joint, "type": "JOINT"},
    )
    for name, pivot in ((left_joint, left_pivot), (right_joint, right_pivot)):
        joint = ET.SubElement(
            hood_root,
            tag("node"),
            {"id": name, "name": name, "sid": name, "type": "JOINT"},
        )
        translate = ET.SubElement(joint, tag("translate"))
        translate.text = " ".join(str(value) for value in pivot)

    visual_scene = root.find(".//c:library_visual_scenes/c:visual_scene", namespace)
    controller_node = ET.SubElement(
        visual_scene, tag("node"), {"id": "BunnyHoodMesh", "name": "BunnyHoodMesh"}
    )
    controller_instance = ET.SubElement(
        controller_node, tag("instance_controller"), {"url": f"#{controller_id}"}
    )
    skeleton = ET.SubElement(controller_instance, tag("skeleton"))
    skeleton.text = "#skeleton_root"

    bind_material = instance.find("c:bind_material", namespace)
    if bind_material is not None:
        controller_instance.append(copy.deepcopy(bind_material))

    output_path.parent.mkdir(parents=True, exist_ok=True)
    tree.write(output_path, encoding="utf-8", xml_declaration=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path, help="Original static Bunny Hood COLLADA file")
    parser.add_argument("output", type=Path, help="Destination for the rigged COLLADA file")
    args = parser.parse_args()
    build_rig(args.source, args.output)


if __name__ == "__main__":
    main()
