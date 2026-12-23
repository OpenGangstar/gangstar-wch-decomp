/*
 * Reward
 *
 * Original file: Reward.cpp
 * Area:          missions
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of Reward.cpp here, in the order they appear in the library.
 */

#include "../core/Sections.h"
#include "Reward.h"
#include "../characters/AnimObject.h"
#include "../scripting/ScriptManager.h"
#include "../ui/Cash.h"
#include "../core/SafeDelete.h"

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
static void _GLOBAL__I__ZN6RewardC2EP7ASpritei() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN6RewardC2EP7ASpritei;
static void _GLOBAL__I__ZN6RewardC2EP7ASpritei()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}

void Reward::setAnim(int id)
{
    currentAnimation = id;
#if defined(__APPLE__)
    // iPad 1.0.0 (0xc7774): the two-argument form, with no frame limit.
    animation->SetAnim(id, 0);
#else
    animation->SetAnim(id);
#endif
}

void Reward::setMessage(int amount, int duration)
{
    if (amount > 0) {
        timer = duration;
        setAnim(rewardAnimation);
        cash->SetCash(amount);
        active = true;
    }
}

void Reward::draw2d() const
{
    if (!ScriptManager::getInstance()->isInCinematic() && active) {
        animation->Draw();
        cash->draw2d();
    }
}

Reward::Reward(ASprite* sprite, int id)
    : HudElement(sprite, -1, true), rewardAnimation(id), timer(-1),
      currentAnimation(-1), countingDown(false), cash(0), active(false)
{
    animation = new AnimObject;
    animation->sprite = sprite;
    animation->SetAnim(-1);
#if defined(__APPLE__)
    // The iPad's HUD sprite has three more frames before the digits.
    cash = new Cash(sprite, 78, 77, 88, 88, 75);
#else
    cash = new Cash(sprite, 75, 74, 85, 85, 72);
#endif
    cash->AlignLeft();
    cash->SetPosition(8, 152);
}

void Reward::update(double elapsed)
{
    if (ScriptManager::getInstance()->isInCinematic())
        return;

    if (countingDown) {
        timer -= elapsed;
        if (timer <= 0) {
            cash->hide();
            active = false;
            setAnim(-1);
            countingDown = false;
        }
    } else if (currentAnimation == rewardAnimation) {
        animation->Update(static_cast<int>(elapsed));
#if defined(__APPLE__)
        if (animation->IsAnimOver(static_cast<float>(elapsed))) {
#else
        if (animation->IsAnimOver()) {
#endif
            cash->show();
            countingDown = true;
        }
    }
}

extern template void SafeDelete<AnimObject>(AnimObject*&);

Reward::~Reward()
{
    SafeDelete(animation);
#if defined(__APPLE__)
    SafeDelete(cash); // out of line on the iPad (0x507b8)
#else
    delete cash;
    cash = 0;
#endif
}
