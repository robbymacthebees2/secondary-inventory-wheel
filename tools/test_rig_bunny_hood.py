import tempfile
import unittest
import xml.etree.ElementTree as ET
from pathlib import Path

from rig_bunny_hood import COLLADA, build_rig, tag


class BunnyHoodRigTests(unittest.TestCase):
    def test_build_rig_binds_two_ears_under_skeleton_root(self):
        source_root = ET.Element(tag("COLLADA"), {"version": "1.4.1"})
        geometries = ET.SubElement(source_root, tag("library_geometries"))
        geometry = ET.SubElement(
            geometries, tag("geometry"), {"id": "geom-017AD52B"}
        )
        mesh = ET.SubElement(geometry, tag("mesh"))
        position_source = ET.SubElement(
            mesh, tag("source"), {"id": "geom-017AD52B-pos"}
        )
        ET.SubElement(
            position_source,
            tag("float_array"),
            {"id": "positions", "count": "9"},
        ).text = "0 0 0 -1 16 0 1 16 0"
        vertices = ET.SubElement(mesh, tag("vertices"), {"id": "vertices"})
        ET.SubElement(
            vertices,
            tag("input"),
            {"semantic": "POSITION", "source": "#geom-017AD52B-pos"},
        )
        triangles = ET.SubElement(mesh, tag("triangles"), {"count": "1"})
        ET.SubElement(
            triangles,
            tag("input"),
            {"semantic": "VERTEX", "source": "#vertices", "offset": "0"},
        )
        ET.SubElement(
            triangles,
            tag("input"),
            {"semantic": "TEXCOORD", "source": "#texcoords", "offset": "1"},
        )
        ET.SubElement(
            triangles,
            tag("input"),
            {"semantic": "COLOR", "source": "#colors", "offset": "2"},
        )
        ET.SubElement(triangles, tag("p")).text = "0 1 2"

        visual_scenes = ET.SubElement(source_root, tag("library_visual_scenes"))
        visual_scene = ET.SubElement(
            visual_scenes, tag("visual_scene"), {"id": "default"}
        )
        source_node = ET.SubElement(visual_scene, tag("node"), {"id": "source"})
        instance = ET.SubElement(
            source_node, tag("instance_geometry"), {"url": "#geom-017AD52B"}
        )
        ET.SubElement(
            source_root,
            tag("scene"),
        ).append(
            ET.Element(tag("instance_visual_scene"), {"url": "#default"})
        )

        with tempfile.TemporaryDirectory() as temporary_directory:
            source_path = Path(temporary_directory) / "source.dae"
            output_path = Path(temporary_directory) / "rigged.dae"
            ET.ElementTree(source_root).write(
                source_path, encoding="utf-8", xml_declaration=True
            )
            build_rig(source_path, output_path)
            rigged = ET.parse(output_path).getroot()

        namespace = {"c": COLLADA}
        joints = rigged.findall(
            ".//c:controller/c:skin/c:joints/c:input", namespace
        )
        joint_source = rigged.find(
            ".//c:source[@id='bunny-joints']/c:Name_array", namespace
        )
        self.assertEqual(joint_source.text.split(), ["HoodRoot", "LeftEar", "RightEar"])
        self.assertEqual(
            [
                (node.get("semantic"), node.get("source"))
                for node in joints
            ],
            [("JOINT", "#bunny-joints"), ("INV_BIND_MATRIX", "#bunny-bindposes")],
        )

        skeleton_root = rigged.find(
            ".//c:visual_scene/c:node[@id='skeleton_root']", namespace
        )
        self.assertIsNotNone(skeleton_root)
        hood_root = skeleton_root.find("c:node[@id='HoodRoot']", namespace)
        self.assertEqual(
            [node.get("id") for node in hood_root.findall("c:node", namespace)],
            ["LeftEar", "RightEar"],
        )
        skeleton = rigged.find(
            ".//c:instance_controller/c:skeleton", namespace
        )
        self.assertEqual(skeleton.text, "#skeleton_root")

        vertex_weights = rigged.find(
            ".//c:controller/c:skin/c:vertex_weights", namespace
        )
        self.assertEqual(vertex_weights.find("c:vcount", namespace).text.split(), ["1"] * 3)
        self.assertEqual(
            vertex_weights.find("c:v", namespace).text.split(),
            ["0", "0", "1", "0", "2", "0"],
        )
        rigged_triangles = rigged.find(
            ".//c:geometry/c:mesh/c:triangles", namespace
        )
        self.assertEqual(rigged_triangles.get("count"), "1")
        self.assertIsNone(
            rigged_triangles.find("c:input[@semantic='COLOR']", namespace)
        )


if __name__ == "__main__":
    unittest.main()
