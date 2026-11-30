struct OcarinaNoteInput {
    u32 button;
    u8 midiNote;
};

enum class PendingOcarinaSong {
    None,
    Healing,
    Epona,
    Saria,
    Soaring,
    GoronLullaby,
    SonataOfAwakening,
    OathToOrder,
    Storms,
    ZeldasLullaby,
    MinuetOfForest,
    NewWaveBossaNova,
    ElegyOfEmptiness,
};

struct OcarinaStormWeatherSnapshot {
    bool active = false;
    std::array<char, 16> stageName{};
    int roomNo = -1;
    int rainCount = 0;
    int baseRainCount = 0;
    u8 diceWeatherMode = 0;
    u8 diceWeatherState = 0;
    u8 diceWeatherPattern = 0;
    u8 weatherType = 0;
    u8 weatherPattern = 0;
    u8 weatherPatternStart = 0;
    u8 weatherPatternEnd = 0;
    u8 previousGatherPattern = 0;
    u8 currentGatherPattern = 0;
    int thunderMode = 0;
    f32 diceWeatherChangeTime = 0.0f;
    f32 diceWeatherTime = 0.0f;
    f32 patternRatio = 0.0f;
    f32 gatherPatternBlend = 0.0f;
};

constexpr std::array<OcarinaNoteInput, 5> kOcarinaNoteInputs = {{
    {PAD_BUTTON_A, 62},      // D4
    {PAD_BUTTON_UP, 74},     // D5
    {PAD_BUTTON_DOWN, 65},   // F4
    {PAD_BUTTON_LEFT, 71},   // B4
    {PAD_BUTTON_RIGHT, 69},  // A4
}};
constexpr std::array<u32, 6> kSongOfHealingSequence = {{
    PAD_BUTTON_LEFT,
    PAD_BUTTON_RIGHT,
    PAD_BUTTON_DOWN,
    PAD_BUTTON_LEFT,
    PAD_BUTTON_RIGHT,
    PAD_BUTTON_DOWN,
}};
constexpr std::array<u32, 6> kEponasSongSequence = {{
    PAD_BUTTON_UP,
    PAD_BUTTON_LEFT,
    PAD_BUTTON_RIGHT,
    PAD_BUTTON_UP,
    PAD_BUTTON_LEFT,
    PAD_BUTTON_RIGHT,
}};
constexpr std::array<u32, 6> kSariasSongSequence = {{
    PAD_BUTTON_DOWN,
    PAD_BUTTON_RIGHT,
    PAD_BUTTON_LEFT,
    PAD_BUTTON_DOWN,
    PAD_BUTTON_RIGHT,
    PAD_BUTTON_LEFT,
}};
constexpr std::array<u32, 6> kSongOfSoaringSequence = {{
    PAD_BUTTON_DOWN,
    PAD_BUTTON_LEFT,
    PAD_BUTTON_UP,
    PAD_BUTTON_DOWN,
    PAD_BUTTON_LEFT,
    PAD_BUTTON_UP,
}};
constexpr std::array<u32, 8> kGoronLullabySequence = {{
    PAD_BUTTON_A,
    PAD_BUTTON_RIGHT,
    PAD_BUTTON_LEFT,
    PAD_BUTTON_A,
    PAD_BUTTON_RIGHT,
    PAD_BUTTON_LEFT,
    PAD_BUTTON_RIGHT,
    PAD_BUTTON_A,
}};
constexpr std::array<u32, 7> kSonataOfAwakeningSequence = {{
    PAD_BUTTON_UP,
    PAD_BUTTON_LEFT,
    PAD_BUTTON_UP,
    PAD_BUTTON_LEFT,
    PAD_BUTTON_A,
    PAD_BUTTON_RIGHT,
    PAD_BUTTON_A,
}};
constexpr std::array<u32, 6> kOathToOrderSequence = {{
    PAD_BUTTON_RIGHT,
    PAD_BUTTON_DOWN,
    PAD_BUTTON_A,
    PAD_BUTTON_DOWN,
    PAD_BUTTON_RIGHT,
    PAD_BUTTON_UP,
}};
constexpr std::array<u32, 6> kSongOfStormsSequence = {{
    PAD_BUTTON_DOWN,
    PAD_BUTTON_RIGHT,
    PAD_BUTTON_UP,
    PAD_BUTTON_DOWN,
    PAD_BUTTON_RIGHT,
    PAD_BUTTON_UP,
}};
constexpr std::array<u32, 6> kZeldasLullabySequence = {{
    PAD_BUTTON_LEFT,
    PAD_BUTTON_UP,
    PAD_BUTTON_RIGHT,
    PAD_BUTTON_LEFT,
    PAD_BUTTON_UP,
    PAD_BUTTON_RIGHT,
}};
constexpr std::array<u32, 6> kMinuetOfForestSequence = {{
    PAD_BUTTON_A,
    PAD_BUTTON_UP,
    PAD_BUTTON_LEFT,
    PAD_BUTTON_RIGHT,
    PAD_BUTTON_LEFT,
    PAD_BUTTON_RIGHT,
}};
constexpr std::array<u32, 7> kNewWaveBossaNovaSequence = {{
    PAD_BUTTON_LEFT,
    PAD_BUTTON_UP,
    PAD_BUTTON_LEFT,
    PAD_BUTTON_RIGHT,
    PAD_BUTTON_DOWN,
    PAD_BUTTON_LEFT,
    PAD_BUTTON_RIGHT,
}};
constexpr std::array<u32, 7> kElegyOfEmptinessSequence = {{
    PAD_BUTTON_RIGHT,
    PAD_BUTTON_LEFT,
    PAD_BUTTON_RIGHT,
    PAD_BUTTON_DOWN,
    PAD_BUTTON_RIGHT,
    PAD_BUTTON_UP,
    PAD_BUTTON_LEFT,
}};
constexpr u32 kOcarinaCapturedButtons =
    PAD_BUTTON_A | PAD_BUTTON_UP | PAD_BUTTON_DOWN | PAD_BUTTON_LEFT |
    PAD_BUTTON_RIGHT;
constexpr u32 kOcarinaOwlStatueParameters =
    0xFFFF0u;  // Type 0 with no switch or map-event binding.
constexpr f32 kOcarinaOwlStatueForwardOffset = 250.0f;
constexpr u32 kOcarinaMidiProgram = 0xF4;  // JASTrack's triangle-wave oscillator.
constexpr u32 kOcarinaMidiNoteId = 1;
constexpr u8 kOcarinaNoteVelocity = 0x7F;
constexpr u8 kOcarinaNoteDurationFrames = 10;
constexpr u16 kElegyMessageGroupCount = 9;
constexpr u32 kElegyModelHeapOverhead = 0x40000;
constexpr std::array<const char*, 4> kElegyModelResources = {{
    "elegy_link.bmd",
    "elegy_deku.bmd",
    "elegy_goron.bmd",
    "elegy_zora.bmd",
}};
// Fit the exported meshes within the Dominion Rod statue's collision envelope.
constexpr std::array<f32, 4> kElegyModelScaleFactors = {{
    0.077f, 0.075f, 0.039f, 0.057f,
}};

enum class ElegyStatueForm : u8 {
    Link,
    Deku,
    Goron,
    Zora,
    None = 0xff,
};

struct ElegyStatueModel {
    JKRExpHeap* heap = nullptr;
    J3DModel* model = nullptr;
    bool loadFailed = false;
};

JASTrack g_ocarinaMidiTrack;
bool g_ocarinaActive = false;
bool g_ocarinaAudioErrorLogged = false;
bool g_ocarinaPresentationActive = false;
bool g_ocarinaStartAnimationComplete = false;
bool g_ocarinaCameraActive = false;
bool g_ocarinaFailureDialogueActive = false;
bool g_ocarinaMusicPaused = false;
bool g_ocarinaMusicPauseWarningLogged = false;
daAlink_c* g_pendingOcarinaStart = nullptr;
u8 g_pendingOcarinaButton = 0;
u8 g_ocarinaNoteFramesRemaining = 0;
u32 g_ocarinaNoteButton = 0;
bool g_ocarinaNoteHeld = false;
std::array<u8, 12> g_ocarinaSongProgress{};
OSTime g_ocarinaSongDeadline = 0;
PendingOcarinaSong g_pendingOcarinaSong = PendingOcarinaSong::None;
OcarinaStormWeatherSnapshot g_ocarinaStormWeatherSnapshot;
fpc_ProcID g_elegyStatueId = fpcM_ERROR_PROCESS_ID_e;
ElegyStatueForm g_elegyStatueForm = ElegyStatueForm::None;
std::array<ElegyStatueModel, 4> g_elegyStatueModels{};
std::array<mods::flow::RegisteredMessage, kElegyMessageGroupCount> g_elegyFirstPageMessages{};
std::array<mods::flow::RegisteredMessage, kElegyMessageGroupCount> g_elegySecondPageMessages{};
std::array<mods::flow::Graph, kElegyMessageGroupCount> g_elegyMenuGraphs{};
std::array<u16, kElegyMessageGroupCount> g_elegyMenuRoots{};
mods::flow::Event g_elegyStatueChoiceEvent{};
dMsgFlow_c g_elegyMenuFlow;
bool g_elegyMenuFlowActive = false;
bool g_elegyMenuStartPending = false;
u16 g_elegyMenuPendingGroup = 0;
bool elegy_statue_menu_is_active() {
    return g_elegyMenuStartPending || g_elegyMenuFlowActive;
}

void exit_ocarina_mode(daAlink_c* alink);
void begin_ocarina_nothing_happened_dialogue(daAlink_c* alink);
void consume_ocarina_input();

Z2SoundMgr* get_game_sound_manager() {
    // The JASGlobalInstance singleton is module-local; use the game's exported audio pointer.
    auto* audioMgr = Z2GetAudioMgr();
    return audioMgr != nullptr ? &audioMgr->mSoundMgr : nullptr;
}

void reset_ocarina_song_progress() {
    g_ocarinaSongProgress.fill(0);
}

void play_ocarina_song_success_cue() {
    auto* audioMgr = Z2GetAudioMgr();
    if (audioMgr == nullptr) {
        svc_log->warn(
            mod_ctx, "Ocarina could not play the bow-and-arrow combo cue: audio manager unavailable");
        return;
    }

    audioMgr->seStart(
        Z2SE_SY_ITEM_COMBINE_ON, NULL, 0, 0, 1.0f, 1.0f, -1.0f, -1.0f, 0);
    svc_log->info(
        mod_ctx, "Ocarina played the bow-and-arrow combo sound for a successful song");
}

void play_song_of_healing() {
    const u16 life = dComIfGs_getLife();
    const u16 maxLife = dComIfGs_getMaxLifeGauge();
    if (life < maxLife) {
        dComIfGp_setItemLifeCount(static_cast<f32>(maxLife - life), 1);
        svc_log->info(mod_ctx, "Song of Healing restored Link to maximum health");
    } else {
        svc_log->info(mod_ctx, "Song of Healing played at maximum health");
    }
}

void play_minuet_of_forest() {
    const u16 oil = dComIfGs_getOil();
    const u16 maxOil = dComIfGs_getMaxOil();
    if (oil < maxOil) {
        dComIfGp_setItemOilCount(static_cast<s16>(maxOil - oil));
        svc_log->info(mod_ctx, "Minuet of Forest refilled Link's lantern oil");
    } else {
        svc_log->info(mod_ctx, "Minuet of Forest played with lantern oil already full");
    }
}

bool load_elegy_statue_model(ElegyStatueForm form) {
    const u8 modelIndex = static_cast<u8>(form);
    if (modelIndex >= g_elegyStatueModels.size()) {
        return false;
    }

    ElegyStatueModel& model = g_elegyStatueModels[modelIndex];
    if (model.model != nullptr) {
        return true;
    }
    if (model.loadFailed) {
        return false;
    }

    ResourceBuffer resource = RESOURCE_BUFFER_INIT;
    const char* resourcePath = kElegyModelResources[modelIndex];
    const ModResult loadResult = svc_resource->load(mod_ctx, resourcePath, &resource);
    if (loadResult != MOD_OK || resource.data == nullptr || resource.size < 8 ||
        std::memcmp(resource.data, "J3D2bmd3", 8) != 0 ||
        resource.size > std::numeric_limits<u32>::max() - kElegyModelHeapOverhead)
    {
        svc_resource->free(mod_ctx, &resource);
        svc_log->error(mod_ctx, "Failed to load an Elegy statue BMD resource");
        model.loadFailed = true;
        return false;
    }

    JKRExpHeap* heap = JKRExpHeap::create(
        static_cast<u32>(resource.size) + kElegyModelHeapOverhead,
        mDoExt_getGameHeap(), true);
    if (heap == nullptr) {
        svc_resource->free(mod_ctx, &resource);
        svc_log->error(mod_ctx, "Failed to create an Elegy statue model heap");
        model.loadFailed = true;
        return false;
    }

    void* modelBuffer = heap->alloc(static_cast<u32>(resource.size), 0x20);
    if (modelBuffer == nullptr) {
        svc_resource->free(mod_ctx, &resource);
        mDoExt_destroyExpHeap(heap);
        svc_log->error(mod_ctx, "Failed to allocate an Elegy statue BMD buffer");
        model.loadFailed = true;
        return false;
    }
    std::memcpy(modelBuffer, resource.data, resource.size);
    svc_resource->free(mod_ctx, &resource);

    JKRHeap* previousHeap = mDoExt_setCurrentHeap(heap);
    J3DModelData* modelData = J3DModelLoaderDataBase::load(modelBuffer, 0x59020010);
    bool modelReady =
        modelData != nullptr && modelData->getMaterialNum() > 0 &&
        modelData->getShapeNum() > 0;
    if (modelReady) {
        modelReady = configure_custom_model_lighting(modelData);
    }
    if (modelReady) {
        modelReady = modelData->newSharedDisplayList(J3DMdlFlag_UseSingleDL) ==
            kJ3DError_Success;
        if (modelReady) {
            modelData->simpleCalcMaterial(const_cast<MtxP>(j3dDefaultMtx));
            modelData->makeSharedDL();
        }
    }

    J3DModel* statueModel = nullptr;
    if (modelReady) {
        statueModel = mDoExt_J3DModel__create(modelData, 0x80000, 0x11000084);
    }
    mDoExt_setCurrentHeap(previousHeap);

    if (statueModel == nullptr) {
        mDoExt_destroyExpHeap(heap);
        svc_log->error(mod_ctx, "Failed to create a J3D model for an Elegy statue");
        model.loadFailed = true;
        return false;
    }

    model.heap = heap;
    model.model = statueModel;
    svc_log->info(mod_ctx, "Loaded a custom Elegy statue model");
    return true;
}

void select_elegy_statue(daAlink_c* alink, ElegyStatueForm form) {
    if (static_cast<u8>(form) >= g_elegyStatueModels.size()) {
        svc_log->warn(mod_ctx, "Elegy of Emptiness received an invalid statue choice");
        return;
    }

    fopAc_ac_c* existingStatue =
        g_elegyStatueId != fpcM_ERROR_PROCESS_ID_e ?
            fopAcM_SearchByID(g_elegyStatueId) :
            nullptr;
    if (existingStatue == nullptr) {
        g_elegyStatueId = fpcM_ERROR_PROCESS_ID_e;
        g_elegyStatueForm = ElegyStatueForm::None;
    } else if (form == g_elegyStatueForm) {
        if (fopAcM_delete(g_elegyStatueId) == 0) {
            svc_log->warn(mod_ctx, "Elegy of Emptiness could not remove its statue");
            return;
        }
        g_elegyStatueId = fpcM_ERROR_PROCESS_ID_e;
        g_elegyStatueForm = ElegyStatueForm::None;
        svc_log->info(mod_ctx, "Elegy of Emptiness removed its statue");
        return;
    }

    if (!load_elegy_statue_model(form)) {
        return;
    }

    if (existingStatue != nullptr) {
        g_elegyStatueForm = form;
        svc_log->info(mod_ctx, "Elegy of Emptiness replaced its statue form");
        return;
    }

    if (alink == nullptr) {
        svc_log->warn(
            mod_ctx, "Elegy of Emptiness could not spawn its statue: player unavailable");
        return;
    }

    cXyz spawnPosition = alink->current.pos;
    spawnPosition.x +=
        cM_ssin(alink->shape_angle.y) * kOcarinaOwlStatueForwardOffset;
    spawnPosition.z +=
        cM_scos(alink->shape_angle.y) * kOcarinaOwlStatueForwardOffset;
    const csXyz statueAngle(0, alink->shape_angle.y, 0);
    const fpc_ProcID statueId = fopAcM_create(
        fpcNm_CSTAF_e, kOcarinaOwlStatueParameters, &spawnPosition,
        fopAcM_GetRoomNo(alink), &statueAngle, nullptr, -1);
    if (statueId == fpcM_ERROR_PROCESS_ID_e) {
        svc_log->warn(mod_ctx, "Elegy of Emptiness could not spawn its statue");
        return;
    }

    g_elegyStatueId = statueId;
    g_elegyStatueForm = form;
    svc_log->info(mod_ctx, "Elegy of Emptiness spawned its selected statue");
}

void on_elegy_statue_choice(
    ModContext*, const FlowEventContext* event, void*) {
    if (event == nullptr) {
        return;
    }
    auto* alink = const_cast<daAlink_c*>(
        static_cast<const daAlink_c*>(event->speaker_actor));
    select_elegy_statue(alink, static_cast<ElegyStatueForm>(event->parameters[0]));
}

mods::flow::RegisteredMessage register_elegy_menu_message(
    u16 group, const mods::flow::MessageBuilder& builder) {
    return mods::flow::register_message(group, {
        builder.build(MESSAGE_LANGUAGE_ENGLISH),
        builder.build(MESSAGE_LANGUAGE_GERMAN),
        builder.build(MESSAGE_LANGUAGE_FRENCH),
        builder.build(MESSAGE_LANGUAGE_SPANISH),
        builder.build(MESSAGE_LANGUAGE_ITALIAN),
        builder.build(MESSAGE_LANGUAGE_JAPANESE),
    });
}

ModResult initialize_elegy_statue_menu() {
    g_elegyStatueChoiceEvent =
        mods::flow::register_event("elegy_statue_choice", on_elegy_statue_choice);
    if (!g_elegyStatueChoiceEvent) {
        svc_log->error(mod_ctx, "Failed to register the Elegy statue selection event");
        return g_elegyStatueChoiceEvent.result();
    }

    const mods::flow::MessageBuilder firstPage =
        mods::flow::MessageBuilder{}
            .box_kind(MESSAGE_BOX_TALK)
            .draw_type(MESSAGE_DRAW_INSTANT)
            .box_position(MESSAGE_POSITION_BOTTOM)
            .text("Choose a statue to summon:")
            .options("Link", "Deku", "More...")
            .await_choice();
    const mods::flow::MessageBuilder secondPage =
        mods::flow::MessageBuilder{}
            .box_kind(MESSAGE_BOX_TALK)
            .draw_type(MESSAGE_DRAW_INSTANT)
            .box_position(MESSAGE_POSITION_BOTTOM)
            .text("Choose a statue to summon:")
            .options("Goron", "Zora", "Back")
            .await_choice();

    for (u16 group = 0; group < kElegyMessageGroupCount; ++group) {
        auto firstMessage = register_elegy_menu_message(group, firstPage);
        if (!firstMessage) {
            svc_log->error(mod_ctx, "Failed to register an Elegy statue menu message");
            return firstMessage.result();
        }
        auto secondMessage = register_elegy_menu_message(group, secondPage);
        if (!secondMessage) {
            svc_log->error(mod_ctx, "Failed to register the second Elegy statue menu message");
            return secondMessage.result();
        }

        mods::flow::GraphBuilder builder{group};
        const auto firstPrompt = builder.add_message(firstMessage.id());
        const auto firstChoice =
            builder.add_branch(FLOW_QUERY_SELECT_3_CANCEL, 0);
        const auto linkChoice = builder.add_event(
            g_elegyStatueChoiceEvent.id(), {static_cast<u8>(ElegyStatueForm::Link), 0, 0, 0});
        const auto dekuChoice = builder.add_event(
            g_elegyStatueChoiceEvent.id(), {static_cast<u8>(ElegyStatueForm::Deku), 0, 0, 0});
        const auto secondPrompt = builder.add_message(secondMessage.id());
        const auto secondChoice =
            builder.add_branch(FLOW_QUERY_SELECT_3_CANCEL, 0);
        const auto goronChoice = builder.add_event(
            g_elegyStatueChoiceEvent.id(), {static_cast<u8>(ElegyStatueForm::Goron), 0, 0, 0});
        const auto zoraChoice = builder.add_event(
            g_elegyStatueChoiceEvent.id(), {static_cast<u8>(ElegyStatueForm::Zora), 0, 0, 0});

        firstPrompt.next(firstChoice.id());
        firstChoice.results(
            {linkChoice.id(), dekuChoice.id(), secondPrompt.id(), mods::flow::kEnd});
        linkChoice.next(mods::flow::kEnd);
        dekuChoice.next(mods::flow::kEnd);
        secondPrompt.next(secondChoice.id());
        secondChoice.results(
            {goronChoice.id(), zoraChoice.id(), firstPrompt.id(), mods::flow::kEnd});
        goronChoice.next(mods::flow::kEnd);
        zoraChoice.next(mods::flow::kEnd);

        auto graph = builder.commit();
        if (!graph) {
            svc_log->error(mod_ctx, "Failed to build the Elegy statue menu flow graph");
            return graph.result();
        }

        g_elegyMenuRoots[group] = firstPrompt.id();
        g_elegyFirstPageMessages[group] = std::move(firstMessage);
        g_elegySecondPageMessages[group] = std::move(secondMessage);
        g_elegyMenuGraphs[group] = std::move(graph);
    }
    return MOD_OK;
}

void begin_elegy_statue_menu(daAlink_c* alink) {
    if (alink == nullptr) {
        svc_log->warn(mod_ctx, "Elegy of Emptiness could not open its menu: player unavailable");
        return;
    }
    const s16 group = dMsgObject_getGroupID();
    if (group < 0 || group >= kElegyMessageGroupCount ||
        g_elegyMenuRoots[static_cast<size_t>(group)] == 0)
    {
        svc_log->error(mod_ctx, "No Elegy statue menu flow is registered for this message group");
        return;
    }
    g_elegyMenuPendingGroup = static_cast<u16>(group);
    g_elegyMenuStartPending = true;
}

void update_elegy_statue_menu() {
    if (!g_elegyMenuFlowActive && g_elegyMenuStartPending) {
        auto* alink = static_cast<daAlink_c*>(dComIfGp_getLinkPlayer());
        if (alink == nullptr) {
            svc_log->warn(
                mod_ctx, "Elegy of Emptiness could not open its menu: player unavailable");
            g_elegyMenuStartPending = false;
            return;
        }
        if (!dMsgObject_isTalkNowCheck()) {
            g_elegyMenuFlow.init(
                alink, g_elegyMenuRoots[g_elegyMenuPendingGroup], 0, nullptr);
            g_elegyMenuFlowActive = true;
            g_elegyMenuStartPending = false;
            svc_log->info(mod_ctx, "Elegy of Emptiness opened the statue selection menu");
        }
    }

    if (!g_elegyMenuFlowActive) {
        return;
    }

    auto* alink = static_cast<daAlink_c*>(dComIfGp_getLinkPlayer());
    if (alink == nullptr) {
        g_elegyMenuFlow.remove();
        g_elegyMenuFlowActive = false;
        consume_ocarina_input();
        return;
    }

    if (g_elegyMenuFlow.doFlow(alink, nullptr, 0) != 0) {
        g_elegyMenuFlowActive = false;
        consume_ocarina_input();
        exit_ocarina_mode(alink);
    }
}

void cancel_elegy_statue_menu() {
    g_elegyMenuStartPending = false;
    if (g_elegyMenuFlowActive) {
        g_elegyMenuFlow.remove();
        g_elegyMenuFlowActive = false;
        consume_ocarina_input();
    }
}

HookAction render_elegy_statue(
    ModContext*, void* args, void* retval, void*) {
    auto* statue = mods::arg<daCstaF_c*>(args, 0);
    if (statue == nullptr || g_elegyStatueId == fpcM_ERROR_PROCESS_ID_e ||
        fopAcM_SearchByID(g_elegyStatueId) != statue ||
        g_elegyStatueForm == ElegyStatueForm::None || statue->mp_model == nullptr)
    {
        return HOOK_CONTINUE;
    }

    const u8 modelIndex = static_cast<u8>(g_elegyStatueForm);
    if (modelIndex >= g_elegyStatueModels.size() ||
        g_elegyStatueModels[modelIndex].model == nullptr)
    {
        return HOOK_CONTINUE;
    }

    J3DModel* model = g_elegyStatueModels[modelIndex].model;
    cXyz modelScale = *statue->mp_model->getBaseScale();
    modelScale.x *= kElegyModelScaleFactors[modelIndex];
    modelScale.y *= kElegyModelScaleFactors[modelIndex];
    modelScale.z *= kElegyModelScaleFactors[modelIndex];
    model->setBaseScale(modelScale);
    mDoMtx_stack_c::copy(statue->mp_model->getBaseTRMtx());
    // The supplied statue meshes are Z-up; the in-game actor transform is Y-up.
    mDoMtx_stack_c::XrotM(0x4000);
    model->setBaseTRMtx(mDoMtx_stack_c::get());
    g_env_light.settingTevStruct(8, &statue->current.pos, &statue->tevStr);
    g_env_light.setLightTevColorType_MAJI(model, &statue->tevStr);
    mDoExt_modelUpdateDL(model);
    cXyz shadowPosition(
        statue->current.pos.x,
        30.0f + model->getAnmMtx(0)[1][3],
        statue->current.pos.z);
    statue->m_shadowKey = dComIfGd_setShadow(
        statue->m_shadowKey, 1, model, &shadowPosition, 1000.0f, 0.0f,
        statue->current.pos.y, statue->m_acch.GetGroundH(), statue->m_acch.m_gnd,
        &statue->tevStr, 0, 1.0f, dDlst_shadowControl_c::getSimpleTex());
    if (retval != nullptr) {
        *static_cast<int*>(retval) = 1;
    }
    return HOOK_SKIP_ORIGINAL;
}

void play_song_of_soaring() {
    dMeter2Info_setPauseStatus(6);
    svc_log->info(mod_ctx, "Song of Soaring opened the warp map");
}

void apply_time_song_effect(bool targetNight) {
    const bool isNight = static_cast<bool>(dKy_daynight_check());
    if (isNight != targetNight) {
        g_env_light.time_change_rate = 1.0f;
    }
}

void play_goron_lullaby() {
    apply_time_song_effect(true);
    svc_log->info(mod_ctx, "Goron Lullaby set the time to night");
}

void play_sonata_of_awakening() {
    apply_time_song_effect(false);
    svc_log->info(mod_ctx, "Sonata of Awakening set the time to day");
}

void clear_ocarina_storm_weather_snapshot() {
    g_ocarinaStormWeatherSnapshot = {};
}

bool ocarina_storm_weather_snapshot_matches_area() {
    const auto& snapshot = g_ocarinaStormWeatherSnapshot;
    const char* stageName = dComIfGp_getStartStageName();
    return snapshot.active && stageName != nullptr && snapshot.stageName[0] != '\0' &&
        std::strcmp(snapshot.stageName.data(), stageName) == 0 &&
        snapshot.roomNo == dComIfGp_roomControl_getStayNo();
}

void save_ocarina_storm_weather_snapshot() {
    auto& snapshot = g_ocarinaStormWeatherSnapshot;
    snapshot = {};
    snapshot.active = true;
    if (const char* stageName = dComIfGp_getStartStageName(); stageName != nullptr) {
        std::strncpy(snapshot.stageName.data(), stageName, snapshot.stageName.size() - 1);
    }

    const auto& env = g_env_light;
    snapshot.roomNo = dComIfGp_roomControl_getStayNo();
    snapshot.rainCount = env.raincnt;
    snapshot.baseRainCount = env.base_raincnt;
    snapshot.diceWeatherMode = env.dice_wether_mode;
    snapshot.diceWeatherState = env.dice_wether_state;
    snapshot.diceWeatherPattern = env.dice_wether_pat;
    snapshot.weatherType = env.wether;
    snapshot.weatherPattern = env.mColpatWeather;
    snapshot.weatherPatternStart = env.wether_pat0;
    snapshot.weatherPatternEnd = env.wether_pat1;
    snapshot.previousGatherPattern = env.mColpatPrevGather;
    snapshot.currentGatherPattern = env.mColpatCurrGather;
    snapshot.thunderMode = env.mThunderEff.mMode;
    snapshot.diceWeatherChangeTime = env.dice_wether_change_time;
    snapshot.diceWeatherTime = env.dice_wether_time;
    snapshot.patternRatio = env.pat_ratio;
    snapshot.gatherPatternBlend = env.mColPatBlendGather;
}

void restore_ocarina_storm_weather_snapshot() {
    const auto snapshot = g_ocarinaStormWeatherSnapshot;
    auto& env = g_env_light;
    dKyw_rain_set(snapshot.rainCount);
    env.base_raincnt = snapshot.baseRainCount;
    env.dice_wether_mode = snapshot.diceWeatherMode;
    env.dice_wether_state = snapshot.diceWeatherState;
    env.dice_wether_pat = snapshot.diceWeatherPattern;
    env.wether = snapshot.weatherType;
    env.mColpatWeather = snapshot.weatherPattern;
    env.wether_pat0 = snapshot.weatherPatternStart;
    env.wether_pat1 = snapshot.weatherPatternEnd;
    env.mThunderEff.mMode = snapshot.thunderMode;
    env.dice_wether_change_time = snapshot.diceWeatherChangeTime;
    env.dice_wether_time = snapshot.diceWeatherTime;
    env.pat_ratio = snapshot.patternRatio;
    dKy_change_colpat(snapshot.currentGatherPattern);
    env.mColpatPrevGather = snapshot.previousGatherPattern;
    env.mColpatCurrGather = snapshot.currentGatherPattern;
    env.mColPatBlendGather = snapshot.gatherPatternBlend;
}

void play_song_of_storms() {
    if (ocarina_storm_weather_snapshot_matches_area()) {
        restore_ocarina_storm_weather_snapshot();
        clear_ocarina_storm_weather_snapshot();
        svc_log->info(mod_ctx, "Song of Storms restored the previous outdoor weather");
        return;
    }

    clear_ocarina_storm_weather_snapshot();
    save_ocarina_storm_weather_snapshot();
    dKyw_rain_set(250);
    g_env_light.dice_wether_mode = DICE_MODE_THUNDER_HEAVY_e;
    g_env_light.mColpatWeather = 2;
    g_env_light.wether_pat0 = 2;
    g_env_light.wether_pat1 = 2;
    g_env_light.mThunderEff.mMode = 1;
    dKy_change_colpat(2);
    svc_log->info(mod_ctx, "Song of Storms changed the outdoor weather to heavy thunder");
}

bool song_requires_time_pass(PendingOcarinaSong song) {
    return song == PendingOcarinaSong::GoronLullaby ||
        song == PendingOcarinaSong::SonataOfAwakening;
}

bool song_requires_weather(PendingOcarinaSong song) {
    return song == PendingOcarinaSong::Storms;
}

bool can_time_pass_for_ocarina_song() {
    return dComIfGp_roomControl_getTimePass() &&
        g_env_light.using_time_control_tag == 0 &&
        !dKy_darkworld_check() &&
        g_env_light.field_0x130a == 0;
}

bool can_change_weather_for_ocarina_song() {
    return dKy_Outdoor_check() && !g_env_light.camera_water_in_status;
}

template <std::size_t SequenceLength>
bool advance_ocarina_song_sequence(
    const std::array<u32, SequenceLength>& sequence, u32 noteButtons,
    u8& progress)
{
    if (noteButtons == sequence[progress]) {
        ++progress;
        if (progress == sequence.size()) {
            progress = 0;
            return true;
        }
        return false;
    }

    progress = noteButtons == sequence[0] ? 1 : 0;
    return false;
}

void begin_ocarina_song(PendingOcarinaSong song, daAlink_c* alink) {
    reset_ocarina_song_progress();
    play_ocarina_song_success_cue();
    if (song_requires_time_pass(song) && !can_time_pass_for_ocarina_song()) {
        begin_ocarina_nothing_happened_dialogue(alink);
        return;
    }
    if (song_requires_weather(song) && !can_change_weather_for_ocarina_song()) {
        begin_ocarina_nothing_happened_dialogue(alink);
        return;
    }

    g_ocarinaSongDeadline = OSGetTime() + OSSecondsToTicks(1);
    g_pendingOcarinaSong = song;
}

void record_ocarina_song_note(u32 noteButtons, daAlink_c* alink) {
    if (g_pendingOcarinaSong != PendingOcarinaSong::None) {
        return;
    }

    if (advance_ocarina_song_sequence(
            kSongOfHealingSequence, noteButtons, g_ocarinaSongProgress[0]))
    {
        begin_ocarina_song(PendingOcarinaSong::Healing, alink);
    } else if (advance_ocarina_song_sequence(
                   kEponasSongSequence, noteButtons, g_ocarinaSongProgress[1]))
    {
        begin_ocarina_song(PendingOcarinaSong::Epona, alink);
    } else if (advance_ocarina_song_sequence(
                   kSariasSongSequence, noteButtons, g_ocarinaSongProgress[2]))
    {
        begin_ocarina_song(PendingOcarinaSong::Saria, alink);
    } else if (advance_ocarina_song_sequence(
                   kSongOfSoaringSequence, noteButtons, g_ocarinaSongProgress[3]))
    {
        begin_ocarina_song(PendingOcarinaSong::Soaring, alink);
    } else if (advance_ocarina_song_sequence(
                   kGoronLullabySequence, noteButtons, g_ocarinaSongProgress[4]))
    {
        begin_ocarina_song(PendingOcarinaSong::GoronLullaby, alink);
    } else if (advance_ocarina_song_sequence(
                   kSonataOfAwakeningSequence, noteButtons, g_ocarinaSongProgress[5]))
    {
        begin_ocarina_song(PendingOcarinaSong::SonataOfAwakening, alink);
    } else if (advance_ocarina_song_sequence(
                   kOathToOrderSequence, noteButtons, g_ocarinaSongProgress[6]))
    {
        begin_ocarina_song(PendingOcarinaSong::OathToOrder, alink);
    } else if (advance_ocarina_song_sequence(
                   kSongOfStormsSequence, noteButtons, g_ocarinaSongProgress[7]))
    {
        begin_ocarina_song(PendingOcarinaSong::Storms, alink);
    } else if (advance_ocarina_song_sequence(
                   kZeldasLullabySequence, noteButtons, g_ocarinaSongProgress[8]))
    {
        begin_ocarina_song(PendingOcarinaSong::ZeldasLullaby, alink);
    } else if (advance_ocarina_song_sequence(
                   kMinuetOfForestSequence, noteButtons, g_ocarinaSongProgress[9]))
    {
        begin_ocarina_song(PendingOcarinaSong::MinuetOfForest, alink);
    } else if (advance_ocarina_song_sequence(
                   kNewWaveBossaNovaSequence, noteButtons, g_ocarinaSongProgress[10]))
    {
        begin_ocarina_song(PendingOcarinaSong::NewWaveBossaNova, alink);
    } else if (advance_ocarina_song_sequence(
                   kElegyOfEmptinessSequence, noteButtons, g_ocarinaSongProgress[11]))
    {
        begin_ocarina_song(PendingOcarinaSong::ElegyOfEmptiness, alink);
    }
}

void initialize_ocarina() {
    g_ocarinaMidiTrack.setBankNumber(0);
    g_ocarinaMidiTrack.setProgNumber(kOcarinaMidiProgram);
    g_ocarinaActive = false;
    g_ocarinaAudioErrorLogged = false;
    g_ocarinaPresentationActive = false;
    g_ocarinaStartAnimationComplete = false;
    g_ocarinaCameraActive = false;
    g_ocarinaMusicPaused = false;
    g_ocarinaMusicPauseWarningLogged = false;
    g_pendingOcarinaStart = nullptr;
    g_pendingOcarinaButton = 0;
    g_ocarinaNoteFramesRemaining = 0;
    g_ocarinaNoteButton = 0;
    g_ocarinaNoteHeld = false;
    g_ocarinaSongDeadline = 0;
    g_pendingOcarinaSong = PendingOcarinaSong::None;
    g_elegyStatueId = fpcM_ERROR_PROCESS_ID_e;
    g_elegyStatueForm = ElegyStatueForm::None;
    g_elegyMenuFlowActive = false;
    g_elegyMenuStartPending = false;
    g_elegyMenuPendingGroup = 0;
    clear_ocarina_storm_weather_snapshot();
    reset_ocarina_song_progress();
}

void pause_ocarina_music() {
    auto* soundMgr = get_game_sound_manager();
    if (soundMgr == nullptr) {
        if (!g_ocarinaMusicPauseWarningLogged) {
            svc_log->warn(mod_ctx, "Ocarina could not pause game music: audio manager unavailable");
            g_ocarinaMusicPauseWarningLogged = true;
        }
        return;
    }

    const bool wasPaused = g_ocarinaMusicPaused;
    soundMgr->getSeqMgr()->pause(true);
    soundMgr->getStreamMgr()->pause(true);
    g_ocarinaMusicPaused = true;
    g_ocarinaMusicPauseWarningLogged = false;
    if (!wasPaused) {
        svc_log->info(mod_ctx, "Ocarina paused sequence and stream music managers");
    }
}

void maintain_ocarina_music_pause() {
    pause_ocarina_music();
}

void resume_ocarina_music() {
    if (!g_ocarinaMusicPaused) {
        return;
    }

    auto* soundMgr = get_game_sound_manager();
    if (soundMgr != nullptr) {
        soundMgr->getSeqMgr()->pause(false);
        soundMgr->getStreamMgr()->pause(false);
        svc_log->info(mod_ctx, "Ocarina resumed sequence and stream music managers");
    } else {
        svc_log->warn(mod_ctx, "Ocarina could not resume game music: audio manager unavailable");
    }
    g_ocarinaMusicPaused = false;
}

void stop_ocarina_note() {
    if (g_ocarinaNoteButton != 0 || g_ocarinaNoteFramesRemaining != 0) {
        g_ocarinaMidiTrack.noteOff(kOcarinaMidiNoteId, 0);
    }
    g_ocarinaNoteFramesRemaining = 0;
    g_ocarinaNoteButton = 0;
    g_ocarinaNoteHeld = false;
}

void stop_ocarina_mode() {
    g_pendingOcarinaStart = nullptr;
    g_pendingOcarinaButton = 0;
    reset_ocarina_song_progress();
    if (!g_ocarinaActive) {
        stop_ocarina_note();
        resume_ocarina_music();
        return;
    }

    stop_ocarina_note();
    g_ocarinaActive = false;
    resume_ocarina_music();
    svc_log->info(mod_ctx, "Ocarina mode ended");
}

void exit_ocarina_mode(daAlink_c* alink) {
    g_ocarinaFailureDialogueActive = false;
    stop_ocarina_mode();
    if (!g_ocarinaPresentationActive || alink == nullptr) {
        return;
    }

    g_ocarinaPresentationActive = false;
    g_ocarinaStartAnimationComplete = false;
    if (g_ocarinaCameraActive) {
        if (auto* camera = dCam_getBody()) {
            camera->EndEventCamera(fopAcM_GetID(alink));
        }
        g_ocarinaCameraActive = false;
    }
    if (alink->mProcID == daAlink_c::PROC_GRASS_WHISTLE_WAIT) {
        alink->resetUpperAnime(daAlink_c::UPPER_2, -1.0f);
        alink->resetFacePriAnime();
        alink->procWaitInit();
    }
}

void begin_ocarina_nothing_happened_dialogue(daAlink_c* alink) {
    if (alink == nullptr) {
        return;
    }

    const f32 ocarinaAnimationFrame = alink->mUnderFrameCtrl[0].getFrame();
    g_pendingOcarinaSong = PendingOcarinaSong::None;
    g_ocarinaSongDeadline = 0;
    exit_ocarina_mode(alink);
    alink->procGrassWhistleWaitInit(0, -1, 0, 0, nullptr);
    if (alink->mProcID != daAlink_c::PROC_GRASS_WHISTLE_WAIT) {
        svc_log->warn(mod_ctx, "Could not start vanilla Ocarina failure dialogue state");
        return;
    }

    alink->field_0x32cc = 0x535;
    alink->mProcVar5.field_0x3012 = 1;
    alink->setSingleAnimeBaseMorf(daAlink_c::ANM_GRASS_WHISTLE_PLAY, 0.0f);
    alink->mUnderFrameCtrl[0].setFrame(ocarinaAnimationFrame);
    if (auto* animation = alink->getNowAnmPackUnder(daAlink_c::UNDER_0)) {
        animation->setFrame(ocarinaAnimationFrame);
    }
    alink->resetUpperAnime(daAlink_c::UPPER_2, -1.0f);
    alink->resetFacePriAnime();
    g_ocarinaFailureDialogueActive = true;
}

bool can_start_ocarina_whistle(const daAlink_c* alink) {
    if (alink == nullptr || alink->checkWolf() || alink->checkEventRun() ||
        alink->checkBoardRide() ||
        alink->checkModeFlg(daAlink_c::MODE_SWIMMING) ||
        alink->checkNoResetFlg0(daAlink_c::FLG0_WATER_IN_MOVE))
    {
        return false;
    }

    if (alink->mProcID == daAlink_c::PROC_WAIT ||
        alink->mProcID == daAlink_c::PROC_MOVE ||
        is_hover_boots_hovering(alink))
    {
        return true;
    }

    if (alink->mLinkAcch.ChkGroundHit()) {
        return false;
    }

    switch (alink->mProcID) {
    case daAlink_c::PROC_AUTO_JUMP:
    case daAlink_c::PROC_DIVE_JUMP:
    case daAlink_c::PROC_ROLL_JUMP:
    case daAlink_c::PROC_FALL:
    case daAlink_c::PROC_SMALL_JUMP:
    case daAlink_c::PROC_BACK_JUMP:
        return true;
    default:
        return false;
    }
}

bool activate_ocarina_whistle(daAlink_c* alink, u8 button) {
    if (!can_start_ocarina_whistle(alink))
    {
        return false;
    }

    alink->commonProcInit(daAlink_c::PROC_GRASS_WHISTLE_WAIT);
    alink->keepItemData();
    alink->setHorseWhistleModel();
    alink->setSingleAnimeBase(daAlink_c::ANM_GRASS_WHISTLE_START);
    alink->setUpperAnimeBaseMorf(
        alink->getMainBckData(daAlink_c::ANM_GRASS_WHISTLE_START)->m_underID,
        -1.0f);
    alink->setFacePriAnime(daAlink_c::ANM_GRASS_WHISTLE_START);
    if (auto* camera = dCam_getBody()) {
        g_ocarinaCameraActive =
            camera->StartEventCamera(12, fopAcM_GetID(alink), nullptr) != 0;
    }
    alink->mProcVar0.field_0x3008 = 0;
    alink->mProcVar2.field_0x300c = 3;
    alink->mProcVar3.field_0x300e = -1;
    alink->mProcVar4.field_0x3010 = 0;
    alink->mProcVar5.field_0x3012 = 0;
    alink->mMsgClassID = fpcM_ERROR_PROCESS_ID_e;
    alink->field_0x3198 = -1;
    alink->field_0x32cc = 0x532;
    alink->mNormalSpeed = 0.0f;
    alink->speedF = 0.0f;
    alink->current.angle.y = alink->shape_angle.y;
    alink->field_0x2f98 = 4;
    dComIfGp_setPlayerStatus1(0, 0x4000000);
    alink->mSelectItemId = button;
    g_ocarinaPresentationActive = true;
    g_ocarinaStartAnimationComplete = false;
    g_ocarinaActive = true;
    pause_ocarina_music();
    svc_log->info(mod_ctx, "Ocarina ready: A and D-pad play notes; B exits");
    return true;
}

bool start_ocarina_whistle(daAlink_c* alink, u8 button) {
    if (!can_start_ocarina_whistle(alink)) {
        return false;
    }

    g_pendingOcarinaStart = alink;
    g_pendingOcarinaButton = button;
    svc_log->info(mod_ctx, "Ocarina activation queued");
    return true;
}

void activate_pending_ocarina(daAlink_c* alink) {
    if (alink == nullptr || alink != g_pendingOcarinaStart) {
        return;
    }

    if (alink->checkWolf() || alink->checkEventRun()) {
        g_pendingOcarinaStart = nullptr;
        g_pendingOcarinaButton = 0;
        svc_log->warn(mod_ctx, "Ocarina activation was cancelled by a player event");
        return;
    }

    if (!can_start_ocarina_whistle(alink)) {
        return;
    }

    const u8 button = g_pendingOcarinaButton;
    g_pendingOcarinaStart = nullptr;
    g_pendingOcarinaButton = 0;
    if (!activate_ocarina_whistle(alink, button)) {
        svc_log->warn(mod_ctx, "Ocarina activation was cancelled before player update ended");
    }
}

void activate_pending_ocarina_after_player_execute(
    ModContext*, void* args, void*, void*)
{
    activate_pending_ocarina(mods::arg<daAlink_c*>(args, 0));
}

void activate_pending_ocarina_before_player_input(ModContext*, void*, void*, void*) {
    activate_pending_ocarina(
        static_cast<daAlink_c*>(dComIfGp_getLinkPlayer()));
}

void play_ocarina_note(u8 midiNote, u32 button) {
    stop_ocarina_note();
    if (g_ocarinaMidiTrack.noteOn(
            kOcarinaMidiNoteId, midiNote, kOcarinaNoteVelocity) == 0)
    {
        if (!g_ocarinaAudioErrorLogged) {
            svc_log->warn(mod_ctx, "JAS could not start an Ocarina test note");
            g_ocarinaAudioErrorLogged = true;
        }
        return;
    }

    g_ocarinaAudioErrorLogged = false;
    g_ocarinaNoteFramesRemaining = kOcarinaNoteDurationFrames;
    g_ocarinaNoteButton = button;
    g_ocarinaNoteHeld = true;
    svc_log->info(mod_ctx, "Ocarina oscillator note started");
}

void consume_ocarina_input() {
    constexpr u32 kPauseButton = PAD_BUTTON_START;
    auto& pad = mDoCPd_c::getCpadInfo(PAD_1);
    auto* gamePad = mDoCPd_c::getGamePad(PAD_1);
    pad.mPressedButtonFlags &= kPauseButton;
    pad.mButtonFlags &= kPauseButton;
    pad.mMainStickPosX = 0.0f;
    pad.mMainStickPosY = 0.0f;
    pad.mMainStickValue = 0.0f;
    pad.mMainStickAngle = 0;
    pad.mCStickPosX = 0.0f;
    pad.mCStickPosY = 0.0f;
    pad.mCStickValue = 0.0f;
    pad.mCStickAngle = 0;
    pad.mTriggerLeft = 0.0f;
    pad.mTriggerRight = 0.0f;
    pad.mAnalogA = 0.0f;
    pad.mAnalogB = 0.0f;
    const auto clearGamePadButtons = [](JUTGamePad::CButton& buttons) {
        buttons.mButton &= PAD_BUTTON_START;
        buttons.mTrigger &= PAD_BUTTON_START;
        buttons.mRelease &= PAD_BUTTON_START;
        buttons.mRepeat &= PAD_BUTTON_START;
        buttons.mAnalogA = 0;
        buttons.mAnalogB = 0;
        buttons.mAnalogL = 0;
        buttons.mAnalogR = 0;
        buttons.mAnalogLf = 0.0f;
        buttons.mAnalogRf = 0.0f;
    };
    if (gamePad != nullptr) {
        clearGamePadButtons(gamePad->mButton);
        gamePad->mMainStick.mPosX = 0.0f;
        gamePad->mMainStick.mPosY = 0.0f;
        gamePad->mMainStick.mValue = 0.0f;
        gamePad->mMainStick.mAngle = 0;
        gamePad->mMainStick.mRawX = 0;
        gamePad->mMainStick.mRawY = 0;
        gamePad->mSubStick.mPosX = 0.0f;
        gamePad->mSubStick.mPosY = 0.0f;
        gamePad->mSubStick.mValue = 0.0f;
        gamePad->mSubStick.mAngle = 0;
        gamePad->mSubStick.mRawX = 0;
        gamePad->mSubStick.mRawY = 0;
    }
    auto& nativePad = JUTGamePad::mPadStatus[PAD_1];
    nativePad.button &= static_cast<u16>(PAD_BUTTON_START);
    nativePad.stickX = 0;
    nativePad.stickY = 0;
    nativePad.substickX = 0;
    nativePad.substickY = 0;
    nativePad.triggerLeft = 0;
    nativePad.triggerRight = 0;
    nativePad.analogA = 0;
    nativePad.analogB = 0;
#if TARGET_PC
    nativePad.extButton = 0;
#endif
}

void handle_ocarina_input(ModContext*, void*, void*, void*) {
    if (!g_ocarinaActive || g_elegyMenuStartPending || g_elegyMenuFlowActive) {
        return;
    }

    auto* alink = static_cast<daAlink_c*>(dComIfGp_getLinkPlayer());
    if (alink == nullptr || alink->checkWolf() ||
        (alink->checkEventRun() && !g_ocarinaCameraActive))
    {
        exit_ocarina_mode(alink);
        return;
    }

    alink->setDoStatus(BUTTON_STATUS_BLOW);
    alink->setGrassCancelStatus(BUTTON_STATUS_BACK);
    auto& pad = mDoCPd_c::getCpadInfo(PAD_1);
    auto* gamePad = mDoCPd_c::getGamePad(PAD_1);
    const u32 triggered = pad.mPressedButtonFlags |
        (gamePad != nullptr ? gamePad->mButton.mTrigger & PAD_BUTTON_LEFT : 0);
    if (g_ocarinaNoteButton != 0) {
        g_ocarinaNoteHeld = (pad.mButtonFlags & g_ocarinaNoteButton) != 0;
        if (g_ocarinaNoteHeld) {
            g_ocarinaNoteFramesRemaining = kOcarinaNoteDurationFrames;
        }
    }
    if ((triggered & PAD_BUTTON_B) != 0) {
        pad.mPressedButtonFlags &= ~PAD_BUTTON_B;
        pad.mButtonFlags &= ~PAD_BUTTON_B;
        alink->mItemTrigger &= static_cast<u8>(~daAlink_c::BTN_B);
        alink->mItemButton &= static_cast<u8>(~daAlink_c::BTN_B);
        exit_ocarina_mode(alink);
    } else {
        const u32 noteButtons = triggered & kOcarinaCapturedButtons;
        if (noteButtons != 0 && (noteButtons & (noteButtons - 1)) == 0) {
            for (const auto& note : kOcarinaNoteInputs) {
                if ((noteButtons & note.button) != 0) {
                    record_ocarina_song_note(noteButtons, alink);
                    play_ocarina_note(note.midiNote, note.button);
                    break;
                }
            }
        } else if (noteButtons != 0) {
            reset_ocarina_song_progress();
        }
    }

    consume_ocarina_input();
}

void suppress_ocarina_input_after_stick_data(ModContext*, void*, void*, void*) {
    if (g_ocarinaActive && !g_elegyMenuStartPending && !g_elegyMenuFlowActive) {
        consume_ocarina_input();
    }
}

HookAction update_ocarina_whistle_wait(ModContext*, void* args, void* retval, void*) {
    if (!g_ocarinaActive) {
        return HOOK_CONTINUE;
    }

    auto* alink = mods::arg<daAlink_c*>(args, 0);
    if (alink == nullptr) {
        return HOOK_CONTINUE;
    }

    alink->setDoStatus(BUTTON_STATUS_BLOW);
    alink->setGrassCancelStatus(BUTTON_STATUS_BACK);
    if (!g_ocarinaStartAnimationComplete &&
        alink->checkAnmEnd(&alink->mUpperFrameCtrl[2]))
    {
        alink->setSingleAnimeBaseMorf(daAlink_c::ANM_GRASS_WHISTLE_PLAY, 0.0f);
        alink->resetUpperAnime(daAlink_c::UPPER_2, -1.0f);
        g_ocarinaStartAnimationComplete = true;
    }

    if (retval != nullptr) {
        *static_cast<int*>(retval) = 1;
    }
    return HOOK_SKIP_ORIGINAL;
}

void finish_ocarina_failure_dialogue(ModContext*, void* args, void*, void*) {
    if (!g_ocarinaFailureDialogueActive) {
        return;
    }

    auto* alink = mods::arg<daAlink_c*>(args, 0);
    if (alink == nullptr) {
        g_ocarinaFailureDialogueActive = false;
        return;
    }
    if (alink->mProcID == daAlink_c::PROC_GRASS_WHISTLE_WAIT) {
        return;
    }

    g_ocarinaFailureDialogueActive = false;
    if (alink->mProcID == daAlink_c::PROC_WAIT) {
        alink->setSingleAnimeBase(daAlink_c::ANM_WAIT);
        alink->resetUpperAnime(daAlink_c::UPPER_2, -1.0f);
        alink->resetFacePriAnime();
    }
}

void update_ocarina() {
    update_elegy_statue_menu();

    if (g_ocarinaActive) {
        maintain_ocarina_music_pause();
    }

    if (g_ocarinaActive) {
        auto* alink = static_cast<daAlink_c*>(dComIfGp_getLinkPlayer());
        if (alink == nullptr || alink->checkWolf() ||
            (alink->checkEventRun() && !g_ocarinaCameraActive))
        {
            exit_ocarina_mode(alink);
        } else if (alink->mProcID != daAlink_c::PROC_GRASS_WHISTLE_WAIT) {
            exit_ocarina_mode(alink);
        }
    }

    if (g_ocarinaNoteFramesRemaining > 0 && !g_ocarinaNoteHeld &&
        --g_ocarinaNoteFramesRemaining == 0)
    {
        stop_ocarina_note();
    }

    if (g_pendingOcarinaSong != PendingOcarinaSong::None &&
        OSGetTime() >= g_ocarinaSongDeadline)
    {
        const PendingOcarinaSong song = g_pendingOcarinaSong;
        g_pendingOcarinaSong = PendingOcarinaSong::None;
        g_ocarinaSongDeadline = 0;
        auto* alink = static_cast<daAlink_c*>(dComIfGp_getLinkPlayer());

        if (song == PendingOcarinaSong::Healing) {
            play_song_of_healing();
            exit_ocarina_mode(alink);
        } else if (song == PendingOcarinaSong::ElegyOfEmptiness) {
            stop_ocarina_note();
            begin_elegy_statue_menu(alink);
            update_elegy_statue_menu();
            if (!g_elegyMenuStartPending && !g_elegyMenuFlowActive) {
                exit_ocarina_mode(alink);
            }
        } else {
            exit_ocarina_mode(alink);
            if (song == PendingOcarinaSong::Epona && alink != nullptr) {
                if (alink->procGrassWhistleWaitInit(3, -1, 0, 0, nullptr) == 0) {
                    svc_log->warn(mod_ctx, "Epona's Song could not start the native horse call");
                }
            } else if (song == PendingOcarinaSong::Saria) {
                dComIfGp_setNextStage("F_SP103", 0x14, 1, -1);
                svc_log->info(mod_ctx, "Saria's Song warped Link to Outside Link's House");
            } else if (song == PendingOcarinaSong::Soaring) {
                play_song_of_soaring();
            } else if (song == PendingOcarinaSong::GoronLullaby) {
                play_goron_lullaby();
            } else if (song == PendingOcarinaSong::SonataOfAwakening) {
                play_sonata_of_awakening();
            } else if (song == PendingOcarinaSong::OathToOrder) {
                const bool isInWolfHowlingMap =
                    std::strcmp(dComIfGp_getStartStageName(), "F_SP200") == 0;
                if (isInWolfHowlingMap) {
                    dComIfGp_setNextStage("F_SP103", 0x14, 1, -1);
                    svc_log->info(
                        mod_ctx,
                        "Oath to Order exited the Wolf Howling Map to the front of Link's House");
                } else {
                    dComIfGp_setNextStage("F_SP200", 0, 0, -1);
                    svc_log->info(mod_ctx, "Oath to Order warped Link to the Wolf Howling Map");
                }
            } else if (song == PendingOcarinaSong::Storms) {
                play_song_of_storms();
            } else if (song == PendingOcarinaSong::ZeldasLullaby) {
                dComIfGp_setNextStage("R_SP301", 0, 0, -1);
                svc_log->info(mod_ctx, "Zelda's Lullaby warped Link to R_SP301");
            } else if (song == PendingOcarinaSong::MinuetOfForest) {
                play_minuet_of_forest();
            } else if (song == PendingOcarinaSong::NewWaveBossaNova) {
                dComIfGp_setNextStage("R_SP300", 0, 0, -1);
                svc_log->info(
                    mod_ctx, "New Wave Bossa Nova warped Link to the Light Arrow area in R_SP300");
            }
        }
    }

}

HookAction suppress_ocarina_damage(ModContext*, void* args, void* retval, void*) {
    auto* alink = mods::arg<daAlink_c*>(args, 0);
    if (!g_ocarinaActive || alink == nullptr || retval == nullptr) {
        return HOOK_CONTINUE;
    }

    *static_cast<int*>(retval) = 0;
    return HOOK_SKIP_ORIGINAL;
}

DEFINE_HOOK(&mDoCPd_c::read, CpadRead);
DEFINE_HOOK(&daAlink_c::setStickData, SetStickDataOcarina);
DEFINE_HOOK(&daAlink_c::procGrassWhistleWait, OcarinaGrassWhistleWait);
DEFINE_HOOK(&daAlink_c::checkDamageAction, OcarinaCheckDamageAction);
DEFINE_HOOK(&daCstaF_c::Draw, ElegyStatueDraw);

void cancel_ocarina_after_scene_change(ModContext*, void*, void* retval, void*) {
    if (retval == nullptr || *static_cast<int*>(retval) == 0) {
        return;
    }

    clear_ocarina_storm_weather_snapshot();
    cancel_elegy_statue_menu();
    g_elegyStatueId = fpcM_ERROR_PROCESS_ID_e;
    g_elegyStatueForm = ElegyStatueForm::None;
    auto* alink = static_cast<daAlink_c*>(dComIfGp_getLinkPlayer());
    exit_ocarina_mode(alink);
}
