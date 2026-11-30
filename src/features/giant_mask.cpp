constexpr char kGiantMaskModelResource[] = "giant_mask.bmd";
constexpr f32 kGiantMaskModelScale = 1.2f;
constexpr f32 kGiantMaskFaceOffsetX = 8.0f;
constexpr f32 kGiantMaskFaceOffsetY = -6.0f;
constexpr s16 kGiantMaskFaceRotationY = 0x4000;
constexpr s16 kGiantMaskModelLocalRollZ = 0x8000;
constexpr f32 kGiantMaskPlayerScale = 2.0f;
constexpr u32 kGiantMaskModelHeapOverhead = 0x40000;

bool g_giantMaskDrawObserved = false;

bool giant_mask_active_for_player(const daAlink_c* player) {
    return player != nullptr && player == daAlink_getAlinkActorClass() &&
           g_giantMaskActive && !g_hoverBootsEquipped && !player->checkWolf();
}

void update_giant_mask_resource() {
    if (!g_giantMaskActive || g_giantMaskLoadFailed) {
        return;
    }
    if (g_giantMaskModel != nullptr) {
        return;
    }
    if (g_giantMaskHeap != nullptr) {
        svc_log->error(
            mod_ctx, "Giant's Mask heap exists without its model; refusing another allocation");
        g_giantMaskLoadFailed = true;
        return;
    }

    ResourceBuffer modelResource = RESOURCE_BUFFER_INIT;
    const ModResult result =
        svc_resource->load(mod_ctx, kGiantMaskModelResource, &modelResource);
    if (result != MOD_OK || modelResource.data == nullptr) {
        svc_resource->free(mod_ctx, &modelResource);
        svc_log->error(
            mod_ctx, "Failed to load the custom Giant's Mask model resource");
        g_giantMaskLoadFailed = true;
        return;
    }
    if (modelResource.size < 8 ||
        std::memcmp(modelResource.data, "J3D2bmd3", 8) != 0 ||
        modelResource.size >
            std::numeric_limits<u32>::max() - kGiantMaskModelHeapOverhead)
    {
        svc_resource->free(mod_ctx, &modelResource);
        svc_log->error(
            mod_ctx, "Custom Giant's Mask BMD has an invalid signature or size");
        g_giantMaskLoadFailed = true;
        return;
    }

    g_giantMaskHeap = JKRExpHeap::create(
        static_cast<u32>(modelResource.size) + kGiantMaskModelHeapOverhead,
        mDoExt_getGameHeap(), true);
    if (g_giantMaskHeap == nullptr) {
        svc_resource->free(mod_ctx, &modelResource);
        svc_log->error(mod_ctx, "Failed to create the Giant's Mask model heap");
        g_giantMaskLoadFailed = true;
        return;
    }

    void* modelBuffer = g_giantMaskHeap->alloc(
        static_cast<u32>(modelResource.size), 0x20);
    if (modelBuffer == nullptr) {
        svc_resource->free(mod_ctx, &modelResource);
        mDoExt_destroyExpHeap(g_giantMaskHeap);
        g_giantMaskHeap = nullptr;
        svc_log->error(mod_ctx, "Failed to allocate the Giant's Mask model buffer");
        g_giantMaskLoadFailed = true;
        return;
    }
    std::memcpy(modelBuffer, modelResource.data, modelResource.size);
    svc_resource->free(mod_ctx, &modelResource);

    JKRHeap* previousHeap = mDoExt_setCurrentHeap(g_giantMaskHeap);
    J3DModelData* modelData =
        J3DModelLoaderDataBase::load(modelBuffer, 0x59020010);
    bool modelReady =
        modelData != nullptr && modelData->getMaterialNum() > 0 &&
        modelData->getShapeNum() > 0;
    const char* modelFailureMessage = nullptr;
    if (modelData == nullptr) {
        modelFailureMessage =
            "J3D loader rejected the custom Giant's Mask BMD";
    } else if (modelData->getMaterialNum() == 0 ||
               modelData->getShapeNum() == 0)
    {
        modelFailureMessage =
            "Custom Giant's Mask BMD has no materials or shapes";
    }
    if (modelReady) {
        modelReady = configure_custom_model_lighting(modelData);
        if (!modelReady) {
            modelFailureMessage =
                "Failed to configure lighting for the custom Giant's Mask";
        }
    }
    if (modelReady) {
        modelReady = modelData->newSharedDisplayList(
            J3DMdlFlag_UseSingleDL) == kJ3DError_Success;
        if (modelReady) {
            modelData->simpleCalcMaterial(const_cast<MtxP>(j3dDefaultMtx));
            modelData->makeSharedDL();
        } else {
            modelFailureMessage =
                "Failed to create the Giant's Mask shared display list";
        }
    }
    if (modelReady) {
        g_giantMaskModel =
            mDoExt_J3DModel__create(modelData, 0x80000, 0x11000084);
        if (g_giantMaskModel == nullptr) {
            modelFailureMessage =
                "Failed to create a J3D model for the custom Giant's Mask";
        }
    }
    mDoExt_setCurrentHeap(previousHeap);
    if (g_giantMaskModel == nullptr) {
        mDoExt_destroyExpHeap(g_giantMaskHeap);
        g_giantMaskHeap = nullptr;
        svc_log->error(
            mod_ctx, modelFailureMessage != nullptr
                ? modelFailureMessage
                : "Failed to create the custom Giant's Mask model");
        g_giantMaskLoadFailed = true;
        return;
    }
    svc_log->info(mod_ctx, "Custom Giant's Mask model loaded");
}

void update_giant_mask() {
    auto* player = static_cast<daAlink_c*>(dComIfGp_getLinkPlayer());
    if (g_hoverBootsEquipped ||
        (player != nullptr && player->checkWolf()))
    {
        g_giantMaskActive = false;
    }
    if (g_giantMaskActive) {
        update_giant_mask_resource();
    }
}

void apply_giant_mask_player_scale(ModContext*, void* args, void*, void*) {
    auto* player = mods::arg<daAlink_c*>(args, 0);
    if (!giant_mask_active_for_player(player) || player->mpLinkModel == nullptr) {
        return;
    }

    MtxP matrix = player->mpLinkModel->getBaseTRMtx();
    for (int row = 0; row < 3; ++row) {
        for (int column = 0; column < 3; ++column) {
            matrix[row][column] *= kGiantMaskPlayerScale;
        }
    }
    DCStoreRangeNoSync(matrix, sizeof(Mtx));
}

void draw_giant_mask_on_player(ModContext*, void* args, void*, void*) {
    auto* player = mods::arg<daAlink_c*>(args, 0);
    if (!giant_mask_active_for_player(player) || g_giantMaskModel == nullptr) {
        return;
    }
    if (!g_giantMaskDrawObserved) {
        svc_log->info(mod_ctx, "Giant's Mask draw hook reached");
        g_giantMaskDrawObserved = true;
    }

    mDoMtx_stack_c::copy(player->getHeadMtx());
    mDoMtx_stack_c::transM(
        kGiantMaskFaceOffsetX, kGiantMaskFaceOffsetY, 0.0f);
    mDoMtx_stack_c::YrotM(kGiantMaskFaceRotationY);
    mDoMtx_stack_c::ZrotM(kGiantMaskModelLocalRollZ);
    mDoMtx_stack_c::scaleM(
        kGiantMaskModelScale, kGiantMaskModelScale, kGiantMaskModelScale);
    g_giantMaskModel->setBaseTRMtx(mDoMtx_stack_c::get());

    dKy_tevstr_c tevStr{};
    g_env_light.settingTevStruct(0, &player->current.pos, &tevStr);
    g_env_light.setLightTevColorType_MAJI(g_giantMaskModel, &tevStr);
    mDoExt_modelUpdateDL(g_giantMaskModel);
}

void deactivate_giant_mask_after_scene_change(
    ModContext*, void*, void* retval, void*)
{
    if (retval != nullptr && *static_cast<int*>(retval) != 0) {
        g_giantMaskActive = false;
    }
}

void shutdown_giant_mask() {
    g_giantMaskActive = false;
    g_giantMaskModel = nullptr;
    if (g_giantMaskHeap != nullptr) {
        mDoExt_destroyExpHeap(g_giantMaskHeap);
        g_giantMaskHeap = nullptr;
    }
    g_giantMaskDrawObserved = false;
    g_giantMaskLoadFailed = false;
}

DEFINE_HOOK(&daAlink_c::setMatrix, GiantMaskSetMatrix);
