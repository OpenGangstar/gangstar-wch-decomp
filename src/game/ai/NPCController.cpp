/*
 * NPCController
 *
 * Original file: NPCController.cpp
 * Area:          ai
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of NPCController.cpp here, in the order they appear in the library.
 */

#include "../core/Sections.h"
#include "NPCController.h"

NPCController::NPCController(gameloft::ai::StateID state, NPC* npc,
    const gameloft::ai::Transition& transition)
    : state(state), npc(npc), transition(transition)
{
}

NPCController::~NPCController()
{
}

void NPCController::switchState(gameloft::ai::StateID, gameloft::ai::TransitionCondition)
{
}

#include "../characters/NPCEvent.h"
namespace gameloft { namespace ai {
struct Transition { const unsigned int* transitions; int count; };
} }
#if defined(__APPLE__)
void NPCController::onEvent(const IEvent* event, const EventManager*)
{
    if (event->getEventID() != 16)
        return;
    const EvNPC* request = static_cast<const EvNPC*>(event);
    if (request->getNPC() != npc)
        return;
    int index = 0;
    const int count = transition.count;
    goto test;
next:
    {
        const unsigned int from = transition.transitions[index];
        const unsigned int condition = transition.transitions[index + 1];
        const unsigned int to = transition.transitions[index + 2];
        if (from != state)
            goto step;
        if (condition != static_cast<unsigned int>(request->getState()))
            goto step;
        switchState(static_cast<gameloft::ai::StateID>(to),
            static_cast<gameloft::ai::TransitionCondition>(request->getState()));
        return;
    }
step:
    index += 3;
test:
    if (index < count)
        goto next;
}

#else
void NPCController::onEvent(const IEvent* event, const EventManager*)
{
    if (event->getEventID() == 16) {
        const EvNPC* request = static_cast<const EvNPC*>(event);
        if (request->getNPC() == npc) {
            for (int index = 0; index < transition.count; index += 3) {
                const unsigned int from = transition.transitions[index];
                const unsigned int condition = transition.transitions[index + 1];
                const unsigned int to = transition.transitions[index + 2];
                if (from == state && condition == static_cast<unsigned int>(request->getState())) {
                    switchState(static_cast<gameloft::ai::StateID>(to),
                        static_cast<gameloft::ai::TransitionCondition>(request->getState()));
                    return;
                }
            }
        }
    }
}

#endif
// Recovered translation-unit SDK and AI startup callbacks.
#include "../core/LocalStartupStorage.h"
#include "../core/LocalStartupText.h"

void operator delete(void*) throw();
extern "C" {
static void __tcf_2() __attribute__((used));
}

#include "../ai/AITransitionTables.h"

extern void* __dso_handle;
extern "C" {
int __aeabi_atexit(void*, void (*)(void*), void*);
void* _ZN3irr4core6stringIcNS0_12irrAllocatorIcEEEaSIcEERS4_PKT_(void*, const char*) __attribute__((weak));
}

extern "C" {
static void __tcf_2()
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
    WCH_IPAD_SDK_STARTUP(__tcf_2)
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
        __aeabi_atexit(0, reinterpret_cast<void (*)(void*)>(__tcf_2), &__dso_handle);
        new (irr::ps::vHalf) irr::ps::LocalVector3(0.5f, 0.5f, 0.5f);
    }
#endif
}

extern "C" {
static void _GLOBAL__I__ZN13NPCControllerC2EN8gameloft2ai7StateIDEP3NPCRKNS1_10TransitionE() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN13NPCControllerC2EN8gameloft2ai7StateIDEP3NPCRKNS1_10TransitionE;
static void _GLOBAL__I__ZN13NPCControllerC2EN8gameloft2ai7StateIDEP3NPCRKNS1_10TransitionE()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}
