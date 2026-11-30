constexpr char kTruthMaskModelResource[] = "stone_mask.bmd";
constexpr f32 kTruthMaskModelScaleX = 1.0f;
constexpr f32 kTruthMaskModelScaleY = 1.0f;
constexpr f32 kTruthMaskModelScaleZ = 1.0f;
constexpr f32 kTruthMaskFaceOffsetX = 14.0f;
constexpr f32 kTruthMaskFaceOffsetY = -8.0f;
constexpr s16 kTruthMaskFaceRotationZ = 0x4000;
constexpr s16 kTruthMaskFaceRotationY = 0x8000;
constexpr s16 kTruthMaskModelLocalRollY = 0x4000;
constexpr u32 kTruthMaskModelHeapOverhead = 0x40000;
constexpr s16 kBubbleActionFightFly = 1;
constexpr s16 kBubbleActionFight = 2;
constexpr s16 kBubbleActionAttack = 3;
constexpr s16 kBubbleActionFly = 5;
constexpr s16 kBubbleActionPathFly = 6;
constexpr u32 kMaxMaskedEnemyExecuteDepth = 64;

struct MaskedEnemyExecuteState {
    fopAc_ac_c* player = nullptr;
    cXyz currentPos{};
    cXyz oldPos{};
    cXyz eyePos{};
    cXyz attentionPos{};
    u32 attentionFlags = 0;
    u8 group = fopAc_PLAYER_e;
    void* processes[kMaxMaskedEnemyExecuteDepth]{};
    u32 depth = 0;
};

MaskedEnemyExecuteState g_maskedEnemyExecuteState;

bool truth_mask_stealth_active() {
    auto* player = daAlink_getAlinkActorClass();
    return g_truthMaskActive && player != nullptr && !player->checkWolf();
}

bool is_enemy_query_for_player(void* args) {
    auto* actor = mods::arg<fopAc_ac_c*>(args, 0);
    auto* target = mods::arg<fopAc_ac_c*>(args, 1);
    return truth_mask_stealth_active() && actor != nullptr &&
           actor->group == fopAc_ENEMY_e &&
           target == static_cast<fopAc_ac_c*>(dComIfGp_getPlayer(0));
}

HookAction hide_truth_masked_player_from_enemy(
    ModContext*, void* args, void* retval, void*)
{
    if (retval != nullptr && is_enemy_query_for_player(args)) {
        *static_cast<f32*>(retval) = 1000000000.0f;
        return HOOK_SKIP_ORIGINAL;
    }
    return HOOK_CONTINUE;
}

HookAction hide_truth_masked_player_angle_from_enemy(
    ModContext*, void* args, void* retval, void*)
{
    if (retval != nullptr && is_enemy_query_for_player(args)) {
        *static_cast<s16*>(retval) = 0x7fff;
        return HOOK_SKIP_ORIGINAL;
    }
    return HOOK_CONTINUE;
}

HookAction hide_truth_masked_player_vertical_angle_from_enemy(
    ModContext*, void* args, void* retval, void*)
{
    if (retval != nullptr && is_enemy_query_for_player(args)) {
        *static_cast<s16*>(retval) = 0x7fff;
        return HOOK_SKIP_ORIGINAL;
    }
    return HOOK_CONTINUE;
}

HookAction hide_truth_masked_player_seen_angle_from_enemy(
    ModContext*, void* args, void* retval, void*)
{
    if (retval != nullptr && is_enemy_query_for_player(args)) {
        *static_cast<s32*>(retval) = 0x7fff;
        return HOOK_SKIP_ORIGINAL;
    }
    return HOOK_CONTINUE;
}

void return_masked_kargorok_to_patrol(e_yc_class* kargorok) {
    if (!truth_mask_stealth_active() || kargorok == nullptr) {
        return;
    }

    const bool following_rider =
        kargorok->mAction == e_yc_class::ACT_FLY &&
        (kargorok->mMode == 3 || kargorok->mMode == 4);
    if (following_rider ||
        kargorok->mAction == e_yc_class::ACT_F_FLY ||
        kargorok->mAction == e_yc_class::ACT_HOVERING ||
        kargorok->mAction == e_yc_class::ACT_ATTACK)
    {
        kargorok->mAction = e_yc_class::ACT_FLY;
        kargorok->mMode = 0;
        kargorok->mFlyAnmMode = 0;
        kargorok->mTimer[1] = 0;
    }
    if (kargorok->mAction == e_yc_class::ACT_FLY) {
        kargorok->mTimer[2] = 300;
    }
}

HookAction prepare_masked_kargorok_execute(
    ModContext*, void* args, void*, void*)
{
    return_masked_kargorok_to_patrol(mods::arg<e_yc_class*>(args, 0));
    return HOOK_CONTINUE;
}

HookAction return_masked_flying_enemies_to_patrol(
    ModContext*, void* args, void*, void*)
{
    if (!truth_mask_stealth_active()) {
        return HOOK_CONTINUE;
    }

    auto* process = mods::arg<void*>(args, 1);
    if (process == nullptr) {
        return HOOK_CONTINUE;
    }

    switch (fpcM_GetName(process)) {
    case fpcNm_E_BA_e: {
        auto* keese = static_cast<e_ba_class*>(process);
        if (keese->mAction == e_ba_class::ACT_FIGHT_FLY ||
            keese->mAction == e_ba_class::ACT_FIGHT ||
            keese->mAction == e_ba_class::ACT_ATTACK)
        {
            if (keese->mHomeType == e_ba_class::HOME_ROOF) {
                keese->mAction = e_ba_class::ACT_RETURN;
            } else if (keese->mpPath != nullptr) {
                keese->mAction = e_ba_class::ACT_PATH_FLY;
            } else {
                keese->mAction = e_ba_class::ACT_FLY;
            }
            keese->mMode = 0;
        }
        break;
    }
    case fpcNm_E_BU_e: {
        auto* bubble = static_cast<e_bu_class*>(process);
        if (bubble->action == kBubbleActionFightFly ||
            bubble->action == kBubbleActionFight ||
            bubble->action == kBubbleActionAttack)
        {
            bubble->action = bubble->ppd != nullptr
                ? kBubbleActionPathFly
                : kBubbleActionFly;
            bubble->mode = 1;
        }
        break;
    }
    default:
        break;
    }

    return HOOK_CONTINUE;
}

HookAction hide_masked_player_from_enemy_execute(
    ModContext*, void* args, void*, void*)
{
    void* process = mods::arg<void*>(args, 1);
    if (process == nullptr || !fopAcM_IsActor(process)) {
        return HOOK_CONTINUE;
    }

    auto* enemy = static_cast<fopAc_ac_c*>(process);
    if (enemy->group != fopAc_ENEMY_e || !truth_mask_stealth_active()) {
        return HOOK_CONTINUE;
    }

    auto& state = g_maskedEnemyExecuteState;
    if (state.depth == 0) {
        auto* player = dComIfGp_getPlayer(0);
        if (player == nullptr) {
            return HOOK_CONTINUE;
        }

        state.player = player;
        state.currentPos = player->current.pos;
        state.oldPos = player->old.pos;
        state.eyePos = player->eyePos;
        state.attentionPos = player->attention_info.position;
        state.attentionFlags = player->attention_info.flags;
        state.group = player->group;

        // Enemy code reads player coordinates directly, bypassing distance and angle hooks.
        const cXyz hiddenPosition(0.0f, -100000.0f, 0.0f);
        player->current.pos = hiddenPosition;
        player->old.pos = hiddenPosition;
        player->eyePos = hiddenPosition;
        player->attention_info.position = hiddenPosition;
        player->attention_info.flags = 0;
        player->group = fopAc_ACTOR_e;
    }

    if (state.depth < kMaxMaskedEnemyExecuteDepth) {
        state.processes[state.depth++] = process;
    }
    return HOOK_CONTINUE;
}

void restore_masked_player_after_enemy_execute(
    ModContext*, void* args, void*, void*)
{
    auto& state = g_maskedEnemyExecuteState;
    if (state.depth == 0) {
        return;
    }

    void* process = mods::arg<void*>(args, 1);
    if (state.processes[state.depth - 1] != process) {
        return;
    }

    --state.depth;
    if (state.depth != 0 || state.player == nullptr) {
        return;
    }

    state.player->current.pos = state.currentPos;
    state.player->old.pos = state.oldPos;
    state.player->eyePos = state.eyePos;
    state.player->attention_info.position = state.attentionPos;
    state.player->attention_info.flags = state.attentionFlags;
    state.player->group = state.group;
    state.player = nullptr;
}

void update_truth_mask_resource() {
    auto* player = daAlink_getAlinkActorClass();
    if (player != nullptr && player->checkWolf()) {
        g_truthMaskActive = false;
    }
    if (!g_truthMaskActive || g_truthMaskModel != nullptr ||
        g_truthMaskLoadFailed)
    {
        return;
    }

    ResourceBuffer modelResource = RESOURCE_BUFFER_INIT;
    const ModResult result =
        svc_resource->load(mod_ctx, kTruthMaskModelResource, &modelResource);
    if (result != MOD_OK || modelResource.data == nullptr ||
        modelResource.size < 8 ||
        std::memcmp(modelResource.data, "J3D2bmd3", 8) != 0 ||
        modelResource.size >
            std::numeric_limits<u32>::max() - kTruthMaskModelHeapOverhead)
    {
        svc_resource->free(mod_ctx, &modelResource);
        svc_log->error(mod_ctx, "Failed to load the custom Stone Mask model resource");
        g_truthMaskLoadFailed = true;
        return;
    }

    g_truthMaskHeap = JKRExpHeap::create(
        static_cast<u32>(modelResource.size) + kTruthMaskModelHeapOverhead,
        mDoExt_getGameHeap(), true);
    if (g_truthMaskHeap == nullptr) {
        svc_resource->free(mod_ctx, &modelResource);
        svc_log->error(mod_ctx, "Failed to create the Stone Mask model heap");
        g_truthMaskLoadFailed = true;
        return;
    }

    void* modelBuffer = g_truthMaskHeap->alloc(
        static_cast<u32>(modelResource.size), 0x20);
    if (modelBuffer == nullptr) {
        svc_resource->free(mod_ctx, &modelResource);
        mDoExt_destroyExpHeap(g_truthMaskHeap);
        g_truthMaskHeap = nullptr;
        svc_log->error(mod_ctx, "Failed to allocate the Stone Mask model buffer");
        g_truthMaskLoadFailed = true;
        return;
    }
    std::memcpy(modelBuffer, modelResource.data, modelResource.size);
    svc_resource->free(mod_ctx, &modelResource);

    JKRHeap* previousHeap = mDoExt_setCurrentHeap(g_truthMaskHeap);
    J3DModelData* modelData =
        J3DModelLoaderDataBase::load(modelBuffer, 0x59020010);
    bool modelReady =
        modelData != nullptr && modelData->getMaterialNum() > 0 &&
        modelData->getShapeNum() > 0;
    if (modelReady) {
        modelReady = configure_custom_model_lighting(modelData);
    }
    if (modelReady) {
        modelReady = modelData->newSharedDisplayList(
            J3DMdlFlag_UseSingleDL) == kJ3DError_Success;
        if (modelReady) {
            modelData->simpleCalcMaterial(const_cast<MtxP>(j3dDefaultMtx));
            modelData->makeSharedDL();
        }
    }
    if (modelReady) {
        g_truthMaskModel =
            mDoExt_J3DModel__create(modelData, 0x80000, 0x11000084);
    }
    mDoExt_setCurrentHeap(previousHeap);
    if (g_truthMaskModel == nullptr) {
        mDoExt_destroyExpHeap(g_truthMaskHeap);
        g_truthMaskHeap = nullptr;
        svc_log->error(mod_ctx, "Failed to create the custom Stone Mask model");
        g_truthMaskLoadFailed = true;
        return;
    }
    svc_log->info(mod_ctx, "Custom Stone Mask model loaded");
}

void draw_truth_mask_on_player(ModContext*, void* args, void*, void*) {
    auto* player = mods::arg<daAlink_c*>(args, 0);
    if (!truth_mask_stealth_active() || player == nullptr ||
        player->checkWolf() || g_truthMaskModel == nullptr)
    {
        return;
    }

    mDoMtx_stack_c::copy(player->getHeadMtx());
    mDoMtx_stack_c::transM(
        kTruthMaskFaceOffsetX, kTruthMaskFaceOffsetY, 0.0f);
    mDoMtx_stack_c::YrotM(kTruthMaskFaceRotationY);
    mDoMtx_stack_c::ZrotM(kTruthMaskFaceRotationZ);
    mDoMtx_stack_c::YrotM(kTruthMaskModelLocalRollY);
    mDoMtx_stack_c::scaleM(
        kTruthMaskModelScaleX, kTruthMaskModelScaleY, kTruthMaskModelScaleZ);
    g_truthMaskModel->setBaseTRMtx(mDoMtx_stack_c::get());

    dKy_tevstr_c tevStr{};
    g_env_light.settingTevStruct(0, &player->current.pos, &tevStr);
    g_env_light.setLightTevColorType_MAJI(g_truthMaskModel, &tevStr);
    mDoExt_modelUpdateDL(g_truthMaskModel);
}

DEFINE_HOOK(&fopAcM_searchActorAngleY, SearchActorAngleY);
DEFINE_HOOK(&fopAcM_searchActorAngleX, SearchActorAngleX);
DEFINE_HOOK(&fopAcM_searchActorDistance, SearchActorDistance);
DEFINE_HOOK(&fopAcM_searchActorDistance2, SearchActorDistance2);
DEFINE_HOOK(&fopAcM_searchActorDistanceXZ, SearchActorDistanceXZ);
DEFINE_HOOK(&fopAcM_searchActorDistanceXZ2, SearchActorDistanceXZ2);
DEFINE_HOOK(&fopAcM_seenActorAngleY, SeenActorAngleY);
DEFINE_HOOK(&fpcMtd_Execute, ExecuteProcessMethod);
DEFINE_HOOK_SYMBOL(
    "src/d/actor/d_a_e_yc.cpp#daE_YC_Execute",
    int(e_yc_class*),
    KargorokExecute);
