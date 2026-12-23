/*
 * WantedLevelManager
 *
 * Original file: WantedLevelManager.cpp
 * Area:          missions
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of WantedLevelManager.cpp here, in the order they appear in the library.
 */

#if defined(__APPLE__)
// iPad: retail's unit compiled its own copy of these singletons; the guard
// pointer slots after its data stay (docs/IPAD.md, "Guard slots").
#include "../ai/StateMachine.h"
#endif
#include "../core/Sections.h"
#include "WantedLevelManager.h"
#include "WantedMeter.h"
#if defined(__APPLE__)
// iPad 1.0.0: the inline IEvent members are seen first (the event temporaries'
// destructors inline away, as in retail).
#include "../core/GameEventMethods.h"
#endif
#include "WantedLevelEvents.h"
#include "../app/Application.h"
#include "../core/EventManager.h"
#include "../core/GameEventMethods.h"
#include "../hud/CHudManager.h"
#include "../hud/MenuManager.h"
#include "../meta/Achievements.h"
#include "../scripting/ScriptManager.h"
#include "../ai/NPC.h"
#include "../characters/NPCEvent.h"
#include "../characters/NPCVehicleEvent.h"
#include "../characters/PlayerEvent.h"
#include "../characters/PlayerTest.h"
#include "../core/NativeStdio.h"

#if defined(__APPLE__)
// iPad 1.0.0 text ids (+7).
#define WANTED_TUTORIAL_TEXT0 0x3087
#define WANTED_TUTORIAL_TEXT1 0x3088
#else
#define WANTED_TUTORIAL_TEXT0 0x3080
#define WANTED_TUTORIAL_TEXT1 0x3081
#endif

class EvWantedEscaped : public IEvent {
public:
#if defined(__APPLE__)
    // iPad 1.0.0: the id is stored before the vtable (base initialiser).
    EvWantedEscaped() : IEvent(24) {}
#else
    EvWantedEscaped() { eventID = 24; }
#endif
    virtual ~EvWantedEscaped() __attribute__((used)) {}
};

void WantedLevelManager::storeWantedLevel()
{
    savedLevel = unknown8;
    savedLockedLevel = lockedLevel;
    savedUnknown16 = unknown16;
    savedUnknown20 = unknown20;
}

void WantedLevelManager::lock(int level)
{
    if (level != -1)
        lockedLevel = level;
    locked = true;
}

void WantedLevelManager::unlock()
{
    locked = false;
}

void WantedLevelManager::restoreWantedLevel()
{
    unknown8 = savedLevel;
    lockedLevel = savedLockedLevel;
    unknown16 = savedUnknown16;
    unknown20 = savedUnknown20;
    Application* application = Application::GetInstance();
    unsigned int level = unknown8;
    application->GetHudManager()->wantedMeter->setWantedLevel(level);
    _processWantedLevel();
}

void WantedLevelManager::resetWantedLevel()
{
#if defined(__APPLE__)
    // iPad 1.0.0: the flag is cleared after the counters.
    unknown8 = 0;
    unknown16 = 0;
    unknown20 = 0;
    unknown76 = false;
#else
    unknown76 = false;
    unknown8 = 0;
    unknown16 = 0;
    unknown20 = 0;
#endif
    Application::GetInstance()->GetHudManager()->wantedMeter->resetTimer();
    Application* application = Application::GetInstance();
    unsigned int level = unknown8;
    application->GetHudManager()->wantedMeter->setWantedLevel(level);
    _processWantedLevel();
    lockedLevel = 0;
}

void WantedLevelManager::clean()
{
    EventManager* events = Application::GetInstance()->GetEventManager();
    events->detach(22, this);
    events->detach(16, this);
    events->detach(19, this);
}

WantedLevelManager::~WantedLevelManager()
{
}

// Recovered translation-unit SDK and AI startup callbacks.
#include "../core/LocalStartupStorage.h"
#include "../core/LocalStartupText.h"
#include "../ai/StateMachine.h"

void operator delete(void*) throw();
extern "C" {
static void __tcf_5() __attribute__((used));
}

#include "../ai/AITransitionTables.h"

extern void* __dso_handle;
extern "C" {
int __aeabi_atexit(void*, void (*)(void*), void*);
void* _ZN3irr4core6stringIcNS0_12irrAllocatorIcEEEaSIcEERS4_PKT_(void*, const char*) __attribute__((weak));
}

extern "C" {
static void __tcf_5()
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
        __aeabi_atexit(0, reinterpret_cast<void (*)(void*)>(__tcf_5), &__dso_handle);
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
static void _GLOBAL__I__ZN18WantedLevelManager18s_bTutoWantedLevelE() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN18WantedLevelManager18s_bTutoWantedLevelE;
static void _GLOBAL__I__ZN18WantedLevelManager18s_bTutoWantedLevelE()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}

class GSBlockingTutorial;
template<> GSBlockingTutorial* StateMachine::pushState<GSBlockingTutorial>() __attribute__((weak));

void WantedLevelManager::_processWantedLevel()
{
    if (locked) {
        unknown8 = lockedLevel;
        return;
    }
    if (unknown8 == lockedLevel)
        return;
    if (unknown8 > lockedLevel && !s_bTutoWantedLevel &&
        !ScriptManager::getInstance()->isInCinematic() && ScriptManager::getInstance()->unknown78) {
        s_bTutoWantedLevel = true;
        MenuManager::getInstance()->setTutorialIds(WANTED_TUTORIAL_TEXT0, WANTED_TUTORIAL_TEXT1);
        StateMachine::getInstance()->pushState<GSBlockingTutorial>();
    }

    Application* application = Application::GetInstance();
    if (unknown8 > lockedLevel)
        unknown76 = true;
    application->GetHudManager()->wantedMeter->setWantedLevel(unknown8);
    if (unknown8 == 0) {
        application->GetEventManager()->raise(EvWantedEscaped());
        unknown20 = 0;
        unknown16 = 0;
    } else {
        application->GetEventManager()->raise(EvWantedLevelChanged());
        switch (unknown8) {
        case 1: unknown16 = 0; unknown20 = 0; break;
        case 2: unknown16 = 3; unknown20 = 1; break;
        case 3: unknown16 = 8; unknown20 = 3; break;
        case 4: unknown16 = 14; unknown20 = 6; break;
        case 5: unknown16 = 20; unknown20 = 10; break;
        }
    }
    AchievementManager::s_achievementManager->recordWantedLevel(unknown8);
#if defined(__APPLE__)
    // iPad 1.0.0: escaping the police reports mission objective 65 when the
    // script flag at 0x6d asks for it.
    if (lockedLevel > 0 && unknown8 == 0 && ScriptManager::getInstance()->ipadUnknown109)
        ScriptManager::getInstance()->missionObjective(65, false);
#endif
}

static const char footArrived[] = "%i cops: +1 foot cop\n";
static const char footRemoved[] = "%i cops: -1 foot cop\n";
static const char carArrived[] = "%i cops: +1 cop car\n";
static const char carRemoved[] = "%i cops: -1 cop car\n";
void WantedLevelManager::onEvent(const IEvent* event, const EventManager*)
{
    lockedLevel = unknown8;
#if defined(__APPLE__)
    // iPad 1.0.0 (0x82ee8): the same cases, laid out in this order.
    switch (event->getEventID()) {
    case 22:
        unknown56 = 0.0;
        switch (static_cast<const EvPlayer*>(event)->getState()) {
        case 0:
            ++unknown16;
            break;
        case 3:
        case 4:
        case 5:
            if (unknown8 <= 0)
                unknown8 = 1;
            break;
        case 7:
            ++unknown20;
            // fall through
        case 6:
        case 8:
            if (unknown8 <= 1)
                unknown8 = 2;
            break;
        }
        break;
    case 16: {
        const EvNPC* npcEvent = static_cast<const EvNPC*>(event);
        if (npcEvent->getNPC()->category428 != 3)
            return;
        switch (npcEvent->getState()) {
        case 18:
            printf(footArrived, ++unknown72);
            unknown76 = true;
            break;
        case 19:
            printf(footRemoved, --unknown72);
            break;
        }
        break;
    }
    case 19: {
        const EvNPCVehicle* vehicleEvent = static_cast<const EvNPCVehicle*>(event);
        switch (vehicleEvent->getType()) {
        case 18:
            printf(carArrived, ++unknown72);
            unknown76 = true;
            break;
        case 19:
            printf(carRemoved, --unknown72);
            break;
        }
        break;
    }
    }
#else
    switch (event->getEventID()) {
    case 16: {
        const EvNPC* npcEvent = static_cast<const EvNPC*>(event);
        if (npcEvent->getNPC()->category428 != 3)
            return;
        if (npcEvent->getState() == 18) {
            printf(footArrived, ++unknown72);
            unknown76 = true;
        } else if (npcEvent->getState() == 19)
            printf(footRemoved, --unknown72);
        break;
    }
    case 19: {
        const EvNPCVehicle* vehicleEvent = static_cast<const EvNPCVehicle*>(event);
        switch (vehicleEvent->getType()) {
        case 18:
            printf(carArrived, ++unknown72);
            unknown76 = true;
            break;
        case 19:
            printf(carRemoved, --unknown72);
            break;
        }
        break;
    }
    case 22:
        unknown56 = 0.0;
        switch (static_cast<const EvPlayer*>(event)->getState()) {
        case 0:
            ++unknown16;
            break;
        case 3:
        case 4:
        case 5:
            if (unknown8 <= 0)
                unknown8 = 1;
            break;
        case 7:
            ++unknown20;
            // fall through
        case 6:
        case 8:
            if (unknown8 <= 1)
                unknown8 = 2;
            break;
        }
        break;
    }
#endif

    if (PlayerTest::GetPlayer()->contextWord == 1)
        unknown8 = 0;
    else if (unknown16 > 2 && unknown8 <= 0)
        unknown8 = 1;
    else if (unknown16 > 2 && unknown8 < 2)
        unknown8 = 2;
    else if ((unknown16 > 7 || unknown20 > 2) && unknown8 <= 2)
        unknown8 = 3;
    else if ((unknown16 > 13 || unknown20 > 5) && unknown8 <= 3)
        unknown8 = 4;
    else if ((unknown16 > 19 || unknown20 > 9) && unknown8 <= 4)
        unknown8 = 5;
    _processWantedLevel();
}

WantedLevelManager::WantedLevelManager()
    : unknown8(0), lockedLevel(0), savedLevel(0), savedLockedLevel(0),
      savedUnknown16(0), savedUnknown20(0), unknown40(10000.0),
      unknown48(5000.0), unknown56(0.0), unknown64(0.0), unknown72(0),
      unknown76(false), unknown77(false), unknown78(false), locked(false)
{
    EventManager* events = Application::GetInstance()->GetEventManager();
    events->attach(22, this);
    events->attach(16, this);
    events->attach(19, this);
}


void WantedLevelManager::update(double elapsed)
{
    Application* application = Application::GetInstance();
    if (unknown72 > 0) {
        application->GetHudManager()->wantedMeter->resetTimer();
        unknown77 = false;
        unknown78 = false;
        return;
    }
    if (unknown76) {
        unknown56 = 0.0;
        unknown77 = true;
        unknown76 = false;
        return;
    }
    if (unknown77) {
        if (unknown56 >= unknown40) {
            application->GetHudManager()->wantedMeter->timer = 1;
            unknown77 = false;
            unknown78 = true;
            unknown64 = 0.0;
        } else {
            unknown56 = unknown56 + elapsed;
        }
        return;
    }
    if (unknown78) {
        if (unknown64 >= unknown48) {
            application->GetHudManager()->wantedMeter->timer = 0;
            if (!locked)
                lockedLevel = unknown8;
            if (--unknown8 > 0) {
                unknown76 = true;
            } else {
                application->GetEventManager()->raise(EvWantedEscaped());
            }
            if (unknown8 < 0)
                unknown8 = 0;
            else
                AchievementManager::s_achievementManager->recordBadgesEscaped(1);
            _processWantedLevel();
            unknown78 = false;
        } else {
            unknown64 = elapsed + unknown64;
        }
    }
}

#if defined(__APPLE__)
bool WantedLevelManager::s_bTutoWantedLevel = false; // iPad: in __data
#else
bool WantedLevelManager::s_bTutoWantedLevel;
#endif
