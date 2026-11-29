uint32_t quick_access_item_is_available(void* userData) {
    return userData == nullptr ? 0u : 1u;
}

uint32_t quick_access_item_usable_in_air(u8 itemId) {
    switch (itemId) {
    case kHoverBootsItem:
    case kDarkLinkItem:
    case kIceArrowItem:
    case kLensOfTruthItem:
    case kTruthMaskItem:
    case kDinFireItem:
    case kNayruLoveItem:
    case kGiantMaskItem:
    case kGoronTunicItemId:
    case kOcarinaItemId:
        return 1u;
    default:
        return 0u;
    }
}

uint32_t use_quick_access_item(void* userData) {
    auto* entry = static_cast<TwilitItemEntry*>(userData);
    if (entry == nullptr) {
        return 0;
    }

    const bool isHawkGrass = entry->itemId == kHawkGrassItem;
    if (isHawkGrass) {
        g_quickAccessHawkGrassUseActive = true;
    }

    auto* alink = static_cast<daAlink_c*>(dComIfGp_getLinkPlayer());
    const bool used = use_secondary_item(alink, entry->itemId, 0);
    if (isHawkGrass && !used) {
        g_quickAccessHawkGrassUseActive = false;
    }
    return used ? 1u : 0u;
}

bool register_twilit_quick_access_items() {
    g_twilitQuickAccessRegistrationPending = false;
    if (svc_te_quick_access == nullptr) {
        g_twilitQuickAccessRegistrationPending = true;
        svc_log->info(
            mod_ctx, "Twilit Essentials Quick Access service is unavailable");
        return false;
    }

    for (auto& entry : g_twilitItems) {
        TwilitEssentialsQuickAccessItemDesc desc =
            TWILIT_ESSENTIALS_QUICK_ACCESS_ITEM_DESC_INIT;
        desc.id = entry.id;
        desc.name = entry.name;
        desc.icon = entry.icon;
        desc.icon_item = entry.iconItem;
        desc.usable_in_air = quick_access_item_usable_in_air(entry.itemId);
        desc.is_available = quick_access_item_is_available;
        desc.use = use_quick_access_item;
        desc.user_data = &entry;

        const ModResult result = svc_te_quick_access->add_item(
            mod_ctx, &desc, &entry.quickAccessHandle);
        if (result != MOD_OK) {
            char errorMessage[160];
            std::snprintf(
                errorMessage, sizeof(errorMessage),
                "Twilit Essentials Quick Access rejected item '%s' (result %d); "
                "rolling back item registrations",
                entry.id, static_cast<int>(result));
            svc_log->error(mod_ctx, errorMessage);
            unregister_twilit_quick_access_items();
            return false;
        }
        entry.quickAccessRegistered = true;
    }

    svc_log->info(
        mod_ctx, "registered all mod items with Twilit Essentials Quick Access");
    return true;
}

void unregister_twilit_quick_access_items() {
    g_twilitQuickAccessRegistrationPending = false;
    if (svc_te_quick_access != nullptr) {
        for (auto& entry : g_twilitItems) {
            if (!entry.quickAccessRegistered) {
                continue;
            }
            const ModResult result = svc_te_quick_access->remove_item(
                mod_ctx, entry.quickAccessHandle);
            if (result != MOD_OK) {
                svc_log->error(
                    mod_ctx, "failed to remove a mod item from Twilit Essentials Quick Access");
            }
            entry.quickAccessRegistered = false;
            entry.quickAccessHandle = 0;
        }
    }
    g_quickAccessHawkGrassUseActive = false;
}

void update_quick_access_hawk_grass_state() {
    if (!g_quickAccessHawkGrassUseActive || g_pendingHawkGrassUse != nullptr) {
        return;
    }

    auto* alink = static_cast<daAlink_c*>(dComIfGp_getLinkPlayer());
    if (alink == nullptr || alink->mProcID != daAlink_c::PROC_GRASS_WHISTLE_WAIT) {
        g_quickAccessHawkGrassUseActive = false;
    }
}

void update_twilit_quick_access_items() {
    if (svc_te_quick_access != nullptr &&
        g_twilitQuickAccessRegistrationPending)
    {
        svc_log->info(
            mod_ctx, "Twilit Essentials Quick Access service became available; "
                     "retrying item registration");
        register_twilit_quick_access_items();
    }
}
