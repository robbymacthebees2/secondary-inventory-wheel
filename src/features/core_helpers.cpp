bool configure_custom_model_lighting(J3DModelData* modelData) {
    if (modelData == nullptr) {
        return false;
    }

    J3DColorChanInfo lightingChannelInfo{};
    lightingChannelInfo.mEnable = 1;
    lightingChannelInfo.mMatSrc = GX_SRC_REG;
    lightingChannelInfo.mLightMask =
        GX_LIGHT0 | GX_LIGHT1 | GX_LIGHT2 | GX_LIGHT3 |
        GX_LIGHT4 | GX_LIGHT5 | GX_LIGHT6 | GX_LIGHT7;
    lightingChannelInfo.mDiffuseFn = GX_DF_CLAMP;
    lightingChannelInfo.mAttnFn = GX_AF_SPOT;
    lightingChannelInfo.mAmbSrc = GX_SRC_REG;
    const J3DColorChan lightingChannel(lightingChannelInfo);

    for (u16 i = 0; i < modelData->getMaterialNum(); ++i) {
        J3DMaterial* material = modelData->getMaterialNodePointer(i);
        if (material == nullptr || material->getColorBlock() == nullptr) {
            return false;
        }

        material->change();
        material->getColorBlock()->setColorChanNum(1);
        material->getColorBlock()->setColorChan(0, lightingChannel);
        J3DTevBlock* tevBlock = material->getTevBlock();
        if (tevBlock == nullptr || tevBlock->getTevStageNum() == 0) {
            return false;
        }
        J3DTevStage* stage = tevBlock->getTevStage(0);
        if (stage == nullptr) {
            return false;
        }
        stage->setTevColorAB(GX_CC_KONST, GX_CC_TEXC);
        stage->setTevColorCD(GX_CC_RASC, GX_CC_C0);
        stage->setTevColorOp(
            GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_4, GX_TRUE, GX_TEVPREV);
        tevBlock->setTevKColorSel(0, GX_TEV_KCSEL_K0);
        J3DMaterialAnm* materialAnm = JKR_NEW J3DMaterialAnm();
        if (materialAnm == nullptr) {
            return false;
        }
        material->setMaterialAnm(materialAnm);
    }

    return true;
}

bool wheelOpensDown() {
    int64_t value = kWheelOpensDown;
    return g_wheelOpenDirection != 0 &&
           svc_config->get_int(mod_ctx, g_wheelOpenDirection, &value) == MOD_OK &&
           value == kWheelOpensDown;
}

int64_t hoverPlaneRaiseBinding() {
    int64_t value = kHoverPlaneRaiseDefaultBinding;
    if (g_hoverPlaneRaiseBinding == 0 ||
        svc_config->get_int(mod_ctx, g_hoverPlaneRaiseBinding, &value) != MOD_OK)
    {
        if (!g_hoverPlaneRaiseConfigReadFailureReported) {
            svc_log->warn(mod_ctx, "could not read Hover Boots raise-plane button config");
            g_hoverPlaneRaiseConfigReadFailureReported = true;
        }
        return kHoverPlaneRaiseDefaultBinding;
    }

    g_hoverPlaneRaiseConfigReadFailureReported = false;
    return std::clamp(value, static_cast<int64_t>(0), static_cast<int64_t>(7));
}

int64_t hoverPlaneLowerBinding() {
    int64_t value = kHoverPlaneLowerDefaultBinding;
    if (g_hoverPlaneLowerBinding == 0 ||
        svc_config->get_int(mod_ctx, g_hoverPlaneLowerBinding, &value) != MOD_OK)
    {
        if (!g_hoverPlaneLowerBindingConfigReadFailureReported) {
            svc_log->warn(mod_ctx, "could not read Hover Boots lower-plane binding config");
            g_hoverPlaneLowerBindingConfigReadFailureReported = true;
        }
        return kHoverPlaneLowerDefaultBinding;
    }

    g_hoverPlaneLowerBindingConfigReadFailureReported = false;
    return std::clamp(value, static_cast<int64_t>(0), static_cast<int64_t>(5));
}

bool hoverPlaneLowerBindingHeld(int64_t binding) {
    const u32 buttons = mDoCPd_c::getHold(PAD_1);
    const u32 extendedButtons = JUTGamePad::mPadStatus[PAD_1].extButton;
    switch (binding) {
    case 0:
        return PADGetNativeButtonPressed(PAD_1) == kNativeLeftShoulderButton;
    case 1:
        return (buttons & PAD_TRIGGER_L) == 0 && mDoCPd_c::getAnalogL(PAD_1) >= 0.5f;
    case 2:
        return (extendedButtons & PAD_BUTTON_LEFT_STICK) != 0;
    case 3:
        return (buttons & PAD_TRIGGER_R) != 0;
    case 4:
        return (buttons & PAD_TRIGGER_R) == 0 && mDoCPd_c::getAnalogR(PAD_1) >= 0.5f;
    case 5:
        return (extendedButtons & PAD_BUTTON_RIGHT_STICK) != 0;
    default:
        return false;
    }
}

bool get_bool_option(ConfigVarHandle handle, bool fallback) {
    bool value = fallback;
    if (handle == 0 || svc_config->get_bool(mod_ctx, handle, &value) != MOD_OK) {
        return fallback;
    }
    return value;
}

bool secondaryWheelBindingEnabled() {
    return get_bool_option(g_secondaryWheelBindingEnabled, true);
}

bool mapOpensDown() {
    return !g_twilitItemsActive && secondaryWheelBindingEnabled() && !wheelOpensDown();
}

bool vanillaAutoJumpDisabled() {
    return get_bool_option(g_disableVanillaAutoJump, false);
}

bool infiniteLavaWalkEnabled() {
    return get_bool_option(g_infiniteLavaWalk, false);
}

bool twilightWardEnabled() {
    return get_bool_option(g_twilightWard, false);
}

bool hawkOneShotDamageEnabled() {
    return get_bool_option(g_hawkOneShotDamage, false);
}

bool hoverBootsWaterWalkingEnabled() {
    return get_bool_option(g_hoverBootsWaterWalking, false);
}

bool sitHealingEnabled() {
    return get_bool_option(g_sitHealingEnabled, false);
}

bool spinnerSurfaceBounceDisabled() {
    return get_bool_option(g_disableSpinnerSurfaceBounce, false);
}

bool spinnerAttackAlwaysActive() {
    return get_bool_option(g_spinnerAttackAlwaysActive, false);
}

bool shieldSurfRBoostEnabled() {
    return get_bool_option(g_shieldSurfRBoost, false);
}

bool hoverBootsAirwalkingEnabled() {
    return !hoverBootsWaterWalkingEnabled();
}

bool is_hover_boots_hovering(const daAlink_c* alink) {
    if (alink == nullptr || !hoverBootsAirwalkingEnabled() ||
        !g_hoverBootsEquipped || !g_hoverGroundHeightValid ||
        alink->mLinkAcch.ChkGroundHit() || alink->checkEventRun() ||
        alink->checkModeFlg(daAlink_c::MODE_SWIMMING))
    {
        return false;
    }

    const bool settledAtPlane =
        std::abs(alink->current.pos.y - g_hoverGroundHeight) <= 1.0f &&
        alink->speed.y <= 0.0f;
    return g_hoverAtSurface || settledAtPlane;
}

bool rupeeMagnetEnabled() {
    return get_bool_option(g_rupeeMagnetEnabled, false);
}

bool rupeeMagnetClawshotOrbsEnabled() {
    return get_bool_option(g_rupeeMagnetClawshotOrbs, false);
}

int64_t rupeeMagnetRadiusPercent() {
    int64_t value = kRupeeMagnetDefaultRadiusPercent;
    if (g_rupeeMagnetRadiusPercent == 0 ||
        svc_config->get_int(mod_ctx, g_rupeeMagnetRadiusPercent, &value) != MOD_OK)
    {
        return kRupeeMagnetDefaultRadiusPercent;
    }
    return std::clamp(value, kRupeeMagnetMinRadiusPercent, kRupeeMagnetMaxRadiusPercent);
}

void initialize_sit_music_options() {
    if (g_sitMusicOptionsInitialized) {
        return;
    }

    constexpr char kSitMusicTrackLabels[kSitMusicOptionCount][48] = {
        "New Wave Bossa Nova",
        "Goron Lullaby",
        "Minuet of Forest",
        "Nocturne of Shadow",
        "Forest Temple",
        "Dragon Roost",
        "OoT",
        "Outset Island",
        "Ganondorf",
        "Astral Observatory",
        "Final Hours",
    };
    for (size_t i = 0; i < kSitMusicOptionCount; ++i) {
        std::memcpy(
            g_sitMusicOptionLabelStorage[i].data(),
            kSitMusicTrackLabels[i],
            sizeof(kSitMusicTrackLabels[i]));
        g_sitMusicOptionLabels[i] = g_sitMusicOptionLabelStorage[i].data();
    }
    g_sitMusicOptionsInitialized = true;
}

int64_t sitMusicSelection() {
    int64_t value = 0;
    if (g_sitMusicTrack == 0 ||
        svc_config->get_int(mod_ctx, g_sitMusicTrack, &value) != MOD_OK)
    {
        if (!g_sitMusicConfigReadFailureReported) {
            svc_log->warn(mod_ctx, "could not read Sit music selector config");
            g_sitMusicConfigReadFailureReported = true;
        }
        return -1;
    }
    g_sitMusicConfigReadFailureReported = false;
    if (value < 0 ||
        value >= static_cast<int64_t>(kSitMusicOptionCount))
    {
        return -1;
    }
    return value;
}

bool is_rupee(u8 itemNo) {
    switch (itemNo) {
    case dItemNo_GREEN_RUPEE_e:
    case dItemNo_BLUE_RUPEE_e:
    case dItemNo_YELLOW_RUPEE_e:
    case dItemNo_RED_RUPEE_e:
    case dItemNo_PURPLE_RUPEE_e:
    case dItemNo_ORANGE_RUPEE_e:
    case dItemNo_SILVER_RUPEE_e:
        return true;
    default:
        return false;
    }
}

bool isSecondaryRing(const dMenu_Ring_c* ring) {
    return ring != nullptr && ring == g_secondaryRing;
}

bool secondaryTunicAssigned(int button) {
    if (button < 0 || button > (g_twilitItemsActive ? 2 : 1)) {
        return false;
    }

    if (g_twilitItemsActive) {
        return twilit_item_id_assigned_to_button(kGoronTunicItemId, button);
    }

    return g_secondarySelectedItems[button] == kGoronTunicSlot;
}

u8 shield_surf_display_item() {
    const u8 shield = dComIfGs_getSelectEquipShield();
    return shield == dItemNo_NONE_e ? dItemNo_SHIELD_e : shield;
}

u8 secondaryItemIdForSlot(u8 slotId) {
    if (slotId == kShieldSurfSlot) {
        return kShieldSurfItemId;
    }
    if (slotId == kSitSlot) {
        return kSitItemId;
    }
    if (slotId == kGoronTunicSlot) {
        return kGoronTunicItemId;
    }
    if (slotId == kOcarinaSlot) {
        return kOcarinaItemId;
    }

    if (slotId >= kSecondarySlotBase &&
        slotId < kSecondarySlotBase + MAX_ITEM_SLOTS)
    {
        return g_secondarySlots[slotId - kSecondarySlotBase];
    }

    return dItemNo_NONE_e;
}

u8 secondaryDisplayItemForId(u8 itemId) {
    if (itemId == kShieldSurfItemId) {
        return shield_surf_display_item();
    }
    if (itemId == kSitItemId) {
        return dItemNo_WOOD_STICK_e;
    }
    if (itemId == kGoronTunicItemId) {
        return kGoronTunicDisplayItem;
    }
    if (itemId == kOcarinaItemId) {
        return kOcarinaDisplayItem;
    }
    if (itemId == kDinFireItem || itemId == kNayruLoveItem ||
        itemId == kGiantMaskItem)
    {
        return dItemNo_WOOD_STICK_e;
    }
    if (itemId == kDarkLinkItem || itemId == kIceArrowItem ||
        itemId == kLensOfTruthItem || itemId == kTruthMaskItem ||
        itemId == kBunnyHoodItem)
    {
        return dItemNo_WOOD_STICK_e;
    }
    if (itemId == kHawkGrassItem || itemId == kHoverBootsItem) {
        return dItemNo_WOOD_STICK_e;
    }
    return itemId;
}

u8 secondaryDisplayItemForSlot(u8 slotId) {
    return secondaryDisplayItemForId(secondaryItemIdForSlot(slotId));
}

bool isHawkGrassSlot(u8 slotId) {
    return slotId >= kSecondarySlotBase &&
           slotId < kSecondarySlotBase + MAX_ITEM_SLOTS &&
           g_secondarySlots[slotId - kSecondarySlotBase] == kHawkGrassItem;
}

SecondaryIconContext secondaryIconContextForSlot(u8 slotId) {
    if (slotId == kShieldSurfSlot) {
        return SecondaryIconContext::ShieldSurf;
    }
    if (slotId == kSitSlot) {
        return SecondaryIconContext::Sit;
    }
    if (slotId == kGoronTunicSlot) {
        return SecondaryIconContext::GoronTunic;
    }
    if (isHawkGrassSlot(slotId)) {
        return SecondaryIconContext::HawkGrass;
    }
    if (slotId >= kSecondarySlotBase &&
        slotId < kSecondarySlotBase + MAX_ITEM_SLOTS &&
        g_secondarySlots[slotId - kSecondarySlotBase] == kDarkLinkItem)
    {
        return SecondaryIconContext::DarkLink;
    }
    if (slotId >= kSecondarySlotBase &&
        slotId < kSecondarySlotBase + MAX_ITEM_SLOTS &&
        g_secondarySlots[slotId - kSecondarySlotBase] == kHoverBootsItem)
    {
        return SecondaryIconContext::HoverBoots;
    }
    if (slotId >= kSecondarySlotBase &&
        slotId < kSecondarySlotBase + MAX_ITEM_SLOTS &&
        g_secondarySlots[slotId - kSecondarySlotBase] == kIceArrowItem)
    {
        return SecondaryIconContext::IceArrow;
    }
    if (slotId >= kSecondarySlotBase &&
        slotId < kSecondarySlotBase + MAX_ITEM_SLOTS &&
        g_secondarySlots[slotId - kSecondarySlotBase] == kLensOfTruthItem)
    {
        return SecondaryIconContext::LensOfTruth;
    }
    if (slotId >= kSecondarySlotBase &&
        slotId < kSecondarySlotBase + MAX_ITEM_SLOTS &&
        g_secondarySlots[slotId - kSecondarySlotBase] == kTruthMaskItem)
    {
        return SecondaryIconContext::TruthMask;
    }
    if (slotId >= kSecondarySlotBase &&
        slotId < kSecondarySlotBase + MAX_ITEM_SLOTS &&
        g_secondarySlots[slotId - kSecondarySlotBase] == kBunnyHoodItem)
    {
        return SecondaryIconContext::BunnyHood;
    }
    if (slotId >= kSecondarySlotBase &&
        slotId < kSecondarySlotBase + MAX_ITEM_SLOTS)
    {
        const u8 item = g_secondarySlots[slotId - kSecondarySlotBase];
        if (item == kDinFireItem) {
            return SecondaryIconContext::DinFire;
        }
        if (item == kNayruLoveItem) {
            return SecondaryIconContext::NayruLove;
        }
        if (item == kGiantMaskItem) {
            return SecondaryIconContext::GiantMask;
        }
    }
    return SecondaryIconContext::None;
}

bool can_start_hawk_grass_whistle(const daAlink_c* alink) {
    return alink != nullptr && !alink->checkWolf() && !alink->checkEventRun() &&
           (alink->mProcID == daAlink_c::PROC_WAIT ||
            alink->mProcID == daAlink_c::PROC_MOVE);
}

void reset_hawk_grass_resource_load() {
    if (g_hawkGrassPhaseRequested) {
        dComIfG_resDelete(&g_hawkGrassPhase, "J_Tobi");
    }
    g_hawkGrassPhase = {};
    g_hawkGrassPhaseRequested = false;
    g_hawkGrassArchiveLoaded = false;
}

int begin_hawk_grass_whistle(daAlink_c* alink, u8 button) {
    if (alink != nullptr && alink->mProcID == daAlink_c::PROC_GRASS_WHISTLE_WAIT) {
        return 1;
    }
    if (!can_start_hawk_grass_whistle(alink)) {
        return 0;
    }

    if (dComIfG_getObjectRes("J_Tobi", 3) == nullptr) {
        svc_log->error(mod_ctx, "Hawk Grass model archive loaded without its model resource");
        reset_hawk_grass_resource_load();
        return 0;
    }

    alink->mSelectItemId = button;
    const int result = alink->procGrassWhistleWaitInit(0, -1, 0, 0, nullptr);
    if (alink->mProcID != daAlink_c::PROC_GRASS_WHISTLE_WAIT) {
        svc_log->warn(mod_ctx, "Hawk Grass whistle action was rejected by the game");
        return result;
    }

    alink->mLeftHandIndex = 0xFE;
    alink->setGrassWhistleModel(0);
    svc_log->info(mod_ctx, "Hawk Grass equipped; press A to play or B to cancel");
    return result;
}

void update_hawk_grass_resource() {
    if (!g_hawkGrassPhaseRequested || g_hawkGrassArchiveLoaded) {
        return;
    }

    const cPhs_Step phase = dComIfG_resLoad(&g_hawkGrassPhase, "J_Tobi");
    if (phase == cPhs_COMPLEATE_e) {
        if (dComIfG_getObjectRes("J_Tobi", 3) == nullptr) {
            svc_log->error(mod_ctx, "Loaded Hawk Grass archive is missing its model resource");
            reset_hawk_grass_resource_load();
            g_pendingHawkGrassUse = nullptr;
            return;
        }

        g_hawkGrassArchiveLoaded = true;
        svc_log->info(mod_ctx, "Hawk Grass model archive loaded");
        if (g_pendingHawkGrassUse != nullptr) {
            auto* pendingAlink = g_pendingHawkGrassUse;
            auto* alink = static_cast<daAlink_c*>(dComIfGp_getLinkPlayer());
            const u8 button = g_pendingHawkGrassButton;
            g_pendingHawkGrassUse = nullptr;
            if (alink == pendingAlink && can_start_hawk_grass_whistle(alink)) {
                begin_hawk_grass_whistle(alink, button);
            }
        }
    } else if (phase == cPhs_ERROR_e || phase == cPhs_UNK3_e) {
        g_pendingHawkGrassUse = nullptr;
        reset_hawk_grass_resource_load();
        svc_log->error(mod_ctx, "Failed to load the Hawk Grass model archive");
    }
}

void update_ice_keese_resource() {
    IceKeeseResourceUpdateGuard updateGuard(g_iceKeeseResourceUpdateActive);
    if (!updateGuard.acquired()) {
        return;
    }

    if ((!g_iceArrowSelected && !g_iceKeesePhaseRequested) ||
        g_iceKeeseArchiveLoaded || g_iceKeeseLoadFailed ||
        g_iceKeeseHeap != nullptr || g_iceKeeseModel != nullptr)
    {
        return;
    }

    g_iceKeesePhaseRequested = true;
    const cPhs_Step phase = dComIfG_resLoad(&g_iceKeesePhase, "E_ib");
    if (phase == cPhs_COMPLEATE_e) {
        g_iceKeeseArchiveLoaded = true;
        auto* modelData = static_cast<J3DModelData*>(
            dComIfG_getObjectRes("E_ib", kIceKeeseModelResource));
        if (modelData == nullptr) {
            svc_log->error(mod_ctx, "Failed to get the Ice Keese model resource");
            g_iceKeeseLoadFailed = true;
            return;
        }

        g_iceKeeseHeap = JKRExpHeap::create(0x40000, mDoExt_getGameHeap(), true);
        if (g_iceKeeseHeap == nullptr) {
            svc_log->error(mod_ctx, "Failed to create the Ice Keese model heap");
            g_iceKeeseLoadFailed = true;
            return;
        }

        JKRHeap* previousHeap = mDoExt_setCurrentHeap(g_iceKeeseHeap);
        g_iceKeeseModel = mDoExt_J3DModel__create(modelData, 0x80000, 0x11000084);
        mDoExt_setCurrentHeap(previousHeap);
        if (g_iceKeeseModel == nullptr) {
            mDoExt_destroyExpHeap(g_iceKeeseHeap);
            g_iceKeeseHeap = nullptr;
            svc_log->error(mod_ctx, "Failed to create the Ice Keese model");
            g_iceKeeseLoadFailed = true;
            return;
        }

        svc_log->info(mod_ctx, "Ice Keese arrow-tip model loaded");
    } else if (phase == cPhs_ERROR_e || phase == cPhs_UNK3_e) {
        svc_log->error(mod_ctx, "Failed to load the Ice Keese model archive");
        g_iceKeeseLoadFailed = true;
    }
}

const char* secondaryItemNameForSlot(u8 slotId) {
    if (slotId == kShieldSurfSlot) {
        return "Shield Surf";
    }
    if (slotId == kSitSlot) {
        return "Sit";
    }
    if (slotId == kGoronTunicSlot) {
        return "Goron Tunic";
    }
    if (slotId == kOcarinaSlot) {
        return "Ocarina";
    }

    if (slotId >= kSecondarySlotBase &&
        slotId < kSecondarySlotBase + MAX_ITEM_SLOTS)
    {
        const u8 item = g_secondarySlots[slotId - kSecondarySlotBase];
        if (item == kHawkGrassItem) {
            return "Hawk Grass";
        }
        if (item == kHoverBootsItem) {
            return "Hover Boots";
        }
        if (item == kDarkLinkItem) {
            return "Dark Link Form";
        }
        if (item == kIceArrowItem) {
            return "Ice Arrow (Bow)";
        }
        if (item == kLensOfTruthItem) {
            return "Lens of Truth";
        }
        if (item == kTruthMaskItem) {
            return "Stone Mask";
        }
        if (item == kDinFireItem) {
            return "Din's Fire";
        }
        if (item == kNayruLoveItem) {
            return "Nayru's Love";
        }
        if (item == kGiantMaskItem) {
            return "Giant's Mask";
        }
        if (item == kBunnyHoodItem) {
            return "Bunny Hood";
        }
    }

    return "";
}

bool secondaryHawkGrassAssigned(int button) {
    if (button < 0 || button > (g_twilitItemsActive ? 2 : 1)) {
        return false;
    }

    if (g_twilitItemsActive) {
        return twilit_item_id_assigned_to_button(kHawkGrassItem, button);
    }

    const u8 slotId = g_secondarySelectedItems[button];
    return slotId >= kSecondarySlotBase &&
           slotId < kSecondarySlotBase + MAX_ITEM_SLOTS &&
           g_secondarySlots[slotId - kSecondarySlotBase] == kHawkGrassItem;
}

bool secondaryHoverBootsAssigned(int button) {
    if (button < 0 || button > (g_twilitItemsActive ? 2 : 1)) {
        return false;
    }

    if (g_twilitItemsActive) {
        return twilit_item_id_assigned_to_button(kHoverBootsItem, button);
    }

    const u8 slotId = g_secondarySelectedItems[button];
    return slotId >= kSecondarySlotBase &&
           slotId < kSecondarySlotBase + MAX_ITEM_SLOTS &&
           g_secondarySlots[slotId - kSecondarySlotBase] == kHoverBootsItem;
}

void spawn_hawk_for_grass(daAlink_c* alink) {
    auto* existingHawk = static_cast<daNPC_TK_c*>(fopAcM_SearchByName(fpcNm_NPC_TK_e));
    if (existingHawk != nullptr) {
        g_spawnedHawkId = fopAcM_GetID(existingHawk);
        g_spawnedHawkAttackSeen = false;
        g_spawnedHawkReturnSeen = false;
        g_spawnedHawkIdleFrames = 0;
        svc_log->info(mod_ctx, "Tracking Hawk selected by modded Hawk Grass");
        return;
    }

    cXyz spawnPosition = alink->current.pos;
    spawnPosition.y += 300.0f;
    const fpc_ProcID hawkId = fopAcM_create(
        fpcNm_NPC_TK_e, 0xFFFFFFFF, &spawnPosition, fopAcM_GetRoomNo(alink),
        &alink->shape_angle, nullptr, -1);
    if (hawkId == fpcM_ERROR_PROCESS_ID_e) {
        svc_log->error(mod_ctx, "Failed to create Hawk actor for Hawk Grass");
    } else {
        g_spawnedHawkId = hawkId;
        g_spawnedHawkAttackSeen = false;
        g_spawnedHawkReturnSeen = false;
        g_spawnedHawkIdleFrames = 0;
        svc_log->info(mod_ctx, "Created Hawk actor for Hawk Grass");
    }
}

void spawn_hawk_after_grass_sound(ModContext*, void* args, void*, void*) {
    auto* alink = mods::arg<daAlink_c*>(args, 0);
    const u32 soundId = mods::arg<u32>(args, 1);
    if (alink == nullptr || soundId != Z2SE_PLAY_REED_TOBIKUSA ||
        alink->mProcID != daAlink_c::PROC_GRASS_WHISTLE_WAIT ||
        alink->field_0x3198 != 0x100)
    {
        return;
    }
    if (!g_quickAccessHawkGrassUseActive &&
        !secondaryHawkGrassAssigned(alink->mSelectItemId))
    {
        return;
    }

    spawn_hawk_for_grass(alink);
    g_quickAccessHawkGrassUseActive = false;
}

void update_spawned_hawk_cleanup() {
    if (g_spawnedHawkId == fpcM_ERROR_PROCESS_ID_e) {
        return;
    }

    fopAc_ac_c* actor = nullptr;
    if (!fopAcM_SearchByID(g_spawnedHawkId, &actor) || actor == nullptr) {
        g_spawnedHawkId = fpcM_ERROR_PROCESS_ID_e;
        g_spawnedHawkAttackSeen = false;
        g_spawnedHawkReturnSeen = false;
        g_spawnedHawkIdleFrames = 0;
        return;
    }

    auto* hawk = static_cast<daNPC_TK_c*>(actor);
    const bool hawkAttacking = hawk->mActionType == 3;
    hawk->mSphere.SetAtType(hawkAttacking ? kHawkAttackType : AT_TYPE_THROW_OBJ);
    hawk->mSphere.SetAtAtp(hawkAttacking && hawkOneShotDamageEnabled() ? 80 : 1);
    if (hawk->mActionType == 3) {
        g_spawnedHawkAttackSeen = true;
    }
    if (g_spawnedHawkAttackSeen && hawk->mActionType == 4) {
        g_spawnedHawkReturnSeen = true;
    }

    auto* alink = static_cast<daAlink_c*>(dComIfGp_getLinkPlayer());
    const bool linkUsingHawk =
        alink != nullptr &&
        (alink->mProcID == daAlink_c::PROC_HAWK_CATCH ||
            alink->mProcID == daAlink_c::PROC_HAWK_SUBJECT);
    if (g_spawnedHawkAttackSeen && g_spawnedHawkReturnSeen &&
        hawk->mActionType == 0 && !linkUsingHawk)
    {
        ++g_spawnedHawkIdleFrames;
    } else {
        g_spawnedHawkIdleFrames = 0;
    }

    if (g_spawnedHawkIdleFrames >= kHawkIdleDespawnDelayFrames) {
        fopAcM_delete(hawk);
        g_spawnedHawkId = fpcM_ERROR_PROCESS_ID_e;
        g_spawnedHawkAttackSeen = false;
        g_spawnedHawkReturnSeen = false;
        g_spawnedHawkIdleFrames = 0;
        svc_log->info(mod_ctx, "Removed modded Hawk after five idle seconds");
        return;
    }

}

bool secondaryItemAssigned(int button) {
    if (button < 0 || button > (g_twilitItemsActive ? 2 : 1)) {
        return false;
    }

    if (g_twilitItemsActive) {
        return twilit_item_assigned_to_button(button);
    }

    return secondaryItemIdForSlot(g_secondarySelectedItems[button]) != dItemNo_NONE_e;
}

bool isValidSecondaryAssignment(int64_t slotId) {
    return slotId == dItemNo_NONE_e || slotId == kShieldSurfSlot ||
           slotId == kSitSlot || slotId == kGoronTunicSlot ||
           slotId == kOcarinaSlot ||
           (slotId >= kSecondarySlotBase &&
            slotId < kSecondarySlotBase + MAX_ITEM_SLOTS);
}
