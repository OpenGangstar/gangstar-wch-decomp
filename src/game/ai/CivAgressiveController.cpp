/*
 * CivAgressiveController
 *
 * Original file: CivAgressiveController.cpp
 * Area:          ai
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of CivAgressiveController.cpp here, in the order they appear in the library.
 */

// Recovered translation-unit SDK and AI startup callbacks.
#include "../core/Sections.h"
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

#include "../core/IPadSdkStartup.h"
static void __static_initialization_and_destruction_0(int initialize, int priority) __attribute__((used));
static void __static_initialization_and_destruction_0(int initialize, int priority)
{
#if defined(__APPLE__)
    WCH_IPAD_SDK_STARTUP(__tcf_3)
#else
    if (initialize == 1) if (priority == 65535) {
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
        irr::scene::quake3::LocalStringStorage& value = irr::scene::quake3::irrEmptyStringc;
        value.array = 0;
        value.allocated = 0;
        value.used = 0;
        value.reference = false;
        _ZN3irr4core6stringIcNS0_12irrAllocatorIcEEEaSIcEERS4_PKT_(&value, localStartupEmptyText);
        __aeabi_atexit(0, reinterpret_cast<void (*)(void*)>(__tcf_3), &__dso_handle);
        new (irr::ps::vHalf) irr::ps::LocalVector3(0.5f, 0.5f, 0.5f);
    }
#endif
}

extern "C" {
static void _GLOBAL__I__ZN22CivAgressiveControllerC2EP3NPCN8gameloft2ai7StateIDE() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN22CivAgressiveControllerC2EP3NPCN8gameloft2ai7StateIDE;
static void _GLOBAL__I__ZN22CivAgressiveControllerC2EP3NPCN8gameloft2ai7StateIDE()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}

#include "NPCController.h"
#include "../app/Application.h"
#include "../core/EventManager.h"
#include "CivAgressiveController.h"
CivAgressiveController::~CivAgressiveController()
{
    Application::GetInstance()->GetEventManager()->detach(16, this);
    Application::GetInstance()->GetEventManager()->detach(22, this);
}

#include "NPC.h"
CivAgressiveController::CivAgressiveController(NPC* value, gameloft::ai::StateID initial)
    : NPCController(initial, value, reinterpret_cast<const gameloft::ai::Transition&>(gameloft::ai::civ_agressive))
{
    if (initial == static_cast<gameloft::ai::StateID>(1))
        npc->goToNextPoint(false);
    Application::GetInstance()->GetEventManager()->attach(16, this);
    Application::GetInstance()->GetEventManager()->attach(22, this);
}

#include "../characters/PlayerTest.h"
void CivAgressiveController::switchState(gameloft::ai::StateID next, gameloft::ai::TransitionCondition)
{
    switch (static_cast<int>(next)) {
    case 1:
        npc->goToNextPoint(false);
        break;
#if defined(__APPLE__)
    case 6:
        npc->attackTarget(reinterpret_cast<LevelObject*>(static_cast<SavePositionInterface*>(PlayerTest::GetPlayer())));
        break;
    case 2:
        npc->wait(2);
        break;
#else
    case 2:
        npc->wait(2);
        break;
    case 6:
        npc->attackTarget(reinterpret_cast<LevelObject*>(static_cast<SavePositionInterface*>(PlayerTest::GetPlayer())));
        break;
#endif
    case 8:
        npc->attackTarget(npc->target);
        break;
    }
    state = next;
}

#include "../characters/PlayerEvent.h"
#include "../vehicles/Vehicle.h"
void CivAgressiveController::onEvent(const IEvent* event, const EventManager* manager)
{
    NPCController::onEvent(event, manager);
    if (event->getEventID() == 22) {
        const EvPlayer* playerEvent = static_cast<const EvPlayer*>(event);
        switch (playerEvent->getState()) {
        case 9:
            npc->SetTarget(PlayerTest::GetPlayer()->getVehicle());
            break;
        case 10:
            npc->SetTarget(reinterpret_cast<LevelObject*>(static_cast<SavePositionInterface*>(PlayerTest::GetPlayer())));
            break;
        }
    }
}
