#pragma once

class daAlink_c;
class J3DModel;

namespace dawnlight {
inline bool dual_wield_owns_model(daAlink_c*, const J3DModel*) {
    return false;
}
}
