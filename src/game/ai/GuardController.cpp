/*
 * GuardController
 *
 * Original file: GuardController.cpp
 * Area:          ai
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of GuardController.cpp here, in the order they appear in the library.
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
static void _GLOBAL__I__ZN15GuardControllerC2EP3NPCN8gameloft2ai7StateIDE() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN15GuardControllerC2EP3NPCN8gameloft2ai7StateIDE;
static void _GLOBAL__I__ZN15GuardControllerC2EP3NPCN8gameloft2ai7StateIDE()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}

extern "C" {
static void __tcf_3()
{
    irr::scene::quake3::LocalStringStorage& value = irr::scene::quake3::irrEmptyStringc;
    if (!value.reference && value.array && value.array != WCH_LOCAL_INLINE_BUFFER(value))
        ::operator delete(value.array);
}
}

#include "NPCController.h"
#include "../app/Application.h"
#include "../core/EventManager.h"
#include "GuardController.h"
GuardController::~GuardController()
{
    Application::GetInstance()->GetEventManager()->detach(16, this);
    Application::GetInstance()->GetEventManager()->detach(22, this);
}

#include "NPC.h"
GuardController::GuardController(NPC* value, gameloft::ai::StateID initial)
    : NPCController(initial, value, reinterpret_cast<const gameloft::ai::Transition&>(gameloft::ai::guard))
{
    npc->flags356 &= ~0x40000u;
    Application::GetInstance()->GetEventManager()->attach(16, this);
    Application::GetInstance()->GetEventManager()->attach(22, this);
    GuardController::switchState(static_cast<gameloft::ai::StateID>(3), static_cast<gameloft::ai::TransitionCondition>(19));
}

#include "../characters/PlayerTest.h"
#include "../combat/Weapon.h"
#include "../vehicles/Vehicle.h"
#if defined(__APPLE__)
// iPad 1.0.0: retail's case order and out-of-line inline helpers.
void GuardController::switchState(gameloft::ai::StateID next, gameloft::ai::TransitionCondition)
{
    switch (next) {
    case 1:
        npc->runToLocation(npc->searchOrigin);
        npc->flags356 |= 0x80000u;
        break;
    case 10:
        npc->flags356 &= ~0x40u;
        if (npc->getWeapon()->getWeaponType() != 8) {
            if (reinterpret_cast<const Character&>(static_cast<const SavePositionInterface&>(*PlayerTest::GetPlayer())).isInVehicle())
                npc->runToLocation(PlayerTest::GetPlayer()->getVehicle()->GetPosition());
            else
                npc->runToLocation(static_cast<SavePositionInterface&>(*PlayerTest::GetPlayer()).GetPosition());
        }
        break;
    case 8:
        npc->attackTarget(npc->target);
        break;
    case 2:
        npc->wait(5);
        break;
    case 3:
        npc->clearOnAlert();
        npc->goToIdle();
        if (reinterpret_cast<const Character&>(static_cast<const SavePositionInterface&>(*PlayerTest::GetPlayer())).isInVehicle())
            npc->lockTarget(PlayerTest::GetPlayer()->getVehicle(), false);
        else
            npc->lockTarget(reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(PlayerTest::GetPlayer())), false);
        break;
    }
    state = next;
}
#else
void GuardController::switchState(gameloft::ai::StateID next, gameloft::ai::TransitionCondition)
{
    switch (next) {
    case 1:
        npc->runToLocation(npc->searchOrigin);
        npc->flags356 |= 0x80000u;
        break;
    case 2:
        npc->wait(5);
        break;
    case 3: {
        npc->clearOnAlert();
        npc->goToIdle();
        PlayerTest* player = PlayerTest::GetPlayer();
        NPC* value;
        LevelObject* target;
        if ((player->flags240 & 0x400u) && static_cast<SavePositionInterface*>(player)->getVehicle()) {
            value = npc;
            target = PlayerTest::GetPlayer()->getVehicle();
        } else {
            value = npc;
            target = reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(PlayerTest::GetPlayer()));
        }
        value->SetTarget(target);
        value->flags356 |= 0x80u;
        break;
    }
    case 8:
        npc->attackTarget(npc->target);
        break;
    case 10: {
        npc->flags356 &= ~0x40u;
        if (npc->getWeapon()->getWeaponType() != 8) {
            PlayerTest* player = PlayerTest::GetPlayer();
            if ((player->flags240 & 0x400u) && static_cast<SavePositionInterface*>(player)->getVehicle())
                npc->runToLocation(PlayerTest::GetPlayer()->getVehicle()->GetPosition());
            else
                npc->runToLocation(static_cast<SavePositionInterface&>(*PlayerTest::GetPlayer()).GetPosition());
        }
        break;
    }
    }
    state = next;
}
#endif

#include "../characters/PlayerTest.h"
#include "../characters/PlayerEvent.h"
#include "../characters/NPCEvent.h"
#include "../vehicles/Vehicle.h"
#include "../core/Quaternion.h"
#if defined(__APPLE__)
void GuardController::onEvent(const IEvent* event, const EventManager* manager)
{
    NPCController::onEvent(event, manager);
    switch (event->getEventID()) {
    case 22: {
        const EvPlayer* playerEvent = static_cast<const EvPlayer*>(event);
        switch (playerEvent->getState()) {
        case 9: {
            irr::core::vector3d<float> point(0,0,0);
            if (npc->canSeeLevelObject(PlayerTest::GetPlayer()->getVehicle(), point)) {
                npc->lockTarget(PlayerTest::GetPlayer()->getVehicle(), false);
            } else {
                npc->lockTarget(PlayerTest::GetPlayer()->getVehicle(), true);
                switchState(static_cast<gameloft::ai::StateID>(3),static_cast<gameloft::ai::TransitionCondition>(19));
            }
            break;
        }
        case 10: {
            irr::core::vector3d<float> point(0,0,0);
            if (npc->canSeeLevelObject(PlayerTest::GetPlayer()->getVehicle(), point)) {
                npc->lockTarget(reinterpret_cast<LevelObject*>(static_cast<SavePositionInterface*>(PlayerTest::GetPlayer())), false);
            } else {
                npc->lockTarget(reinterpret_cast<LevelObject*>(static_cast<SavePositionInterface*>(PlayerTest::GetPlayer())), true);
                switchState(static_cast<gameloft::ai::StateID>(3),static_cast<gameloft::ai::TransitionCondition>(19));
            }
            break;
        }
        }
        break;
    }
    }
    const EvNPC* npcEvent = static_cast<const EvNPC*>(event);
    if (npcEvent->getNPC() == npc) {
        switch(npcEvent->getState()) {
        case 1:
            if (state == 1) {
                const_cast<NPC*>(npcEvent->getNPC())->SetRotation(reinterpret_cast<const irr::core::quaternion&>(npc->unknown372));
                npc->flags356 &= ~0x80000u;
            }
            break;
        case 21:
            if (reinterpret_cast<const Character&>(static_cast<const SavePositionInterface&>(*PlayerTest::GetPlayer())).isInVehicle())
                npc->SetTarget(PlayerTest::GetPlayer()->getVehicle());
            else
                npc->SetTarget(reinterpret_cast<LevelObject*>(static_cast<SavePositionInterface*>(PlayerTest::GetPlayer())));
            break;
        case 5:
            if (state == 1) npc->flags356 &= ~0x10000u;
            break;
        }
    }
}
#else
void GuardController::onEvent(const IEvent* event, const EventManager* manager)
{
    NPCController::onEvent(event, manager);
    switch (event->getEventID()) {
    case 22: {
        const EvPlayer* playerEvent = static_cast<const EvPlayer*>(event);
        switch (playerEvent->getState()) {
        case 9: {
            irr::core::vector3d<float> point(0,0,0);
            if (npc->canSeeLevelObject(PlayerTest::GetPlayer()->getVehicle(), point)) {
                NPC* guard = npc;
                LevelObject* target = PlayerTest::GetPlayer()->getVehicle();
                guard->SetTarget(target);
                guard->flags356 |= 128;
            } else {
                NPC* guard = npc;
                LevelObject* target = PlayerTest::GetPlayer()->getVehicle();
                guard->SetTarget(target);
                guard->flags356 |= 384;
                switchState(static_cast<gameloft::ai::StateID>(3),static_cast<gameloft::ai::TransitionCondition>(19));
            }
            break;
        }
        case 10: {
            irr::core::vector3d<float> point(0,0,0);
            if (npc->canSeeLevelObject(PlayerTest::GetPlayer()->getVehicle(), point)) {
                NPC* guard = npc;
                LevelObject* target = reinterpret_cast<LevelObject*>(static_cast<SavePositionInterface*>(PlayerTest::GetPlayer()));
                guard->SetTarget(target);
                guard->flags356 |= 128;
            } else {
                NPC* guard = npc;
                LevelObject* target = reinterpret_cast<LevelObject*>(static_cast<SavePositionInterface*>(PlayerTest::GetPlayer()));
                guard->SetTarget(target);
                guard->flags356 |= 384;
                switchState(static_cast<gameloft::ai::StateID>(3),static_cast<gameloft::ai::TransitionCondition>(19));
            }
            break;
        }
        }
        break;
    }
    }
    const EvNPC* npcEvent = static_cast<const EvNPC*>(event);
    if (npcEvent->getNPC() == npc) {
        switch(npcEvent->getState()) {
        case 5:
            if (state == 1) npc->flags356 &= ~0x10000u;
            break;
        case 21: {
            PlayerTest* player = PlayerTest::GetPlayer();
            if ((player->flags240 & 0x400) && static_cast<SavePositionInterface*>(player)->getVehicle())
                npc->SetTarget(PlayerTest::GetPlayer()->getVehicle());
            else
                npc->SetTarget(reinterpret_cast<LevelObject*>(static_cast<SavePositionInterface*>(PlayerTest::GetPlayer())));
            break;
        }
        case 1:
            if (state == 1) {
                const_cast<NPC*>(npcEvent->getNPC())->SetRotation(reinterpret_cast<const irr::core::quaternion&>(npc->unknown372));
                npc->flags356 &= ~0x80000u;
            }
            break;
        }
    }
}
#endif
