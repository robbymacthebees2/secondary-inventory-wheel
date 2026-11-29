#pragma once

#include "mods/service.hpp"

#define TWILIT_ESSENTIALS_QUICK_ACCESS_SERVICE_ID \
    "com.dusklight.twilit_essentials.quick_access"
#define TWILIT_ESSENTIALS_QUICK_ACCESS_SERVICE_MAJOR 1u
#define TWILIT_ESSENTIALS_QUICK_ACCESS_SERVICE_MINOR 2u
#define TWILIT_ESSENTIALS_QUICK_ACCESS_ID_MAX 63u
#define TWILIT_ESSENTIALS_QUICK_ACCESS_MAX_ITEMS 16u
#define TWILIT_ESSENTIALS_QUICK_ACCESS_MAX_PAGES 8u

typedef uint64_t TwilitEssentialsQuickAccessItemHandle;
typedef uint64_t TwilitEssentialsQuickAccessPageHandle;

struct TwilitEssentialsQuickAccessItemDesc {
    uint32_t struct_size;
    const char* id;
    const char* name;
    const char* icon;
    uint32_t icon_item;
    uint32_t usable_in_air;
    uint32_t (*is_available)(void* user_data);
    uint32_t (*use)(void* user_data);
    uint32_t (*get_count)(void* user_data, int32_t* out_count, int32_t* out_max);
    void* user_data;
    uint32_t combine_a_item;
    const char* combine_a_id;
    uint32_t combine_b_item;
    const char* combine_b_id;
    uint32_t use_item;
    TwilitEssentialsQuickAccessPageHandle page;
    uint32_t (*is_active)(void* user_data);
};

#define TWILIT_ESSENTIALS_QUICK_ACCESS_ITEM_DESC_INIT \
    {sizeof(TwilitEssentialsQuickAccessItemDesc), nullptr, nullptr, nullptr, 0xFFu, 0, \
        nullptr, nullptr, nullptr, nullptr, 0xFFu, nullptr, 0xFFu, nullptr, 0xFFu, 0, \
        nullptr}

struct TwilitEssentialsQuickAccessPageDesc {
    uint32_t struct_size;
    const char* id;
    const char* name;
    uint32_t max_slots;
    uint32_t use_on_pick;
};

#define TWILIT_ESSENTIALS_QUICK_ACCESS_PAGE_DESC_INIT \
    {sizeof(TwilitEssentialsQuickAccessPageDesc), nullptr, nullptr, 8u, 0u}

struct TwilitEssentialsQuickAccessService {
    ServiceHeader header;
    ModResult (*add_item)(
        ModContext* caller, const TwilitEssentialsQuickAccessItemDesc* desc,
        TwilitEssentialsQuickAccessItemHandle* out_handle);
    ModResult (*remove_item)(
        ModContext* caller, TwilitEssentialsQuickAccessItemHandle handle);
    ModResult (*add_page)(
        ModContext* caller, const TwilitEssentialsQuickAccessPageDesc* desc,
        TwilitEssentialsQuickAccessPageHandle* out_handle);
    ModResult (*remove_page)(
        ModContext* caller, TwilitEssentialsQuickAccessPageHandle handle);
};

MOD_DECLARE_SERVICE(
    TwilitEssentialsQuickAccessService, svc_te_quick_access,
    TWILIT_ESSENTIALS_QUICK_ACCESS_SERVICE_ID,
    TWILIT_ESSENTIALS_QUICK_ACCESS_SERVICE_MAJOR,
    TWILIT_ESSENTIALS_QUICK_ACCESS_SERVICE_MINOR);
