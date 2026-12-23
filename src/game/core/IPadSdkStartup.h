/*
 * iPad: the static initialisation every translation unit that includes the
 * game's common header runs (retail __StaticInit block, 0x2bd0-0x1ca68): the
 * engine's empty string, the half vector and the ten AI transition lists.
 *
 * Android's units spell the parts they need by hand; on the iPad every unit
 * has all of them, in this order.
 */
#ifndef WCH_CORE_IPAD_SDK_STARTUP_H
#define WCH_CORE_IPAD_SDK_STARTUP_H

#if defined(__APPLE__)
#include "LocalStartupStorage.h"
#include "LocalStartupText.h"
#include "../ai/AITransitionTables.h"

// The body of __static_initialization_and_destruction_0; extra statements of
// one unit follow in the variable argument.
#define WCH_IPAD_SDK_STARTUP(destroyString, ...) \
    if (initialize == 1) if (priority == 65535) { \
        irr::scene::quake3::LocalStringStorage& value = irr::scene::quake3::irrEmptyStringc; \
        value.array = 0; \
        value.allocated = 0; \
        value.used = 0; \
        value.reference = false; \
        _ZN3irr4core6stringIcNS0_12irrAllocatorIcEEEaSIcEERS4_PKT_(&value, localStartupEmptyText); \
        __cxa_atexit(reinterpret_cast<void (*)(void*)>(destroyString), 0, &__dso_handle); \
        new (irr::ps::vHalf) irr::ps::LocalVector3(0.5f, 0.5f, 0.5f); \
        new (gameloft::ai::civ_passive) gameloft::ai::LocalTransitionList(gameloft::ai::civPassive_trans, 75); \
        new (gameloft::ai::npc_scripted) gameloft::ai::LocalTransitionList(gameloft::ai::scriptedNpc_trans, 12); \
        new (gameloft::ai::civ_agressive) gameloft::ai::LocalTransitionList(gameloft::ai::civAggressive_trans, 57); \
        new (gameloft::ai::gang_member) gameloft::ai::LocalTransitionList(gameloft::ai::gangMember_trans, 3); \
        new (gameloft::ai::cop) gameloft::ai::LocalTransitionList(gameloft::ai::cop_trans, 78); \
        new (gameloft::ai::swat) gameloft::ai::LocalTransitionList(gameloft::ai::swat_trans, 3); \
        new (gameloft::ai::civ_vehicle) gameloft::ai::LocalTransitionList(gameloft::ai::civ_vehicle_trans, 36); \
        new (gameloft::ai::cop_vehicle) gameloft::ai::LocalTransitionList(gameloft::ai::cop_vehicle_trans, 45); \
        new (gameloft::ai::guard) gameloft::ai::LocalTransitionList(gameloft::ai::guard_trans, 42); \
        new (gameloft::ai::scripted_vehicle) gameloft::ai::LocalTransitionList(gameloft::ai::scripted_vehicle_trans, 21); \
        __VA_ARGS__ \
    }
#endif

#endif
