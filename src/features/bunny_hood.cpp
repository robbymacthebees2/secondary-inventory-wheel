constexpr char kBunnyHoodModelResource[] = "bunny_hood.bmd";
constexpr f32 kBunnyHoodSpeedMultiplier = 2.0f;
constexpr f32 kBunnyHoodModelScale = 0.6f;
constexpr f32 kBunnyHoodHeadOffsetY = -30.0f;
constexpr s16 kBunnyHoodModelLocalRollZ = 0x8000;
constexpr s16 kBunnyHoodModelRotationY = -0x4000;
constexpr u32 kBunnyHoodModelHeapOverhead = 0x40000;
constexpr u16 kBunnyHoodLeftEarJoint = 1;
constexpr u16 kBunnyHoodRightEarJoint = 2;
constexpr f32 kBunnyHoodEarMaxFrameMovement = 40.0f;
constexpr f32 kBunnyHoodEarSpringStiffness = 0.18f;
constexpr f32 kBunnyHoodEarSpringDamping = 0.72f;
constexpr f32 kBunnyHoodEarPhysicsStrength = 5.0f;
constexpr f32 kBunnyHoodEarGaitAmplitude = 0.12f;
constexpr f32 kBunnyHoodEarGaitDistanceScale = 0.06f;
constexpr f32 kBunnyHoodEarInwardSplayCorrection = 0.15f;
constexpr f32 kBunnyHoodRadiansToAngle = 32768.0f / 3.14159265358979323846f;
constexpr f32 kBunnyHoodTwoPi = 6.28318530717958647692f;

struct BunnyHoodSpeedAdjustment {
    daAlink_c* player = nullptr;
    f32 maxSpeed = 0.0f;
};

struct BunnyHoodAnimationRateAdjustment {
    daAlink_c* player = nullptr;
    std::array<f32, 3> underRates{};
    std::array<bool, 3> underAdjusted{};
};

struct BunnyHoodFramePassRateAdjustment {
    J3DFrameCtrl* frameCtrl = nullptr;
    f32 rate = 0.0f;
};

struct BunnyHoodEarSpring {
    f32 pitch = 0.0f;
    f32 pitchVelocity = 0.0f;
    f32 roll = 0.0f;
    f32 rollVelocity = 0.0f;
};

struct BunnyHoodEarPhysics {
    daAlink_c* player = nullptr;
    cXyz previousPosition{};
    f32 previousForwardVelocity = 0.0f;
    f32 previousLateralVelocity = 0.0f;
    f32 gaitPhase = 0.0f;
    std::array<BunnyHoodEarSpring, 2> ears{};
    bool hasPreviousPosition = false;
};

struct BunnyHoodEarBaseRotation {
    s16 pitch = 0;
    s16 roll = 0;
};

std::array<BunnyHoodSpeedAdjustment, 4> g_bunnyHoodSpeedAdjustments{};
size_t g_bunnyHoodSpeedAdjustmentDepth = 0;
BunnyHoodAnimationRateAdjustment g_bunnyHoodAnimationRateAdjustment{};
BunnyHoodFramePassRateAdjustment g_bunnyHoodFramePassRateAdjustment{};
BunnyHoodEarPhysics g_bunnyHoodEarPhysics{};
std::array<BunnyHoodEarBaseRotation, 2> g_bunnyHoodEarBaseRotations{};
bool g_bunnyHoodAnimationRatesAdjusted = false;
bool g_bunnyHoodActive = false;
bool g_bunnyHoodLoadFailed = false;
JKRExpHeap* g_bunnyHoodHeap = nullptr;
J3DModel* g_bunnyHoodModel = nullptr;

bool bunny_hood_active_for_player(const daAlink_c* player) {
    return player != nullptr && player == daAlink_getAlinkActorClass() &&
           g_bunnyHoodActive && !player->checkWolf();
}

bool bunny_hood_locomotion_animation_active(
    const daAlink_c* player, size_t index)
{
    if (player == nullptr || index >= 2) {
        return false;
    }

    const auto isLocomotionAnimation = [](const daAlink_c* link, size_t slot) {
        const auto matches = [link, slot](daAlink_c::daAlink_ANM animation) {
            return slot == 0 ? link->checkUnderMove0BckNoArc(animation) :
                               link->checkUnderMove1BckNoArc(animation);
        };
        return
            matches(daAlink_c::ANM_WALK) ||
            matches(daAlink_c::ANM_RUN) ||
            matches(daAlink_c::ANM_RUN_B) ||
            matches(daAlink_c::ANM_WALK_HEAVY) ||
            matches(daAlink_c::ANM_WALK_SLOPE) ||
            matches(daAlink_c::ANM_ATN_BACK_WALK) ||
            matches(daAlink_c::ANM_ATN_BACK_RUN) ||
            matches(daAlink_c::ANM_ATN_LOCK_BACK_WALK) ||
            matches(daAlink_c::ANM_ATN_LOCK_BACK_RUN) ||
            matches(daAlink_c::ANM_ATN_WALK_LEFT) ||
            matches(daAlink_c::ANM_ATN_LOCK_WALK_LEFT) ||
            matches(daAlink_c::ANM_ATN_WALK_RIGHT) ||
            matches(daAlink_c::ANM_ATN_LOCK_WALK_RIGHT) ||
            matches(daAlink_c::ANM_ATN_RUN_LEFT) ||
            matches(daAlink_c::ANM_ATN_LOCK_RUN_LEFT) ||
            matches(daAlink_c::ANM_ATN_RUN_RIGHT) ||
            matches(daAlink_c::ANM_ATN_LOCK_RUN_RIGHT) ||
            matches(daAlink_c::ANM_IRONBALL_WALK);
    };

    return bunny_hood_active_for_player(player) &&
           isLocomotionAnimation(player, index);
}

bool bunny_hood_uses_vanilla_action_timing(const daAlink_c* player) {
    if (player == nullptr) {
        return false;
    }

    const u16 process = player->mProcID;
    return
        (process >= daAlink_c::PROC_FRONT_ROLL &&
         process <= daAlink_c::PROC_BACK_JUMP_LAND) ||
        process == daAlink_c::PROC_ROLL_JUMP ||
        process == daAlink_c::PROC_STEP_MOVE ||
        (process >= daAlink_c::PROC_HANG_START &&
         process <= daAlink_c::PROC_HANG_LEVER_DOWN) ||
        (process >= daAlink_c::PROC_LADDER_UP_START &&
         process <= daAlink_c::PROC_LADDER_MOVE) ||
        (process >= daAlink_c::PROC_GRAB_READY &&
         process <= daAlink_c::PROC_GRAB_STAND) ||
        process == daAlink_c::PROC_INSECT_CATCH ||
        (process >= daAlink_c::PROC_PICK_UP &&
         process <= daAlink_c::PROC_PICK_PUT) ||
        (process >= daAlink_c::PROC_CLIMB_UP_START &&
         process <= daAlink_c::PROC_ROOF_SWITCH_HANG) ||
        process == daAlink_c::PROC_LOOK_UP_TO_GET_ITEM ||
        process == daAlink_c::PROC_OPEN_TREASURE ||
        process == daAlink_c::PROC_GET_ITEM;
}

void set_bunny_hood_ear_rotations() {
    if (g_bunnyHoodModel == nullptr) {
        return;
    }

    auto* modelData = g_bunnyHoodModel->getModelData();
    if (modelData == nullptr) {
        return;
    }

    const std::array<u16, 2> jointIndices{
        kBunnyHoodLeftEarJoint, kBunnyHoodRightEarJoint};
    for (size_t i = 0; i < jointIndices.size(); ++i) {
        J3DJoint* joint = modelData->getJointNodePointer(jointIndices[i]);
        if (joint == nullptr) {
            continue;
        }

        auto& rotation = joint->getTransformInfo().mRotation;
        const f32 inwardSign = i == 0 ? -1.0f : 1.0f;
        rotation.x = static_cast<s16>(
            g_bunnyHoodEarBaseRotations[i].pitch +
            g_bunnyHoodEarPhysics.ears[i].pitch * kBunnyHoodRadiansToAngle);
        rotation.z = static_cast<s16>(
            g_bunnyHoodEarBaseRotations[i].roll +
            inwardSign * kBunnyHoodEarInwardSplayCorrection *
                kBunnyHoodRadiansToAngle +
            g_bunnyHoodEarPhysics.ears[i].roll * kBunnyHoodRadiansToAngle);
    }
}

void reset_bunny_hood_ear_physics() {
    g_bunnyHoodEarPhysics = {};
    set_bunny_hood_ear_rotations();
}

void advance_bunny_hood_ear_spring(
    BunnyHoodEarSpring& spring, f32 targetPitch, f32 targetRoll)
{
    spring.pitchVelocity +=
        (targetPitch - spring.pitch) * kBunnyHoodEarSpringStiffness;
    spring.pitchVelocity *= kBunnyHoodEarSpringDamping;
    spring.pitch += spring.pitchVelocity;

    spring.rollVelocity +=
        (targetRoll - spring.roll) * kBunnyHoodEarSpringStiffness;
    spring.rollVelocity *= kBunnyHoodEarSpringDamping;
    spring.roll += spring.rollVelocity;
}

void update_bunny_hood_ear_physics(daAlink_c* player) {
    if (!bunny_hood_active_for_player(player) || g_bunnyHoodModel == nullptr) {
        reset_bunny_hood_ear_physics();
        return;
    }

    auto* modelData = g_bunnyHoodModel->getModelData();
    if (modelData == nullptr ||
        modelData->getJointNum() <= kBunnyHoodRightEarJoint)
    {
        reset_bunny_hood_ear_physics();
        return;
    }

    if (g_bunnyHoodEarPhysics.player != player ||
        !g_bunnyHoodEarPhysics.hasPreviousPosition)
    {
        g_bunnyHoodEarPhysics = {};
        g_bunnyHoodEarPhysics.player = player;
        g_bunnyHoodEarPhysics.previousPosition = player->current.pos;
        g_bunnyHoodEarPhysics.hasPreviousPosition = true;
        set_bunny_hood_ear_rotations();
        return;
    }

    const f32 deltaX =
        player->current.pos.x - g_bunnyHoodEarPhysics.previousPosition.x;
    const f32 deltaZ =
        player->current.pos.z - g_bunnyHoodEarPhysics.previousPosition.z;
    g_bunnyHoodEarPhysics.previousPosition = player->current.pos;

    const f32 movementDistance = std::sqrt(deltaX * deltaX + deltaZ * deltaZ);
    const bool positionDeltaValid = std::abs(deltaX) + std::abs(deltaZ) <=
        kBunnyHoodEarMaxFrameMovement;
    const f32 positionTravel = positionDeltaValid ? movementDistance : 0.0f;
    const f32 speedX = player->speed.x;
    const f32 speedZ = player->speed.z;
    const f32 speedDistance = std::sqrt(speedX * speedX + speedZ * speedZ);
    const f32 gaitDistance =
        std::max({positionTravel, speedDistance, std::abs(player->speedF)});

    const f32 sinYaw = cM_ssin(player->shape_angle.y);
    const f32 cosYaw = cM_scos(player->shape_angle.y);
    const bool hasPositionMotion = positionTravel > 0.05f;
    const f32 forwardVelocity = hasPositionMotion ?
        deltaX * sinYaw + deltaZ * cosYaw :
        speedDistance > 0.05f ?
            speedX * sinYaw + speedZ * cosYaw :
            player->speedF;
    const f32 lateralVelocity = hasPositionMotion ?
        deltaX * cosYaw - deltaZ * sinYaw :
        speedX * cosYaw - speedZ * sinYaw;
    const f32 forwardAcceleration =
        forwardVelocity - g_bunnyHoodEarPhysics.previousForwardVelocity;
    const f32 lateralAcceleration =
        lateralVelocity - g_bunnyHoodEarPhysics.previousLateralVelocity;
    if (gaitDistance > 0.05f) {
        g_bunnyHoodEarPhysics.gaitPhase = std::fmod(
            g_bunnyHoodEarPhysics.gaitPhase +
                gaitDistance * kBunnyHoodEarGaitDistanceScale,
            kBunnyHoodTwoPi);
    }
    g_bunnyHoodEarPhysics.previousForwardVelocity = forwardVelocity;
    g_bunnyHoodEarPhysics.previousLateralVelocity = lateralVelocity;

    const f32 targetPitch = std::clamp(
        (-forwardVelocity * 0.012f - forwardAcceleration * 0.004f +
         std::sin(g_bunnyHoodEarPhysics.gaitPhase) *
             kBunnyHoodEarGaitAmplitude) *
            kBunnyHoodEarPhysicsStrength,
        -0.9f,
        0.9f);
    const f32 targetRoll = std::clamp(
        (lateralVelocity * 0.01f + lateralAcceleration * 0.003f +
         std::sin(g_bunnyHoodEarPhysics.gaitPhase) *
             kBunnyHoodEarGaitAmplitude) *
            kBunnyHoodEarPhysicsStrength,
        -0.9f,
        0.9f);
    advance_bunny_hood_ear_spring(
        g_bunnyHoodEarPhysics.ears[0], targetPitch, targetRoll);
    advance_bunny_hood_ear_spring(
        g_bunnyHoodEarPhysics.ears[1], targetPitch, targetRoll);
    set_bunny_hood_ear_rotations();
}

void update_bunny_hood_resource() {
    if (!g_bunnyHoodActive || g_bunnyHoodModel != nullptr ||
        g_bunnyHoodLoadFailed)
    {
        return;
    }

    ResourceBuffer modelResource = RESOURCE_BUFFER_INIT;
    const ModResult result =
        svc_resource->load(mod_ctx, kBunnyHoodModelResource, &modelResource);
    if (result != MOD_OK || modelResource.data == nullptr ||
        modelResource.size < 8 ||
        std::memcmp(modelResource.data, "J3D2bmd3", 8) != 0 ||
        modelResource.size >
            std::numeric_limits<u32>::max() - kBunnyHoodModelHeapOverhead)
    {
        svc_resource->free(mod_ctx, &modelResource);
        svc_log->error(mod_ctx, "Failed to load the custom Bunny Hood model resource");
        g_bunnyHoodLoadFailed = true;
        return;
    }

    g_bunnyHoodHeap = JKRExpHeap::create(
        static_cast<u32>(modelResource.size) + kBunnyHoodModelHeapOverhead,
        mDoExt_getGameHeap(), true);
    if (g_bunnyHoodHeap == nullptr) {
        svc_resource->free(mod_ctx, &modelResource);
        svc_log->error(mod_ctx, "Failed to create the Bunny Hood model heap");
        g_bunnyHoodLoadFailed = true;
        return;
    }

    void* modelBuffer = g_bunnyHoodHeap->alloc(
        static_cast<u32>(modelResource.size), 0x20);
    if (modelBuffer == nullptr) {
        svc_resource->free(mod_ctx, &modelResource);
        mDoExt_destroyExpHeap(g_bunnyHoodHeap);
        g_bunnyHoodHeap = nullptr;
        svc_log->error(mod_ctx, "Failed to allocate the Bunny Hood model buffer");
        g_bunnyHoodLoadFailed = true;
        return;
    }
    std::memcpy(modelBuffer, modelResource.data, modelResource.size);
    svc_resource->free(mod_ctx, &modelResource);

    JKRHeap* previousHeap = mDoExt_setCurrentHeap(g_bunnyHoodHeap);
    J3DModelData* modelData =
        J3DModelLoaderDataBase::load(modelBuffer, 0x59020010);
    bool modelReady =
        modelData != nullptr && modelData->getMaterialNum() > 0 &&
        modelData->getShapeNum() > 0 &&
        modelData->getJointNum() > kBunnyHoodRightEarJoint &&
        modelData->getJointNodePointer(kBunnyHoodLeftEarJoint) != nullptr &&
        modelData->getJointNodePointer(kBunnyHoodRightEarJoint) != nullptr;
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
        g_bunnyHoodModel =
            mDoExt_J3DModel__create(modelData, 0x80000, 0x11000084);
    }
    mDoExt_setCurrentHeap(previousHeap);
    if (g_bunnyHoodModel == nullptr) {
        mDoExt_destroyExpHeap(g_bunnyHoodHeap);
        g_bunnyHoodHeap = nullptr;
        svc_log->error(mod_ctx, "Failed to create the custom Bunny Hood model");
        g_bunnyHoodLoadFailed = true;
        return;
    }
    g_bunnyHoodEarBaseRotations[0] = {
        modelData->getJointNodePointer(kBunnyHoodLeftEarJoint)
            ->getTransformInfo().mRotation.x,
        modelData->getJointNodePointer(kBunnyHoodLeftEarJoint)
            ->getTransformInfo().mRotation.z};
    g_bunnyHoodEarBaseRotations[1] = {
        modelData->getJointNodePointer(kBunnyHoodRightEarJoint)
            ->getTransformInfo().mRotation.x,
        modelData->getJointNodePointer(kBunnyHoodRightEarJoint)
            ->getTransformInfo().mRotation.z};
    svc_log->info(mod_ctx, "Custom Bunny Hood model loaded");
}

void draw_bunny_hood_on_player(ModContext*, void* args, void*, void*) {
    auto* player = mods::arg<daAlink_c*>(args, 0);
    if (!bunny_hood_active_for_player(player) || g_bunnyHoodModel == nullptr) {
        return;
    }

    set_bunny_hood_ear_rotations();
    mDoMtx_stack_c::copy(player->getHeadMtx());
    mDoMtx_stack_c::transM(0.0f, kBunnyHoodHeadOffsetY, 0.0f);
    mDoMtx_stack_c::ZrotM(kBunnyHoodModelLocalRollZ);
    mDoMtx_stack_c::YrotM(kBunnyHoodModelRotationY);
    mDoMtx_stack_c::scaleM(
        kBunnyHoodModelScale, kBunnyHoodModelScale, kBunnyHoodModelScale);
    g_bunnyHoodModel->setBaseTRMtx(mDoMtx_stack_c::get());

    g_env_light.setLightTevColorType_MAJI(
        g_bunnyHoodModel, &player->tevStr);
    mDoExt_modelUpdateDL(g_bunnyHoodModel);
}

void update_bunny_hood_ear_physics_after_player_execute(
    ModContext*, void* args, void*, void*)
{
    update_bunny_hood_ear_physics(mods::arg<daAlink_c*>(args, 0));
}

HookAction scale_bunny_hood_animation_rates(
    ModContext*, void* args, void*, void*)
{
    auto* player = mods::arg<daAlink_c*>(args, 0);
    if (!bunny_hood_active_for_player(player) ||
        bunny_hood_uses_vanilla_action_timing(player) ||
        g_bunnyHoodAnimationRatesAdjusted)
    {
        return HOOK_CONTINUE;
    }

    g_bunnyHoodAnimationRateAdjustment.player = player;
    auto& adjustment = g_bunnyHoodAnimationRateAdjustment;
    for (size_t i = 0; i < adjustment.underRates.size(); ++i) {
        if (!bunny_hood_locomotion_animation_active(player, i)) {
            continue;
        }
        auto& frameCtrl = player->mUnderFrameCtrl[i];
        adjustment.underRates[i] = frameCtrl.getRate();
        adjustment.underAdjusted[i] = true;
        frameCtrl.setRate(adjustment.underRates[i] * kBunnyHoodSpeedMultiplier);
    }
    if (std::none_of(
            adjustment.underAdjusted.begin(),
            adjustment.underAdjusted.end(),
            [](bool adjusted) { return adjusted; }))
    {
        g_bunnyHoodAnimationRateAdjustment = {};
        return HOOK_CONTINUE;
    }
    g_bunnyHoodAnimationRatesAdjusted = true;
    return HOOK_CONTINUE;
}

void restore_bunny_hood_animation_rates(
    ModContext*, void* args, void*, void*)
{
    if (!g_bunnyHoodAnimationRatesAdjusted) {
        return;
    }

    auto* player = mods::arg<daAlink_c*>(args, 0);
    if (player != g_bunnyHoodAnimationRateAdjustment.player) {
        svc_log->error(mod_ctx, "Bunny Hood animation-rate hook state is inconsistent");
    }
    player = g_bunnyHoodAnimationRateAdjustment.player;
    if (player != nullptr) {
        for (size_t i = 0; i < g_bunnyHoodAnimationRateAdjustment.underRates.size(); ++i) {
            if (g_bunnyHoodAnimationRateAdjustment.underAdjusted[i]) {
                player->mUnderFrameCtrl[i].setRate(
                    g_bunnyHoodAnimationRateAdjustment.underRates[i]);
            }
        }
    }
    g_bunnyHoodAnimationRateAdjustment = {};
    g_bunnyHoodAnimationRatesAdjusted = false;
}

HookAction scale_bunny_hood_frame_pass_rate(
    ModContext*, void* args, void*, void*)
{
    auto* player = daAlink_getAlinkActorClass();
    auto* frameCtrl = mods::arg<J3DFrameCtrl*>(args, 0);
    if (!bunny_hood_active_for_player(player) ||
        bunny_hood_uses_vanilla_action_timing(player) ||
        g_bunnyHoodAnimationRatesAdjusted ||
        g_bunnyHoodFramePassRateAdjustment.frameCtrl != nullptr ||
        frameCtrl == nullptr)
    {
        return HOOK_CONTINUE;
    }

    for (size_t i = 0; i < 3; ++i) {
        if (frameCtrl == &player->mUnderFrameCtrl[i] &&
            bunny_hood_locomotion_animation_active(player, i))
        {
            auto& adjustment = g_bunnyHoodFramePassRateAdjustment;
            adjustment.frameCtrl = frameCtrl;
            adjustment.rate = frameCtrl->getRate();
            frameCtrl->setRate(adjustment.rate * kBunnyHoodSpeedMultiplier);
            return HOOK_CONTINUE;
        }
    }
    return HOOK_CONTINUE;
}

void restore_bunny_hood_frame_pass_rate(
    ModContext*, void* args, void*, void*)
{
    auto& adjustment = g_bunnyHoodFramePassRateAdjustment;
    if (adjustment.frameCtrl == nullptr) {
        return;
    }

    auto* frameCtrl = mods::arg<J3DFrameCtrl*>(args, 0);
    if (frameCtrl != adjustment.frameCtrl) {
        svc_log->error(mod_ctx, "Bunny Hood frame-pass hook state is inconsistent");
    }
    adjustment.frameCtrl->setRate(adjustment.rate);
    adjustment = {};
}

HookAction scale_bunny_hood_movement_speed(
    ModContext*, void* args, void*, void*)
{
    auto* player = mods::arg<daAlink_c*>(args, 0);
    if (!bunny_hood_active_for_player(player) ||
        bunny_hood_uses_vanilla_action_timing(player))
    {
        return HOOK_CONTINUE;
    }
    if (g_bunnyHoodSpeedAdjustmentDepth >=
        g_bunnyHoodSpeedAdjustments.size())
    {
        svc_log->error(mod_ctx, "Bunny Hood movement-speed hook stack is full");
        return HOOK_CONTINUE;
    }

    auto& adjustment =
        g_bunnyHoodSpeedAdjustments[g_bunnyHoodSpeedAdjustmentDepth++];
    adjustment.player = player;
    adjustment.maxSpeed = player->mMaxSpeed;
    player->mMaxSpeed *= kBunnyHoodSpeedMultiplier;
    mods::arg_ref<f32>(args, 1) *= kBunnyHoodSpeedMultiplier;
    mods::arg_ref<f32>(args, 2) *= kBunnyHoodSpeedMultiplier;
    return HOOK_CONTINUE;
}

void restore_bunny_hood_movement_speed(
    ModContext*, void* args, void*, void*)
{
    if (g_bunnyHoodSpeedAdjustmentDepth == 0) {
        return;
    }

    auto* player = mods::arg<daAlink_c*>(args, 0);
    auto& adjustment =
        g_bunnyHoodSpeedAdjustments[g_bunnyHoodSpeedAdjustmentDepth - 1];
    if (adjustment.player != player) {
        svc_log->error(mod_ctx, "Bunny Hood movement-speed hook stack is inconsistent");
    }

    if (adjustment.player != nullptr) {
        adjustment.player->mMaxSpeed = adjustment.maxSpeed;
    }
    adjustment = {};
    --g_bunnyHoodSpeedAdjustmentDepth;
}

void shutdown_bunny_hood() {
    g_bunnyHoodActive = false;
    reset_bunny_hood_ear_physics();
    if (g_bunnyHoodAnimationRatesAdjusted) {
        auto* player = g_bunnyHoodAnimationRateAdjustment.player;
        if (player != nullptr) {
            for (size_t i = 0; i < g_bunnyHoodAnimationRateAdjustment.underRates.size(); ++i) {
                if (g_bunnyHoodAnimationRateAdjustment.underAdjusted[i]) {
                    player->mUnderFrameCtrl[i].setRate(
                        g_bunnyHoodAnimationRateAdjustment.underRates[i]);
                }
            }
        }
        g_bunnyHoodAnimationRateAdjustment = {};
        g_bunnyHoodAnimationRatesAdjusted = false;
    }
    while (g_bunnyHoodSpeedAdjustmentDepth > 0) {
        auto& adjustment =
            g_bunnyHoodSpeedAdjustments[--g_bunnyHoodSpeedAdjustmentDepth];
        if (adjustment.player != nullptr) {
            adjustment.player->mMaxSpeed = adjustment.maxSpeed;
        }
        adjustment = {};
    }
    g_bunnyHoodModel = nullptr;
    if (g_bunnyHoodHeap != nullptr) {
        mDoExt_destroyExpHeap(g_bunnyHoodHeap);
        g_bunnyHoodHeap = nullptr;
    }
    g_bunnyHoodLoadFailed = false;
}

DEFINE_HOOK(&daAlink_c::allAnimePlay, BunnyHoodAllAnimePlay);
DEFINE_HOOK(&J3DFrameCtrl::checkPass, BunnyHoodFrameCtrlCheckPass);
DEFINE_HOOK(&daAlink_c::setNormalSpeedF, BunnyHoodSetNormalSpeedF);
