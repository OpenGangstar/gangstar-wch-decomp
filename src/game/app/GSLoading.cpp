/*
 * GSLoading
 *
 * Original file: GSLoading.cpp
 * Area:          app
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of GSLoading.cpp here, in the order they appear in the library.
 */

#include "../core/Sections.h"
#include "GSLoading.h"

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

GSLoading::GSLoading() {}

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
static void _GLOBAL__I_m_background() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I_m_background;
static void _GLOBAL__I_m_background()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}

GSLoading::~GSLoading() {}

bool GSLoading::isGameLoaded()
{
    return s_bGameLoaded;
}

bool GSLoading::s_bGameLoaded = false;

void GSLoading::setGameLoaded(bool loaded)
{
    s_bGameLoaded = loaded;
}

#include "../core/ASprite.h"
#include "../hud/MenuManager.h"
ASprite* m_background = 0;
static const char loadingInterruptSpriteName[] = "./interrupt.bsprite";
void GSLoading::LoadingResumed()
{
    m_background = new ASprite(loadingInterruptSpriteName);
    m_background->unknown33 = false;
    MenuManager::getInstance()->setText(static_cast<MenuManager::eText>(7), 0x5000, 0);
}

#include "../core/ASprite.h"
#include "../hud/MenuManager.h"

extern ASprite* m_background;

void GSLoading::LoadingPaused()
{
    delete m_background;
    m_background = 0;
    MenuManager::getInstance()->setText(static_cast<MenuManager::eText>(7), static_cast<const char*>(0), 0);
}

#include "../app/Application.h"
#include "../core/ASprite.h"
#include "../hud/MenuManager.h"
#include "../input/TouchScreenBase.h"

extern ASprite* m_background;
static const char loadingSplashSprite[] = "./splash.bsprite";

#if defined(__APPLE__)
void GSLoading::ctor(const StateMachine*)
{
    unknown10 = true;
    Application::GetInstance()->GetTouchScreen()->disable();
    background = new ASprite(loadingSplashSprite);
    background->unknown33 = false;
    step = -2;
    percent = 0;
}
#else
void GSLoading::ctor(const StateMachine*)
{
    Application::GetInstance()->GetTouchScreen()->disable();
    if (!m_background)
        m_background = new ASprite(loadingSplashSprite);
    m_background->unknown33 = false;
    unknown4 = 0;
    unknown8 = 0;
    MenuManager::getInstance()->setText(static_cast<MenuManager::eText>(7), 0x5000, 0);
}
#endif

#include "Application.h"
#include "../hud/MenuManager.h"
#include "../input/TouchScreenBase.h"
#if defined(__APPLE__)
#include "../core/SafeDelete.h"
void GSLoading::dtor(const StateMachine*)
{
    SafeDelete(background);
    MenuManager::getInstance()->setText(static_cast<MenuManager::eText>(7), -1, 0);
    MenuManager::getInstance()->setText(static_cast<MenuManager::eText>(8), static_cast<const char*>(0), 0);
    s_bGameLoaded = false;
    Application::GetInstance()->GetTouchScreen()->clear();
    Application::GetInstance()->GetTouchScreen()->enable();
    MenuManager::freeTexture("splash.bmp");
    MenuManager::freeTexture("splash_final.bmp");
    Application::GetInstance()->startSoundThread();
    MenuManager::getInstance()->showTexts();
}
#else
void GSLoading::dtor(const StateMachine*)
{
    MenuManager::getInstance()->setText(static_cast<MenuManager::eText>(7), -1, 0);
    MenuManager::getInstance()->setText(static_cast<MenuManager::eText>(8), static_cast<const char*>(0), 0);
    s_bGameLoaded = true;
    Application::GetInstance()->GetTouchScreen()->clear();
    Application::GetInstance()->GetTouchScreen()->enable();
}
#endif

#include "../app/Application.h"
#include "../ai/StateMachine.h"
#include "../core/NativeStdio.h"
#include "../hud/MenuManager.h"
#include "../input/TouchScreenBase.h"
#include "../rendering/GS3DStuff.h"

template<> GS3DStuff* StateMachine::switchState<GS3DStuff>() __attribute__((weak));
static const char loadingPercentFormat[] = "%i%%";

#if defined(__APPLE__)
extern "C" void _ZN11Application4InitEv(Application* application);

void GSLoading::unknown51294()
{
    // Retail passes no argument: the iPad's Application::Init takes the device
    // from the application itself.
    _ZN11Application4InitEv(Application::GetInstance());
    MenuManager::getInstance()->setText(static_cast<MenuManager::eText>(7), 0x5000, 0);
}

void GSLoading::update(StateMachine* machine)
{
    Application::GetInstance()->GetTouchScreen()->clear();
    switch (step) {
    case -1:
        unknown51294();
        // Fall through.
    case -2:
        ++step;
        return;
    }
    if (step <= 13) {
        char text[8];
        sprintf(text, loadingPercentFormat, percent);
        MenuManager::getInstance()->setText(static_cast<MenuManager::eText>(8), text, 0);
        step = GS3DStuff::load(step, percent);
        Application::GetInstance()->GetTouchScreen()->clear();
    } else {
        ++step;
    }
    if (step == 17) {
        Application::GetInstance()->SetDrawAll(true);
        machine->switchState<GS3DStuff>();
    }
}
#else
void GSLoading::update(StateMachine* machine)
{
    if (unknown4 <= 13) {
        char text[8];
        sprintf(text, loadingPercentFormat, unknown8);
        MenuManager::getInstance()->setText(static_cast<MenuManager::eText>(8), text, 0);
        unknown4 = GS3DStuff::load(unknown4, unknown8);
        Application::GetInstance()->GetTouchScreen()->clear();
    } else {
        ++unknown4;
    }
    if (unknown4 == 17)
        machine->switchState<GS3DStuff>();
}
#endif

#include "../core/ASprite.h"
#include "../app/Application.h"
#include "../core/VideoDriver.h"
#include "../core/SceneNode.h"
#include "../core/IrrlichtDevice.h"

extern ASprite* m_background;

#if defined(__APPLE__)
void GSLoading::draw(const StateMachine*)
{
    Application::GetInstance()->GetDevice()->getVideoDriver()->beginScene2D();
    background->PaintFrame(0, 0, 1, 0);
    Application::GetInstance()->GetDevice()->getVideoDriver()->endScene2D();
}
#else
void GSLoading::draw(const StateMachine*)
{
    Application::GetInstance()->GetDevice()->getVideoDriver()->beginScene2D();
    m_background->PaintFrame(0, 0, 0, 0);
    m_background->PaintFrame(1, 0, 0, 0);
    int frame = static_cast<int>(static_cast<float>(static_cast<int>(unknown8)) / 5.0f + 2.0f);
    m_background->PaintFrame(frame, 0, 0, 0);
    Application::GetInstance()->GetDevice()->getVideoDriver()->endScene2D();
}
#endif
