/*
 * GSMainMenu
 *
 * Original file: GSMainMenu.cpp
 * Area:          ui
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of GSMainMenu.cpp here, in the order they appear in the library.
 */

#include "../core/Sections.h"
#include "GSMainMenu.h"
#include "../app/Application.h"
#include "../input/TouchScreenBase.h"
#include "../hud/MenuManager.h"
#include "../persistence/SaveGame.h"
#if defined(__APPLE__)
#include "../ai/StateMachine.h"
#include "../app/GSLoading.h"
#include "../audio/SoundManager.h"
#include "../core/EventManager.h"
#include "../persistence/StringManager.h"
#include "../rendering/GS3DStuff.h"
#include "../rendering/RenderFX.h"
#endif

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

#if defined(__APPLE__)
// The iPad has no main menu state: its application switches to GSLoading.
// This file's code (0xa8f00-0xa90bc) is instead the state that the main
// menu's fourth button pushes (vtable 0x4b89a4); its name is not known. It
// shuts the game's subsystems down, runs a full-screen promotion object and
// starts the game again once that is finished.
extern "C" {
void glMatrixMode(unsigned int mode);
void glViewport(int x, int y, int width, int height);
void glEnableClientState(unsigned int array);
void glEnable(unsigned int capability);
// Helpers known only by their retail addresses.
void unknown2230c(int language); // creates the promotion object
bool unknown21bdc();             // whether it has finished
void unknown221f0();             // destroys it
void unknown28dec(EventManager* manager);
void _ZN12EventManager14clearListenersEv(EventManager* manager); // private in EventManager.h
void unknown28de0(EventManager* manager);
extern int unknown4ee228;        // GS3DStuff's loading state
}

struct StateMachineApplicationView { unsigned char beforeStateMachine[0x40]; StateMachine* stateMachine; };

Unknown4b89a4::Unknown4b89a4() {}

Unknown4b89a4::~Unknown4b89a4() {}

void Unknown4b89a4::draw(const StateMachine*) {}

void Unknown4b89a4::update(StateMachine*)
{
    if (!unloaded) {
        unloaded = true;
        Application::GetInstance()->unknown200ac();
    }
    if (unknown21bdc()) {
        unknown221f0();
        glMatrixMode(0x1700);        // GL_MODELVIEW
        glViewport(0, 0, 768, 1024);
        glEnableClientState(0x8074); // GL_VERTEX_ARRAY
        glEnableClientState(0x8076); // GL_COLOR_ARRAY
        glEnableClientState(0x8078); // GL_TEXTURE_COORD_ARRAY
        glEnable(0x0de1);            // GL_TEXTURE_2D
        glEnable(0x0bc0);            // GL_ALPHA_TEST
        glEnable(0x0be2);            // GL_BLEND
        glEnable(0x0b44);            // GL_CULL_FACE
        glEnable(0x0b71);            // GL_DEPTH_TEST
        SoundManager::getInstance()->resumeAllSounds();
        unknown4ee228 = 2;
        reinterpret_cast<const StateMachineApplicationView*>(Application::GetInstance())->stateMachine
            ->switchState<GSLoading>();
    }
}

void Unknown4b89a4::ctor(const StateMachine*)
{
    unloaded = false;
    unknown28dec(Application::GetInstance()->GetEventManager());
    _ZN12EventManager14clearListenersEv(Application::GetInstance()->GetEventManager());
    Application::GetInstance()->SetDrawAll(false);
    MenuManager::getInstance()->popAll(false);
    MenuManager::getInstance();
    RenderFX::ClearFonts(0);
    SoundManager::getInstance()->pauseAllSounds();
    Application::GetInstance()->stopSoundThread();
    GS3DStuff::unload();
    Application::GetInstance()->unknown1f808();
    unknown2230c(Application::GetInstance()->GetStringManager()->currentPack);
}

void Unknown4b89a4::dtor(const StateMachine*)
{
    Application::GetInstance()->unknown1f834();
    unknown28de0(Application::GetInstance()->GetEventManager());
}
#else
void GSMainMenu::draw(const StateMachine*) {}

void GSMainMenu::draw2d(const StateMachine*) {}

void GSMainMenu::update(StateMachine*)
{
    if (!MenuManager::getInstance()->areAnimsEnabled())
        MenuManager::getInstance()->enableAnims(true);
}

void GSMainMenu::dtor(const StateMachine*)
{
    MenuManager::getInstance()->popAll(true);
    Application::GetInstance()->stopSoundThread();
    s_musicPlaying = false;
}

void GSMainMenu::ctor(const StateMachine*)
{
    Application* app = Application::GetInstance();
    app->GetTouchScreen()->clear();
    SaveGame save;
    save.LoadAndApply(SaveGame::GetDefaultFilename());
    MenuManager::getInstance()->push("MainMenu", true);
    app->startSoundThread();
}

GSMainMenu::GSMainMenu() : unknown4(0), unknown8(0), unknown12(0), unknown16(0) {}
#endif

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
static void _GLOBAL__I__ZN10GSMainMenuC2Ev() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN10GSMainMenuC2Ev;
static void _GLOBAL__I__ZN10GSMainMenuC2Ev()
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

#if !defined(__APPLE__)
GSMainMenu::~GSMainMenu() {}
#endif
