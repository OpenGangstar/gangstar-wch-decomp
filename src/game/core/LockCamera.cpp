/*
 * LockCamera
 *
 * Original file: LockCamera.cpp
 * Area:          core
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of LockCamera.cpp here, in the order they appear in the library.
 */

// Recovered translation-unit SDK and AI startup callbacks.
#include "../core/Sections.h"
#include "../core/LocalStartupStorage.h"
#include "../core/LocalStartupText.h"
#include "CameraVariants.h"
#include "../characters/PlayerTest.h"

void LockCamera::debug(irr::video::IVideoDriver*)
{
}

LockCamera::~LockCamera()
{
}

void LockCamera::init(LevelObject* object, int)
{
    owner = object;
    if (!owner)
        return;
    LevelObject* target = static_cast<PlayerTest*>(object)->_GetTarget();
    if (!target)
        return;
    irr::core::vector3d<float> direction = target->GetPosition() - static_cast<PlayerTest*>(owner)->GetPosition();
    direction.normalize();
    irr::core::vector3d<float> pos = owner->GetPosition() - direction * 300.0f;
    pos += static_cast<PlayerTest*>(owner)->GetRight() * 80.0f;
    pos.Z = owner->GetPosition().Z + 150.0f;
    setPosition(pos);
    setLookAt(target->GetPosition());
    lookAt.Z = target->GetPosition().Z + 120.0f;
}

LockCamera::LockCamera(LevelObject* object)
{
    init(object, 0);
}

void LockCamera::update(float)
{
    if (!owner)
        return;
    LevelObject* target = static_cast<PlayerTest*>(owner)->_GetTarget();
    if (!target)
        return;

    irr::core::vector3d<float> direction = target->GetPosition() - owner->GetPosition();
    direction.normalize();
    irr::core::vector3d<float> pos = owner->GetPosition() - direction * 300.0f;
    pos += static_cast<PlayerTest*>(owner)->GetRight() * 80.0f;
    pos.Z = owner->GetPosition().Z + 150.0f;
    setPosition(pos);
    setLookAt(target->GetPosition());
    lookAt.Z = target->GetPosition().Z + 120.0f;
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
static void _GLOBAL__I__ZN10LockCameraC2EP11LevelObject() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN10LockCameraC2EP11LevelObject;
static void _GLOBAL__I__ZN10LockCameraC2EP11LevelObject()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}
