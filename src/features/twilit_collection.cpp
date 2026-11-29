constexpr uint32_t kOcarinaSongCollectionSlotCount = 3;
constexpr uint32_t kOcarinaSongCollectionKinds[kOcarinaSongCollectionSlotCount] = {
    TWILIT_ESSENTIALS_COLLECTION_SHIELD,
    TWILIT_ESSENTIALS_COLLECTION_SWORD,
    TWILIT_ESSENTIALS_COLLECTION_SWORD,
};
constexpr uint32_t kOcarinaSongCollectionColumns[kOcarinaSongCollectionSlotCount] = {
    5, 5, 6,
};
constexpr const char* kOcarinaSongCollectionNames[kOcarinaSongCollectionSlotCount] = {
    "Ocarina Songs I",
    "Ocarina Songs II",
    "Ocarina Songs III",
};
constexpr const char* kOcarinaSongCollectionDescriptions[kOcarinaSongCollectionSlotCount] = {
    "Song of Healing - Left, Right, Down, Left, Right, Down\n\n"
    "Epona's Song - Up, Left, Right, Up, Left, Right\n\n"
    "Song of Soaring - Down, Left, Up, Down, Left, Up",
    "Saria's Song - Down, Right, Left, Down, Right, Left\n\n"
    "Zelda's Lullaby - Left, Up, Right, Left, Up, Right\n\n"
    "Oath to Order - Right, Down, A, Down, Right, Up",
    "Sonata of Awakening - Up, Left, Up, Left, A, Right, A\n\n"
    "Goron Lullaby - A, Right, Left, A, Right, Left, Right, A\n\n"
    "Song of Storms - Down, Right, Up, Down, Right, Up"
};

std::array<TwilitEssentialsCollectionSlotHandle, kOcarinaSongCollectionSlotCount>
    g_ocarinaSongCollectionHandles{};
bool g_ocarinaSongCollectionRegistered = false;
bool g_ocarinaSongCollectionRegistrationPending = false;
bool g_ocarinaSongCollectionEquipErrorLogged = false;

uint32_t ocarina_song_collection_is_unlocked(void*) {
    return 1;
}

bool register_ocarina_song_collection_slot() {
    g_ocarinaSongCollectionRegistrationPending = false;
    if (svc_te_collection == nullptr) {
        g_ocarinaSongCollectionRegistrationPending = true;
        svc_log->warn(
            mod_ctx, "Twilit Essentials Collection service unavailable; Ocarina song slot is pending");
        return false;
    }

    for (uint32_t index = 0; index < kOcarinaSongCollectionSlotCount; ++index) {
        TwilitEssentialsCollectionSlotDesc desc =
            TWILIT_ESSENTIALS_COLLECTION_SLOT_DESC_INIT;
        desc.kind = kOcarinaSongCollectionKinds[index];
        desc.column = kOcarinaSongCollectionColumns[index];
        desc.base_item = dItemNo_NONE_e;
        desc.name = kOcarinaSongCollectionNames[index];
        desc.description = kOcarinaSongCollectionDescriptions[index];
        desc.icon = kOcarinaSongIconResource;
        desc.is_unlocked = ocarina_song_collection_is_unlocked;

        const ModResult result =
            svc_te_collection->add_slot(mod_ctx, &desc, &g_ocarinaSongCollectionHandles[index]);
        if (result == MOD_OK && g_ocarinaSongCollectionHandles[index] != 0) {
            continue;
        }

        svc_log->error(mod_ctx, "failed to register an Ocarina song collection slot");
        if (g_ocarinaSongCollectionHandles[index] != 0) {
            const ModResult removeResult =
                svc_te_collection->remove_slot(mod_ctx, g_ocarinaSongCollectionHandles[index]);
            if (removeResult != MOD_OK) {
                svc_log->error(mod_ctx, "failed to roll back an Ocarina song collection slot");
            }
            g_ocarinaSongCollectionHandles[index] = 0;
        }
        for (uint32_t registeredIndex = 0; registeredIndex < index; ++registeredIndex) {
            const ModResult removeResult = svc_te_collection->remove_slot(
                mod_ctx, g_ocarinaSongCollectionHandles[registeredIndex]);
            if (removeResult != MOD_OK) {
                svc_log->error(mod_ctx, "failed to roll back an Ocarina song collection slot");
            }
            g_ocarinaSongCollectionHandles[registeredIndex] = 0;
        }
        return false;
    }

    const ModResult refreshResult = svc_te_collection->refresh(mod_ctx);
    if (refreshResult != MOD_OK) {
        svc_log->error(mod_ctx, "failed to refresh the Ocarina song Collection slots");
    }

    g_ocarinaSongCollectionRegistered = true;
    svc_log->info(mod_ctx, "registered the Ocarina song reference slots in the Collection menu");
    return true;
}

void update_ocarina_song_collection_slot() {
    if (g_ocarinaSongCollectionRegistrationPending && svc_te_collection != nullptr) {
        register_ocarina_song_collection_slot();
    }

    if (!g_ocarinaSongCollectionRegistered || svc_te_collection == nullptr) {
        return;
    }

    bool equipError = false;
    for (const auto handle : g_ocarinaSongCollectionHandles) {
        uint32_t equipped = 0;
        ModResult result = svc_te_collection->is_equipped(mod_ctx, handle, &equipped);
        if (result == MOD_OK && equipped != 0) {
            result = svc_te_collection->set_equipped(mod_ctx, handle, 0);
        }
        if (result != MOD_OK) {
            equipError = true;
        }
    }

    if (equipError && !g_ocarinaSongCollectionEquipErrorLogged) {
        svc_log->error(mod_ctx, "failed to keep the Ocarina song reference unequipped");
        g_ocarinaSongCollectionEquipErrorLogged = true;
    } else if (!equipError) {
        g_ocarinaSongCollectionEquipErrorLogged = false;
    }
}

void unregister_ocarina_song_collection_slot() {
    g_ocarinaSongCollectionRegistrationPending = false;
    if (!g_ocarinaSongCollectionRegistered) {
        return;
    }

    if (svc_te_collection != nullptr) {
        for (auto& handle : g_ocarinaSongCollectionHandles) {
            if (handle == 0) {
                continue;
            }
            const ModResult result = svc_te_collection->remove_slot(mod_ctx, handle);
            if (result != MOD_OK) {
                svc_log->error(mod_ctx, "failed to remove an Ocarina song collection slot");
            }
            handle = 0;
        }
    }

    g_ocarinaSongCollectionHandles.fill(0);
    g_ocarinaSongCollectionRegistered = false;
    g_ocarinaSongCollectionEquipErrorLogged = false;
}
