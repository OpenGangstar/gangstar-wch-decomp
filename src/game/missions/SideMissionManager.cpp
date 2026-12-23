/*
 * SideMissionManager
 *
 * Original file: SideMissionManager.cpp
 * Area:          missions
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of SideMissionManager.cpp here, in the order they appear in the library.
 */

// Recovered translation-unit SDK and AI startup callbacks.
#include "../core/Sections.h"
#include "SideMissionTimerText.h"
#include "AmbulanceSideMission.h"
#include "DeliverySideMission.h"
#include "../vehicles/TaxiSideMission.h"
#include "../core/SafeDelete.h"
#include "../ui/GSSideMissionMenu.h"
#include "../ai/StateMachine.h"
#include "../vehicles/Vehicle.h"
#include "../hud/MenuManager.h"
#include "../app/Application.h"
#include "../audio/SoundManager.h"
#include "../characters/PlayerTest.h"
#include "../hud/CHudManager.h"
#include "../meta/Achievements.h"
#include "../scripting/ScriptManager.h"
#include "Mission.h"
#include "SideMissionManager.h"
#include "SideMission.h"
#include "../core/LocalStartupStorage.h"
#include "../core/LocalStartupText.h"
#include "../ai/StateMachine.h"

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
        __aeabi_atexit(0, reinterpret_cast<void (*)(void*)>(__tcf_4), &__dso_handle);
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
static void _GLOBAL__I__ZN18SideMissionManager22s_ambulanceSideMissionE() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN18SideMissionManager22s_ambulanceSideMissionE;
static void _GLOBAL__I__ZN18SideMissionManager22s_ambulanceSideMissionE()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}

void SideMissionManager::debug()
{
}

int SideMissionManager::s_step;

void SideMissionManager::confirm()
{
    s_step = 4;
}

AmbulanceSideMission* SideMissionManager::s_ambulanceSideMission;
DeliverySideMission* SideMissionManager::s_deliverySideMission;
TaxiSideMission* SideMissionManager::s_taxiSideMission;
SideMission* SideMissionManager::s_currentMission;
int SideMissionManager::s_nextMissionTimer;

extern "C" long lrand48();
#if defined(__APPLE__)
// The iPad calls the C library's rand(); Android's rand() is lrand48().
extern "C" int rand();
#define lrand48 rand
#endif

void SideMissionManager::setNextMissionTimer()
{
    s_nextMissionTimer = 2000 + lrand48() % 1000;
}

bool SideMissionManager::isInSideMission()
{
    return s_currentMission && s_currentMission->inProgress();
}

void SideMissionManager::update(unsigned int elapsed)
{
    switch (s_step) {
    case 0:
        initMission();
        if (s_currentMission) {
            setNextMissionTimer();
            s_step = 1;
        }
        break;
    case 1:
        s_nextMissionTimer -= elapsed;
        if (isMissionAvailable()) {
#if defined(__APPLE__)
            SoundManager::getInstance()->unknown316fc(116, false, 0, true);
#else
            SoundManager* sound = SoundManager::getInstance();
            sound->unknown140 = true;
            sound->playEx(116, 0, false, 1.0f, 0, true, 1.0f, 0);
            sound->unknown140 = false;
#endif
            Application::GetInstance()->GetHudManager()->toggleRadioCB(true);
            s_currentMission->init();
            s_step = 2;
        }
        break;
    case 3:
        s_step = 4;
        break;
    case 4:
        s_currentMission->start();
        s_step = 5;
        break;
    case 5:
        s_currentMission->update(elapsed);
        if (!isInSideMission())
            s_step = 6;
        break;
    case 6: {
        const int reward = s_currentMission->getReward();
        PlayerTest::GetPlayer()->addCash(reward, 3000);
        AchievementManager::s_achievementManager->recordMissionCash(reward);
        if (s_currentMission->finished())
            s_step = 0;
        else {
            setNextMissionTimer();
            s_step = 3;
        }
        break;
    }
    }
}

bool SideMissionManager::isMissionAvailable()
{
    if (isInSideMission())
        return false;
    if (static_cast<Mission*>(ScriptManager::getInstance()->getMission())->getState() == 4)
        return false;
    return s_nextMissionTimer <= 0;
}

void SideMissionManager::initMission()
{
    Vehicle* vehicle = PlayerTest::GetPlayer()->getVehicle();
    if (!vehicle)
        return;
#if defined(__APPLE__)
    // The iPad's taxi metatype is 155.
    switch (vehicle->GetMetatype()) {
    case 5:
        s_currentMission = s_ambulanceSideMission;
        break;
    case 39:
        s_currentMission = s_deliverySideMission;
        break;
    case 155:
        s_currentMission = s_taxiSideMission;
        break;
    }
#else
    switch (vehicle->GetMetatype()) {
    case 153:
        s_currentMission = s_taxiSideMission;
        break;
    case 5:
        s_currentMission = s_ambulanceSideMission;
        break;
    case 39:
        s_currentMission = s_deliverySideMission;
        break;
    }
#endif
}

void SideMissionManager::stop(bool showMessage)
{
    if (s_currentMission) {
        s_currentMission->stop(showMessage);
        s_currentMission = 0;
    }
    MenuManager::getInstance()->setText(MenuManager::MissionTimerText, static_cast<const char*>(0), 0);
    Application::GetInstance()->GetHudManager()->toggleRadioCB(false);
    s_step = 0;
}

void SideMissionManager::clean()
{
    SafeDelete(s_ambulanceSideMission);
    SafeDelete(s_deliverySideMission);
    SafeDelete(s_taxiSideMission);
    s_currentMission = 0;
}

void SideMissionManager::init()
{
    s_ambulanceSideMission = new AmbulanceSideMission;
    s_deliverySideMission = new DeliverySideMission;
    s_taxiSideMission = new TaxiSideMission;
    s_currentMission = 0;
    s_step = 0;
}

template<> GSSideMissionMenu* StateMachine::pushState<GSSideMissionMenu>() __attribute__((weak));

void SideMissionManager::start()
{
    if (isMissionAvailable() && s_step == 2) {
        Application::GetInstance()->GetHudManager()->toggleRadioCB(false);
        StateMachine::getInstance()->pushState<GSSideMissionMenu>();
    }
}

void SideMissionManager::draw()
{
#if defined(__APPLE__)
    // iPad: separate returns, and the menu text is cleared in both branches.
    if (!s_currentMission)
        return;
    if (static_cast<Mission*>(ScriptManager::getInstance()->getMission())->getState() == 4)
        return;
    if (isInSideMission()) {
        const int timer = s_currentMission->getTimer();
        if (timer >= 0) {
            char text[8];
            formatSideMissionTime(text, "%02d:%02d:%01d", timer);
            MenuManager::getInstance()->setText(MenuManager::MissionTimerText, text, 0);
        } else if (MenuManager::getInstance()->getText(MenuManager::MissionTimerText)) {
            MenuManager::getInstance()->setText(MenuManager::MissionTimerText, static_cast<const char*>(0), 0);
        }
    } else if (MenuManager::getInstance()->getText(MenuManager::MissionTimerText)) {
        MenuManager::getInstance()->setText(MenuManager::MissionTimerText, static_cast<const char*>(0), 0);
    }
#else
    if (!s_currentMission ||
        static_cast<Mission*>(ScriptManager::getInstance()->getMission())->getState() == 4)
        return;
    int timer;
    // GCC 4.2 places the retail timer-display path first with this hint.
    if (__builtin_expect(isInSideMission(), 1) && (timer = s_currentMission->getTimer()) >= 0) {
        char text[8];
        formatSideMissionTime(text, "%02d:%02d:%01d", timer);
        MenuManager::getInstance()->setText(MenuManager::MissionTimerText, text, 0);
        return;
    }
    if (MenuManager::getInstance()->getText(MenuManager::MissionTimerText)) {
        MenuManager::getInstance()->setText(
            MenuManager::MissionTimerText, static_cast<const char*>(0), 0);
    }
#endif
}
