DEFINE_HOOK(&daAlink_c::procFallInit, ManualJumpLedgeFallInit);
DEFINE_HOOK(&daAlink_c::procWolfFallInit, ManualJumpWolfLedgeFallInit);
DEFINE_HOOK(&daAlink_c::procAutoJump, ManualJumpProcAutoJump);
DEFINE_HOOK(&daAlink_c::commonProcInit, ManualJumpCommonProcInit);

enum class ManualJumpButton : int {
    R = 0,
    LeftBumper,
    RightStick,
    LeftStick,
};

struct ManualJumpInputState {
    bool held = false;
    bool pressed = false;
    bool suppressed = false;

    void sample(bool down, bool blocked) {
        if (blocked && down) {
            suppressed = true;
        }
        if (!down) {
            suppressed = false;
        }
        down = down && !blocked && !suppressed;
        pressed = down && !held;
        held = down;
    }
};

struct AutoJumpFlagScope {
    daAlink_c* link = nullptr;
    bool added = false;
    f32 forwardSpeed = 0.0f;
    s16 moveAngle = 0;
};

std::array<ManualJumpInputState, 3> s_manualJumpInputs{};
thread_local std::vector<AutoJumpFlagScope> s_autoJumpFlagScopes;
daAlink_c* s_manualJumpOwner = nullptr;

void reset_manual_jump_input_state() {
    s_manualJumpInputs = {};
    s_autoJumpFlagScopes.clear();
    s_manualJumpOwner = nullptr;
}

bool manual_jump_enabled() {
    return get_bool_option(g_manualJumpEnabled, true);
}

int64_t manual_jump_button() {
    int64_t value = 0;
    if (g_manualJumpButton == 0 ||
        svc_config->get_int(mod_ctx, g_manualJumpButton, &value) != MOD_OK)
    {
        return 0;
    }
    return std::clamp(value, static_cast<int64_t>(0), static_cast<int64_t>(3));
}

f32 manual_jump_height_multiplier() {
    int64_t value = 100;
    if (g_manualJumpHeightPercent != 0) {
        svc_config->get_int(mod_ctx, g_manualJumpHeightPercent, &value);
    }
    value = std::clamp(value, static_cast<int64_t>(100), static_cast<int64_t>(500));
    return static_cast<f32>(value) / 100.0f;
}

bool manual_jump_input_blocked() {
    bool visible = true;
    return !daAlink_getAlinkActorClass() || dComIfGp_isPauseFlag() ||
        !svc_ui || !svc_ui->is_any_document_visible ||
        svc_ui->is_any_document_visible(mod_ctx, &visible) != MOD_OK || visible;
}

void sample_manual_jump_input(ModContext*, void*, void*, void*) {
    const auto& pad = JUTGamePad::mPadStatus[PAD_1];
    const bool connected = pad.err == PAD_ERR_NONE;
    const bool blocked = manual_jump_input_blocked();
    const std::array<bool, 3> down{{
        connected && (pad.extButton & PAD_BUTTON_RIGHT_STICK) != 0,
        connected && (pad.extButton & PAD_BUTTON_LEFT_STICK) != 0,
        PADGetNativeButtonPressed(PAD_1) == kNativeLeftShoulderButton,
    }};
    for (size_t i = 0; i < down.size(); ++i) {
        s_manualJumpInputs[i].sample(down[i], blocked);
    }
}

bool manual_jump_pressed() {
    switch (static_cast<ManualJumpButton>(manual_jump_button())) {
    case ManualJumpButton::R:
        return mDoCPd_c::getTrigLockR(PAD_1) != 0;
    case ManualJumpButton::LeftBumper:
        return s_manualJumpInputs[2].pressed;
    case ManualJumpButton::RightStick:
        return s_manualJumpInputs[0].pressed;
    case ManualJumpButton::LeftStick:
        return s_manualJumpInputs[1].pressed;
    }
    return false;
}

bool manual_jump_held() {
    switch (static_cast<ManualJumpButton>(manual_jump_button())) {
    case ManualJumpButton::R:
        return mDoCPd_c::getHoldLockR(PAD_1) != 0;
    case ManualJumpButton::LeftBumper:
        return s_manualJumpInputs[2].held;
    case ManualJumpButton::RightStick:
        return s_manualJumpInputs[0].held;
    case ManualJumpButton::LeftStick:
        return s_manualJumpInputs[1].held;
    }
    return false;
}

bool switch_target_active(daAlink_c* link) {
    return dComIfGs_getOptAttentionType() == 1 &&
        link->mAttention != nullptr && link->mAttention->LockonTruth() &&
        (link->mTargetedActor != nullptr || link->mAttention->LockonTarget(0) != nullptr);
}

bool chain_context_active(daAlink_c* link) {
    if (link->checkFmChainGrabAnime()) {
        return true;
    }
    const u8 previousChainSlot = link->field_0x2fa3;
    const bool available = link->searchFmChainPos() != 0;
    link->field_0x2fa3 = previousChainSlot;
    return available;
}

bool status_blocks_r_jump(u8 status) {
    switch (status) {
    case BUTTON_STATUS_ENTER:
    case BUTTON_STATUS_GRAB:
    case BUTTON_STATUS_PULL_DOWN:
    case BUTTON_STATUS_PUSH:
    case BUTTON_STATUS_RESIST:
    case BUTTON_STATUS_STRIKE:
    case BUTTON_STATUS_PULL:
    case BUTTON_STATUS_HOLD_ON:
    case BUTTON_STATUS_UNK_123:
    case BUTTON_STATUS_UNK_150:
    case BUTTON_STATUS_UNK_153:
        return true;
    default:
        return false;
    }
}

bool action_prompt_context_active() {
    return status_blocks_r_jump(dComIfGp_getDoStatus()) ||
        status_blocks_r_jump(dComIfGp_getDoStatusForce());
}

bool front_wall_context_active(daAlink_c* link) {
    link->setFrontWallType();
    return link->checkResetFlg0(daPy_py_c::RFLG0_UNK_8) != 0;
}

bool r_action_context_active(daAlink_c* link) {
    if (dComIfGp_getRStatus() != BUTTON_STATUS_NONE ||
        dComIfGp_getRStatusForce() != BUTTON_STATUS_NONE ||
        action_prompt_context_active() || front_wall_context_active(link))
    {
        return true;
    }
    return (link->mAttention != nullptr && link->checkAttentionLock()) ||
        link->mTargetedActor != nullptr ||
        (mDoCPd_c::getHoldLockL(PAD_1) != 0 && switch_target_active(link)) ||
        chain_context_active(link);
}

bool ground_movement_proc(daAlink_c* link) {
    switch (link->mProcID) {
    case daAlink_c::PROC_GRAB_WAIT:
        return !link->checkWolf() && link->checkGrabAnime() &&
            link->mGrabItemAcKeep.getActor() != nullptr;
    case daAlink_c::PROC_WAIT:
    case daAlink_c::PROC_MOVE:
    case daAlink_c::PROC_ATN_MOVE:
    case daAlink_c::PROC_ATN_ACTOR_WAIT:
    case daAlink_c::PROC_ATN_ACTOR_MOVE:
    case daAlink_c::PROC_WAIT_TURN:
    case daAlink_c::PROC_MOVE_TURN:
    case daAlink_c::PROC_WOLF_WAIT:
    case daAlink_c::PROC_WOLF_MOVE:
    case daAlink_c::PROC_WOLF_DASH:
    case daAlink_c::PROC_WOLF_WAIT_TURN:
    case daAlink_c::PROC_WOLF_ATN_AC_MOVE:
        return true;
    default:
        return false;
    }
}

bool ground_jump_context_ready(daAlink_c* link, bool allowHoverSurface) {
    if (link == nullptr || !ground_movement_proc(link)) {
        return false;
    }

    const bool humanCarrying = !link->checkWolf() && link->checkGrabAnime() &&
        link->mGrabItemAcKeep.getActor() != nullptr;
    const bool wolfCarrying = link->checkWolf() && link->checkWolfGrabAnime() &&
        link->mGrabItemAcKeep.getActor() != nullptr;
    const bool carrying = humanCarrying || wolfCarrying;
    const bool onJumpSurface = link->mLinkAcch.ChkGroundHit() ||
        (allowHoverSurface && is_hover_boots_hovering(link));
    return link->mGndPolyAtt1 != 0xFF && !link->checkFlyAtnWait() &&
        !link->checkModeFlg(0x70C12) &&
        link->mProcID != daAlink_c::PROC_DOOR_OPEN &&
        link->mProcID != daAlink_c::PROC_WARP &&
        !link->getSumouMode() && !link->checkPlayerDemoMode() &&
        !link->checkEventRun() && !dComIfGp_event_runCheck() &&
        !link->checkMagneBootsFly() && !link->checkMagneBootsOn() &&
        !link->checkNotJumpSinkLimit() &&
        (!link->checkGrabAnime() || humanCarrying) &&
        (!link->checkWolf() || !link->checkWolfGrabAnime() || wolfCarrying) &&
        (link->mGrabItemAcKeep.getActor() == nullptr || carrying) &&
        onJumpSurface && !r_action_context_active(link);
}

void set_manual_jump_direction(daAlink_c* link) {
    if (link->checkInputOnR()) {
        link->shape_angle.y = link->mMoveAngle;
    }
    link->current.angle.y = link->shape_angle.y;
}

void apply_manual_jump_height(daAlink_c* link) {
    link->speed.y *= std::sqrt(manual_jump_height_multiplier());
}

void apply_manual_jump_movement(daAlink_c* link) {
    if (!link->checkInputOnR()) {
        link->speedF = 0.0f;
        link->mNormalSpeed = 0.0f;
    }
    link->mLinkAcch.ClrGroundHit();
    link->setJumpMode();
}

bool start_manual_ground_jump(daAlink_c* link, bool allowHoverSurface) {
    if (!manual_jump_enabled() || !ground_jump_context_ready(link, allowHoverSurface)) {
        return false;
    }

    set_manual_jump_direction(link);
    if (link->checkWolf()) {
        if (!link->procWolfAutoJumpInit(1)) {
            return false;
        }
        apply_manual_jump_movement(link);
        apply_manual_jump_height(link);
        s_manualJumpOwner = nullptr;
        return true;
    }

    constexpr u16 kSwordItem = 0x103;
    if (link->mGrabItemAcKeep.getActor() == nullptr &&
        link->mEquipItem == kSwordItem &&
        (mDoCPd_c::getHoldB(PAD_1) || mDoCPd_c::getTrigB(PAD_1)))
    {
        if (!link->procCutJumpInit(FALSE)) {
            return false;
        }
        apply_manual_jump_movement(link);
        s_manualJumpOwner = nullptr;
        return true;
    }

    if (!link->procAutoJumpInit(1)) {
        return false;
    }
    apply_manual_jump_movement(link);
    apply_manual_jump_height(link);
    s_manualJumpOwner = link;
    return true;
}

bool start_hover_plane_manual_jump(daAlink_c* link) {
    return start_manual_ground_jump(link, true);
}

void suppress_ledge_auto_jump(daAlink_c* link) {
    if (!manual_jump_enabled() || !vanillaAutoJumpDisabled() || link == nullptr ||
        s_autoJumpFlagScopes.empty() ||
        link->mMode == daPy_py_c::SMODE_WOLF_PUZZLE ||
        link->mProcID == daAlink_c::PROC_WOLF_GIANT_PUZZLE ||
        link->checkPlayerDemoMode() || link->checkEventRun() ||
        dComIfGp_event_runCheck() ||
        link->checkEndResetFlg0(daPy_py_c::ERFLG0_FORCE_AUTO_JUMP) ||
        link->checkEndResetFlg0(daPy_py_c::ERFLG0_NOT_AUTO_JUMP))
    {
        return;
    }

    link->onEndResetFlg0(daPy_py_c::ERFLG0_NOT_AUTO_JUMP);
    auto& scope = s_autoJumpFlagScopes.back();
    scope.added = true;
    scope.forwardSpeed = link->speedF;
    scope.moveAngle = link->current.angle.y;
}

HookAction before_ledge_fall_init(ModContext*, void* args, void*, void*) {
    auto* link = mods::arg<daAlink_c*>(args, 0);
    if (!link || s_autoJumpFlagScopes.empty()) {
        return HOOK_CONTINUE;
    }
    const auto& scope = s_autoJumpFlagScopes.back();
    if (!scope.added || scope.link != link || mods::arg<int>(args, 1) != 1 ||
        link->mLinkAcch.ChkGroundHit() || !ground_movement_proc(link))
    {
        return HOOK_CONTINUE;
    }

    mods::arg_ref<int>(args, 1) = 2;
    link->mNormalSpeed = scope.forwardSpeed;
    link->current.angle.y = scope.moveAngle;
    link->speed.y = 0.0f;
    return HOOK_CONTINUE;
}

HookAction before_check_auto_jump_action(ModContext*, void* args, void* retval, void*) {
    auto* link = mods::arg<daAlink_c*>(args, 0);
    s_autoJumpFlagScopes.push_back({link});
    if (manual_jump_enabled() && manual_jump_pressed() &&
        start_manual_ground_jump(link, true))
    {
        track_hover_plane_manual_jump(link);
        *static_cast<BOOL*>(retval) = TRUE;
        return HOOK_SKIP_ORIGINAL;
    }

    suppress_ledge_auto_jump(link);
    return HOOK_CONTINUE;
}

void after_check_auto_jump_action(ModContext*, void*, void*, void*) {
    if (s_autoJumpFlagScopes.empty()) {
        return;
    }
    const auto scope = s_autoJumpFlagScopes.back();
    s_autoJumpFlagScopes.pop_back();
    if (scope.added && scope.link != nullptr) {
        scope.link->mEndResetFlg0 &= ~daPy_py_c::ERFLG0_NOT_AUTO_JUMP;
    }
}

HookAction before_manual_jump_fall_init(ModContext* ctx, void* args, void* retval, void* user) {
    return before_ledge_fall_init(ctx, args, retval, user);
}

HookAction before_manual_jump_proc_auto_jump(ModContext*, void* args, void* retval, void*) {
    auto* link = mods::arg<daAlink_c*>(args, 0);
    if (!manual_jump_enabled() || s_manualJumpOwner != link ||
        !manual_jump_held() || !mDoCPd_c::getTrigB(PAD_1) ||
        link->mEquipItem != 0x103 ||
        link->mGrabItemAcKeep.getActor() != nullptr)
    {
        return HOOK_CONTINUE;
    }

    set_manual_jump_direction(link);
    if (!link->procCutJumpInit(TRUE)) {
        return HOOK_CONTINUE;
    }
    apply_manual_jump_movement(link);
    s_manualJumpOwner = nullptr;
    *static_cast<int*>(retval) = 1;
    return HOOK_SKIP_ORIGINAL;
}

HookAction before_manual_jump_common_proc_init(ModContext*, void* args, void*, void*) {
    auto* link = mods::arg<daAlink_c*>(args, 0);
    const auto nextProc = mods::arg<daAlink_c::daAlink_PROC>(args, 1);
    if (s_manualJumpOwner == link && nextProc != daAlink_c::PROC_AUTO_JUMP) {
        s_manualJumpOwner = nullptr;
    }
    return HOOK_CONTINUE;
}
