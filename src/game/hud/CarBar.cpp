/*
 * CarBar
 *
 * Original file: CarBar.cpp
 * Area:          hud
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of CarBar.cpp here, in the order they appear in the library.
 */

#include "../core/Sections.h"
#include "Gauge.h"
#include "../characters/PlayerTest.h"
#include "../vehicles/Vehicle.h"

#include "CarBar.h"

void CarBar::update(double)
{
    PlayerTest* player = PlayerTest::GetPlayer();
#if defined(__APPLE__)
    if (player && static_cast<SavePositionInterface&>(*player).isInVehicle()) {
#else
    if (player && (player->flags240 & 1024) && static_cast<SavePositionInterface*>(player)->getVehicle()) {
#endif
        const int width = fillWidth;
        const int health = static_cast<SavePrimaryInterface*>(player)->getVehicle()->getHealth();
        const int maximum = static_cast<SavePrimaryInterface*>(player)->getVehicle()->getMaxHealth();
        fillLeft = width - width * health / maximum;
    }
}

CarBar::~CarBar() {}

CarBar::CarBar(ASprite* image, int firstFrame, int fill, int overlay)
    : Gauge(image, firstFrame, fill, overlay)
{
}

void CarBar::draw2d() const
{
    PlayerTest* player = PlayerTest::GetPlayer();
    // The retail short-circuit reaches the vehicle test when player is null.
#if defined(__APPLE__)
    if ((flags & 1) && (player || static_cast<SavePositionInterface&>(*player).isInVehicle()))
#else
    if ((flags & 1) && (player || ((player->flags240 & 1024) &&
                                 static_cast<SavePositionInterface&>(*player).getVehicle())))
#endif
        Gauge::draw2d();
}

// Recovered translation-unit SDK and AI startup callbacks.
#include "../core/LocalStartupStorage.h"
#include "../core/LocalStartupText.h"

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
static void _GLOBAL__I__ZN6CarBarC2EP7ASpriteiii() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN6CarBarC2EP7ASpriteiii;
static void _GLOBAL__I__ZN6CarBarC2EP7ASpriteiii()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}
