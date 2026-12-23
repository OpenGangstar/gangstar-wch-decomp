/*
 * MissionConditionStayWithin
 *
 * Original file: MissionConditionStayWithin.cpp
 * Area:          missions
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of MissionConditionStayWithin.cpp here, in the order they appear in the library.
 */

#include "../core/Sections.h"
#include "IMissionCondition.h"
#include "../hud/MenuManager.h"
#include "../scripting/ScriptManager.h"
#include "../world/LevelObject.h"
#include "../characters/PlayerTest.h"
#include "../vehicles/Vehicle.h"
#include "../app/Application.h"
#include "../persistence/StringManager.h"
#include "MissionTimerText.h"

class MissionConditionStayWithin : public IMissionCondition {
public:
    MissionConditionStayWithin(LevelObject* target, int distance, int timeLimit);
    virtual ~MissionConditionStayWithin();
    virtual bool evaluate(int elapsed);
    virtual void draw();

private:
    LevelObject* target;
    int distanceSquared;
    int timer;
    int timerLimit;
    int timeLimit;
};

void MissionConditionStayWithin::draw()
{
}

MissionConditionStayWithin::MissionConditionStayWithin(LevelObject* target, int distance, int timeLimit)
    : target(target), distanceSquared(0), timer(10000), timerLimit(10000)
{
    ScriptManager::getInstance()->displayOnMinimap(this->target, true, true);
    this->target->showHighlight(1);
    int radius = distance / 100;
    distanceSquared = radius * radius;
    this->timeLimit = timeLimit;
}

bool MissionConditionStayWithin::evaluate(int elapsed)
{
    PlayerTest* player = PlayerTest::GetPlayer();
#if defined(__APPLE__)
    const float distance = player->isInVehicle()
#else
    const float distance = ((player->flags240 & 0x400) && static_cast<SavePositionInterface*>(player)->getVehicle())
#endif
        ? PlayerTest::GetPlayer()->getVehicle()->GetPosition().getDistanceFromSQ(target->GetPosition())
        : PlayerTest::GetPlayer()->GetPosition().getDistanceFromSQ(target->GetPosition());

    if (static_cast<int>(distance / 10000.0f) > distanceSquared) {
        timer -= elapsed;
        if (!MenuManager::getInstance()->getText(MenuManager::StayWithinText))
            MenuManager::getInstance()->setText(MenuManager::StayWithinText,
                Application::GetInstance()->GetStringManager()->getString(timeLimit), 0);
    } else {
        timer = timerLimit;
        if (MenuManager::getInstance()->getText(MenuManager::StayWithinText))
            MenuManager::getInstance()->setText(MenuManager::StayWithinText, static_cast<const char*>(0), 0);
    }

    if (timer != timerLimit) {
        if (timer < 0)
            timer = 0;
        char text[8];
        showMissionTimer(text, timer);
    } else {
        MenuManager::getInstance()->setText(MenuManager::MissionTimerText, static_cast<const char*>(0), 0);
    }
    return timer > 0;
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
static void _GLOBAL__I__ZN26MissionConditionStayWithinC2EP11LevelObjectii() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN26MissionConditionStayWithinC2EP11LevelObjectii;
static void _GLOBAL__I__ZN26MissionConditionStayWithinC2EP11LevelObjectii()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}

MissionConditionStayWithin::~MissionConditionStayWithin()
{
    ScriptManager::getInstance()->displayOnMinimap(target, false, true);
    target->showHighlight(-1);
    MenuManager::getInstance()->setText(MenuManager::MissionTimerText, static_cast<const char*>(0), 0);
    MenuManager::getInstance()->setText(MenuManager::StayWithinText, static_cast<const char*>(0), 0);
}
