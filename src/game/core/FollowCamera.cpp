/*
 * FollowCamera
 *
 * Original file: FollowCamera.cpp
 * Area:          core
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of FollowCamera.cpp here, in the order they appear in the library.
 */

// Recovered translation-unit SDK and AI startup callbacks.
#include "../core/Sections.h"
#include "../core/LocalStartupStorage.h"
#include "../core/LocalStartupText.h"
#include "../core/CameraVariants.h"
#include "../characters/PhysicAttributes.h"
#include "../characters/Character.h"
#include "Quaternion.h"

extern "C" float acosf(float);

static inline __attribute__((always_inline))
irr::core::vector3d<float> followCameraOffset(const irr::core::vector3d<float>& facing)
{
    const irr::core::vector3d<float> up(0.0f, 0.0f, 1.0f);
    return irr::core::vector3d<float>(
        -facing.Y * up.Z + facing.Z * up.Y,
        -facing.Z * up.X + facing.X * up.Z,
        -facing.X * up.Y + facing.Y * up.X);
}

#if defined(__APPLE__)
extern "C" float _ZNK3irr4core8vector3dIfE17getDistanceFromSQERKS2_(
    const irr::core::vector3d<float>* self, const irr::core::vector3d<float>& other);
#endif
#if defined(__APPLE__)
// iPad: the out-of-line cross product (0x2f62c), up x facing, with the up
// vector built after getFacing at each call site.
#define FOLLOW_CAMERA_OFFSET(facing) \
    irr::core::crossProductOf(facing, irr::core::vector3d<float>(0.0f, 0.0f, 1.0f))
#else
#define FOLLOW_CAMERA_OFFSET(facing) followCameraOffset(facing)
#endif

void FollowCamera::init(LevelObject* target, int mode)
{
    owner = static_cast<Character*>(target);
    if (owner) {
        setLookAt(owner->GetPosition());
        previousHeight = owner->GetPosition().Z;
        if (physics) {
            physics->SetPhysicInfo(*owner->getPhysicAttributes()->info, 0);
            previousHeight = physics->GetHeight(owner->GetPosition(), 0, false);
        }
        lookAt.Z = previousHeight + 180.0f;

        if (mode == 0)
            setPosition(owner->GetPosition() - owner->GetFront() * 450.0f);
        else if (mode == 1)
            setPosition(owner->GetPosition() - (-owner->GetFront()) * 450.0f);
        position.Z = owner->GetPosition().Z + 150.0f;
        owner->setCameraOffset(FOLLOW_CAMERA_OFFSET(getFacing()));
    }
    flag32 = false;
    physics->SetIsOnGround(0, false);
}

void FollowCamera::goBehind(LevelObject* object)
{
    if (!object)
        return;

    setLookAt(owner->GetPosition());
    lookAt.Z = owner->GetPosition().Z + 180.0f;

    irr::core::vector3d<float> direction = object->GetPosition() - owner->GetPosition();
    direction.normalize();
    setPosition(owner->GetPosition() - direction * 450.0f);
    position.Z = owner->GetPosition().Z + 150.0f;
}

void FollowCamera::debug(irr::video::IVideoDriver*)
{
}

void FollowCamera::updateAngles(int horizontal, int vertical)
{
    updateCameraInputRates(horizontal, vertical, yawRate, pitchRate);
}

FollowCamera::~FollowCamera()
{
    delete physics;
}

FollowCamera::FollowCamera(Character* owner)
    : yawRate(0.0f), pitchRate(0.0f)
{
    physics = new PhysicAttributes(1, 0);
    init(owner, 0);
}

void operator delete(void*) throw();
extern "C" {
static void __tcf_3() __attribute__((used));
}

#include "../ai/AITransitionTables.h"

extern void* __dso_handle;
extern "C" {
int __aeabi_atexit(void*, void (*)(void*), void*);
void* _ZN3irr4core6stringIcNS0_12irrAllocatorIcEEEaSIcEERS4_PKT_(void*, const char*) __attribute__((weak));
}

extern "C" {
static void __tcf_3()
{
    irr::scene::quake3::LocalStringStorage& value = irr::scene::quake3::irrEmptyStringc;
    if (!value.reference && value.array && value.array != WCH_LOCAL_INLINE_BUFFER(value))
        ::operator delete(value.array);
}
}

static void __static_initialization_and_destruction_0(int initialize, int priority) __attribute__((used));
static void __static_initialization_and_destruction_0(int initialize, int priority)
{
    if (initialize == 1) if (priority == 65535) {
        irr::scene::quake3::LocalStringStorage& value = irr::scene::quake3::irrEmptyStringc;
        value.array = 0;
        value.allocated = 0;
        value.used = 0;
        value.reference = false;
        _ZN3irr4core6stringIcNS0_12irrAllocatorIcEEEaSIcEERS4_PKT_(&value, localStartupEmptyText);
        __aeabi_atexit(0, reinterpret_cast<void (*)(void*)>(__tcf_3), &__dso_handle);
        new (irr::ps::vHalf) irr::ps::LocalVector3(0.5f, 0.5f, 0.5f);
        new (gameloft::ai::civ_passive) gameloft::ai::LocalTransitionList(gameloft::ai::civPassive_trans, 75);
        new (gameloft::ai::npc_scripted) gameloft::ai::LocalTransitionList(gameloft::ai::scriptedNpc_trans, 12);
        new (gameloft::ai::civ_agressive) gameloft::ai::LocalTransitionList(gameloft::ai::civAggressive_trans, 57);
        new (gameloft::ai::gang_member) gameloft::ai::LocalTransitionList(gameloft::ai::gangMember_trans, 3);
        new (gameloft::ai::cop) gameloft::ai::LocalTransitionList(gameloft::ai::cop_trans, 78);
        new (gameloft::ai::swat) gameloft::ai::LocalTransitionList(gameloft::ai::swat_trans, 3);
        new (gameloft::ai::civ_vehicle) gameloft::ai::LocalTransitionList(gameloft::ai::civ_vehicle_trans, 36);
        new (gameloft::ai::cop_vehicle) gameloft::ai::LocalTransitionList(gameloft::ai::cop_vehicle_trans, 45);
        new (gameloft::ai::guard) gameloft::ai::LocalTransitionList(gameloft::ai::guard_trans, 42);
        new (gameloft::ai::scripted_vehicle) gameloft::ai::LocalTransitionList(gameloft::ai::scripted_vehicle_trans, 21);
    }
}

extern "C" {
static void _GLOBAL__I__ZN12FollowCameraC2EP9Character() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN12FollowCameraC2EP9Character;
static void _GLOBAL__I__ZN12FollowCameraC2EP9Character()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}

#if defined(__APPLE__)
extern "C" double acos(double);
#endif

void FollowCamera::updatePosition(float elapsed, const irr::core::vector3d<float>& pivot,
    float distance, irr::core::vector3d<float>& yawAxis,
    irr::core::vector3d<float>& pitchAxis, float maximumPitch, float minimumPitch)
{
    const float degreesPerRadian = 57.2957763671875f;
    irr::core::vector3d<float> direction = position - pivot;
    direction.normalize();
#if defined(__APPLE__)
    // iPad 1.0.0 takes the double acos and scales it in double precision.
    const float pitchStep = elapsed * pitchRate;
    const float pitch = pitchStep * degreesPerRadian +
        static_cast<float>(acos(direction.dotProduct(yawAxis)) * degreesPerRadian);
#else
    const float previousPitch = acosf(direction.dotProduct(yawAxis));
    const float pitchStep = elapsed * pitchRate;
    const float pitch = pitchStep * degreesPerRadian + previousPitch * degreesPerRadian;
#endif
    if ((pitch >= minimumPitch || pitchStep > 0.0f) &&
        (pitch <= maximumPitch || pitchStep < 0.0f)) {
        irr::core::quaternion rotation;
        rotation.fromAngleAxis(pitchStep, pitchAxis);
        rotation.normalize();
        pitchRate = 0.0f;
        position = (rotation * direction) * distance + pivot;
    }

    irr::core::quaternion rotation;
    rotation.fromAngleAxis(elapsed * yawRate, yawAxis);
    rotation.normalize();
    yawRate = 0.0f;
    direction = position - pivot;
    direction.normalize();
    position = (rotation * direction) * distance + pivot;
}

#include "../characters/Character.h"
irr::core::vector3d<float> FollowCamera::getFacing() const
{
    irr::core::vector3d<float> facing;
    if (owner) {
        facing = owner->GetPosition() - position;
        const irr::core::vector3d<float> up(0.0f, 0.0f, 1.0f);
        facing = up.crossProduct(facing);
        facing = facing.normalize();
    }
    return facing;
}


#include "../characters/PlayerTest.h"
namespace {
struct FollowCameraOwnerView {
    unsigned char unknown0[156];
    float height;
};
}

static inline __attribute__((always_inline))
float followCameraGroundHeight(const Character* character)
{
#if defined(__APPLE__)
    return character->groundHeight();
#else
    return character->GetPosition().Z -
        reinterpret_cast<const FollowCameraOwnerView*>(character)->height;
#endif
}

void FollowCamera::update(float)
{
    if (!owner)
        return;

    const float maximumDistance = 450.0f;
    const float minimumDistance = 450.0f;
    const float heightDelta = position.Z - previousHeight;
    position.Z = owner->GetPosition().Z;
#if defined(__APPLE__)
    // iPad (0x61d40): a call to the out-of-line getDistanceFromSQ (0x31f60).
    const float distance = _ZNK3irr4core8vector3dIfE17getDistanceFromSQERKS2_(&position, owner->GetPosition());
    const irr::core::vector3d<float> facing = getFacing();
    const irr::core::vector3d<float> right = static_cast<PlayerTest*>(owner)->GetRight();
    const int distanceSquared = static_cast<int>(distance);
#else
    const irr::core::vector3d<float> offset = position - owner->GetPosition();
    const irr::core::vector3d<float> facing = getFacing();
    const irr::core::vector3d<float> right = static_cast<PlayerTest*>(owner)->GetRight();
    const int distanceSquared = static_cast<int>(offset.getLengthSQ());
#endif

    if (distanceSquared > static_cast<int>(maximumDistance * maximumDistance)) {
        if (flag32) {
            owner->setCameraOffset(FOLLOW_CAMERA_OFFSET(getFacing()));
            flag32 = false;
        }
        irr::core::vector3d<float> nextPosition = owner->GetPosition() + owner->getCameraOffset() * maximumDistance;
        nextPosition.Z = followCameraGroundHeight(owner);
        setPosition(nextPosition);
    } else if (distanceSquared < static_cast<int>(minimumDistance * minimumDistance)) {
        if (flag32) {
            owner->setCameraOffset(FOLLOW_CAMERA_OFFSET(getFacing()));
            flag32 = false;
        }
        irr::core::vector3d<float> nextPosition = owner->GetPosition() + owner->getCameraOffset() * minimumDistance;
        nextPosition.Z = followCameraGroundHeight(owner);
        setPosition(nextPosition);
    } else {
        flag32 = true;
    }

    previousHeight = followCameraGroundHeight(owner);
    position.Z = heightDelta + previousHeight;
    setLookAt(owner->GetPosition());
    lookAt.Z = followCameraGroundHeight(owner) + 180.0f;
}
