/*
 * GSBustedMenu
 *
 * Original file: GSBustedMenu.cpp
 * Area:          ui
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of GSBustedMenu.cpp here, in the order they appear in the library.
 */

#include "../core/Sections.h"
#include "GSBustedMenu.h"
#include "../audio/SoundManager.h"
#include "../ai/StateMachine.h"
#include "../input/TouchScreenBase.h"
#include "MenuDialogs.h"
#include "../combat/WeaponManager.h"
#include "../app/Application.h"
#include "../hud/MenuManager.h"
#include "../hud/CHudManager.h"
#include "../scripting/ScriptManager.h"

#include "../core/LocalStartupStorage.h"

#include "../core/LocalStartupText.h"

void operator delete(void*) throw();
extern "C" {
static void __tcf_4() __attribute__((used));
extern StateMachine _ZZN12StateMachine11getInstanceEvE2sm __attribute__((weak));
static void __tcf_3() __attribute__((used));
}

#include "../ai/AITransitionTables.h"

extern void* __dso_handle;
extern "C" {
int __aeabi_atexit(void*, void (*)(void*), void*);
void* _ZN3irr4core6stringIcNS0_12irrAllocatorIcEEEaSIcEERS4_PKT_(void*, const char*) __attribute__((weak));
}

void GSBustedMenu::draw(const StateMachine*) {}

void GSBustedMenu::draw2d(const StateMachine*) {}

extern "C" {
static void __tcf_4()
{
    irr::scene::quake3::LocalStringStorage& value = irr::scene::quake3::irrEmptyStringc;
    if (!value.reference && value.array && value.array != WCH_LOCAL_INLINE_BUFFER(value))
        ::operator delete(value.array);
}
}

extern "C" {
static void __tcf_3()
{
    _ZZN12StateMachine11getInstanceEvE2sm.~StateMachine();
}
}

void GSBustedMenu::dtor(const StateMachine*)
{
    MenuManager::getInstance()->showTexts();
    Application::GetInstance()->GetHudManager()->show();
    ScriptManager::getInstance()->resume();
}

void GSBustedMenu::ctor(const StateMachine*)
{
    Application::GetInstance()->GetTouchScreen()->clear();
    ScriptManager::getInstance()->pause();
    Application::GetInstance()->GetHudManager()->hide();
    unknown8 = MenuManager::getInstance()->getDepth();
    unknown4 = Application::GetInstance()->GetWeaponManager()->getKeepWeaponsWhenBustedCost();
    MenuManager::getInstance()->hideTexts();
    Menus::ConfirmPayment* dialog = static_cast<Menus::ConfirmPayment*>(MenuManager::getInstance()->getState("CopBribe"));
    dialog->SetMessage(PLATFORM_TEXT_ID(0x305f, 0x3066));
    dialog->SetPrice(unknown4);
    MenuManager::getInstance()->push("CopBribe", false);
}

GSBustedMenu::GSBustedMenu() : unknown8(0) {}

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
static void _GLOBAL__I__ZN12GSBustedMenuC2Ev() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN12GSBustedMenuC2Ev;
static void _GLOBAL__I__ZN12GSBustedMenuC2Ev()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}

void GSBustedMenu::update(StateMachine*)
{
    if (unknown8 < MenuManager::getInstance()->getDepth()) return;
    bool confirmed = static_cast<Menus::Confirm*>(MenuManager::getInstance()->getState("CopBribe"))->Confirmed();
    if (confirmed) {
        SoundManager* sound = SoundManager::getInstance();
#if defined(__APPLE__)
        sound->unknown316fc(214, false, 0, true);
#else
        sound->unknown140 = true;
        sound->playEx(214, 0, false, 1.0f, 0, true, 1.0f, 0);
        sound->unknown140 = false;
#endif
        PlayerTest::GetPlayer()->subCash(unknown4);
    } else {
        SoundManager* sound = SoundManager::getInstance();
#if defined(__APPLE__)
        sound->unknown316fc(219, false, 0, true);
#else
        sound->unknown140 = true;
        sound->playEx(219, 0, false, 1.0f, 0, true, 1.0f, 0);
        sound->unknown140 = false;
#endif
        Application::GetInstance()->GetWeaponManager()->lockAllWeapons();
#if defined(__APPLE__)
        PlayerTest::GetPlayer()->setArmor(0, -1);
#else
        PlayerTest::GetPlayer()->setContextArmor(0);
#endif
    }
    StateMachine::getInstance()->popState();
}

GSBustedMenu::~GSBustedMenu() {}
