/*
 * Revive
 *
 * Original file: Revive.cpp
 * Area:          missions
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of Revive.cpp here, in the order they appear in the library.
 */

#if defined(__APPLE__)
// iPad: retail's unit compiled its own copy of these singletons; the guard
// pointer slots after its data stay (docs/IPAD.md, "Guard slots").
#include "../audio/SoundManager.h"
#include "../ai/StateMachine.h"
#endif
#include "../core/Sections.h"
#include "Revive.h"
#include "WantedLevelManagerSingleton.h"
#include "../characters/AnimObject.h"
#include "WantedLevelManager.h"
#include "../app/Application.h"
#include "../characters/PlayerTest.h"
#include "../hud/CHudManager.h"
#include "../ui/Cash.h"
#include "../combat/WeaponManager.h"
#include "../scripting/ScriptManager.h"
#include "../scripting/Script.h"
#include "../ui/GSBustedMenu.h"
#include "../ui/Message.h"

void Revive::finishCashLostAnims()
{
    cashAnimationTime = 0;
}

void Revive::draw2d()
{
    if (__builtin_expect(state != 3, 0))
        return;
    cashLost->Draw();
    cashRemaining->Draw();
    cash->draw2d();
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
static void _GLOBAL__I__ZN6ReviveC2Eb() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN6ReviveC2Eb;
static void _GLOBAL__I__ZN6ReviveC2Eb()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}

Revive::~Revive()
{
    delete cashLost;
    delete cashRemaining;
    delete cash;
}


Revive::Revive(bool busted)
    : busted(busted), cashAnimationTime(0)
{
    ASprite* sprite = Application::GetInstance()->GetHudManager()->reviveSprite;
    cashLost = new AnimObject;
    cashLost->sprite = sprite;
    cashRemaining = new AnimObject;
    cashRemaining->sprite = sprite;
    unknown12 = 0;
#if defined(__APPLE__)
    cash = new Cash(sprite, 78, 77, 88, 88, 76); // iPad sprite frames +3
#else
    cash = new Cash(sprite, 75, 74, 85, 85, 73);
#endif

    int penalty = 200;
    if (this->busted)
        penalty = (WantedLevelManager::getInstance()->unknown8 + 1) * 50;
    if (penalty > PlayerTest::GetPlayer()->cash)
        penalty = PlayerTest::GetPlayer()->cash;
    cash->SetCash(penalty);
    cash->AlignLeft();
    cash->SetPosition(8, 152);
    PlayerTest::GetPlayer()->subCash(penalty);
    state = 2;
}

template<> GSBustedMenu* StateMachine::pushState<GSBustedMenu>() __attribute__((weak));

#if defined(__APPLE__)
// iPad 1.0.0: the animation-over checks look ahead by the frame's time.
#define REVIVE_IS_ANIM_OVER(animation) (animation)->IsAnimOver(static_cast<float>(elapsed))
#else
#define REVIVE_IS_ANIM_OVER(animation) (animation)->IsAnimOver()
#endif

bool Revive::update(int elapsed)
{
    if (cashAnimationTime > 0)
        cashAnimationTime -= elapsed;

    switch (state) {
    case 0:
        state = 2;
        return false;
    case 2: {
        ScriptManager* scripts = ScriptManager::getInstance();
        if (scripts->isSkipButtonVisible())
            scripts->hideSkipButton();
        if (scripts->findScript(17)->getState() == Script::State2) {
            state = 4;
            return false;
        }

        if (busted) {
            if (scripts->findScript(90)->getState() == Script::State2)
                return false;
            PlayerTest::GetPlayer()->lockSwitchWeapon();
        } else {
            Script* deathScript = scripts->findScript(91);
            Application::GetInstance()->GetWeaponManager()->lockAllWeapons();
            Application::GetInstance()->GetHudManager()->switchWeapon();
#if defined(__APPLE__)
            PlayerTest::GetPlayer()->setArmor(0, -1);
#else
            PlayerTest::GetPlayer()->setContextArmor(0);
#endif
            if (deathScript->getState() == Script::State2)
                return false;
        }

        cashLost->SetAnim(12);
        cashRemaining->SetAnim(13);
        state = 3;
        return false;
    }
    case 3: {
        const int remaining = cash->GetCash();
        if (cashLost->animation == 12 && !REVIVE_IS_ANIM_OVER(cashLost)) {
            if (cashRemaining->animation == 13 && !REVIVE_IS_ANIM_OVER(cashRemaining))
                cashRemaining->Update(elapsed);
            cashLost->Update(elapsed);
            if (REVIVE_IS_ANIM_OVER(cashLost)) {
#if defined(__APPLE__)
                const int text = busted ? 0x3065 : 0x3062;
#else
                const int text = busted ? 0x305e : 0x305b;
#endif
                cashAnimationTime = 2000;
                static_cast<Message*>(Application::GetInstance()->GetHudManager()->message172)
                    ->setMessage(text, cashAnimationTime, static_cast<MenuManager::eText>(9));
                cash->show();
            }
        } else if (cashLost->animation == 14 && !REVIVE_IS_ANIM_OVER(cashLost)) {
            cashLost->Update(elapsed);
            if (REVIVE_IS_ANIM_OVER(cashLost))
                goto finish;
        } else if (cashAnimationTime <= 0) {
            MenuManager::getInstance()->setText(static_cast<MenuManager::eText>(9),
                static_cast<const char*>(0), 0);
            cashLost->SetAnim(14);
        }
        if (remaining != 0)
            return false;
finish:
        PlayerTest::GetPlayer()->unlockSwitchWeapon();
        if (busted && Application::GetInstance()->GetWeaponManager()->getKeepWeaponsWhenBustedCost() > 0) {
            const int cost = Application::GetInstance()->GetWeaponManager()->getKeepWeaponsWhenBustedCost();
            PlayerTest* player = PlayerTest::GetPlayer();
            if (player->isRichAsCroesus() || player->cash >= cost) {
                StateMachine::getInstance()->pushState<GSBustedMenu>();
                return true;
            }
        }
        break;
    }
    case 4:
        PlayerTest::GetPlayer()->setCash(0);
        break;
    default:
        return false;
    }

    Application::GetInstance()->GetWeaponManager()->lockAllWeapons();
#if defined(__APPLE__)
    PlayerTest::GetPlayer()->setArmor(0, -1);
#else
    PlayerTest::GetPlayer()->setContextArmor(0);
#endif
    return true;
}
