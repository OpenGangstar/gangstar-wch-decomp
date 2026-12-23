/*
 * AIManager
 *
 * Original file: AIManager.cpp
 * Area:          ai
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of AIManager.cpp here, in the order they appear in the library.
 */

#if defined(__APPLE__)
#define WCH_AI_MANAGER_CONTAINERS 1
#endif
#include "../core/Sections.h"
#include "../vehicles/Vehicle.h"
#include "AIManager.h"
#include "../app/Application.h"
#include "../core/EventManager.h"
#include "../core/GameEventMethods.h"
#include "../missions/WantedLevelEvents.h"

#if !defined(__APPLE__)
extern "C" void clearReceivers(void*)
    __asm__("_ZN9stlp_priv10_List_baseIP14IEventReceiverSaIS2_EE5clearEv")
    __attribute__((weak));

inline AIManager::ReceiverList::~ReceiverList()
{
    clearReceivers(this);
}
#endif

AIManager::AIManager() : unknown20(0)
{
    EventManager* events = Application::GetInstance()->GetEventManager();
    events->attach(17, this);
    events->attach(18, this);
    events->attach(20, this);
    events->attach(21, this);
}

AIManager::~AIManager()
{
}

// Observed prefix shared by the controllers stored in both lists.
struct AIControllerPrefix : IEventReceiver {
    unsigned int unknown4;
    void* target;
};

#if !defined(__APPLE__)
struct AIManager::ReceiverNode : ReceiverList {
    IEventReceiver* receiver;
};

inline __attribute__((always_inline)) void AIManager::ReceiverList::removeForTarget(const void* target)
{
    ReceiverList* link = next;
    while (this != link) {
        ReceiverNode* node = static_cast<ReceiverNode*>(link);
        if (static_cast<AIControllerPrefix*>(node->receiver)->target == target) {
            delete node->receiver;
            node->receiver = 0;
            ReceiverList* nextNode = node->next;
            ReceiverList* previousNode = node->previous;
            previousNode->next = nextNode;
            nextNode->previous = previousNode;
            ::operator delete(node);
            return;
        }
        link = link->next;
    }
}
#endif

#if defined(__APPLE__)
// iPad 1.0.0: std::list members; SafeDelete is the out-of-line template 0x7ee04.
#include "../core/SafeDelete.h"
#define WCH_REMOVE_LOOP(receivers, object, condition) \
    for (i = receivers.begin(); condition; ++i) { \
        if (static_cast<AIControllerPrefix*>(*i)->target == object) { \
            SafeDelete(*i); \
            receivers.erase(i); \
            break; \
        } \
    }
#define WCH_REMOVE_FOR_TARGET(receivers, object) \
    std::list<IEventReceiver*>::iterator i; \
    WCH_REMOVE_LOOP(receivers, object, i != receivers.end())

void AIManager::removeAI(Vehicle* vehicle)
{
    WCH_REMOVE_FOR_TARGET(secondList, vehicle)
}

void AIManager::removeAI(NPC* npc)
{
    WCH_REMOVE_FOR_TARGET(firstList, npc)
}
#else
void AIManager::removeAI(Vehicle* vehicle)
{
    secondList.removeForTarget(vehicle);
}

void AIManager::removeAI(NPC* npc)
{
    firstList.removeForTarget(npc);
}
#endif

// Recovered translation-unit SDK and AI startup callbacks.
#include "../core/LocalStartupStorage.h"
#include "../core/LocalStartupText.h"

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
static void _GLOBAL__I__ZN9AIManagerC2Ev() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN9AIManagerC2Ev;
static void _GLOBAL__I__ZN9AIManagerC2Ev()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}

#if defined(__APPLE__)
// The condition is an argument: retail's compares have the end first in some
// loops and last in others, and these spellings give that operand order.
#define WCH_CLEAR_OWNED(receivers, condition) \
    for (std::list<IEventReceiver*>::iterator i = receivers.begin(); condition;) { \
        std::list<IEventReceiver*>::iterator next = i; \
        ++next; \
        SafeDelete(*i); \
        receivers.erase(i); \
        i = next; \
    }

void AIManager::clean()
{
    typedef std::list<IEventReceiver*>::const_iterator ConstIterator;
    WCH_CLEAR_OWNED(firstList, ConstIterator(firstList.end()) != ConstIterator(i))
    WCH_CLEAR_OWNED(secondList, i != secondList.end())
    EventManager* events = Application::GetInstance()->GetEventManager();
    events->detach(17, this);
    events->detach(18, this);
    events->detach(20, this);
    events->detach(21, this);
}

#include "../characters/NPCEvent.h"
#include "../characters/NPCDespawnEvent.h"
#include "../vehicles/VehicleEvents.h"
void AIManager::onEvent(const IEvent* event, const EventManager*)
{
    std::list<IEventReceiver*>::iterator i; // shared by the loops, as retail's compares need
    switch (event->getEventID()) {
    case 17: {
        WCH_REMOVE_LOOP(firstList, static_cast<const EvNPCDeath*>(event)->getTarget(), i != firstList.end())
        break;
    }
    case 18: {
        WCH_REMOVE_LOOP(firstList, static_cast<const EvNPCDespawn*>(event)->getTarget(), i != firstList.end())
        break;
    }
    case 21: {
        WCH_REMOVE_LOOP(secondList, static_cast<const EvVehicleDeactivated*>(event)->getTarget(), i._M_node != reinterpret_cast<std::_List_node_base*>(&secondList))
        break;
    }
    case 20: {
        WCH_REMOVE_LOOP(secondList, static_cast<const EvVehicleDestroyed*>(event)->getTarget(), i != secondList.end())
        break;
    }
    }
}
#else
inline __attribute__((always_inline)) void AIManager::ReceiverList::clearOwnedReceivers()
{
    ReceiverList* link = next;
    while (this != link) {
        ReceiverNode* node = static_cast<ReceiverNode*>(link);
        ReceiverList* saved = link->next;
        delete node->receiver;
        node->receiver = 0;
        ReceiverList* nextNode = link->next;
        ReceiverList* previousNode = link->previous;
        previousNode->next = nextNode;
        nextNode->previous = previousNode;
        ::operator delete(link);
        link = saved;
    }
}
void AIManager::clean()
{
    firstList.clearOwnedReceivers();
    secondList.clearOwnedReceivers();
    EventManager* events = Application::GetInstance()->GetEventManager();
    events->detach(17, this);
    events->detach(18, this);
    events->detach(20, this);
    events->detach(21, this);
}

#include "../characters/NPCEvent.h"
#include "../characters/NPCDespawnEvent.h"
#include "../vehicles/VehicleEvents.h"
void AIManager::onEvent(const IEvent* event, const EventManager*)
{
    switch (event->getEventID()) {
    case 17: {
        ReceiverList* link = firstList.next;
        while (&firstList != link) {
            ReceiverNode* node = static_cast<ReceiverNode*>(link);
            if (static_cast<AIControllerPrefix*>(node->receiver)->target == static_cast<const EvNPCDeath*>(event)->getTarget()) {
                delete node->receiver;
                node->receiver = 0;
                ReceiverList* nextNode = node->next;
                ReceiverList* previousNode = node->previous;
                previousNode->next = nextNode;
                nextNode->previous = previousNode;
                ::operator delete(node);
                break;
            }
            link = link->next;
        }
        break;
    }
    case 18: {
        ReceiverList* link = firstList.next;
        while (&firstList != link) {
            ReceiverNode* node = static_cast<ReceiverNode*>(link);
            if (static_cast<AIControllerPrefix*>(node->receiver)->target == static_cast<const EvNPCDespawn*>(event)->getTarget()) {
                delete node->receiver;
                node->receiver = 0;
                ReceiverList* nextNode = node->next;
                ReceiverList* previousNode = node->previous;
                previousNode->next = nextNode;
                nextNode->previous = previousNode;
                ::operator delete(node);
                break;
            }
            link = link->next;
        }
        break;
    }
    case 20: {
        ReceiverList* link = secondList.next;
        while (&secondList != link) {
            ReceiverNode* node = static_cast<ReceiverNode*>(link);
            if (static_cast<AIControllerPrefix*>(node->receiver)->target == static_cast<const EvVehicleDestroyed*>(event)->getTarget()) {
                delete node->receiver;
                node->receiver = 0;
                ReceiverList* nextNode = node->next;
                ReceiverList* previousNode = node->previous;
                previousNode->next = nextNode;
                nextNode->previous = previousNode;
                ::operator delete(node);
                break;
            }
            link = link->next;
        }
        break;
    }
    case 21: {
        ReceiverList* link = secondList.next;
        while (&secondList != link) {
            ReceiverNode* node = static_cast<ReceiverNode*>(link);
            if (static_cast<AIControllerPrefix*>(node->receiver)->target == static_cast<const EvVehicleDeactivated*>(event)->getTarget()) {
                delete node->receiver;
                node->receiver = 0;
                ReceiverList* nextNode = node->next;
                ReceiverList* previousNode = node->previous;
                previousNode->next = nextNode;
                nextNode->previous = previousNode;
                ::operator delete(node);
                break;
            }
            link = link->next;
        }
        break;
    }
    }
}

#endif

#include "NPC.h"
#include "NPCController.h"
#include "../core/NativeStdio.h"
#if !defined(__APPLE__)
#include "../core/NativeAllocator.h"
namespace stlp_priv { template<class T> struct _List_node; }
namespace std {
template<> stlp_priv::_List_node<IEventReceiver*>* allocator<stlp_priv::_List_node<IEventReceiver*> >::allocate(unsigned int, const void*) __attribute__((weak));
}
#endif
#include "CivPassiveController.h"
#include "CivAgressiveController.h"
#include "CopController.h"
#include "GuardController.h"
#include "VehicleController.h"
class CopVehicleController : public VehicleController {
public:
    CopVehicleController(Vehicle* vehicle, const gameloft::ai::Transition& transition,
        gameloft::ai::StateID state);
    virtual ~CopVehicleController();
    virtual void onEvent(const IEvent*, const EventManager*);
    virtual void switchState(gameloft::ai::StateID);

private:
    int unknown28;
};
static const char aiInvalidType[] = "AIManager was asked to addAI on an invalid AI Type: %i\n";
#if defined(__APPLE__)
// iPad 1.0.0: retail's case order, which Apple GCC keeps.
void AIManager::addAI(Vehicle* vehicle, gameloft::ai::StateID initial)
{
    switch (vehicle->unknown240) {
    case 0:
        if (initial == 0)
            secondList.push_back(new VehicleController(vehicle, reinterpret_cast<const gameloft::ai::Transition&>(gameloft::ai::civ_vehicle), static_cast<gameloft::ai::StateID>(1)));
        else
            secondList.push_back(new VehicleController(vehicle, reinterpret_cast<const gameloft::ai::Transition&>(gameloft::ai::civ_vehicle), initial));
        break;
    case 6:
        secondList.push_back(new VehicleController(vehicle, reinterpret_cast<const gameloft::ai::Transition&>(gameloft::ai::scripted_vehicle), initial));
        break;
    case 3: {
        CopVehicleController* cop;
        if (initial == 0)
            cop = new CopVehicleController(vehicle, reinterpret_cast<const gameloft::ai::Transition&>(gameloft::ai::cop_vehicle), static_cast<gameloft::ai::StateID>(1));
        else
            cop = new CopVehicleController(vehicle, reinterpret_cast<const gameloft::ai::Transition&>(gameloft::ai::cop_vehicle), initial);
        EvWantedLevelChanged event;
        cop->onEvent(&event, Application::GetInstance()->GetEventManager());
        secondList.push_back(cop);
        break;
    }
    }
}

void AIManager::addAI(NPC* npc,gameloft::ai::StateID initial)
{
    NPCController* controller;
    switch(npc->category428) {
    case 6: {
        if (initial == 0)
            controller = new CivPassiveController(npc, reinterpret_cast<const gameloft::ai::Transition&>(gameloft::ai::npc_scripted), static_cast<gameloft::ai::StateID>(1));
        else
            controller = new CivPassiveController(npc, reinterpret_cast<const gameloft::ai::Transition&>(gameloft::ai::npc_scripted), initial);
        break;
    }
    case 0: {
        if (initial == 0)
            controller = new CivPassiveController(npc, reinterpret_cast<const gameloft::ai::Transition&>(gameloft::ai::civ_passive), static_cast<gameloft::ai::StateID>(1));
        else
            controller = new CivPassiveController(npc, reinterpret_cast<const gameloft::ai::Transition&>(gameloft::ai::civ_passive), initial);
        break;
    }
    case 1: case 2: {
        if (initial == 0)
            controller = new CivAgressiveController(npc, static_cast<gameloft::ai::StateID>(1));
        else
            controller = new CivAgressiveController(npc, initial);
        break;
    }
    case 3: {
        CopController* cop;
        if (initial == 0)
            cop = new CopController(npc, static_cast<gameloft::ai::StateID>(1));
        else
            cop = new CopController(npc, initial);
        EvWantedLevelChanged event;
        cop->onEvent(&event,Application::GetInstance()->GetEventManager());
        controller = cop;
        break;
    }
    case 5: {
        if (initial == 0)
            controller = new GuardController(npc, static_cast<gameloft::ai::StateID>(3));
        else
            controller = new GuardController(npc, initial);
        break;
    }
    default:
        printf(aiInvalidType,npc->category428);
        return;
    }
    firstList.push_back(controller);
}
#else
inline void AIManager::ReceiverList::append(IEventReceiver* receiver)
{
    typedef std::allocator<stlp_priv::_List_node<IEventReceiver*> > Allocator;
    ReceiverNode* node = reinterpret_cast<ReceiverNode*>(reinterpret_cast<Allocator*>(this)->allocate(1,0));
    node->receiver = receiver;
    node->next = this;
    ReceiverList* last = previous;
    node->previous = last;
    last->next = node;
    previous = node;
}
void AIManager::addAI(Vehicle* vehicle, gameloft::ai::StateID initial)
{
    switch (vehicle->unknown240) {
    case 3: {
        CopVehicleController* cop;
        if (initial == 0)
            cop = new CopVehicleController(vehicle, reinterpret_cast<const gameloft::ai::Transition&>(gameloft::ai::cop_vehicle), static_cast<gameloft::ai::StateID>(1));
        else
            cop = new CopVehicleController(vehicle, reinterpret_cast<const gameloft::ai::Transition&>(gameloft::ai::cop_vehicle), initial);
        EvWantedLevelChanged event;
        cop->onEvent(&event, Application::GetInstance()->GetEventManager());
        secondList.append(cop);
        break;
    }
    case 0:
        if (initial == 0)
            secondList.append(new VehicleController(vehicle, reinterpret_cast<const gameloft::ai::Transition&>(gameloft::ai::civ_vehicle), static_cast<gameloft::ai::StateID>(1)));
        else
            secondList.append(new VehicleController(vehicle, reinterpret_cast<const gameloft::ai::Transition&>(gameloft::ai::civ_vehicle), initial));
        break;
    case 6:
        secondList.append(new VehicleController(vehicle, reinterpret_cast<const gameloft::ai::Transition&>(gameloft::ai::scripted_vehicle), initial));
        break;
    }
}
void AIManager::addAI(NPC* npc,gameloft::ai::StateID initial)
{
    NPCController* controller;
    switch(npc->category428) {
    case 0: {
        if (initial == 0)
            controller = new CivPassiveController(npc, reinterpret_cast<const gameloft::ai::Transition&>(gameloft::ai::civ_passive), static_cast<gameloft::ai::StateID>(1));
        else
            controller = new CivPassiveController(npc, reinterpret_cast<const gameloft::ai::Transition&>(gameloft::ai::civ_passive), initial);
        break;
    }
    case 1: case 2: {
        if (initial == 0)
            controller = new CivAgressiveController(npc, static_cast<gameloft::ai::StateID>(1));
        else
            controller = new CivAgressiveController(npc, initial);
        break;
    }
    case 3: {
        CopController* cop;
        if (initial == 0)
            cop = new CopController(npc, static_cast<gameloft::ai::StateID>(1));
        else
            cop = new CopController(npc, initial);
        EvWantedLevelChanged event;
        cop->onEvent(&event,Application::GetInstance()->GetEventManager());
        controller = cop;
        break;
    }
    case 5: {
        if (initial == 0)
            controller = new GuardController(npc, static_cast<gameloft::ai::StateID>(3));
        else
            controller = new GuardController(npc, initial);
        break;
    }
    case 6: {
        if (initial == 0)
            controller = new CivPassiveController(npc, reinterpret_cast<const gameloft::ai::Transition&>(gameloft::ai::npc_scripted), static_cast<gameloft::ai::StateID>(1));
        else
            controller = new CivPassiveController(npc, reinterpret_cast<const gameloft::ai::Transition&>(gameloft::ai::npc_scripted), initial);
        break;
    }
    default:
        printf(aiInvalidType,npc->category428);
        return;
    }
    typedef std::allocator<stlp_priv::_List_node<IEventReceiver*> > Allocator;
    ReceiverNode* node = reinterpret_cast<ReceiverNode*>(reinterpret_cast<Allocator*>(&firstList)->allocate(1,0));
    node->receiver = controller;
    node->next = &firstList;
    ReceiverList* previous = firstList.previous;
    node->previous = previous;
    previous->next = node;
    firstList.previous = node;
}
#endif
