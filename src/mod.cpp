#include <atomic>

#ifdef nullptr
#undef nullptr
#endif

#include <chrono>

#include "mods/service.hpp"
#include "mods/svc/audio_res.h"
#include "mods/svc/config.h"
#include "mods/svc/flow.hpp"
#include "mods/svc/gfx.h"
#include "mods/svc/hook.hpp"
#include "mods/svc/interp.h"
#include "mods/svc/log.h"
#include "mods/svc/resource.h"
#include "mods/svc/save.h"
#include "mods/svc/ui.h"
#include "twilit_essentials/items.h"
#include "twilit_essentials/quick_access.h"

#include "JSystem/J3DGraphBase/J3DMaterial.h"
#include "JSystem/J3DGraphBase/J3DPacket.h"
#include "JSystem/J3DGraphBase/J3DShapeDraw.h"
#include "JSystem/J3DGraphBase/J3DSys.h"
#include "JSystem/J3DGraphBase/J3DTexture.h"
#include "JSystem/J3DGraphAnimator/J3DJoint.h"
#include "JSystem/J3DGraphAnimator/J3DModel.h"
#include "JSystem/J3DGraphLoader/J3DModelLoader.h"
#include "JSystem/J2DGraph/J2DGrafContext.h"
#include "JSystem/J2DGraph/J2DPicture.h"
#include "JSystem/J2DGraph/J2DTextBox.h"
#include "JSystem/JAudio2/JAUSectionHeap.h"
#include "JSystem/JAudio2/JASTrack.h"
#include "JSystem/JAudio2/JASWaveArcLoader.h"
#include "JSystem/JAudio2/JASWaveInfo.h"
#include "JSystem/JKernel/JKRExpHeap.h"
#include "JSystem/JUtility/JUTNameTab.h"
#include "m_Do/m_Do_machine.h"
#include "m_Do/m_Do_mtx.h"
#include "d/actor/d_a_alink.h"
#include "d/actor/d_a_arrow.h"
#include "d/actor/d_a_e_ba.h"
#include "d/actor/d_a_e_bu.h"
#include "d/actor/d_a_e_yc.h"
#include "d/actor/d_a_e_po.h"
#include "d/actor/d_a_ni.h"
#include "d/actor/d_a_obj_glowSphere.h"
#include "d/actor/d_a_spinner.h"
#include "d/actor/d_a_obj_ice_s.h"
#include "d/actor/d_a_obj_iceleaf.h"
#include "d/actor/d_a_npc_chin.h"
#include "d/d_a_item_static.h"
#include "d/actor/d_a_npc_tk.h"
#include "d/actor/d_a_cstaF.h"
#include "SSystem/SComponent/c_cc_d.h"
#include "SSystem/SComponent/c_cc_s.h"
#include "d/d_com_inf_game.h"
#include "d/d_com_inf_actor.h"
#include "d/d_drawlist.h"
#include "d/d_msg_object.h"
#include "d/d_lib.h"
#include "d/d_meter2.h"
#include "d/d_particle_name.h"
#include "d/d_meter2_draw.h"
#include "d/d_menu_letter.h"
#include "d/d_menu_ring.h"
#include "d/d_menu_window.h"
#include "d/d_meter_map.h"
#include "d/d_camera.h"
#include "d/d_meter2_info.h"
#include "d/d_meter_HIO.h"
#include "d/d_msg_string_base.h"
#include "d/d_kankyo.h"
#include "d/d_pane_class.h"
#include "d/d_select_cursor.h"
#include "Z2AudioLib/Z2AudioMgr.h"
#include "Z2AudioLib/Z2SceneMgr.h"
#include "Z2AudioLib/Z2Param.h"
#include "Z2AudioLib/Z2SeqMgr.h"
#include "Z2AudioLib/Z2SoundMgr.h"
#include "f_op/f_op_actor_mng.h"
#include "f_op/f_op_view.h"
#include "f_pc/f_pc_name.h"
#include "f_pc/f_pc_leaf.h"
#include "f_pc/f_pc_method.h"
#include "f_pc/f_pc_manager.h"
#include "m_Do/m_Do_controller_pad.h"
#include "m_Do/m_Do_ext.h"
#include "Z2AudioLib/Z2AudioMgr.h"

#include <dolphin/os.h>
#include <dolphin/pad.h>
#include <dolphin/gx/GXAurora.h>
#include <aurora/aurora.h>

// Legacy Dolphin headers define nullptr as 0 under MSVC.
#ifdef nullptr
#undef nullptr
#endif

#include <algorithm>
#include <array>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <limits>
#include <mutex>
#include <vector>

DEFINE_MOD();
IMPORT_SERVICE(ConfigService, svc_config);
IMPORT_SERVICE(AudioResService, svc_audio_res);
IMPORT_SERVICE(FlowService, svc_flow);
IMPORT_SERVICE(GfxService, svc_gfx);
IMPORT_SERVICE(HookService, svc_hook);
IMPORT_SERVICE(InterpService, svc_interp);
IMPORT_SERVICE(LogService, svc_log);
IMPORT_SERVICE(ResourceService, svc_resource);
IMPORT_SERVICE(MessageService, svc_message);
IMPORT_SERVICE(SaveService, svc_save);
IMPORT_SERVICE_VERSION(UiService, svc_ui, 3u);
IMPORT_OPTIONAL_SERVICE(TwilitEssentialsItemsService, svc_te_items);
IMPORT_OPTIONAL_SERVICE(TwilitEssentialsQuickAccessService, svc_te_quick_access);

namespace {

constexpr int kWheelOpensLeft = 0;
constexpr int kWheelOpensDown = 1;
constexpr int64_t kHoverPlaneRaiseDefaultBinding = 0;
constexpr int64_t kHoverPlaneLowerDefaultBinding = 5;
// SDL_GamepadButton::LEFT_SHOULDER; the mod SDK only exposes native button polling.
constexpr s32 kNativeLeftShoulderButton = 9;
// SDL_GamepadButton::RIGHT_STICK.
constexpr s32 kNativeRightStickButton = 8;
constexpr u8 kShieldSurfSlot = 0xFC;
constexpr u8 kSitSlot = 0xFD;
constexpr u8 kGoronTunicSlot = 0xFE;
constexpr u8 kOcarinaSlot = 0xF0;
constexpr u8 kShieldSurfItemId = 0xF7;
constexpr u8 kSitItemId = 0xF9;
constexpr u8 kGoronTunicItemId = 0xFB;
constexpr u8 kOcarinaItemId = 0xF4;
constexpr u8 kOcarinaDisplayItem = dItemNo_HORSE_FLUTE_e;
constexpr u8 kHawkGrassItem = 0xFD;
constexpr u8 kHoverBootsItem = 0xFC;
constexpr u8 kDarkLinkItem = 0xFA;
constexpr u8 kIceArrowItem = 0xF8;
constexpr u8 kLensOfTruthItem = 0xF6;
constexpr u8 kTruthMaskItem = 0xF5;
constexpr u8 kDinFireItem = 0xF1;
constexpr u8 kNayruLoveItem = 0xF2;
constexpr u8 kGiantMaskItem = 0xF3;
constexpr u8 kBunnyHoodItem = 0xEE;
constexpr u8 kSecondarySlotBase = 0x80;
constexpr u8 kSecondaryWheelSlotCount = MAX_ITEM_SLOTS + 4;
constexpr u16 kFireDamagePulseInterval = 30;
constexpr u8 kFireDamageAmount = 1;
constexpr f32 kSecondaryIconScale = 0.55f;
constexpr f32 kSecondaryCursorScale = 0.5f;
constexpr u32 kHoverLandingRecoveryFrames = 30;
constexpr u32 kGoronLavaReturnDelayFrames = 5 * 30;
constexpr u16 kIceArrowType = 3;
constexpr u16 kIceArrowFreezeFrames = 90;
constexpr u16 kIceKeeseModelResource = 13;
constexpr f32 kIceKeeseArrowTipOffset = 95.0f;
constexpr f32 kIceKeeseArrowScale = 0.3f;
constexpr size_t kItemTextureBufferSize = 0xC00;
constexpr char kHoverBootsIconResource[] = "hover_boots_wings.bti";
constexpr char kDarkLinkIconResource[] = "dark_link.bti";
constexpr char kIceArrowIconResource[] = "ice_arrow.bti";
constexpr char kLensOfTruthIconResource[] = "lens_of_truth.bti";
constexpr char kTruthMaskIconResource[] = "truth_mask.bti";
constexpr char kSitIconResource[] = "sit.bti";
constexpr char kDinFireIconResource[] = "din_fire.bti";
constexpr char kNayruLoveIconResource[] = "nayru_love.bti";
constexpr char kGiantMaskIconResource[] = "giant_mask.bti";
constexpr char kBunnyHoodIconResource[] = "bunny_hood.bti";
constexpr char kHawkGrassIconResource[] = "hawk_grass.bti";
constexpr char kShieldSurfIconResource[] = "shield_surf.bti";
constexpr char kGoronTunicIconResource[] = "goron_tunic.bti";
constexpr char kSecondaryAssignmentsBlobName[] = "secondaryAssignments";
constexpr u8 kGoronTunicDisplayItem = dItemNo_WEAR_KOKIRI_e;
constexpr u32 kHawkAttackType =
    AT_TYPE_THROW_OBJ | AT_TYPE_NORMAL_SWORD | AT_TYPE_BOMB;
constexpr unsigned int kHawkIdleDespawnDelayFrames = 5 * 30;
constexpr unsigned int kHoverWaterMissToleranceFrames = 8;
constexpr f32 kSitModelGroundOffset = -28.0f;
constexpr f32 kSitModelForwardOffset = 65.0f;
constexpr f32 kShieldSurfBoardRaise = 15.0f;
constexpr int64_t kRupeeMagnetDefaultRadiusPercent = 100;
constexpr int64_t kRupeeMagnetMinRadiusPercent = 50;
constexpr int64_t kRupeeMagnetMaxRadiusPercent = 300;
constexpr f32 kRupeeMagnetBaseRadius = 300.0f;
constexpr int64_t kOutgoingDamageDefaultPercent = 100;
constexpr int64_t kOutgoingDamageMinPercent = 100;
constexpr int64_t kOutgoingDamageMaxPercent = 1000;
constexpr u32 kSitMusicBossaNovaTrackToken = 1;
constexpr u32 kSitMusicGoronLullabyTrackToken = 2;
constexpr u32 kSitMusicMinuetOfForestTrackToken = 3;
constexpr u32 kSitMusicNocturneOfShadowTrackToken = 4;
constexpr u32 kSitMusicForestTempleTrackToken = 5;
constexpr u32 kSitMusicDragonRoostTrackToken = 6;
constexpr u32 kSitMusicOoTTrackToken = 7;
constexpr u32 kSitMusicOutsetIslandTrackToken = 8;
constexpr u32 kSitMusicGanondorfTrackToken = 9;
constexpr u32 kSitMusicAstralObservatoryTrackToken = 10;
constexpr u32 kSitMusicFinalHoursTrackToken = 11;
constexpr size_t kSitMusicOptionCount = 11;

struct SitMusicWaveMapping {
    u32 track;
    u8 wave1;
    u8 alternateWave1;
    u8 wave2 = 0;
};

struct SitMusicWaveSnapshot {
    bool active = false;
    u8 requestWave1 = 0;
    u8 requestWave2 = 0;
    u8 loadedWave1 = 0;
    u8 loadedWave2 = 0;
    u32 mainTrack = static_cast<u32>(-1);
    u32 streamTrack = static_cast<u32>(-1);
    u8 mainStatus = 0xff;
    f32 streamMaster = 1.0f;
};

constexpr SitMusicWaveMapping kSitMusicWaveMappings[] = {
    {kSitMusicBossaNovaTrackToken, 0, 0},
    {kSitMusicGoronLullabyTrackToken, 0, 0},
    {kSitMusicMinuetOfForestTrackToken, 0, 0},
    {kSitMusicNocturneOfShadowTrackToken, 0, 0},
    {kSitMusicForestTempleTrackToken, 0, 0},
    {kSitMusicDragonRoostTrackToken, 0, 0},
    {kSitMusicOoTTrackToken, 0, 0},
    {kSitMusicOutsetIslandTrackToken, 0, 0},
    {kSitMusicGanondorfTrackToken, 0, 0},
    {kSitMusicAstralObservatoryTrackToken, 0, 0},
    {kSitMusicFinalHoursTrackToken, 0, 0},
};

enum class SecondaryIconContext : u8 {
    None,
    ShieldSurf,
    Sit,
    GoronTunic,
    HawkGrass,
    HoverBoots,
    DarkLink,
    IceArrow,
    LensOfTruth,
    TruthMask,
    DinFire,
    NayruLove,
    GiantMask,
    BunnyHood,
};

struct SecondaryAssignmentSaveData {
    std::array<u8, MAX_SELECT_ITEM> active{};
    std::array<u8, MAX_SELECT_ITEM> alternate{};
    std::array<u8, MAX_SELECT_ITEM> alternateGameItems{};
    std::array<u8, MAX_SELECT_ITEM> alternateGameMixItems{};
};

enum class SitActionState : u8 {
    Inactive,
    Seated,
};

ConfigVarHandle g_wheelOpenDirection = 0;
ConfigVarHandle g_secondaryWheelBindingEnabled = 0;
ConfigVarHandle g_useTwilitEssentialsItems = 0;
ConfigVarHandle g_extraItemSetsEnabled = 0;
ConfigVarHandle g_hoverPlaneRaiseBinding = 0;
ConfigVarHandle g_disableVanillaAutoJump = 0;
ConfigVarHandle g_manualJumpEnabled = 0;
ConfigVarHandle g_manualJumpButton = 0;
ConfigVarHandle g_manualJumpHeightPercent = 0;
ConfigVarHandle g_hoverPlaneLowerBinding = 0;
ConfigVarHandle g_infiniteLavaWalk = 0;
ConfigVarHandle g_twilightWard = 0;
ConfigVarHandle g_hawkOneShotDamage = 0;
ConfigVarHandle g_hoverBootsWaterWalking = 0;
ConfigVarHandle g_shieldSurfRBoost = 0;
ConfigVarHandle g_rupeeMagnetEnabled = 0;
ConfigVarHandle g_rupeeMagnetClawshotOrbs = 0;
ConfigVarHandle g_rupeeMagnetRadiusPercent = 0;
ConfigVarHandle g_darkLinkOutgoingDamagePercent = 0;
ConfigVarHandle g_giantMaskOutgoingDamagePercent = 0;
ConfigVarHandle g_sitMusicTrack = 0;
ConfigVarHandle g_sitHealingEnabled = 0;
ConfigVarHandle g_disableSpinnerSurfaceBounce = 0;
ConfigVarHandle g_spinnerAttackAlwaysActive = 0;
ConfigVarHandle g_nayruLoveCooldownSeconds = 0;
ConfigVarHandle g_doubleBallAndChainSwingSpeed = 0;
std::array<std::array<char, 48>, kSitMusicOptionCount> g_sitMusicOptionLabelStorage{};
std::array<const char*, kSitMusicOptionCount> g_sitMusicOptionLabels{};
bool g_sitMusicOptionsInitialized = false;
u32 g_sitMusicActiveTrack = 0;
u32 g_sitMusicStreamSoundId = 0;
u32 g_sitMusicGoronLullabySoundId = 0;
u32 g_sitMusicMinuetOfForestSoundId = 0;
u32 g_sitMusicNocturneOfShadowSoundId = 0;
u32 g_sitMusicForestTempleSoundId = 0;
u32 g_sitMusicDragonRoostSoundId = 0;
u32 g_sitMusicOoTSoundId = 0;
u32 g_sitMusicOutsetIslandSoundId = 0;
u32 g_sitMusicGanondorfSoundId = 0;
u32 g_sitMusicAstralObservatorySoundId = 0;
u32 g_sitMusicFinalHoursSoundId = 0;
bool g_sitMusicAreaFadePending = false;
u16 g_sitMusicAreaFadeFrames = 0;
bool g_sitMusicAreaFadeTimeoutReported = false;
u32 g_sitMusicLastStartedTrack = 0;
u32 g_sitMusicReportedOverrideTrack = 0;
int64_t g_sitMusicLastLoggedSelection = -1;
bool g_sitMusicConfigReadFailureReported = false;
bool g_sitMusicAudioManagerUnavailableReported = false;
SitMusicWaveSnapshot g_sitMusicWaveSnapshot{};
u32 g_sitMusicWaveTrack = 0;
bool g_sitMusicBattleOverrideActive = false;
bool g_sitMusicOriginalBattleBgmOff = true;
bool g_sitMusicRestoreFailureReported = false;
u8 g_sitMusicResolvedWave1 = 0;
u32 g_sitMusicReportedFailureTrack = 0;
u32 g_sitMusicWaveFailureTrack = 0;
std::array<bool, 256> g_sitMusicOwnedWaves{};
std::array<bool, 256> g_sitMusicWaveEraseFailureReported{};
std::array<bool, 256> g_sitMusicWaveReleaseScheduled{};
std::array<u8, 256> g_sitMusicWaveReleaseFrames{};
UiMenuTabHandle g_robinMenuTab = 0;
UiWindowHandle g_robinSettingsWindow = 0;
SaveObserverHandle g_secondarySaveObserver = 0;
dMenu_Ring_c* g_secondaryRing = nullptr;
bool g_openingSecondaryRing = false;
bool g_goronTunicEquipped = false;
u32 g_goronLavaContactFrames = 0;
bool g_hoverBootsEquipped = false;
bool g_shieldSurfActive = false;
bool g_shieldSurfStartPending = false;
bool g_shieldSurfDismountPending = false;
bool g_shieldSurfHoverPlaneActive = false;
bool g_shieldSurfGroundPolygonValid = false;
cBgS_PolyInfo g_shieldSurfGroundPolygon;
fpc_ProcID g_shieldSurfBoardId = fpcM_ERROR_PROCESS_ID_e;
unsigned int g_shieldSurfStartWaitFrames = 0;
bool g_darkLinkFormActive = false;
bool g_giantMaskActive = false;
bool g_darkLinkOutgoingDamageConfigReadFailureReported = false;
bool g_giantMaskOutgoingDamageConfigReadFailureReported = false;
bool g_giantMaskLoadFailed = false;
JKRExpHeap* g_giantMaskHeap = nullptr;
J3DModel* g_giantMaskModel = nullptr;
SitActionState g_sitActionState = SitActionState::Inactive;
s16 g_sitOriginalShapeAngleX = 0;
s16 g_sitOriginalShapeAngleZ = 0;
struct IceArrowFrozenTarget {
    fpc_ProcID actorId = fpcM_ERROR_PROCESS_ID_e;
    J3DModel* model = nullptr;
    cXyz frozenPosition{};
    csXyz frozenAngle{};
    csXyz frozenShapeAngle{};
    f32 originalGravity = 0.0f;
    f32 originalMaxFallSpeed = 0.0f;
    GXColorS10 originalTevColor{};
    u16 framesRemaining = 0;
    bool shaderColorCaptured = false;
    bool active = false;
};
std::array<IceArrowFrozenTarget, 32> g_iceArrowFrozenTargets{};
cCcD_Obj* g_iceArrowSuppressedAttackCollider = nullptr;
fpc_ProcID g_iceArrowExecutingActorId = fpcM_ERROR_PROCESS_ID_e;
fpc_ProcID g_iceArrowPreviousExecutingActorIds[16]{};
u8 g_iceArrowActorExecuteDepth = 0;
bool g_iceArrowSelected = false;
bool g_lensOfTruthActive = false;
bool g_secondaryItemInputHandled = false;
bool g_hoverPlaneRaiseConfigReadFailureReported = false;
bool g_hoverPlaneLowerBindingConfigReadFailureReported = false;
bool g_hoverPlaneLowerBindingWasHeld = false;
bool g_hoverPlaneRaiseLeftStickWasHeld = false;
bool g_hoverPlaneRaiseRightStickWasHeld = false;
bool g_hoverPlaneRaiseLeftBumperWasHeld = false;
bool g_hoverPlaneRaiseLeftStickTriggered = false;
bool g_hoverPlaneRaiseRightStickTriggered = false;
bool g_hoverPlaneRaiseLeftBumperTriggered = false;
bool g_hoverPlaneRaiseJumpActive = false;
bool g_hoverPlaneRaiseJumpHasAscended = false;
bool g_hoverPlaneRaiseJumpOnBoard = false;
bool g_hoverPlaneRaiseGroundCheckTemporarilyDisabled = false;
f32 g_hoverPlaneRaiseJumpPeakY = 0.0f;
bool g_hoverGroundHeightValid = false;
bool g_hoverLandingSequenceActive = false;
bool g_hoverAtSurface = false;
bool g_hoverWaterGroundPlaneActive = false;
f32 g_hoverWaterSurfaceHeight = 0.0f;
f32 g_hoverWaterUnderlyingGroundHeight = -G_CM3D_F_INF;
unsigned int g_hoverWaterMissFrames = 0;
bool g_secondaryHudAssignmentsInitialized = false;
SecondaryIconContext g_secondaryIconContext = SecondaryIconContext::None;
dMeter2_c* g_secondaryHudOwner = nullptr;
std::array<u8, MAX_SELECT_ITEM> g_secondaryHudAssignments{};
std::array<bool, MAX_SELECT_ITEM> g_secondaryHudRefreshPending{};
bool g_secondaryExtraButtonsSwapHandled = false;
bool g_secondaryExtraButtonsSwapInput = false;
bool g_secondaryExtraButtonsSwapPending = false;
dMenu_Ring_c* g_secondaryExtraButtonsSwapPendingRing = nullptr;
f32 g_hoverGroundHeight = 0.0f;
u32 g_hoverLandingFrames = 0;
u32 g_hoverRippleEmitter = 0;
bool g_hoverMagicEffectActive = false;
std::array<std::array<u32, 3>, 2> g_hoverMagicEmitters{};
bool g_primaryRingOpen = false;
bool g_duskItemRingOpen = false;
bool g_hoverPlaneMenuQueryFailureReported = false;
bool g_pendingPrimaryItemSync = false;
bool g_deletingSecondaryRing = false;
bool g_hoverBootsTransitionPending = false;
int g_keyWaitDepth = 0;
int g_mapInputDepth = 0;
request_of_phase_process_class g_hawkGrassPhase{};
request_of_phase_process_class g_iceKeesePhase{};
JKRExpHeap* g_iceKeeseHeap = nullptr;
J3DModel* g_iceKeeseModel = nullptr;
std::atomic_flag g_iceKeeseResourceUpdateActive = ATOMIC_FLAG_INIT;
struct IceKeeseResourceUpdateGuard {
    explicit IceKeeseResourceUpdateGuard(std::atomic_flag& flag)
        : m_flag(flag), m_acquired(!m_flag.test_and_set(std::memory_order_acquire)) {}

    ~IceKeeseResourceUpdateGuard() {
        if (m_acquired) {
            m_flag.clear(std::memory_order_release);
        }
    }

    bool acquired() const {
        return m_acquired;
    }

private:
    std::atomic_flag& m_flag;
    bool m_acquired;
};
daAlink_c* g_pendingHawkGrassUse = nullptr;
u8 g_pendingHawkGrassButton = 0;
bool g_hawkGrassPhaseRequested = false;
bool g_hawkGrassArchiveLoaded = false;
bool g_iceKeesePhaseRequested = false;
bool g_iceKeeseArchiveLoaded = false;
bool g_iceKeeseLoadFailed = false;
fpc_ProcID g_spawnedHawkId = fpcM_ERROR_PROCESS_ID_e;
bool g_spawnedHawkAttackSeen = false;
bool g_spawnedHawkReturnSeen = false;
unsigned int g_spawnedHawkIdleFrames = 0;

std::array<u8, MAX_ITEM_SLOTS> g_secondarySlots = [] {
    std::array<u8, MAX_ITEM_SLOTS> slots{};
    slots.fill(dItemNo_NONE_e);
    slots[0] = kHawkGrassItem;
    slots[1] = kHoverBootsItem;
    slots[2] = kDarkLinkItem;
    slots[3] = kIceArrowItem;
    slots[4] = kLensOfTruthItem;
    slots[5] = kTruthMaskItem;
    slots[6] = kDinFireItem;
    slots[7] = kNayruLoveItem;
    slots[8] = kGiantMaskItem;
    slots[9] = kBunnyHoodItem;
    return slots;
}();
std::array<u8, MAX_SELECT_ITEM> g_secondarySelectedItems = [] {
    std::array<u8, MAX_SELECT_ITEM> items{};
    items.fill(dItemNo_NONE_e);
    return items;
}();
std::array<u8, MAX_SELECT_ITEM> g_secondaryAlternateSelectedItems = [] {
    std::array<u8, MAX_SELECT_ITEM> items{};
    items.fill(dItemNo_NONE_e);
    return items;
}();
std::array<u8, MAX_SELECT_ITEM> g_extraItemSetAlternateItems = [] {
    std::array<u8, MAX_SELECT_ITEM> items{};
    items.fill(dItemNo_NONE_e);
    return items;
}();
std::array<u8, MAX_SELECT_ITEM> g_extraItemSetAlternateMixItems = [] {
    std::array<u8, MAX_SELECT_ITEM> items{};
    items.fill(dItemNo_NONE_e);
    return items;
}();
bool g_twilitItemsActive = false;
bool g_twilitItemsRegistrationPending = false;
bool g_twilitQuickAccessRegistrationPending = false;
bool g_quickAccessHawkGrassUseActive = false;
bool g_twilitItemsSettingEnabled = true;
std::array<u8, kSecondaryWheelSlotCount> g_secondaryWheelSlotIds{};
std::array<f32, kSecondaryWheelSlotCount> g_secondaryWheelSlotPosX{};
std::array<f32, kSecondaryWheelSlotCount> g_secondaryWheelSlotPosY{};
std::array<s16, kSecondaryWheelSlotCount> g_secondaryWheelSlotAngles{};
bool g_secondaryRingInterpolationErrorLogged = false;
std::array<J2DPicture*, 3> g_tunicWheelItemTex{};
std::array<ResTIMG*, 3> g_tunicWheelItemBuf{};
JKRExpHeap* g_tunicWheelItemHeap = nullptr;
J2DPicture* g_sitWheelItemTex = nullptr;
ResTIMG* g_sitWheelItemBuf = nullptr;
JKRExpHeap* g_sitWheelItemHeap = nullptr;
std::array<J2DPicture*, 3> g_ocarinaWheelItemTex{};
std::array<ResTIMG*, 3> g_ocarinaWheelItemBuf{};
JKRExpHeap* g_ocarinaWheelItemHeap = nullptr;
J2DPicture* g_lensOfTruthWheelItemTex = nullptr;
ResTIMG* g_lensOfTruthWheelItemBuf = nullptr;
JKRExpHeap* g_lensOfTruthWheelItemHeap = nullptr;
std::array<J2DPicture*, 3> g_shieldSurfWheelItemTex{};
std::array<ResTIMG*, 3> g_shieldSurfWheelItemBuf{};
JKRExpHeap* g_shieldSurfWheelItemHeap = nullptr;
bool g_truthMaskActive = false;
bool g_truthMaskLoadFailed = false;
JKRExpHeap* g_truthMaskHeap = nullptr;
J3DModel* g_truthMaskModel = nullptr;

void reset_shield_surf_state_for_save_change();
void reset_shield_surf_mirror_observation();
HookAction begin_shield_surf_mirror_observation_frame(
    ModContext*, void*, void*, void*);
void clear_shield_surf_mirror_observation_after_scene_change(
    ModContext*, void*, void*, void*);
void reset_hover_plane_raise_input_state();
void reset_manual_jump_input_state();
bool start_hover_plane_manual_jump(daAlink_c* alink);
void track_hover_plane_manual_jump(daAlink_c* alink);
ModResult store_secondary_assignment_sets(ModContext* ctx);
bool register_twilit_essentials_items();
void unregister_twilit_essentials_items();
bool register_twilit_quick_access_items();
void unregister_twilit_quick_access_items();
void update_twilit_quick_access_items();
bool twilit_item_assigned_to_button(int button);
bool twilit_item_id_assigned_to_button(u8 itemId, int button);
bool use_secondary_item(daAlink_c* alink, u8 itemId, int button);
bool start_ocarina_whistle(daAlink_c* alink, u8 button);
bool giant_mask_active_for_player(const daAlink_c* player);

// Feature modules share this translation unit's private state and hook declarations.
#include "features/core_helpers.cpp"
#include "features/ocarina.cpp"
#include "features/hover_boots.cpp"
#include "features/secondary_wheel.cpp"
#include "features/extra_buttons.cpp"
#include "features/world_hooks.cpp"
#include "features/goron_tunic.cpp"
}  // namespace

#include "features/fierce_deity.hpp"
#include "features/dark_link_runtime.cpp"
#include "features/fierce_deity_eye_bloom.cpp"
#include "features/fierce_deity_veil.cpp"
#include "features/fierce_deity_visual.cpp"

struct FierceDeityState {
    uint32_t struct_size;
    uint32_t enabled;
    uint32_t visible;
    uint32_t active;
    float percentage;
};

struct FierceDeityHudService {
    ServiceHeader header;
    ModResult (*get_state)(ModContext* ctx, FierceDeityState* out_state);
};

static ModResult fierce_get_state(ModContext*, FierceDeityState* out) {
    if (out == nullptr || out->struct_size < sizeof(FierceDeityState)) {
        return MOD_INVALID_ARGUMENT;
    }
    out->enabled = 1;
    out->visible = 0;
    out->active = g_darkLinkFormActive ? 1u : 0u;
    out->percentage = 0.0f;
    return MOD_OK;
}

static constexpr FierceDeityHudService g_fierceService{
    SERVICE_HEADER(FierceDeityHudService, 1, 0),
    fierce_get_state,
};
EXPORT_SERVICE_AS(
    g_fierceService,
    "dev.twilitrealm.secondary_inventory_wheel.dark_link_state");

namespace {

#include "features/character_actions.cpp"
#include "features/sit_music.cpp"
#include "features/shield_surf.cpp"
#include "features/fire_sphere.cpp"
#include "features/nayru_love.cpp"
#include "features/giant_mask.cpp"
#include "features/bunny_hood.cpp"
#include "features/hover_plane.cpp"
#include "features/settings.cpp"
#include "features/ice_arrow.cpp"
#include "features/lens_of_truth.cpp"
#include "features/truth_mask.cpp"
#include "features/ocarina_song_guide.cpp"
#include "features/twilit_items.cpp"
#include "features/twilit_quick_access.cpp"
#include "features/iron_ball.cpp"
#include "features/manual_jump.cpp"

#define ADD_PRE_WITH_OPTIONS(HookType, callback, options)                                          \
    do {                                                                                           \
        const ModResult hookResult = mods::hook::add_pre<HookType>(callback, options);              \
        if (hookResult != MOD_OK) {                                                                \
            svc_log->error(mod_ctx, "failed to install hook " #HookType);                          \
            return hookResult;                                                                     \
        }                                                                                          \
    } while (false)

#define ADD_POST_WITH_OPTIONS(HookType, callback, options)                                         \
    do {                                                                                           \
        const ModResult hookResult = mods::hook::add_post<HookType>(callback, options);             \
        if (hookResult != MOD_OK) {                                                                \
            svc_log->error(mod_ctx, "failed to install hook " #HookType);                         \
            return hookResult;                                                                     \
        }                                                                                          \
    } while (false)

ModResult install_hooks() {
    HookOptions ocarinaInputHookOptions = HOOK_OPTIONS_INIT;
    ocarinaInputHookOptions.priority = std::numeric_limits<s32>::max();
    HookOptions extraItemSetHookOptions = HOOK_OPTIONS_INIT;
    extraItemSetHookOptions.priority = std::numeric_limits<s32>::max();

    ADD_PRE(OpenExplain, suppress_secondary_explain);
    ADD_POST(SetNameString, name_secondary_item);
    ADD_PRE(RingSetSelectItem, prepare_secondary_equip_icon);
    ADD_POST(RingSetSelectItem, finish_secondary_equip_icon);
    ADD_POST(RingSetJumpItem, clear_secondary_assignment_for_vanilla_ring);
    ADD_PRE(RingIsMixItemOn, show_ice_arrow_combo_on_prompt);
    ADD_PRE(RingIsMixItemOff, show_ice_arrow_combo_off_prompt);
    ADD_PRE(ChangeTextureItemXY, prepare_hover_boots_hud_icon);
    ADD_POST(ChangeTextureItemXY, finish_hover_boots_hud_icon);
    ADD_POST(MeterMoveButtonXY, refresh_secondary_hud_assignments);
    ADD_POST(ReadItemTexture, replace_secondary_custom_icon);
    ADD_POST(SetWaterY, treat_lava_as_surface);
    ADD_POST(SetWaterY, treat_water_as_surface_with_hover_boots);
    ADD_POST(SetRoomInfo, maintain_lava_ground);
    ADD_POST(SetRoomInfo, maintain_hover_water_surface);
    ADD_POST_WITH_OPTIONS(
        SetStickData, suppress_z_item_input_while_right_trigger_held, &extraItemSetHookOptions);
    ADD_PRE(ExtraButtonsItemAction, suppress_z_item_action_while_right_trigger_held);
    ADD_PRE(AutoGroundHit, preserve_hover_plane_raise_takeoff);
    ADD_POST(AutoGroundHit, maintain_hover_height);
    ADD_PRE(PlayerExecute, dawnlight::before_dark_link_player_execute);
    ADD_PRE(PlayerExecute, prepare_hover_plane_raise_ground_check);
    ADD_POST(PlayerExecute, finish_hover_plane_raise_ground_check);
    ADD_POST(PlayerExecute, disable_hover_boots_for_wolf);
    ADD_POST(PlayerExecute, dawnlight::after_dark_link_player_execute);
    ADD_POST(PlayerExecute, update_bunny_hood_ear_physics_after_player_execute);
    ADD_PRE(GetGroundAngle, flatten_hover_water_ground_angle);
    ADD_PRE(GetSlidePolygon, suppress_submerged_water_slide_polygon);
    ADD_PRE(CheckSlope, suppress_submerged_water_slope);
    ADD_PRE(SetStepsOffset, suppress_submerged_water_step_offset);
    ADD_PRE(IceSlipBgCheck, skip_submerged_ice_slip);
    ADD_PRE(SwimOutAfter, keep_hover_boots_on_water_surface);
    ADD_PRE(CheckAutoJumpAction, before_check_auto_jump_action);
    ADD_POST(CheckAutoJumpAction, after_check_auto_jump_action);
    ADD_PRE(ManualJumpLedgeFallInit, before_ledge_fall_init);
    ADD_PRE(ManualJumpWolfLedgeFallInit, before_manual_jump_fall_init);
    ADD_PRE(ManualJumpProcAutoJump, before_manual_jump_proc_auto_jump);
    ADD_PRE(ManualJumpCommonProcInit, before_manual_jump_common_proc_init);
    ADD_PRE(CheckAutoJumpAction, handle_hover_airborne_action);
    ADD_PRE(CheckNormalAction, inject_hover_plane_ground_for_action);
    ADD_POST(CheckNormalAction, restore_hover_plane_ground_after_action);
    ADD_PRE(ProcHangStartInit, suppress_hover_ledge_grab);
    ADD_PRE(ProcHangFallStartInit, suppress_hover_ledge_grab);
    ADD_PRE(CheckLandAction, land_on_lava_surface);
    ADD_PRE(SetSandShapeOffset, lower_sit_model_to_ground);
    ADD_PRE(SetSandShapeOffset, prepare_lava_sinking);
    ADD_PRE(CheckWaterPolygonUnder, suppress_lava_submersion);
    ADD_PRE(CheckPolyDamage, suppress_lava_damage);
    ADD_PRE(ProcDamageInit, suppress_twilight_ward_object_hit_stun);
    ADD_PRE(ProcCoLargeDamageInit, prevent_shield_surf_collision_knockoff);
    ADD_PRE(ProcCoLargeDamageInit, suppress_twilight_ward_large_hit_stun);
    ADD_PRE(SetHeavyBoots, handle_hover_boots_heavy_toggle);
    ADD_POST(SetStickData, update_secondary_assigned_item_input);
    ADD_POST(SetStickData, suppress_sit_stick_input);
    ADD_POST_WITH_OPTIONS(
        SetStickDataOcarina, suppress_ocarina_input_after_stick_data, &ocarinaInputHookOptions);
    ADD_POST_WITH_OPTIONS(
        CpadRead, activate_pending_ocarina_before_player_input, &ocarinaInputHookOptions);
    ADD_POST_WITH_OPTIONS(
        CpadRead, capture_extra_item_set_input, &extraItemSetHookOptions);
    ADD_POST_WITH_OPTIONS(CpadRead, handle_ocarina_input, &ocarinaInputHookOptions);
    ADD_POST(CpadRead, sample_manual_jump_input);
    ADD_POST(PlayerExecute, activate_pending_ocarina_after_player_execute);
    ADD_PRE(ElegyStatueDraw, render_elegy_statue);
    ADD_PRE(OcarinaCheckDamageAction, suppress_ocarina_damage);
    ADD_PRE(OcarinaGrassWhistleWait, update_ocarina_whistle_wait);
    ADD_POST(OcarinaGrassWhistleWait, finish_ocarina_failure_dialogue);
    ADD_PRE(OcarinaLetterCount, prepare_ocarina_song_guide_letter);
    ADD_POST(OcarinaLetterCount, include_ocarina_song_guide_in_letter_list);
    ADD_POST(OcarinaLetterInitCalc, restore_ocarina_song_guide_letter_number);
    ADD_PRE(OcarinaLetterNewCount, hide_ocarina_song_guide_from_new_mail_check);
    ADD_POST(OcarinaLetterNewCount, restore_ocarina_song_guide_after_new_mail_check);
    ADD_PRE(OcarinaLetterNewSender, hide_ocarina_song_guide_from_new_mail_check);
    ADD_POST(OcarinaLetterNewSender, restore_ocarina_song_guide_after_new_mail_check);
    ADD_PRE(OcarinaLetterReceive, hide_ocarina_song_guide_from_new_mail_check);
    ADD_POST(OcarinaLetterReceive, restore_ocarina_song_guide_after_new_mail_check);
    ADD_PRE(OcarinaLetterGetString, set_ocarina_song_guide_label);
    ADD_PRE(OcarinaLetterGetStringPage, set_ocarina_song_guide_page);
    ADD_PRE(OcarinaLetterGetPageMax, set_ocarina_song_guide_page_count);
    ADD_PRE(OcarinaLetterReadOpen, begin_ocarina_song_guide_letter);
    ADD_PRE(OcarinaLetterReadClose, end_ocarina_song_guide_letter);
    ADD_PRE(CheckSnowCode, allow_shield_surf_on_any_ground);
    ADD_PRE(CheckShieldDraw, suppress_player_shield_draw_during_surf);
    ADD_PRE(CheckNextActionBow, suppress_bow_action_during_shield_surf);
    ADD_PRE(CheckWaitAction, preserve_sit_idle_animation);
    ADD_POST(HawkGrassVoiceStart, spawn_hawk_after_grass_sound);
    ADD_PRE(RingMove, handle_secondary_ring_move);
    ADD_PRE(RingDraw, handle_secondary_ring_draw);
    ADD_PRE(RingIsMoveEnd, handle_secondary_ring_move_end);
    ADD_PRE(RingIsOpen, open_secondary_ring);
    ADD_PRE(RingIsClose, close_secondary_ring);

    ADD_PRE(KeyWait, begin_key_wait);
    ADD_POST(KeyWait, end_key_wait);
    ADD_PRE(RingCreate, prepare_secondary_wheel);
    ADD_POST(RingCreate, finish_secondary_wheel);
    ADD_PRE(RingDelete, prepare_ring_delete);
    ADD_POST(RingDelete, clear_secondary_wheel);
    ADD_PRE_WITH_OPTIONS(
        KeyWait, swap_secondary_assignments_on_key_wait, &extraItemSetHookOptions);
    ADD_PRE_WITH_OPTIONS(
        ExtraButtonsRingSwap,
        swap_secondary_assignments_on_ring_wait_pre,
        &extraItemSetHookOptions);
    ADD_POST(ExtraButtonsRingSwap, swap_secondary_assignments_on_ring_wait);
    ADD_PRE(
        ExtraButtonsSetSelectItemForce,
        refresh_extra_item_set_ring_indices);
    ADD_PRE(ExtraButtonsMidnaTalk, suppress_midna_talk_during_extra_item_swap);
    ADD_PRE(UpTrigger, suppress_up_trigger_during_elegy_menu);
    ADD_PRE(DownTrigger, remap_down_trigger);
    ADD_PRE(LeftTrigger, remap_left_trigger);
    ADD_PRE(RightTrigger, suppress_throne_room_map_right_trigger);

    ADD_PRE(MapAvailability, suppress_throne_room_map);
    ADD_PRE(MapMeterMove, begin_map_input);
    ADD_POST(MapMeterMove, end_map_input);
    ADD_PRE(MapKeyCheck, begin_map_input);
    ADD_POST(MapKeyCheck, end_map_input);
    ADD_PRE(MapShow, begin_map_input);
    ADD_POST(MapShow, end_map_input);
    ADD_PRE(CheckRestartRoom, prevent_lava_return);
    ADD_PRE(PlayerExecute, update_ice_arrow_freezes);
    ADD_PRE(PlayerExecute, begin_shield_surf_mirror_observation_frame);
    ADD_POST(PlayerExecute, process_shield_surf_transition);
    ADD_POST(PlayerDraw, draw_truth_mask_on_player);
    ADD_POST(PlayerDraw, draw_giant_mask_on_player);
    ADD_POST(PlayerDraw, draw_bunny_hood_on_player);
    ADD_POST(CheckSceneChange, disable_hover_boots_after_scene_change);
    ADD_POST(CheckSceneChange, clear_shield_surf_mirror_observation_after_scene_change);
    ADD_POST(CheckSceneChange, clear_ice_arrow_water_platforms_after_scene_change);
    ADD_POST(CheckSceneChange, fire_sphere::clear_after_scene_change);
    ADD_POST(CheckSceneChange, nayru_love::clear_after_scene_change);
    ADD_POST(CheckSceneChange, cancel_ocarina_after_scene_change);
    ADD_PRE(
        nayru_love::NayruLoveDamageAction,
        nayru_love::before_damage_action);
    ADD_PRE(OffWolfEyeUp, preserve_lens_of_truth_vision);
    ADD_POST(BoardCommon, boost_shield_surf_speed);
    ADD_PRE(BoardCommon, prepare_shield_surf_hover_plane_board_common);
    ADD_POST(BoardCommon, restore_shield_surf_hover_plane_board_common);
    ADD_PRE(ShieldSurfGetTriPla, flatten_shield_surf_hover_plane_polygon);
    ADD_PRE(SpinnerSetReflectAngle, prevent_spinner_surface_bounce);
    ADD_PRE(SpinnerReflectAccept, keep_spinner_attack_always_active);
    ADD_PRE(IceLeafExecute, keep_shield_surf_board_in_ride_mode);
    ADD_PRE(IceLeafDraw, draw_shield_surf_on_native_board);
    ADD_PRE(ShieldSurfMirrorModelUpdate, before_shield_surf_mirror_model_draw);
    ADD_PRE(ShieldSurfMirrorModelEntry, before_shield_surf_mirror_model_draw);
    ADD_POST(MakeArrow, set_ice_arrow_actor_type_after_creation);
    ADD_POST(ArrowExecute, create_ice_arrow_water_platform_on_execute);
    ADD_POST(IcePlatformExecute, scale_ice_arrow_water_platform);
    ADD_POST(ArrowDraw, draw_ice_keese_on_held_arrow);
    ADD_PRE(ChangeArrowType, apply_ice_arrow_bow_selection);
    ADD_PRE(ArrowAtHitCallBack, register_ice_arrow_hit);
    ADD_PRE(MorfFrameUpdate, freeze_ice_arrow_target_animation);
    ADD_PRE(LeafExecute, begin_ice_arrow_actor_execute);
    ADD_PRE(LeafExecute, prepare_lens_poe_execute);
    ADD_POST(LeafExecute, reveal_lens_poe_after_execute);
    ADD_POST(LeafExecute, hold_ice_arrow_target_in_place);
    ADD_POST(LeafExecute, end_ice_arrow_actor_execute);
    ADD_PRE(CollisionSet, suppress_ice_frozen_enemy_attack);
    ADD_PRE(ExecuteProcessMethod, return_masked_flying_enemies_to_patrol);
    ADD_PRE(ExecuteProcessMethod, hide_masked_player_from_enemy_execute);
    ADD_POST(ExecuteProcessMethod, restore_masked_player_after_enemy_execute);
    ADD_PRE(KargorokExecute, prepare_masked_kargorok_execute);
    ADD_PRE(SearchActorAngleY, hide_truth_masked_player_angle_from_enemy);
    ADD_PRE(SearchActorAngleX, hide_truth_masked_player_vertical_angle_from_enemy);
    ADD_PRE(SearchActorDistance, hide_truth_masked_player_from_enemy);
    ADD_PRE(SearchActorDistance2, hide_truth_masked_player_from_enemy);
    ADD_PRE(SearchActorDistanceXZ, hide_truth_masked_player_from_enemy);
    ADD_PRE(SearchActorDistanceXZ2, hide_truth_masked_player_from_enemy);
    ADD_PRE(SeenActorAngleY, hide_truth_masked_player_seen_angle_from_enemy);
    ADD_PRE(DrawItemNum, hide_secondary_assigned_vanilla_ammo_count);
    ADD_POST(CollisionSet, restore_ice_frozen_enemy_attack);
    ADD_PRE(ProcCoLavaReturnInit, delay_goron_lava_return);
    ADD_PRE(CheckRestartRoom, suppress_water_surface_restart);
    ADD_PRE(CheckSceneChange, suppress_submerged_water_exit);
    ADD_POST(ModelCalc, reapply_tunic_override_after_model_calc);
    ADD_POST(GiantMaskSetMatrix, apply_giant_mask_player_scale);
    ADD_PRE(BunnyHoodAllAnimePlay, scale_bunny_hood_animation_rates);
    ADD_POST(BunnyHoodAllAnimePlay, restore_bunny_hood_animation_rates);
    ADD_PRE(BunnyHoodFrameCtrlCheckPass, scale_bunny_hood_frame_pass_rate);
    ADD_POST(BunnyHoodFrameCtrlCheckPass, restore_bunny_hood_frame_pass_rate);
    ADD_PRE(BunnyHoodSetNormalSpeedF, scale_bunny_hood_movement_speed);
    ADD_POST(BunnyHoodSetNormalSpeedF, restore_bunny_hood_movement_speed);
    ADD_PRE(ModelCalc, offset_sit_model_forward_before_calc);
    ADD_POST(LightTevColorTypeMaji, reapply_tunic_override_after_lighting);
    ADD_POST(SettingTevStruct, apply_ice_arrow_shader_after_tev_setup);
    ADD_PRE(MaterialDiff, dawnlight::apply_goron_tunic_material_diff);
    ADD_POST(DamageMagnification, dawnlight::double_dark_link_incoming_damage);
    ADD_PRE(SwordAtParam, dawnlight::apply_outgoing_sword_damage_modifiers);
    ADD_PRE(CylinderAtParam, dawnlight::apply_outgoing_cylinder_sword_damage_modifiers);
    ADD_PRE(InitCutTurnAt, dawnlight::apply_outgoing_cut_turn_damage_modifiers);
    ADD_POST(ModelCalc, update_hover_magic_after_model_calc);
    ADD_POST(SetWaterDropColor, tint_goron_tunic);
    ADD_POST(ItemExecute, collect_nearby_rupees);
    ADD_PRE(GlowSphereExecute, collect_nearby_clawshot_orbs);
    return MOD_OK;
}

#undef ADD_PRE
#undef ADD_POST
#undef ADD_POST_WITH_OPTIONS

}  // namespace

extern "C" {
MOD_EXPORT ModResult mod_initialize(ModError* error) {
    (void)&mod_meta_header_record;
    (void)&mod_meta_import_svc_te_items;
    (void)&mod_meta_import_svc_te_quick_access;
    g_darkLinkFormActive = false;
    g_darkLinkOutgoingDamageConfigReadFailureReported = false;
    g_giantMaskOutgoingDamageConfigReadFailureReported = false;
    g_hoverPlaneMenuQueryFailureReported = false;
    g_shieldSurfActive = false;
    g_shieldSurfStartPending = false;
    g_shieldSurfDismountPending = false;
    g_shieldSurfBoardId = fpcM_ERROR_PROCESS_ID_e;
    g_shieldSurfStartWaitFrames = 0;
    reset_shield_surf_mirror_observation();
    reset_hover_plane_raise_input_state();
    reset_manual_jump_input_state();
    g_iceArrowSelected = false;
    g_lensOfTruthActive = false;
    g_lensVisionActivated = false;
    g_iceArrowFrozenTargets.fill({});
    g_sitActionState = SitActionState::Inactive;
    g_sitMusicActiveTrack = 0;
    g_sitMusicAreaFadePending = false;
    g_sitMusicAreaFadeFrames = 0;
    g_sitMusicAreaFadeTimeoutReported = false;
    g_sitMusicLastStartedTrack = 0;
    g_sitMusicReportedOverrideTrack = 0;
    g_sitMusicLastLoggedSelection = -1;
    g_sitMusicConfigReadFailureReported = false;
    g_sitMusicAudioManagerUnavailableReported = false;
    g_sitMusicReportedFailureTrack = 0;
    g_sitMusicWaveFailureTrack = 0;
    g_secondaryItemInputHandled = false;
    g_twilitQuickAccessRegistrationPending = false;
    g_quickAccessHawkGrassUseActive = false;
    const ModResult sitMusicResult = initialize_sit_music_stream();
    if (sitMusicResult != MOD_OK) {
        return sitMusicResult;
    }
    initialize_ocarina();
    const ModResult elegyFlowResult = initialize_elegy_statue_menu();
    if (elegyFlowResult != MOD_OK) {
        return elegyFlowResult;
    }
    g_hoverPlaneRaiseConfigReadFailureReported = false;
    g_hoverPlaneLowerBindingConfigReadFailureReported = false;
    g_hoverPlaneLowerBindingWasHeld = false;
    g_secondaryRingInterpolationErrorLogged = false;

    ConfigVarDesc config = CONFIG_VAR_DESC_INIT;
    config.name = "mapOpenDirection";
    config.type = CONFIG_VAR_INT;
    config.default_int = kWheelOpensDown;
    ModResult result = svc_config->register_var(mod_ctx, &config, &g_wheelOpenDirection);
    if (result != MOD_OK) {
        svc_log->error(mod_ctx, "failed to register secondary wheel direction setting");
        return result;
    }

    config = CONFIG_VAR_DESC_INIT;
    config.name = "secondaryWheelBindingEnabled";
    config.type = CONFIG_VAR_BOOL;
    config.default_bool = true;
    result = svc_config->register_var(mod_ctx, &config, &g_secondaryWheelBindingEnabled);
    if (result != MOD_OK) {
        svc_log->error(mod_ctx, "failed to register secondary wheel binding setting");
        return result;
    }

    config = CONFIG_VAR_DESC_INIT;
    config.name = "useTwilitEssentialsItems";
    config.type = CONFIG_VAR_BOOL;
    config.default_bool = true;
    result = svc_config->register_var(mod_ctx, &config, &g_useTwilitEssentialsItems);
    if (result != MOD_OK) {
        svc_log->error(mod_ctx, "failed to register Twilit Essentials item-page setting");
        return result;
    }

    config = CONFIG_VAR_DESC_INIT;
    config.name = "extraItemSets";
    config.type = CONFIG_VAR_BOOL;
    config.default_bool = true;
    result = svc_config->register_var(mod_ctx, &config, &g_extraItemSetsEnabled);
    if (result != MOD_OK) {
        svc_log->error(mod_ctx, "failed to register extra item sets setting");
        return result;
    }

    config = CONFIG_VAR_DESC_INIT;
    config.name = "hoverPlaneRaiseBinding";
    config.type = CONFIG_VAR_INT;
    config.default_int = kHoverPlaneRaiseDefaultBinding;
    result = svc_config->register_var(mod_ctx, &config, &g_hoverPlaneRaiseBinding);
    if (result != MOD_OK) {
        svc_log->error(mod_ctx, "failed to register Hover Boots raise-plane button setting");
        return result;
    }

    config = CONFIG_VAR_DESC_INIT;
    config.name = "disableVanillaAutoJump";
    config.type = CONFIG_VAR_BOOL;
    config.default_bool = false;
    result = svc_config->register_var(mod_ctx, &config, &g_disableVanillaAutoJump);
    if (result != MOD_OK) {
        svc_log->error(mod_ctx, "failed to register vanilla auto-jump setting");
        return result;
    }

    config = CONFIG_VAR_DESC_INIT;
    config.name = "manualJumpEnabled";
    config.type = CONFIG_VAR_BOOL;
    config.default_bool = true;
    result = svc_config->register_var(mod_ctx, &config, &g_manualJumpEnabled);
    if (result != MOD_OK) {
        svc_log->error(mod_ctx, "failed to register Manual Jump setting");
        return result;
    }

    config = CONFIG_VAR_DESC_INIT;
    config.name = "manualJumpButton";
    config.type = CONFIG_VAR_INT;
    config.default_int = 0;
    result = svc_config->register_var(mod_ctx, &config, &g_manualJumpButton);
    if (result != MOD_OK) {
        svc_log->error(mod_ctx, "failed to register Manual Jump button setting");
        return result;
    }

    config = CONFIG_VAR_DESC_INIT;
    config.name = "manualJumpHeightPercent";
    config.type = CONFIG_VAR_INT;
    config.default_int = 100;
    result = svc_config->register_var(mod_ctx, &config, &g_manualJumpHeightPercent);
    if (result != MOD_OK) {
        svc_log->error(mod_ctx, "failed to register Manual Jump height setting");
        return result;
    }

    config = CONFIG_VAR_DESC_INIT;
    config.name = "infiniteLavaWalk";
    config.type = CONFIG_VAR_BOOL;
    config.default_bool = false;
    result = svc_config->register_var(mod_ctx, &config, &g_infiniteLavaWalk);
    if (result != MOD_OK) {
        svc_log->error(mod_ctx, "failed to register infinite lava walk setting");
        return result;
    }

    config = CONFIG_VAR_DESC_INIT;
    config.name = "twilightWard";
    config.type = CONFIG_VAR_BOOL;
    config.default_bool = false;
    result = svc_config->register_var(mod_ctx, &config, &g_twilightWard);
    if (result != MOD_OK) {
        svc_log->error(mod_ctx, "failed to register Twilight Ward setting");
        return result;
    }

    config = CONFIG_VAR_DESC_INIT;
    config.name = "hawkOneShotDamage";
    config.type = CONFIG_VAR_BOOL;
    config.default_bool = false;
    result = svc_config->register_var(mod_ctx, &config, &g_hawkOneShotDamage);
    if (result != MOD_OK) {
        svc_log->error(mod_ctx, "failed to register Hawk Grass damage setting");
        return result;
    }

    config = CONFIG_VAR_DESC_INIT;
    config.name = "hoverBootsWaterWalking";
    config.type = CONFIG_VAR_BOOL;
    config.default_bool = false;
    result = svc_config->register_var(mod_ctx, &config, &g_hoverBootsWaterWalking);
    if (result != MOD_OK) {
        svc_log->error(mod_ctx, "failed to register Hover Boots water walking setting");
        return result;
    }

    config = CONFIG_VAR_DESC_INIT;
    config.name = "nayruLoveCooldownSeconds";
    config.type = CONFIG_VAR_INT;
    config.default_int = 5;
    result = svc_config->register_var(
        mod_ctx, &config, &g_nayruLoveCooldownSeconds);
    if (result != MOD_OK) {
        svc_log->error(mod_ctx, "failed to register Nayru's Love cooldown setting");
        return result;
    }

    config = CONFIG_VAR_DESC_INIT;
    config.name = "doubleBallAndChainSwingSpeed";
    config.type = CONFIG_VAR_BOOL;
    config.default_bool = false;
    result = svc_config->register_var(
        mod_ctx, &config, &g_doubleBallAndChainSwingSpeed);
    if (result != MOD_OK) {
        svc_log->error(mod_ctx, "failed to register Ball and Chain swing-speed setting");
        return result;
    }

    config = CONFIG_VAR_DESC_INIT;
    config.name = "hoverPlaneLowerBinding";
    config.type = CONFIG_VAR_INT;
    config.default_int = kHoverPlaneLowerDefaultBinding;
    result = svc_config->register_var(mod_ctx, &config, &g_hoverPlaneLowerBinding);
    if (result != MOD_OK) {
        svc_log->error(mod_ctx, "failed to register Hover Boots lower-plane binding setting");
        return result;
    }

    config = CONFIG_VAR_DESC_INIT;
    config.name = "shieldSurfRBoost";
    config.type = CONFIG_VAR_BOOL;
    config.default_bool = false;
    result = svc_config->register_var(mod_ctx, &config, &g_shieldSurfRBoost);
    if (result != MOD_OK) {
        svc_log->error(mod_ctx, "failed to register Shield Surf R-button speed boost setting");
        return result;
    }

    config = CONFIG_VAR_DESC_INIT;
    config.name = "rupeeMagnetEnabled";
    config.type = CONFIG_VAR_BOOL;
    config.default_bool = false;
    result = svc_config->register_var(mod_ctx, &config, &g_rupeeMagnetEnabled);
    if (result != MOD_OK) {
        svc_log->error(mod_ctx, "failed to register Rupee Magnet setting");
        return result;
    }

    config = CONFIG_VAR_DESC_INIT;
    config.name = "rupeeMagnetClawshotOrbs";
    config.type = CONFIG_VAR_BOOL;
    config.default_bool = false;
    result = svc_config->register_var(mod_ctx, &config, &g_rupeeMagnetClawshotOrbs);
    if (result != MOD_OK) {
        svc_log->error(mod_ctx, "failed to register Rupee Magnet clawshot-orb setting");
        return result;
    }

    config = CONFIG_VAR_DESC_INIT;
    config.name = "rupeeMagnetRadiusPercent";
    config.type = CONFIG_VAR_INT;
    config.default_int = kRupeeMagnetDefaultRadiusPercent;
    result = svc_config->register_var(mod_ctx, &config, &g_rupeeMagnetRadiusPercent);
    if (result != MOD_OK) {
        svc_log->error(mod_ctx, "failed to register Rupee Magnet radius setting");
        return result;
    }

    config = CONFIG_VAR_DESC_INIT;
    config.name = "darkLinkOutgoingDamagePercent";
    config.type = CONFIG_VAR_INT;
    config.default_int = kOutgoingDamageDefaultPercent;
    result = svc_config->register_var(
        mod_ctx, &config, &g_darkLinkOutgoingDamagePercent);
    if (result != MOD_OK) {
        svc_log->error(mod_ctx, "failed to register Dark Link outgoing damage setting");
        return result;
    }

    config = CONFIG_VAR_DESC_INIT;
    config.name = "giantMaskOutgoingDamagePercent";
    config.type = CONFIG_VAR_INT;
    config.default_int = kOutgoingDamageDefaultPercent;
    result = svc_config->register_var(
        mod_ctx, &config, &g_giantMaskOutgoingDamagePercent);
    if (result != MOD_OK) {
        svc_log->error(mod_ctx, "failed to register Giant's Mask outgoing damage setting");
        return result;
    }

    config = CONFIG_VAR_DESC_INIT;
    config.name = "sitMusicTrack";
    config.type = CONFIG_VAR_INT;
    config.default_int = 0;
    result = svc_config->register_var(mod_ctx, &config, &g_sitMusicTrack);
    if (result != MOD_OK) {
        svc_log->error(mod_ctx, "failed to register Sit music setting");
        return result;
    }

    config = CONFIG_VAR_DESC_INIT;
    config.name = "sitHealingEnabled";
    config.type = CONFIG_VAR_BOOL;
    config.default_bool = false;
    result = svc_config->register_var(mod_ctx, &config, &g_sitHealingEnabled);
    if (result != MOD_OK) {
        svc_log->error(mod_ctx, "failed to register Sit healing setting");
        return result;
    }

    config = CONFIG_VAR_DESC_INIT;
    config.name = "disableSpinnerSurfaceBounce";
    config.type = CONFIG_VAR_BOOL;
    config.default_bool = false;
    result = svc_config->register_var(mod_ctx, &config, &g_disableSpinnerSurfaceBounce);
    if (result != MOD_OK) {
        svc_log->error(mod_ctx, "failed to register Spinner surface bounce setting");
        return result;
    }

    config = CONFIG_VAR_DESC_INIT;
    config.name = "spinnerAttackAlwaysActive";
    config.type = CONFIG_VAR_BOOL;
    config.default_bool = false;
    result = svc_config->register_var(mod_ctx, &config, &g_spinnerAttackAlwaysActive);
    if (result != MOD_OK) {
        svc_log->error(mod_ctx, "failed to register Spinner attack hitbox setting");
        return result;
    }

    int64_t sitMusicTrack = 0;
    result = svc_config->get_int(mod_ctx, g_sitMusicTrack, &sitMusicTrack);
    if (result != MOD_OK) {
        svc_log->error(mod_ctx, "failed to read Sit music setting");
        return result;
    }
    if (sitMusicTrack < 0 ||
        sitMusicTrack >= static_cast<int64_t>(kSitMusicOptionCount))
    {
        svc_log->warn(mod_ctx, "reset legacy Sit music selection to New Wave Bossa Nova");
        result = svc_config->set_int(mod_ctx, g_sitMusicTrack, 0);
        if (result != MOD_OK) {
            svc_log->error(mod_ctx, "failed to reset invalid Sit music selection");
            return result;
        }
    }

    result = svc_save->observe_saves(
        mod_ctx, clear_secondary_items_for_new_save, restore_secondary_items_for_save,
        persist_secondary_items_for_save, nullptr, &g_secondarySaveObserver);
    if (result != MOD_OK) {
        svc_log->error(mod_ctx, "failed to observe game save lifecycle");
        return result;
    }
    restore_secondary_items_for_save(mod_ctx, 0, nullptr);
    register_twilit_essentials_items();
    register_twilit_quick_access_items();

    UiModsPanelDesc panel = UI_MODS_PANEL_DESC_INIT;
    panel.build = build_panel;
    result = svc_ui->register_mods_panel(mod_ctx, &panel);
    if (result != MOD_OK) {
        svc_log->error(mod_ctx, "failed to register the secondary wheel settings panel");
        return result;
    }

    UiMenuTabDesc menuTab = UI_MENU_TAB_DESC_INIT;
    menuTab.label = "Robin's W&T";
    menuTab.on_selected = open_robin_settings_window;
    result = svc_ui->register_menu_tab(mod_ctx, &menuTab, &g_robinMenuTab);
    if (result != MOD_OK) {
        svc_log->error(mod_ctx, "failed to register Robin's W&T menu entry");
        return result;
    }

    result = install_hooks();
    if (result != MOD_OK) {
        return result;
    }
    result = dawnlight::initialize_fierce_deity_visual(error);
    if (result != MOD_OK) {
        return result;
    }
    svc_log->info(mod_ctx, "secondary inventory wheel initialized");
    (void)error;
    return MOD_OK;
}

MOD_EXPORT ModResult mod_update(ModError*) {
    update_twilit_essentials_items();
    update_twilit_quick_access_items();
    if (mDoCPd_c::getTrigX(PAD_1) == 0 && mDoCPd_c::getTrigY(PAD_1) == 0) {
        g_secondaryItemInputHandled = false;
    }
    if (g_hoverBootsTransitionPending) {
        auto* alink = static_cast<daAlink_c*>(dComIfGp_getLinkPlayer());
        if (alink == nullptr || alink->mProcID != daAlink_c::PROC_BOOTS_EQUIP) {
            g_hoverBootsTransitionPending = false;
        }
    }
    dawnlight::tick_dark_veil(
        daAlink_getAlinkActorClass(), g_darkLinkFormActive);
    update_ball_and_chain_swing_speed();
    update_sit_action();
    update_ocarina();
    update_sit_music();
    update_goron_lava_contact_timer();
    update_hover_boots();
    update_ice_arrow_water_platforms();
    recover_shield_surf_state(
        static_cast<daAlink_c*>(dComIfGp_getLinkPlayer()));
    update_hover_landing_recovery(
        static_cast<daAlink_c*>(dComIfGp_getLinkPlayer()));
    update_hover_plane_raise_jump(
        static_cast<daAlink_c*>(dComIfGp_getLinkPlayer()));
    update_hawk_grass_resource();
    update_quick_access_hawk_grass_state();
    update_ice_keese_resource();
    update_spawned_hawk_cleanup();
    update_lens_of_truth_poes();
    update_truth_mask_resource();
    update_bunny_hood_resource();
    fire_sphere::update(nullptr, nullptr, nullptr, nullptr);
    nayru_love::update(nullptr, nullptr, nullptr, nullptr);
    update_giant_mask();
    return MOD_OK;
}

MOD_EXPORT ModResult mod_shutdown(ModError*) {
    exit_ocarina_mode(static_cast<daAlink_c*>(dComIfGp_getLinkPlayer()));
    reset_manual_jump_input_state();
    restore_ocarina_song_guide_letter_data();
    unregister_twilit_essentials_items();
    unregister_twilit_quick_access_items();
    g_quickAccessHawkGrassUseActive = false;
    fire_sphere::stop_effect();
    nayru_love::cancel();
    shutdown_giant_mask();
    shutdown_bunny_hood();
    dawnlight::shutdown_dark_veil();
    dawnlight::shutdown_eye_bloom();
    dawnlight::shutdown_fierce_deity();
    clear_ice_arrow_water_platforms();
    if (g_secondarySaveObserver != 0) {
        const ModResult result =
            svc_save->unobserve_saves(mod_ctx, g_secondarySaveObserver);
        if (result != MOD_OK) {
            svc_log->error(mod_ctx, "failed to unregister game save observer");
        }
        g_secondarySaveObserver = 0;
    }
    if (g_sitActionState == SitActionState::Seated) {
        auto* alink = static_cast<daAlink_c*>(dComIfGp_getLinkPlayer());
        if (alink != nullptr && !alink->checkEventRun() &&
            alink->mProcID == daAlink_c::PROC_WAIT)
        {
            restore_sit_shape_angles(alink);
            alink->mSinkShapeOffset = 0.0f;
            alink->setSingleAnimeBase(daAlink_c::ANM_WAIT);
        }
    }
    stop_sit_music_track();
    g_sitActionState = SitActionState::Inactive;
    if (g_robinSettingsWindow != 0) {
        svc_ui->window_close(mod_ctx, g_robinSettingsWindow);
        g_robinSettingsWindow = 0;
    }
    if (g_robinMenuTab != 0) {
        svc_ui->unregister_menu_tab(mod_ctx, g_robinMenuTab);
        g_robinMenuTab = 0;
    }
    if (g_hawkGrassPhaseRequested) {
        dComIfG_resDelete(&g_hawkGrassPhase, "J_Tobi");
    }
    if (g_iceKeeseHeap != nullptr) {
        mDoExt_destroyExpHeap(g_iceKeeseHeap);
        g_iceKeeseHeap = nullptr;
        g_iceKeeseModel = nullptr;
    }
    if (g_iceKeesePhaseRequested) {
        dComIfG_resDelete(&g_iceKeesePhase, "E_ib");
    }
    if (g_truthMaskHeap != nullptr) {
        mDoExt_destroyExpHeap(g_truthMaskHeap);
        g_truthMaskHeap = nullptr;
        g_truthMaskModel = nullptr;
    }
    g_hawkGrassPhase = {};
    g_iceKeesePhase = {};
    g_hawkGrassPhaseRequested = false;
    g_hawkGrassArchiveLoaded = false;
    g_iceKeesePhaseRequested = false;
    g_iceKeeseArchiveLoaded = false;
    g_iceKeeseLoadFailed = false;
    g_pendingHawkGrassUse = nullptr;
    g_pendingHawkGrassButton = 0;
    forget_secondary_ring_pose(g_secondaryRing);
    g_secondaryRing = nullptr;
    g_openingSecondaryRing = false;
    g_secondaryHudOwner = nullptr;
    g_secondaryHudAssignmentsInitialized = false;
    g_secondaryHudRefreshPending.fill(false);
    g_goronTunicEquipped = false;
    g_goronLavaContactFrames = 0;
    g_hoverBootsEquipped = false;
    g_giantMaskActive = false;
    g_darkLinkFormActive = false;
    g_iceArrowSelected = false;
    g_lensOfTruthActive = false;
    g_truthMaskActive = false;
    update_lens_of_truth_poes();
    g_iceArrowFrozenTargets.fill({});
    g_secondaryItemInputHandled = false;
    g_hoverGroundHeightValid = false;
    g_hoverLandingSequenceActive = false;
    g_hoverAtSurface = false;
    clear_hover_water_ground_plane();
    g_hoverLandingFrames = 0;
    g_hoverRippleEmitter = 0;
    stop_hover_magic_effects();
    g_primaryRingOpen = false;
    g_duskItemRingOpen = false;
    g_pendingPrimaryItemSync = false;
    g_deletingSecondaryRing = false;
    g_hoverBootsTransitionPending = false;
    clear_tunic_wheel_textures();
    g_keyWaitDepth = 0;
    g_mapInputDepth = 0;
    svc_log->info(mod_ctx, "secondary inventory wheel unloaded");
    return MOD_OK;
}
}
