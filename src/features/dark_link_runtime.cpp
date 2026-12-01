#include "fierce_deity.hpp"
#include "fierce_deity_eye_bloom.hpp"
#include "fierce_deity_veil.hpp"

#include "d/actor/d_a_alink.h"
#include "d/d_com_inf_game.h"
#include "d/d_meter2_info.h"
#include "d/d_msg_object.h"
#include "f_op/f_op_actor_mng.h"
#include "mods/svc/hook.hpp"
#include "mods/service.hpp"

#ifdef nullptr
#undef nullptr
#endif

#include <algorithm>
#include <limits>

namespace dawnlight {
namespace {

struct RuntimeState {
    daAlink_c* link = nullptr;
    fpc_ProcID linkId = fpcM_ERROR_PROCESS_ID_e;
    bool active = false;
    FierceDeityTint displayedTint = FierceDeityTint::None;
};

RuntimeState s_state;

bool same_link(daAlink_c* link) {
    return link != nullptr && s_state.link == link &&
        s_state.linkId == fopAcM_GetID(link);
}

bool menu_or_pause_active() {
    return dMeter2Info_getWindowStatus() != 0 ||
        dMeter2Info_getPauseStatus() != 0 || dComIfGp_isPauseFlag() ||
        dComIfGp_event_runCheck() || dMeter2Info_isShopTalkFlag() ||
        dMsgObject_isTalkNowCheck();
}

void reset_for_link(daAlink_c* link) {
    fierce_deity_transition_cancel(nullptr);
    s_state = {};
    s_state.link = link;
    s_state.linkId =
        link != nullptr ? fopAcM_GetID(link) : fpcM_ERROR_PROCESS_ID_e;
    s_state.active = g_darkLinkFormActive;
    s_state.displayedTint = FierceDeityTint::None;
}

bool can_transform(daAlink_c* link) {
    return link != nullptr && !link->checkWolf() && !link->checkDeadHP() &&
        !link->checkEventRun() && !link->checkSceneChangeAreaStart() &&
        !link->checkHorseRide() && !link->checkCanoeRide() &&
        !link->checkBoardRide() && !link->checkSpinnerRide() &&
        link->getSumouMode() == 0 && link->mClothesChangeWaitTimer == 0 &&
        !link->checkNoResetFlg2(daPy_py_c::FLG2_UNK_280000);
}

void service_dark_link_visual(daAlink_c* link) {
    if (link == nullptr || !can_transform(link) || menu_or_pause_active() ||
        fierce_deity_transition_busy())
    {
        return;
    }

    const auto targetTint = s_state.active ? FierceDeityTint::Dark :
                                             FierceDeityTint::None;
    if (s_state.displayedTint == targetTint) return;
    fierce_deity_transition_tint(
        link, s_state.displayedTint, targetTint, s_state.active);
    s_state.displayedTint = targetTint;
}

HookAction before_dark_link_player_execute(
    ModContext*, void* args, void* retval, void*)
{
    auto* link = mods::arg<daAlink_c*>(args, 0);
    if (link == nullptr || link != daAlink_getAlinkActorClass()) {
        return HOOK_CONTINUE;
    }
    if (!same_link(link)) reset_for_link(link);
    s_state.active = g_darkLinkFormActive;

    if (link->checkWolf() || link->checkDeadHP() ||
        link->checkSceneChangeAreaStart())
    {
        g_darkLinkFormActive = false;
        s_state.active = false;
        fierce_deity_transition_cancel(link);
        return HOOK_CONTINUE;
    }

    if (link->mClothesChangeWaitTimer != 0 || !can_transform(link)) {
        fierce_deity_transition_cancel(link);
    }
    service_dark_link_visual(link);
    (void)retval;
    return HOOK_CONTINUE;
}

void after_dark_link_player_execute(ModContext*, void* args, void*, void*) {
    auto* link = mods::arg<daAlink_c*>(args, 0);
    if (!same_link(link)) return;
    if (!menu_or_pause_active()) {
        fierce_deity_transition_tick(link);
    }
}

}  // namespace

void begin_dark_link_transition(daAlink_c*, bool entering) {
    s_state.active = entering;
}

bool fierce_deity_active() {
    return s_state.active;
}

bool fierce_deity_enabled() {
    return true;
}

bool fierce_deity_input_consumed() {
    return false;
}

void fierce_deity_touch_button(uint32_t, bool) {}

bool fierce_deity_dark_visual_active() {
    return s_state.active &&
        s_state.displayedTint == FierceDeityTint::Dark;
}

bool fierce_deity_model_reload_active() {
    auto* link = daAlink_getAlinkActorClass();
    return link != nullptr && link->mClothesChangeWaitTimer != 0;
}

bool dark_link_aura_enabled() {
    return true;
}

FierceDeityTint fierce_deity_displayed_tint() {
    return s_state.displayedTint;
}

void shutdown_fierce_deity() {
    auto* link = daAlink_getAlinkActorClass();
    g_darkLinkFormActive = false;
    s_state.active = false;
    fierce_deity_transition_cancel(link);
    s_state = {};
}

bool tint_goron_material_for_draw(daAlink_c* alink, J3DMaterial* material) {
    if (!g_goronTunicEquipped || alink == nullptr ||
        alink->getClothesChangeWaitTimer() != 0 || material == nullptr)
    {
        return false;
    }

    auto* bodyModel = alink->field_0x064C;
    auto* hatModel = alink->mpLinkHatModel != nullptr ?
        alink->mpLinkHatModel->getModelData() : nullptr;
    const u16* bodyIndices = nullptr;
    size_t bodyIndexCount = 0;
    const u16* hatIndices = nullptr;
    size_t hatIndexCount = 0;
    static constexpr u16 zoraBodyIndices[] = {13, 0, 1};
    static constexpr u16 magicBodyIndices[] = {11, 10, 9, 8, 6};
    static constexpr u16 casualBodyIndices[] = {7, 5};
    static constexpr u16 zoraHatIndices[] = {1};
    static constexpr u16 magicHatIndices[] = {2, 1};
    static constexpr u16 casualHatIndices[] = {0};

    if (alink->checkZoraWearAbility()) {
        bodyIndices = zoraBodyIndices;
        bodyIndexCount = std::size(zoraBodyIndices);
        hatIndices = zoraHatIndices;
        hatIndexCount = std::size(zoraHatIndices);
    } else if (alink->checkMagicArmorWearAbility()) {
        bodyIndices = magicBodyIndices;
        bodyIndexCount = std::size(magicBodyIndices);
        hatIndices = magicHatIndices;
        hatIndexCount = std::size(magicHatIndices);
    } else if (daAlink_c::checkCasualWearFlg()) {
        bodyIndices = casualBodyIndices;
        bodyIndexCount = std::size(casualBodyIndices);
        hatIndices = casualHatIndices;
        hatIndexCount = std::size(casualHatIndices);
    } else {
        return false;
    }

    auto matchesMaterial = [material](J3DModelData* model, const u16* indices,
                                      size_t count) {
        if (model == nullptr) return false;
        for (size_t i = 0; i < count; ++i) {
            const u16 index = indices[i];
            if (index < model->getMaterialNum() &&
                model->getMaterialNodePointer(index) == material)
            {
                tint_clothing_material(model, index);
                return true;
            }
        }
        return false;
    };

    return matchesMaterial(bodyModel, bodyIndices, bodyIndexCount) ||
        matchesMaterial(hatModel, hatIndices, hatIndexCount);
}

HookAction apply_goron_tunic_material_diff(
    ModContext*, void* args, void*, void*)
{
    auto* material = mods::arg<J3DMaterial*>(args, 0);
    auto* alink = static_cast<daAlink_c*>(dComIfGp_getLinkPlayer());
    if (tint_goron_material_for_draw(alink, material)) {
        mods::arg_ref<u32>(args, 1) |= J3DDiffFlag_TevReg;
    }
    return HOOK_CONTINUE;
}

void double_dark_link_incoming_damage(
    ModContext*, void* args, void* retval, void*)
{
    auto* alink = mods::arg<daAlink_c*>(args, 0);
    if (!g_darkLinkFormActive || alink == nullptr || alink->checkWolf()) return;
    *static_cast<f32*>(retval) *= 4.0f;
}

int64_t outgoing_damage_percent(
    ConfigVarHandle handle, bool& readFailureReported, const char* warningMessage)
{
    int64_t percent = kOutgoingDamageDefaultPercent;
    if (handle == 0 ||
        svc_config->get_int(mod_ctx, handle, &percent) != MOD_OK)
    {
        if (!readFailureReported) {
            svc_log->warn(mod_ctx, warningMessage);
            readFailureReported = true;
        }
        return kOutgoingDamageDefaultPercent;
    }

    readFailureReported = false;
    return std::clamp(
        percent, kOutgoingDamageMinPercent, kOutgoingDamageMaxPercent);
}

int apply_outgoing_damage_modifiers(daAlink_c* alink, int damage) {
    if (alink == nullptr || damage <= 0) return damage;
    const bool darkLinkActive = g_darkLinkFormActive && !alink->checkWolf();
    const bool giantMaskActive = giant_mask_active_for_player(alink);
    if (!darkLinkActive && !giantMaskActive) return damage;

    int64_t scaleNumerator = 1;
    int64_t scaleDenominator = 1;
    if (darkLinkActive) {
        scaleNumerator *= outgoing_damage_percent(
            g_darkLinkOutgoingDamagePercent,
            g_darkLinkOutgoingDamageConfigReadFailureReported,
            "Could not read Dark Link outgoing damage setting; using 100%");
        scaleDenominator *= 100;
    }
    if (giantMaskActive) {
        scaleNumerator *= outgoing_damage_percent(
            g_giantMaskOutgoingDamagePercent,
            g_giantMaskOutgoingDamageConfigReadFailureReported,
            "Could not read Giant's Mask outgoing damage setting; using 100%");
        scaleDenominator *= 100;
    }
    const int64_t scaledDamage =
        (static_cast<int64_t>(damage) * scaleNumerator +
         scaleDenominator / 2) / scaleDenominator;
    return static_cast<int>(std::min(
        scaledDamage, static_cast<int64_t>(std::numeric_limits<int>::max())));
}

HookAction apply_outgoing_sword_damage_modifiers(
    ModContext*, void* args, void*, void*)
{
    auto* alink = mods::arg<daAlink_c*>(args, 0);
    mods::arg_ref<int>(args, 4) =
        apply_outgoing_damage_modifiers(alink, mods::arg<int>(args, 4));
    return HOOK_CONTINUE;
}

HookAction apply_outgoing_cylinder_sword_damage_modifiers(
    ModContext*, void* args, void*, void*)
{
    auto* alink = mods::arg<daAlink_c*>(args, 0);
    constexpr u32 kSwordAttackTypes =
        AT_TYPE_NORMAL_SWORD | AT_TYPE_MASTER_SWORD;
    if ((mods::arg<u32>(args, 1) & kSwordAttackTypes) == 0) {
        return HOOK_CONTINUE;
    }
    mods::arg_ref<int>(args, 5) =
        apply_outgoing_damage_modifiers(alink, mods::arg<int>(args, 5));
    return HOOK_CONTINUE;
}

HookAction apply_outgoing_cut_turn_damage_modifiers(
    ModContext*, void* args, void*, void*)
{
    auto* alink = mods::arg<daAlink_c*>(args, 0);
    mods::arg_ref<int>(args, 2) =
        apply_outgoing_damage_modifiers(alink, mods::arg<int>(args, 2));
    return HOOK_CONTINUE;
}

}  // namespace dawnlight
