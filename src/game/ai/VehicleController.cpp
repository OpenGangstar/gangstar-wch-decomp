/*
 * VehicleController
 *
 * Original file: VehicleController.cpp
 * Area:          ai
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of VehicleController.cpp here, in the order they appear in the library.
 */

#include "../core/Sections.h"
#include "VehicleController.h"
#include "../app/Application.h"
#include "../core/EventManager.h"
#include "../vehicles/Vehicle.h"
#include "../world/Path.h"
#include "../characters/PhysicAttributes.h"
#if defined(__APPLE__)
// iPad: the singleton must be defined before the unit's first function body.
// The compiler then loads its guard through a pointer, as retail does.
#include "AIManagerSingleton.h"
#endif

VehicleController::VehicleController(Vehicle* vehicle,
    const gameloft::ai::Transition& transition, gameloft::ai::StateID state)
    : state(state), vehicle(vehicle), path(0), transition(transition),
      unknown20(0), waypoint(0)
{
    switchState(state);
    Application::GetInstance()->GetEventManager()->attach(19, this);
    Application::GetInstance()->GetEventManager()->attach(22, this);
}

VehicleController::~VehicleController()
{
    Application::GetInstance()->GetEventManager()->detach(19, this);
    Application::GetInstance()->GetEventManager()->detach(22, this);
}

irr::core::vector3d<float> VehicleController::getNextWaypoint()
{
    irr::core::vector3d<float> position;
    if (path && waypoint < path->getSize()) {
        path->getWaypoint(waypoint++, position);
        if (vehicle->isLoopingOnPathToFollow())
            waypoint %= path->getSize();
    }
    return position;
}

irr::core::vector3d<float> VehicleController::getNextPoint()
{
    const Path* nextPath = vehicle->getPathToFollow();
    if (!nextPath || nextPath != path) {
#if defined(__APPLE__)
        path = nextPath;
        waypoint = 0;
#else
        waypoint = 0;
        path = nextPath;
#endif
    }

    if (path) {
        vehicle->setCurrentWaypoint(waypoint);
        if (waypoint < path->getSize())
            return getNextWaypoint();
    }

    return vehicle->getPhysicAttributes()->GetNextRandomPos(0, 1, vehicle->GetPosition());
}

// Recovered translation-unit SDK and AI startup callbacks.
#include "../core/LocalStartupStorage.h"
#include "../core/LocalStartupText.h"
#if !defined(__APPLE__)
#include "AIManagerSingleton.h"
#endif

void operator delete(void*) throw();
extern "C" {
static void __tcf_4() __attribute__((used));
}

#include "../ai/AITransitionTables.h"

extern void* __dso_handle;
extern "C" {
int __aeabi_atexit(void*, void (*)(void*), void*);
void* _ZN3irr4core6stringIcNS0_12irrAllocatorIcEEEaSIcEERS4_PKT_(void*, const char*) __attribute__((weak));
}

extern "C" {
static void __tcf_4()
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
    WCH_IPAD_SDK_STARTUP(__tcf_4)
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
        __aeabi_atexit(0, reinterpret_cast<void (*)(void*)>(__tcf_4), &__dso_handle);
        new (irr::ps::vHalf) irr::ps::LocalVector3(0.5f, 0.5f, 0.5f);
    }
#endif
}

extern "C" {
static void _GLOBAL__I__ZN17VehicleControllerC2EP7VehicleRKN8gameloft2ai10TransitionENS3_7StateIDE() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN17VehicleControllerC2EP7VehicleRKN8gameloft2ai10TransitionENS3_7StateIDE;
static void _GLOBAL__I__ZN17VehicleControllerC2EP7VehicleRKN8gameloft2ai10TransitionENS3_7StateIDE()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}

#include "NPC.h"
#include "../world/GameObjectManager.h"
#if defined(__APPLE__)
#include "../rendering/GS3DStuff.h"
void VehicleController::switchState(gameloft::ai::StateID next)
{
    switch (static_cast<int>(next)) {
    case 8:
        vehicle->flags344 &= ~128u;
        break;
    case 1:
        vehicle->driveToLocation(getNextPoint(), false);
        break;
    case 5: {
        irr::core::vector3d<float> position = vehicle->GetPosition();
        Vehicle* fleeing = vehicle;
        fleeing->flee(fleeing->getPhysicAttributes()->GetNextRandomPos(0, 1, position));
        break;
    }
    case 4:
        vehicle->freeze();
        break;
    case 2:
        vehicle->wait(2);
        break;
    case 11: {
        NPC* driver = static_cast<NPC*>(vehicle->getDriver());
        if (driver) {
            if (!driver->isEnabled()) {
                driver->enable();
                // Two nested tests: each stays its own branch, as in retail.
                if (driver->category428 != static_cast<unsigned int>(-1))
                    if (driver->category428 != 6)
                        AIManager::getInstance()->addAI(driver, static_cast<gameloft::ai::StateID>(0));
            } else if (!GS3DStuff::isObjectVisible(driver)) {
                GameObjectManager* manager = GameObjectManager::s_gom;
                driver->show();
                manager->Remove(driver);
                manager->Add(driver, 0);
            }
            if (vehicle->flags344 & 4096) {
                driver->getOutOfVehicle(true, true);
                driver->SetTarget(vehicle->aiTarget);
            } else
                driver->getOutOfVehicle(true, false);
            AIManager::getInstance()->removeAI(vehicle);
            return;
        }
        break;
    }
    }
    state = next;
}
#else
void VehicleController::switchState(gameloft::ai::StateID next)
{
    switch (static_cast<int>(next)) {
    case 8:
        vehicle->flags344 &= ~128u;
        break;
    case 11: {
        NPC* driver = static_cast<NPC*>(vehicle->getDriver());
        if (driver) {
            if (!driver->isEnabled()) {
                driver->enable();
                if (driver->category428 != static_cast<unsigned int>(-1) && driver->category428 != 6)
                    AIManager::getInstance()->addAI(driver, static_cast<gameloft::ai::StateID>(0));
            } else if (!driver->sceneNode || !driver->sceneNode->isVisible()) {
                GameObjectManager* manager = GameObjectManager::s_gom;
                driver->show();
                manager->Remove(driver);
                manager->Add(driver, 0);
            }
            if (vehicle->flags344 & 4096) {
                driver->getOutOfVehicle(true, true);
                driver->SetTarget(vehicle->aiTarget);
            } else
                driver->getOutOfVehicle(true, false);
            AIManager::getInstance()->removeAI(vehicle);
            return;
        }
        break;
    }
    case 1:
        vehicle->driveToLocation(getNextPoint(), false);
        break;
    case 2:
        vehicle->wait(2);
        break;
    case 4:
        vehicle->freeze();
        break;
    case 5:
        {
        irr::core::vector3d<float> position = vehicle->GetPosition();
        Vehicle* fleeing = vehicle;
        fleeing->flee(fleeing->getPhysicAttributes()->GetNextRandomPos(0, 1, position));
        }
        break;
    }
    state = next;
}
#endif

#include "../characters/NPCVehicleEvent.h"
#include "../characters/PlayerTest.h"
#include "../characters/PlayerEvent.h"
namespace gameloft { namespace ai {
struct Transition { const unsigned int* values; int count; };
} }
#if defined(__APPLE__)
static inline int readState(const int* state) { return *state; }
#define IPAD_READ_STATE readState(reinterpret_cast<const int*>(this))
void VehicleController::onEvent(const IEvent* event, const EventManager*)
{
    // No code: ten discarded inline reads free SSA names, which sets operand order as in retail.
    IPAD_READ_STATE; IPAD_READ_STATE; IPAD_READ_STATE; IPAD_READ_STATE; IPAD_READ_STATE;
    IPAD_READ_STATE; IPAD_READ_STATE; IPAD_READ_STATE; IPAD_READ_STATE; IPAD_READ_STATE;
    // No code: the branch hints below only set block frequencies, which order register priorities as in retail.
    switch (event->getEventID()) {
    case 19: {
        const EvNPCVehicle* vehicleEvent = static_cast<const EvNPCVehicle*>(event);
        if (__builtin_expect(vehicleEvent->getVehicle() == vehicle, 0)) {
            for (unsigned int i = 0; static_cast<int>(i) < transition.count; i += 3) {
                const unsigned int from = transition.values[i];
                const unsigned int condition = transition.values[i + 1];
                const unsigned int to = transition.values[i + 2];
                if (__builtin_expect(from == state && condition == static_cast<unsigned int>(vehicleEvent->getType()), 0)) {
                    switchState(static_cast<gameloft::ai::StateID>(to));
                    return;
                }
            }
        }
        break;
    }
    case 22: {
        const EvPlayer* playerEvent = static_cast<const EvPlayer*>(event);
        switch (playerEvent->getState()) {
        case 9:
            if (__builtin_expect(state == 8, 1)) {
                LevelObject* target = vehicle->aiTarget;
                LevelObject* playerTarget = reinterpret_cast<LevelObject*>(static_cast<SavePositionInterface*>(PlayerTest::GetPlayer()));
                if (__builtin_expect(playerTarget == target, 1))
                    vehicle->aiTarget = PlayerTest::GetPlayer()->getVehicle();
            }
            break;
        case 10:
            if (state == 8) {
                LevelObject* target = vehicle->aiTarget;
                LevelObject* playerTarget = PlayerTest::GetPlayer()->getVehicle();
                if (target == playerTarget)
                    vehicle->aiTarget = reinterpret_cast<LevelObject*>(static_cast<SavePositionInterface*>(PlayerTest::GetPlayer()));
            }
            break;
        }
        break;
    }
    }
}
#undef IPAD_READ_STATE
#else
void VehicleController::onEvent(const IEvent* event, const EventManager*)
{
    switch (event->getEventID()) {
    case 19: {
        const EvNPCVehicle* vehicleEvent = static_cast<const EvNPCVehicle*>(event);
        if (vehicleEvent->getVehicle() == vehicle) {
            for (unsigned int i = 0; static_cast<int>(i) < transition.count; i += 3) {
                const unsigned int from = transition.values[i];
                const unsigned int condition = transition.values[i + 1];
                const unsigned int to = transition.values[i + 2];
                if (from == state && condition == static_cast<unsigned int>(vehicleEvent->getType())) {
                    switchState(static_cast<gameloft::ai::StateID>(to));
                    return;
                }
            }
        }
        break;
    }
    case 22: {
        const EvPlayer* playerEvent = static_cast<const EvPlayer*>(event);
        switch (playerEvent->getState()) {
        case 9:
            if (state == 8) {
                LevelObject* target = vehicle->aiTarget;
                LevelObject* playerTarget = reinterpret_cast<LevelObject*>(static_cast<SavePositionInterface*>(PlayerTest::GetPlayer()));
                if (playerTarget == target)
                    vehicle->aiTarget = PlayerTest::GetPlayer()->getVehicle();
            }
            break;
        case 10:
            if (state == 8) {
                LevelObject* target = vehicle->aiTarget;
                LevelObject* playerTarget = PlayerTest::GetPlayer()->getVehicle();
                if (target == playerTarget)
                    vehicle->aiTarget = reinterpret_cast<LevelObject*>(static_cast<SavePositionInterface*>(PlayerTest::GetPlayer()));
            }
            break;
        }
        break;
    }
    }
}
#endif
