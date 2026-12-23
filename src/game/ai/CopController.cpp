/*
 * CopController
 *
 * Original file: CopController.cpp
 * Area:          ai
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of CopController.cpp here, in the order they appear in the library.
 */

// Recovered translation-unit SDK and AI startup callbacks.
#include "../core/Sections.h"
#include "../core/LocalStartupStorage.h"
#include "../missions/WantedLevelManagerSingleton.h"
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
static void _GLOBAL__I__ZN13CopController20s_hasAttemptedArrestE() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN13CopController20s_hasAttemptedArrestE;
static void _GLOBAL__I__ZN13CopController20s_hasAttemptedArrestE()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}

extern "C" {
static void __tcf_4()
{
    irr::scene::quake3::LocalStringStorage& value = irr::scene::quake3::irrEmptyStringc;
    if (!value.reference && value.array && value.array != WCH_LOCAL_INLINE_BUFFER(value))
        ::operator delete(value.array);
}
}

#include "NPCController.h"
#include "../app/Application.h"
#include "../core/EventManager.h"
#include "CopController.h"
CopController::~CopController()
{
    if (unknown20)
        s_hasAttemptedArrest=false;
    EventManager* events=Application::GetInstance()->GetEventManager();
    events->detach(16,this);
    events->detach(23,this);
    events->detach(24,this);
    events->detach(22,this);
}

CopController::CopController(NPC* npc,gameloft::ai::StateID initial)
    : NPCController(initial,npc,reinterpret_cast<const gameloft::ai::Transition&>(gameloft::ai::cop)), unknown16(0), unknown20(false)
{
    CopController::switchState(initial,gameloft::ai::UnknownTransitionCondition);
    EventManager* events=Application::GetInstance()->GetEventManager();
    events->attach(16,this);
    events->attach(23,this);
    events->attach(24,this);
    events->attach(22,this);
}

#include "NPC.h"
#include "../characters/PlayerTest.h"
#include "../characters/PlayerEvent.h"
#include "../vehicles/Vehicle.h"
#if defined(__APPLE__)
// iPad 1.0.0: pursue is the header inline NPC::lockTarget (weak, so never a
// sibling call).
#define pursue(pursuer, target, aggressive) (pursuer)->lockTarget((target), (aggressive))
// iPad 1.0.0: the case order gives the retail block order; the player test
// goes through isInVehicle.
void CopController::switchState(gameloft::ai::StateID next,gameloft::ai::TransitionCondition condition)
{
    switch (next) {
    case static_cast<gameloft::ai::StateID>(1):
        npc->goToNextPoint(false);
        break;
    case static_cast<gameloft::ai::StateID>(6):
        npc->goToLocation(PlayerTest::GetPlayer()->GetPosition());
        break;
    case static_cast<gameloft::ai::StateID>(10):
        npc->flags356 &= ~0x40u;
        npc->runToLocation(PlayerTest::GetPlayer()->GetPosition());
        break;
    case static_cast<gameloft::ai::StateID>(8): {
#if defined(__APPLE__)
        // reinterpret_cast (not a derived-to-base conversion) gives the retail
        // register choice.
        LevelObject* target=reinterpret_cast<LevelObject*>(static_cast<SavePositionInterface*>(PlayerTest::GetPlayer()));
#else
        LevelObject* target=static_cast<SavePositionInterface*>(PlayerTest::GetPlayer());
#endif
        // Reference cast: the player is never null here (no null check in retail).
        if (static_cast<SavePositionInterface&>(*PlayerTest::GetPlayer()).isInVehicle())
            target=static_cast<SavePrimaryInterface*>(PlayerTest::GetPlayer())->getVehicle();
        if (condition==static_cast<gameloft::ai::TransitionCondition>(21)) {
            if (npc->target!=static_cast<SavePrimaryInterface*>(PlayerTest::GetPlayer())->getVehicle()) {
                switchState(static_cast<gameloft::ai::StateID>(1),static_cast<gameloft::ai::TransitionCondition>(21));
                return;
            }
            Application::GetInstance()->GetEventManager()->raise(EvPlayer(4));
        }
        pursue(npc, target, true);
        if (WantedLevelManager::getInstance()->unknown8<=1)
            npc->flags356 |= 0x40000u;
        else
            npc->flags356 &= ~0x40000u;
        if (static_cast<SavePrimaryInterface*>(PlayerTest::GetPlayer())->getVehicle()==target && !s_hasAttemptedArrest) {
            s_hasAttemptedArrest=true;
            unknown20=true;
            npc->goToVehicle(static_cast<Vehicle*>(static_cast<SavePrimaryInterface*>(PlayerTest::GetPlayer())->getVehicle()),true,true,false,true);
        } else {
            npc->attackTarget(target);
        }
        break;
    }
    case static_cast<gameloft::ai::StateID>(2):
        npc->wait(5);
        break;
    }
    state=next;
}
#else
void CopController::switchState(gameloft::ai::StateID next,gameloft::ai::TransitionCondition condition)
{
    switch (next) {
    case static_cast<gameloft::ai::StateID>(1):
        npc->goToNextPoint(false);
        break;
    case static_cast<gameloft::ai::StateID>(2):
        npc->wait(5);
        break;
    case static_cast<gameloft::ai::StateID>(6):
        npc->goToLocation(PlayerTest::GetPlayer()->GetPosition());
        break;
    case static_cast<gameloft::ai::StateID>(10):
        npc->flags356 &= ~0x40u;
        npc->runToLocation(PlayerTest::GetPlayer()->GetPosition());
        break;
    case static_cast<gameloft::ai::StateID>(8): {
        LevelObject* target=reinterpret_cast<LevelObject*>(static_cast<SavePositionInterface*>(PlayerTest::GetPlayer()));
        PlayerTest* player=PlayerTest::GetPlayer();
        if ((player->flags240&0x400u) && static_cast<SavePositionInterface*>(player)->getVehicle())
            target=static_cast<SavePrimaryInterface*>(PlayerTest::GetPlayer())->getVehicle();
        if (condition==static_cast<gameloft::ai::TransitionCondition>(21)) {
            if (npc->target==static_cast<SavePrimaryInterface*>(PlayerTest::GetPlayer())->getVehicle())
                Application::GetInstance()->GetEventManager()->raise(EvPlayer(4));
            else {
                switchState(static_cast<gameloft::ai::StateID>(1),static_cast<gameloft::ai::TransitionCondition>(21));
                return;
            }
        }
        NPC* controlled=npc;
        controlled->SetTarget(target);
        controlled->flags356 |= 0x180u;
        if (WantedLevelManager::getInstance()->unknown8<=1)
            npc->flags356 |= 0x40000u;
        else
            npc->flags356 &= ~0x40000u;
        if (static_cast<SavePrimaryInterface*>(PlayerTest::GetPlayer())->getVehicle()==target && !s_hasAttemptedArrest) {
            s_hasAttemptedArrest=true;
            unknown20=true;
            npc->goToVehicle(static_cast<Vehicle*>(static_cast<SavePrimaryInterface*>(PlayerTest::GetPlayer())->getVehicle()),true,true,false,true);
        } else {
            npc->attackTarget(target);
        }
        break;
    }
    }
    state=next;
}
#endif

#include "../characters/NPCEvent.h"
#include "../missions/WantedLevelManager.h"
static inline void raiseWantedLevel(WantedLevelManager* manager, const int level)
{
    if (manager->unknown8 < level) {
        manager->unknown8 = level;
        manager->_processWantedLevel();
    }
}
// File-local view of the NPC fields this unit writes outside its friend access.
#if defined(__APPLE__)
// iPad 1.0.0: LevelObject is 24 bytes larger.
#define COP_NPC_VIEW_HEAD 260
#else
#define COP_NPC_VIEW_HEAD 236
#endif
struct CopNPCView {
    unsigned char unknown0[COP_NPC_VIEW_HEAD];
    unsigned int movementFlags;
    unsigned char unknown240[116];
    unsigned int flags356;
};
#if !defined(__APPLE__)
static inline void pursue(NPC* pursuer, LevelObject* target, bool aggressive)
{
    pursuer->SetTarget(target);
    reinterpret_cast<CopNPCView*>(pursuer)->flags356 |= 0x80u;
    if (aggressive)
        reinterpret_cast<CopNPCView*>(pursuer)->flags356 |= 0x100u;
}
#endif
#if defined(__APPLE__)
// iPad 1.0.0: the out-of-line Character::isInVehicle; reference cast, no null check.
#define COP_PLAYER_IN_VEHICLE(player) static_cast<SavePositionInterface&>(*(player)).isInVehicle()
#else
#define COP_PLAYER_IN_VEHICLE(player) (((player)->flags240 & 0x400u) && static_cast<SavePositionInterface*>(player)->getVehicle())
#endif
void CopController::onEvent(const IEvent* event, const EventManager* manager)
{
    NPCController::onEvent(event, manager);
    WantedLevelManager* (*getWanted)() = WantedLevelManager::getInstance;
    int wanted = getWanted()->unknown8;
    switch (event->getEventID()) {
    case 16: {
        const EvNPC* change = static_cast<const EvNPC*>(event);
        NPC* affected = const_cast<NPC*>(change->getNPC());
        NPC* mine = npc;
        if (affected != mine)
            break;
        switch (change->getState()) {
        case 5:
            if (state == 1) {
                if (unknown16)
                    pursue(affected, reinterpret_cast<LevelObject*>(static_cast<SavePositionInterface*>(PlayerTest::GetPlayer())), false);
                npc->flags356 &= ~0x10000u;
            }
        case 21:
            if (wanted) {
                PlayerTest* player = PlayerTest::GetPlayer();
                if (COP_PLAYER_IN_VEHICLE(player))
                    npc->SetTarget(static_cast<SavePrimaryInterface*>(PlayerTest::GetPlayer())->getVehicle());
                else
                    npc->SetTarget(reinterpret_cast<LevelObject*>(static_cast<SavePositionInterface*>(PlayerTest::GetPlayer())));
            }
            break;
        }
        break;
    }
#if !defined(__APPLE__)
    case 22:
        switch (static_cast<const EvPlayer*>(event)->getState()) {
        case 2:
            if ((static_cast<SavePositionInterface&>(*PlayerTest::GetPlayer()).GetPosition() - npc->GetPosition()).getLengthSQ() <= 9000000.0f) {
                PlayerTest* player = PlayerTest::GetPlayer();
                if (COP_PLAYER_IN_VEHICLE(player))
                    npc->attackTarget(static_cast<SavePrimaryInterface*>(PlayerTest::GetPlayer())->getVehicle());
                else
                    npc->attackTarget(reinterpret_cast<LevelObject*>(static_cast<SavePositionInterface*>(PlayerTest::GetPlayer())));
                raiseWantedLevel(getWanted(), 1);
            }
            break;
        case 9:
            if (wanted > 0) {
                npc->SetTarget(static_cast<SavePrimaryInterface*>(PlayerTest::GetPlayer())->getVehicle());
                if (!s_hasAttemptedArrest && state == 8) {
                    s_hasAttemptedArrest = true;
                    unknown20 = true;
                    npc->goToVehicle(static_cast<Vehicle*>(static_cast<SavePrimaryInterface*>(PlayerTest::GetPlayer())->getVehicle()), true, true, false, true);
                }
            }
            break;
        case 10:
            if (wanted > 0) {
                npc->clearOnAlert();
                npc->flags356 = 0;
                reinterpret_cast<CopNPCView*>(npc)->movementFlags = 0;
                pursue(npc, reinterpret_cast<LevelObject*>(static_cast<SavePositionInterface*>(PlayerTest::GetPlayer())), true);
                if (unknown20) {
                    unknown20 = false;
                    s_hasAttemptedArrest = false;
                }
            }
            break;
        case 11:
            unknown16 = 0;
            npc->clearOnAlert();
            switchState(static_cast<gameloft::ai::StateID>(1), static_cast<gameloft::ai::TransitionCondition>(14));
            break;
        }
        break;
#endif
    case 23:
#if defined(__APPLE__)
        // iPad 1.0.0: the zero level is tested first.
        if (wanted <= 0)
            unknown16 = 0;
        else if (wanted > 2)
            unknown16 = 3;
        else
            unknown16 = wanted;
#else
        if (wanted > 0) {
            if (wanted > 2)
                unknown16 = 3;
            else
                unknown16 = wanted;
        } else
            unknown16 = 0;
#endif
        if (wanted > 0) {
            bool aggressive = wanted > 2;
            PlayerTest* player = PlayerTest::GetPlayer();
            if (COP_PLAYER_IN_VEHICLE(player))
                pursue(npc, static_cast<SavePrimaryInterface*>(PlayerTest::GetPlayer())->getVehicle(), aggressive);
            else
                pursue(npc, reinterpret_cast<LevelObject*>(static_cast<SavePositionInterface*>(PlayerTest::GetPlayer())), aggressive);
            break;
        }
    case 24:
        unknown16 = 0;
        npc->clearOnAlert();
        switchState(static_cast<gameloft::ai::StateID>(1), static_cast<gameloft::ai::TransitionCondition>(19));
        break;
#if defined(__APPLE__)
    // iPad 1.0.0: case 22 comes last in the retail block order, and its
    // case 11 before 9 and 10.
    case 22:
        switch (static_cast<const EvPlayer*>(event)->getState()) {
        case 2:
            if ((static_cast<SavePositionInterface&>(*PlayerTest::GetPlayer()).GetPosition() - npc->GetPosition()).getLengthSQ() <= 9000000.0f) {
                PlayerTest* player = PlayerTest::GetPlayer();
                if (COP_PLAYER_IN_VEHICLE(player))
                    npc->attackTarget(static_cast<SavePrimaryInterface*>(PlayerTest::GetPlayer())->getVehicle());
                else
                    npc->attackTarget(reinterpret_cast<LevelObject*>(static_cast<SavePositionInterface*>(PlayerTest::GetPlayer())));
                raiseWantedLevel(getWanted(), 1);
            }
            break;
        case 11:
            unknown16 = 0;
            npc->clearOnAlert();
            switchState(static_cast<gameloft::ai::StateID>(1), static_cast<gameloft::ai::TransitionCondition>(14));
            break;
        case 9:
            if (wanted > 0) {
                npc->SetTarget(static_cast<SavePrimaryInterface*>(PlayerTest::GetPlayer())->getVehicle());
                if (!s_hasAttemptedArrest && state == 8) {
                    s_hasAttemptedArrest = true;
                    unknown20 = true;
                    npc->goToVehicle(static_cast<Vehicle*>(static_cast<SavePrimaryInterface*>(PlayerTest::GetPlayer())->getVehicle()), true, true, false, true);
                }
            }
            break;
        case 10:
            if (wanted > 0) {
                npc->clearOnAlert();
                npc->flags356 = 0;
                reinterpret_cast<CopNPCView*>(npc)->movementFlags = 0;
                pursue(npc, reinterpret_cast<LevelObject*>(static_cast<SavePositionInterface*>(PlayerTest::GetPlayer())), true);
                if (unknown20) {
                    unknown20 = false;
                    s_hasAttemptedArrest = false;
                }
            }
            break;
        }
        break;
#endif
    }
}

#if defined(__APPLE__)
// iPad 1.0.0: explicitly zero-initialised, so it lives in __data.
bool CopController::s_hasAttemptedArrest = false;
#else
bool CopController::s_hasAttemptedArrest;
#endif
