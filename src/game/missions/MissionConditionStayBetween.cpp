/*
 * MissionConditionStayBetween
 *
 * Original file: MissionConditionStayBetween.cpp
 * Area:          missions
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of MissionConditionStayBetween.cpp here, in the order they appear in the library.
 */

// Recovered translation-unit SDK and AI startup callbacks.
#include "../core/Sections.h"
#include "../characters/PlayerTest.h"
#include "../vehicles/Vehicle.h"
#include "../hud/SpyGauge.h"
#include "../app/Application.h"
#include "../hud/CHudManager.h"
#include "../core/EventManager.h"
#include "../characters/NPCEvent.h"
#include "../ai/NPC.h"
#include "IMissionCondition.h"
#include "../core/GameEvents.h"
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
static void _GLOBAL__I__ZN27MissionConditionStayBetweenC2EP11LevelObjectff() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN27MissionConditionStayBetweenC2EP11LevelObjectff;
static void _GLOBAL__I__ZN27MissionConditionStayBetweenC2EP11LevelObjectff()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}

class LevelObject;

class MissionConditionStayBetween : public IMissionCondition, public IEventReceiver {
public:
#if defined(__APPLE__)
    // iPad: a second object (stored, unused here) precedes the two distances.
    MissionConditionStayBetween(LevelObject* target, LevelObject* other, float maxDistance, float minDistance);
#else
    MissionConditionStayBetween(LevelObject* target, float maxDistance, float minDistance);
#endif
    virtual ~MissionConditionStayBetween();
    virtual bool evaluate(int elapsed);
    virtual void draw();
    virtual void onEvent(const IEvent* event, const EventManager* manager);

private:
    LevelObject* target;
#if defined(__APPLE__)
    LevelObject* other;
#endif
    float maxDistance;
    float minDistance;
    bool targetEventReceived;
};

void MissionConditionStayBetween::draw()
{
}

void MissionConditionStayBetween::onEvent(const IEvent* event, const EventManager*)
{
    if (event->getEventID() == 16) {
        const EvNPC* npcEvent = static_cast<const EvNPC*>(event);
#if defined(__APPLE__)
        if (npcEvent->getState() == 9 && (npcEvent->getNPC() == target || npcEvent->getNPC() == other))
            targetEventReceived = true;
#else
        if (npcEvent->getState() == 9 && npcEvent->getNPC() == target)
            targetEventReceived = true;
#endif
    }
}

#if defined(__APPLE__)
MissionConditionStayBetween::MissionConditionStayBetween(
    LevelObject* target, LevelObject* other, float maxDistance, float minDistance)
    : target(target), other(other), maxDistance(maxDistance), minDistance(minDistance), targetEventReceived(false)
#else
MissionConditionStayBetween::MissionConditionStayBetween(
    LevelObject* target, float maxDistance, float minDistance)
    : target(target), maxDistance(maxDistance), minDistance(minDistance), targetEventReceived(false)
#endif
{
    Application::GetInstance()->GetHudManager()->useSpyBGInSpyGauge();
    Application::GetInstance()->GetHudManager()->showSpyGauge(true);
    Application::GetInstance()->GetEventManager()->attach(16, this);
    this->target->showHighlight(0);
}

MissionConditionStayBetween::~MissionConditionStayBetween()
{
    Application::GetInstance()->GetHudManager()->showSpyGauge(false);
    Application::GetInstance()->GetEventManager()->detach(16, this);
    target->showHighlight(-1);
}

bool MissionConditionStayBetween::evaluate(int)
{
    if (!target || target->isDead() || targetEventReceived)
        return false;

    PlayerTest* player = PlayerTest::GetPlayer();
    LevelObject* source =
        reinterpret_cast<LevelObject*>(static_cast<SavePositionInterface*>(player));
    if (static_cast<SavePrimaryInterface*>(player)->getVehicle())
        source = static_cast<SavePrimaryInterface*>(player)->getVehicle();

    const irr::core::vector3d<float> sourcePosition = source->GetPosition();
    const irr::core::vector3d<float> targetPosition = target->GetPosition();
#if defined(__APPLE__)
    const float distance = sourcePosition.getDistanceFrom(targetPosition);
#else
    const float distance = (sourcePosition - targetPosition).getLength();
#endif
    if (distance > maxDistance || distance < minDistance)
        return false;

    Application::GetInstance()->GetHudManager()->spyGauge->setPercentage(
        (distance - minDistance) / (maxDistance - minDistance));
    return true;
}
