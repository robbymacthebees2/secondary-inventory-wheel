ModResult store_secondary_assignment_sets(ModContext* ctx) {
    SecondaryAssignmentSaveData assignments{};
    assignments.active = g_secondarySelectedItems;
    assignments.alternate = g_secondaryAlternateSelectedItems;
    assignments.alternateGameItems = g_extraItemSetAlternateItems;
    assignments.alternateGameMixItems = g_extraItemSetAlternateMixItems;
    return svc_save->set_blob(
        ctx, kSecondaryAssignmentsBlobName, &assignments, sizeof(assignments));
}

void swap_vanilla_item_sets() {
    if (!get_bool_option(g_extraItemSetsEnabled, true)) {
        return;
    }

    for (int index = 0; index < MAX_SELECT_ITEM; ++index) {
        const u8 activeItem = dComIfGs_getSelectItemIndex(index);
        const u8 activeMixItem = dComIfGs_getMixItemIndex(index);
        dComIfGs_setSelectItemIndex(index, g_extraItemSetAlternateItems[index]);
        dComIfGs_setMixItemIndex(index, g_extraItemSetAlternateMixItems[index]);
        g_extraItemSetAlternateItems[index] = activeItem;
        g_extraItemSetAlternateMixItems[index] = activeMixItem;
    }
    Z2GetAudioMgr()->seStart(
        Z2SE_SY_ITEM_SET_X, nullptr, 0, 0, 1.0f, 1.0f, -1.0f, -1.0f, 0);
}

void swap_secondary_assignment_sets() {
    swap_vanilla_item_sets();
    std::swap(g_secondarySelectedItems, g_secondaryAlternateSelectedItems);

    if (g_secondaryRing != nullptr) {
        for (int button = 0; button < 2; ++button) {
            const u8 slot = g_secondarySelectedItems[button];
            g_secondaryRing->setSelectItem(
                button, secondaryDisplayItemForSlot(slot));
            const auto found = std::find(
                g_secondaryWheelSlotIds.begin(),
                g_secondaryWheelSlotIds.end(), slot);
            const u8 wheelSlot = found == g_secondaryWheelSlotIds.end()
                ? dItemNo_NONE_e
                : static_cast<u8>(found - g_secondaryWheelSlotIds.begin());
            if (button == 0) {
                g_secondaryRing->mXButtonSlot = wheelSlot;
            } else {
                g_secondaryRing->mYButtonSlot = wheelSlot;
            }
        }
    }

    if (!secondaryTunicAssigned(0) && !secondaryTunicAssigned(1)) {
        g_goronTunicEquipped = false;
        g_goronLavaContactFrames = 0;
    }
    if (!secondaryHoverBootsAssigned(0) && !secondaryHoverBootsAssigned(1)) {
        disable_hover_boots();
    }

    if (g_secondaryHudAssignmentsInitialized) {
        g_secondaryHudAssignments = g_secondarySelectedItems;
        for (int button = 0; button < 2; ++button) {
            g_secondaryHudRefreshPending[button] = true;
        }
    }

    if (store_secondary_assignment_sets(mod_ctx) != MOD_OK) {
        svc_log->error(mod_ctx, "failed to save extra item set assignments");
    }
}

bool extra_item_set_swap_combo_active() {
    return g_secondaryExtraButtonsSwapInput &&
           (!g_twilitItemsActive || get_bool_option(g_extraItemSetsEnabled, true));
}

bool right_trigger_held(const interface_of_controller_pad& pad) {
    return pad.mHoldLockR != 0 || (pad.mButtonFlags & PAD_TRIGGER_R) != 0;
}

void suppress_z_item_input_while_right_trigger_held(
    ModContext*, void* args, void*, void*)
{
    auto* alink = mods::arg<daAlink_c*>(args, 0);
    if (alink == nullptr || !right_trigger_held(mDoCPd_c::getCpadInfo(PAD_1))) {
        return;
    }

    alink->mItemTrigger &= static_cast<u8>(~daAlink_c::BTN_Z);
    alink->mItemButton &= static_cast<u8>(~daAlink_c::BTN_Z);
}

HookAction suppress_z_item_action_while_right_trigger_held(
    ModContext*, void* args, void*, void*)
{
    auto* alink = mods::arg<daAlink_c*>(args, 0);
    if (alink != nullptr && right_trigger_held(mDoCPd_c::getCpadInfo(PAD_1))) {
        alink->mItemTrigger &= static_cast<u8>(~daAlink_c::BTN_Z);
        alink->mItemButton &= static_cast<u8>(~daAlink_c::BTN_Z);
    }
    return HOOK_CONTINUE;
}

bool extra_buttons_swap_requested() {
    if (g_secondaryExtraButtonsSwapHandled || !extra_item_set_swap_combo_active()) {
        return false;
    }

    auto* alink = static_cast<daAlink_c*>(dComIfGp_getLinkPlayer());
    if (alink != nullptr) {
        alink->mItemTrigger &= static_cast<u8>(~daAlink_c::BTN_Z);
        alink->mItemButton &= static_cast<u8>(~daAlink_c::BTN_Z);
    }

    g_secondaryExtraButtonsSwapHandled = true;
    g_secondaryExtraButtonsSwapInput = false;
    return true;
}

void capture_extra_item_set_input(ModContext*, void*, void*, void*) {
    auto& pad = mDoCPd_c::getCpadInfo(PAD_1);
    const bool zHeld = (pad.mButtonFlags & PAD_TRIGGER_Z) != 0;
    const bool consumeZ = right_trigger_held(pad);
    const bool swapChord =
        consumeZ && (pad.mPressedButtonFlags & PAD_TRIGGER_Z) != 0 &&
        (!g_twilitItemsActive || get_bool_option(g_extraItemSetsEnabled, true));

    if (!zHeld) {
        g_secondaryExtraButtonsSwapHandled = false;
    }
    g_secondaryExtraButtonsSwapInput = swapChord;
    if (!swapChord) {
        if (consumeZ) {
            pad.mButtonFlags &= ~PAD_TRIGGER_Z;
            pad.mPressedButtonFlags &= ~PAD_TRIGGER_Z;
        }
        return;
    }

    pad.mButtonFlags &= ~PAD_TRIGGER_Z;
    pad.mPressedButtonFlags &= ~PAD_TRIGGER_Z;
    if (auto* alink = static_cast<daAlink_c*>(dComIfGp_getLinkPlayer());
        alink != nullptr)
    {
        alink->mItemTrigger &= static_cast<u8>(~daAlink_c::BTN_Z);
        alink->mItemButton &= static_cast<u8>(~daAlink_c::BTN_Z);
    }

    if (g_duskItemRingOpen) {
        g_secondaryExtraButtonsSwapPending = true;
        g_secondaryExtraButtonsSwapPendingRing = nullptr;
        return;
    }
    if (extra_buttons_swap_requested()) {
        swap_secondary_assignment_sets();
    }
}

bool ring_item_transition_in_progress(const dMenu_Ring_c* ring) {
    if (ring == nullptr) {
        return false;
    }
    for (int index = 0; index < 4; ++index) {
        if (ring->field_0x674[index] != 0) {
            return true;
        }
    }
    return false;
}

HookAction swap_secondary_assignments_on_key_wait(
    ModContext*, void*, void*, void*)
{
    if (g_secondaryRing != nullptr || g_primaryRingOpen || g_duskItemRingOpen ||
        g_secondaryExtraButtonsSwapPending)
    {
        return HOOK_CONTINUE;
    }
    if (extra_buttons_swap_requested()) {
        swap_secondary_assignment_sets();
    }
    if (extra_item_set_swap_combo_active()) {
        return HOOK_SKIP_ORIGINAL;
    }
    return HOOK_CONTINUE;
}

HookAction swap_secondary_assignments_on_ring_wait_pre(
    ModContext*, void* args, void*, void*)
{
    auto* ring = mods::arg<dMenu_Ring_c*>(args, 0);
    if (g_secondaryExtraButtonsSwapPending) {
        return HOOK_SKIP_ORIGINAL;
    }
    if (!extra_item_set_swap_combo_active()) {
        return HOOK_CONTINUE;
    }

    if (extra_buttons_swap_requested()) {
        if (ring_item_transition_in_progress(ring)) {
            g_secondaryExtraButtonsSwapPending = true;
            g_secondaryExtraButtonsSwapPendingRing = ring;
        } else {
            swap_secondary_assignment_sets();
        }
    }
    return HOOK_SKIP_ORIGINAL;
}

HookAction refresh_extra_item_set_ring_indices(
    ModContext*, void* args, void*, void*)
{
    if (!get_bool_option(g_extraItemSetsEnabled, true)) {
        return HOOK_CONTINUE;
    }

    auto* ring = mods::arg<dMenu_Ring_c*>(args, 0);
    const int index = mods::arg<int>(args, 1);
    if (ring == nullptr) {
        return HOOK_CONTINUE;
    }

    if (index == 0) {
        ring->field_0x6b8[1] = dComIfGs_getMixItemIndex(1);
        ring->field_0x6b4[1] = dComIfGs_getSelectItemIndex(1);
    } else if (index == 1) {
        ring->field_0x6b8[0] = dComIfGs_getMixItemIndex(0);
        ring->field_0x6b4[0] = dComIfGs_getSelectItemIndex(0);
    }
    return HOOK_CONTINUE;
}

HookAction suppress_midna_talk_during_extra_item_swap(
    ModContext*, void*, void*, void*)
{
    if (right_trigger_held(mDoCPd_c::getCpadInfo(PAD_1)) &&
        (!g_twilitItemsActive || get_bool_option(g_extraItemSetsEnabled, true)))
    {
        return HOOK_SKIP_ORIGINAL;
    }
    return HOOK_CONTINUE;
}

void swap_secondary_assignments_on_ring_wait(
    ModContext*, void* args, void*, void*)
{
    auto* ring = mods::arg<dMenu_Ring_c*>(args, 0);
    if (g_secondaryExtraButtonsSwapPending) {
        if (g_secondaryExtraButtonsSwapPendingRing == nullptr) {
            g_secondaryExtraButtonsSwapPendingRing = ring;
        }
        if (ring == g_secondaryExtraButtonsSwapPendingRing &&
            !ring_item_transition_in_progress(ring))
        {
            g_secondaryExtraButtonsSwapPending = false;
            g_secondaryExtraButtonsSwapPendingRing = nullptr;
            g_secondaryExtraButtonsSwapInput = false;
            g_secondaryExtraButtonsSwapHandled = true;
            swap_secondary_assignment_sets();
        }
        return;
    }
    if (ring_item_transition_in_progress(ring)) {
        return;
    }
    if (extra_buttons_swap_requested()) {
        swap_secondary_assignment_sets();
    }
}
