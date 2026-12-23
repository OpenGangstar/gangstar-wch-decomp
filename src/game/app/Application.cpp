/*
 * Application
 *
 * Original file: Application.cpp
 * Area:          app
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of Application.cpp here, in the order they appear in the library.
 */

#if defined(__APPLE__)
#define WCH_APPLICATION_UNIT // selects the libstdc++ members in Application.h
#include "GSLoading.h" // the real class, before SaveGameInterfaces.h's partial one
#include "../core/IPadList.h"
#endif
#include "../core/Sections.h"
#include "../core/VideoDriver.h"
#include "../input/TouchScreenMouseEvent.h"
#include "Application.h"
#include "../core/ASprite.h"
#include "../core/SafeDelete.h"
#include "../input/CControlManager.h"
#include "../core/VideoDriver.h"
#include "../persistence/SaveGame.h"
#include "../persistence/SaveGameInterfaces.h"
#include "../audio/SoundManager.h"
#include "../vehicles/Vehicle.h"
#include "../core/GameEventMethods.h"
#include "../core/SceneNode.h"
#include "../core/IrrlichtDevice.h"
#include "../core/VideoDriver.h"
#include "../ai/StateMachine.h"

class GSLoading;
// Global state shared with the menu, cutscene and loading code.
int iAdditionMenuDepth;
bool bIsInCutscene;
#if defined(__APPLE__)
extern GSLoading* gsLoading;
extern bool isInterrupt;
#else
GSLoading* gsLoading;
bool isInterrupt;
#endif
CCustomMaterialRenderer* Application::s_materialRenderer = 0;

void Application::GetScreenDimensions(int& width, int& height) const
{
    irr::core::dimension2d<unsigned int> dimensions = device->getVideoDriver()->getScreenSize();
#if defined(__APPLE__)
    // iPad 1.0.0 (0x1f0e0): the screen is used rotated, so the two are swapped.
    width = dimensions.Height;
    height = dimensions.Width;
#else
    width = dimensions.Width;
    height = dimensions.Height;
#endif
}

// Recovered module startup family; storage remains local to this TU.
#include "../core/LocalStartupStorage.h"

#include "../core/LocalStartupText.h"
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

#if defined(__APPLE__)
#include "../core/IPadSdkStartup.h"
// iPad: the current performance profile (0x4f1a2c, 16 bytes) and the far
// values every profile shares. Names of the form unknown<address> are
// placeholders; GS3DStuff.cpp reads both.
struct PerformanceProfile {
    int level;
    int unknown4;
    int unknown8;
    bool lensFlare;
    bool unknown13;
    bool collide;
    __attribute__((__long_call__))
    PerformanceProfile(int level, int second, int third, bool flare, bool fourth, bool collision);
};
struct PerformanceProfileStorage {
    int unknown0[4];
};
extern "C" {
int* unknown4ee028 = 0;
int unknown4ee02c = 0;
PerformanceProfileStorage unknown4f1a2c;
// Sets the default far values. A long call to a function defined here is a plain bl,
// but never a tail call: retail has none here, nor in the two constructors.
__attribute__((__long_call__)) void unknown29e0()
{
    unknown4ee028[0] = 35000;
    unknown4ee028[1] = 30000;
    unknown4ee028[2] = 25000;
    unknown4ee028[3] = 5000;
    unknown4ee028[4] = 2500;
}
static void __tcf_6() __attribute__((used));
static void __tcf_6()
{
    delete[] unknown4ee028;
}
}

PerformanceProfile::PerformanceProfile(int first, int second, int third, bool flare, bool fourth, bool collision)
{
    unknown4ee02c = 5;
    unknown4ee028 = new int[5];
    level = first;
    unknown4 = second;
    unknown8 = third;
    lensFlare = flare;
    unknown13 = fourth;
    collide = collision;
    unknown29e0();
}
#endif

static void __static_initialization_and_destruction_0(int initialize, int priority) __attribute__((used));
static void __static_initialization_and_destruction_0(int initialize, int priority)
{
#if defined(__APPLE__)
    WCH_IPAD_SDK_STARTUP(__tcf_5,
        new (&unknown4f1a2c) PerformanceProfile(2, 2, 3, true, true, true);
        __cxa_atexit(reinterpret_cast<void (*)(void*)>(__tcf_6), 0, &__dso_handle);)
#else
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
#endif
}

extern "C" {
static void _GLOBAL__I_iAdditionMenuDepth() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I_iAdditionMenuDepth;
static void _GLOBAL__I_iAdditionMenuDepth()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}

void Application::SetIsDemoVersion(bool enabled) { demoVersion = enabled; }
bool Application::GetIsDemoVersion() { return demoVersion; }
void __attribute__((noinline)) Application::ReInit(irr::IrrlichtDevice* newDevice) { device = newDevice; }
#if !defined(__APPLE__)
void Application::InitIPhoneFileSystem() {}
#endif
void Application::dumpMonitoredPointers() {}
void Application::SetDrawAll(bool enabled) { drawAll = enabled; }

CCustomMaterialRenderer* Application::GetMaterialRenderer() { return s_materialRenderer; }

void Application::SetDefaultLanguage(int language)
{
    if (static_cast<unsigned int>(language) <= 5)
        defaultLanguage = language;
}

void Application::ReInitWin32(irr::IrrlichtDevice* newDevice) { ReInit(newDevice); }

#if defined(__APPLE__)
extern "C" int usleep(unsigned int);
#endif
void Application::stopSoundThread()
{
    if (soundThreadPlaying) {
        SoundManager::getInstance()->stopLowFpsMusic();
        soundThreadPlaying = false;
#if defined(__APPLE__)
        // iPad waits a second for the music to stop.
        usleep(1000000);
#endif
    }
}

void Application::startSoundThread()
{
    if (soundNeedsInit) {
        SoundManager::getInstance()->init();
        RegisterForUpdate(SoundManager::getInstance());
        Vehicle::RegisterCarSoundsCallbacks();
        soundNeedsInit = false;
    }
    if (!soundThreadPlaying) {
#if defined(__APPLE__)
        SoundManager::getInstance()->playLowFpsMusic(30, true); // iPad music id
#else
        SoundManager::getInstance()->playLowFpsMusic(29, true);
#endif
        soundThreadPlaying = true;
    }
}

namespace stlp_priv {
template<class T> struct _List_node : RegistrationLink {
    T value;
};
}

#include "../core/NativeAllocator.h"
namespace std {
template<> stlp_priv::_List_node<irr::IEventReceiver*>* allocator<stlp_priv::_List_node<irr::IEventReceiver*> >::allocate(unsigned int count, const void* hint) __attribute__((weak));
template<> stlp_priv::_List_node<IUpdatable*>* allocator<stlp_priv::_List_node<IUpdatable*> >::allocate(unsigned int count, const void* hint) __attribute__((weak));
template<> stlp_priv::_List_node<IDrawable*>* allocator<stlp_priv::_List_node<IDrawable*> >::allocate(unsigned int count, const void* hint) __attribute__((weak));

#if defined(__APPLE__)
} // namespace std (the allocator declarations above)
// iPad orders the HUD drawables by layer (0x2057c, weak: reached through a
// pointer); the name is not recovered.
inline bool compareDrawingLayer(IDrawable* first, IDrawable* second)
{
    return first->getDrawingLayer() < second->getDrawingLayer();
}

void Application::UnRegisterForIrrlichtEvents(irr::IEventReceiver* receiver)
{
    if (receiver)
        eventReceivers.remove(receiver);
}

void Application::UnRegisterForDrawingOnHUD(IDrawable* drawable)
{
    if (drawable)
        hudDrawables.remove(drawable);
}

void Application::UnRegisterForDrawingInScene(IDrawable* drawable)
{
    if (drawable)
        sceneDrawables.remove(drawable);
}

void Application::UnRegisterForUpdate(IUpdatable* object)
{
    if (object)
        updatables.remove(object);
}

void Application::RegisterForIrrlichtEvents(irr::IEventReceiver* receiver)
{
    if (receiver)
        eventReceivers.push_back(receiver);
}

void Application::RegisterForDrawingInScene(IDrawable* drawable)
{
    if (drawable)
        sceneDrawables.push_back(drawable);
}

void Application::RegisterForDrawingOnHUD(IDrawable* drawable)
{
    if (drawable) {
        hudDrawables.push_back(drawable);
        hudDrawables.sort(compareDrawingLayer);
    }
}

void Application::RegisterForUpdate(IUpdatable* object)
{
    if (object)
        updatables.push_back(object);
}

#else
// Partial view of the retail STLport list sentinel.
template<class T, class Alloc = allocator<T> > class list {
public:
    void remove(const T& value) __attribute__((weak));
};
}

namespace {
template<class T>
inline void removeRegistration(void* list, T*& object)
{
    if (object)
        static_cast<std::list<T*>*>(list)->remove(object);
}


}

void Application::UnRegisterForIrrlichtEvents(irr::IEventReceiver* receiver)
{
    removeRegistration(&eventReceivers, receiver);
}

void Application::UnRegisterForDrawingOnHUD(IDrawable* drawable)
{
    removeRegistration(&hudDrawables, drawable);
}

void Application::UnRegisterForDrawingInScene(IDrawable* drawable)
{
    removeRegistration(&sceneDrawables, drawable);
}

#include "ApplicationListIterator.h"

void Application::UnRegisterForUpdate(IUpdatable* object)
{
    if (object) {
        typedef stlp_priv::_List_iterator<IUpdatable*, std::_Nonconst_traits<IUpdatable*> > iterator;
        typedef stlp_priv::_List_node<IUpdatable*> Node;
        IUpdatable* const& value = object;
        iterator first(updatables._M_node._M_data.next);
        iterator last(&updatables._M_node._M_data);
        while (first != last) {
            iterator next = first;
            ++next;
            if (value == *first) {
                stlp_priv::RegistrationLink* nextNode = first._M_node->next;
                stlp_priv::RegistrationLink* prevNode = first._M_node->previous;
                Node* node = static_cast<Node*>(first._M_node);
                prevNode->next = nextNode;
                nextNode->previous = prevNode;
                ::operator delete(node);
            }
            first = next;
        }
    }
}

namespace {
template<class T>
inline void appendRegistration(void* list, stlp_priv::RegistrationLink*& tail, T* object)
{
    if (object) {
        typedef stlp_priv::_List_node<T*> Node;
        stlp_priv::RegistrationLink* root = static_cast<stlp_priv::RegistrationLink*>(list);
        Node* node = static_cast<std::allocator<Node>*>(list)->allocate(1, 0);
        node->value = object;
        stlp_priv::RegistrationLink* previous = tail;
        node->next = root;
        node->previous = previous;
        previous->next = node;
        tail = node;
    }
}
}

void Application::RegisterForIrrlichtEvents(irr::IEventReceiver* receiver)
{
    appendRegistration(&eventReceivers, eventReceivers._M_node._M_data.previous, receiver);
}

void Application::RegisterForDrawingInScene(IDrawable* drawable)
{
    appendRegistration(&sceneDrawables, sceneDrawables._M_node._M_data.previous, drawable);
}

void Application::RegisterForDrawingOnHUD(IDrawable* drawable)
{
    appendRegistration(&hudDrawables, hudDrawables._M_node._M_data.previous, drawable);
}

void Application::RegisterForUpdate(IUpdatable* object)
{
    appendRegistration(&updatables, updatables._M_node._M_data.previous, object);
}

#endif

#if !defined(__APPLE__)
void Application::Pause()
{
    stateMachine->sleep();
    if (GSLoading::isGameLoaded()) {
        SaveGame save;
        save.SampleAndSave(SaveGame::GetDefaultFilename());
    }
}

namespace {
const char resumeSpritePath[] WCH_SECTION(".rodata.application_resume_sprite") =
    "./interrupt.bsprite";
const char logoSpritePath[] WCH_SECTION(".rodata.application_logo_sprite") =
    "./gameloft_logo_01.bsprite";
}

void Application::StartGlobalResuming()
{
    resumeElapsed = 0;
    resumeFrame = 0;
    const unsigned int count = device->getVideoDriver()->getTextureManager()->getTextureCount();
    resumeInitialTextureCount = count;
    resumeTextureCount = count;
    if (!resumeSprite) {
        resumeSprite = new ASprite(resumeSpritePath);
        resumeSprite->unknown33 = false;
    }
}

namespace {
inline __attribute__((always_inline)) irr::video::IVideoDriver* beginSpriteFrame(
    irr::IrrlichtDevice* const& device, unsigned int background)
{
    irr::video::IVideoDriver* driver = device->getVideoDriver();
    device->getSceneManager();
    device->getGUIEnvironment();
    driver->setClearColor(irr::video::SColor(255, background, background, background));
    driver->beginScene();
    driver->clearBuffers(3);
    driver->beginScene2D();
    return driver;
}

inline __attribute__((always_inline)) void endSpriteFrame(irr::video::IVideoDriver* driver)
{
    driver->endScene2D();
    driver->endScene();
    driver->swapBuffers(0);
}
}

template void SafeDelete<CControlManager>(CControlManager*&);

extern "C" int sWindowWidth;

void Application::LogoDraw()
{
    irr::video::IVideoDriver* driver = beginSpriteFrame(device, 255);
    logoSprite->PaintFrame(0, sWindowWidth / 3, 165, 0);
    endSpriteFrame(driver);
}

void Application::GlobalResumingDraw()
{
    irr::video::IVideoDriver* driver = beginSpriteFrame(device, 0);
    resumeSprite->PaintFrame(0, 0, 0, 0);
    resumeSprite->PaintFrame(1, 0, 0, 0);
    resumeSprite->PaintFrame(2 + 20 * resumeElapsed / resumeTextureCount, 0, 0, 0);
    endSpriteFrame(driver);
}

void Application::StartLogo()
{
    logoFrame = 0;
    logoFrameCount = 100;
    logoSprite = new ASprite(logoSpritePath);
    logoSprite->unknown33 = false;
}

void Application::LogoUpdate()
{
    if (logoFrame < logoFrameCount) {
        LogoDraw();
        if (++logoFrame == logoFrameCount) {
            delete logoSprite;
            logoSprite = 0;
        }
    }
}

namespace std {
template<class T> struct less;
template<class First, class Second> struct pair;
template<class Key, class Value, class Compare, class Alloc>
class map {
public:
    template<class Lookup> Value& operator[](const Lookup& key) __attribute__((weak));
};
}

namespace stlp_priv {
template<class Pair> struct _Select1st;
template<class Pair> struct _MapTraitsT;
template<class Key, class Compare, class Pair, class Select, class Traits, class Alloc>
class _Rb_tree {
public:
    unsigned int erase_unique(const Key& key) __attribute__((weak));
};
}

namespace {
typedef std::pair<void* const, const char*> MonitoredPointerEntry;
typedef std::allocator<MonitoredPointerEntry> MonitoredPointerAllocator;
typedef std::map<void*, const char*, std::less<void*>, MonitoredPointerAllocator> MonitoredPointerMap;
typedef stlp_priv::_Rb_tree<void*, std::less<void*>, MonitoredPointerEntry,
    stlp_priv::_Select1st<MonitoredPointerEntry>, stlp_priv::_MapTraitsT<MonitoredPointerEntry>,
    MonitoredPointerAllocator> MonitoredPointerTree;
}

namespace std {
template<> template<>
const char*& map<void*, const char*, less<void*>, MonitoredPointerAllocator>::operator[]<void*>(
    void* const& key) __attribute__((weak));
}

void Application::stopMonitoring(void* pointer)
{
    reinterpret_cast<MonitoredPointerTree*>(&monitoredPointers)->erase_unique(pointer);
}

void Application::startMonitoring(void* pointer, const char* name)
{
    (*reinterpret_cast<MonitoredPointerMap*>(&monitoredPointers))[pointer] = name;
}

#endif

// Historical partial-interface note, superseded by the recovery below.
// Observed IEvent-derived interface only; payload layout is not asserted.
// Native event payload recovered from Application::OnEvent.
class EvMouseMove : public IEvent {
public:
    // Payload recovered from the native event translation path.
    EvMouseMove(short a, short b) : IEvent(1), x(a), y(b) {}
    short x, y;
    virtual ~EvMouseMove() __attribute__((used)) {}
};

// Historical partial-interface note, superseded by the recovery below.
// Observed deletion interface only; payload and allocation extent remain unrecovered.
// Do not instantiate this partial event interface.
// Native keyboard payload; the trailing byte is initialized false.
class EvKeyboard : public IEvent {
public:
    // Payload recovered from the native event translation path.
    #if defined(__APPLE__)
    // The iPad takes the key first and passes the last byte in.
    EvKeyboard(int b, wchar_t a, bool c, bool d, bool e, bool f = false)
        : IEvent(0), character(a), key(b), pressed(c), shift(d), control(e), unknown19(f) {}
#else
    EvKeyboard(wchar_t a, int b, bool c, bool d, bool e)
        : IEvent(0), character(a), key(b), pressed(c), shift(d), control(e), unknown19(false) {}
#endif
    wchar_t character;
    int key;
    bool pressed, shift, control, unknown19;
    virtual ~EvKeyboard() __attribute__((used)) {}
};

// Historical partial-interface note, superseded by the recovery below.
// Observed event hierarchy only; no payload extent is asserted.
// Native wheel payload; the float input is converted before construction.
class EvMouseWheel : public IEvent {
public:
    // Payload recovered from the native event translation path.
    explicit EvMouseWheel(int a) : IEvent(3), delta(a) {}
    int delta;
    virtual ~EvMouseWheel() __attribute__((used)) {}
};

// Historical partial-interface note, superseded by the recovery below.
// Partial event interface only; mouse-button payload remains unrecovered.
// Native button payload with 16-bit coordinate storage.
class EvMouseButton : public IEvent {
public:
    // Payload recovered from the native event translation path.
    EvMouseButton(int a, bool b, short c, short d) : IEvent(2), button(a), pressed(b), x(c), y(d) {}
    int button;
    bool pressed;
    short x, y;
    virtual ~EvMouseButton() __attribute__((used)) {}
};

#if !defined(__APPLE__)
bool Application::IsLogoOver()
{
    bool playing;
    if (logoFrame < logoFrameCount)
        playing = true;
    else
        playing = false;
    return !playing;
}

bool Application::IsGlobalResumingOver()
{
    bool resuming;
    if(resumeElapsed<resumeTextureCount)
        resuming=true;
    else
        resuming=false;
    return !resuming;
}

#include "../input/TouchScreenMouseEvent.h"
#include "../ui/MainMenu.h"
#include "../hud/MenuManager.h"
extern "C" int __android_log_print(int, const char*, const char*, ...);
static const char key_tag[] WCH_SECTION(".rodata.application_key_tag") = "@d.d";
static const char key_back[] WCH_SECTION(".rodata.application_key_back") = "------------------------appKeyReleased: TYPE_KEY_BACK:%d";
static const char key_igm[] WCH_SECTION(".rodata.application_key_igm") = "------------------------appKeyReleased:TYPE_KEY_TO_IGM%d";
static const char key_mm[] WCH_SECTION(".rodata.application_key_mm") = "------------------------appKeyReleased:TYPE_KEY_TO_MM%d";
static const char key_device[] WCH_SECTION(".rodata.application_key_device") = "------------------------appKeyReleased:TYPE_KEY_TO_DEVICE%d";
static const char key_post[] WCH_SECTION(".rodata.application_key_post") = "------------------------appKeyReleased:TYPE_KEY_TO_DEVICE:postEventFromUser";
static const char key_main[] WCH_SECTION(".rodata.application_key_main") = "MainMenu";
void Application::ProcessKeyEvent(bool pressed, int type)
{
    irr::SEvent event;
    if (pressed) {
        event.type = irr::SEvent::MouseInputEvent;
        event.mouse.event = irr::SEvent::LeftPressed;
    } else {
        event.type = irr::SEvent::MouseInputEvent;
        event.mouse.event = irr::SEvent::LeftReleased;
    }
    if (type == 1) {
        __android_log_print(4, key_tag, key_back, !pressed);
        event.mouse.x = 20;
        event.mouse.y = 313;
        device->postEventFromUser(event);
    } else if (type == 2) {
        __android_log_print(4, key_tag, key_igm, !pressed);
        event.mouse.x = 33;
        event.mouse.y = 33;
        device->postEventFromUser(event);
    } else if (type == 3) {
        __android_log_print(4, key_tag, key_mm, !pressed);
        event.mouse.x = 66;
        event.mouse.y = 240;
        device->postEventFromUser(event);
    } else if (type == 4) {
        if (pressed) {
            __android_log_print(4, key_tag, key_device, 0);
        } else {
            __android_log_print(4, key_tag, key_device, 1);
            static_cast<Menus::MainMenu*>(MenuManager::getInstance()->getState(key_main))->SetPause(true);
        }
        return;
    }
    __android_log_print(4, key_tag, key_post);
}

#include "../hud/MenuManager.h"

extern "C" void nativeNotifyPause();

void Application::appKeyReleased(int key)
{
    if (stateMachine->states.back()->isKindOf(19) || bIsInCutscene)
        return;
    lastPressedKey = -1;
    if (key == 82) {
        if (stateMachine->states.back()->isKindOf(16)) {
            if (MenuManager::getInstance()->getDepth() - iAdditionMenuDepth <= 1)
                ProcessKeyEvent(false, 1);
        } else if (stateMachine->states.back()->isKindOf(1)) {
            ProcessKeyEvent(false, 2);
        }
    } else if (key == 4) {
        if (stateMachine->states.back()->isKindOf(16)) {
            if (MenuManager::getInstance()->getDepth() - iAdditionMenuDepth > 1)
                ProcessKeyEvent(false, 1);
            else
                ProcessKeyEvent(false, 3);
        } else if (stateMachine->states.back()->isKindOf(18)) {
            if (MenuManager::getInstance()->getDepth() - iAdditionMenuDepth > 1)
                ProcessKeyEvent(false, 1);
            else
                ProcessKeyEvent(false, 4);
        } else if (stateMachine->states.back()->isKindOf(1)) {
            ProcessKeyEvent(false, 2);
        } else if (stateMachine->states.back()->isKindOf(23)) {
            ProcessKeyEvent(false, 1);
        } else if (stateMachine->states.back()->isKindOf(22)) {
            ProcessKeyEvent(false, 1);
        } else if (stateMachine->states.back()->isKindOf(21)) {
            nativeNotifyPause();
        }
    }
}

#include "../hud/MenuManager.h"

void Application::appKeyPressed(int key)
{
    if (bIsInCutscene || lastPressedKey == key)
        return;
    lastPressedKey = key;
    if (key == 82) {
        if (stateMachine->states.back()->isKindOf(16)) {
            if (MenuManager::getInstance()->getDepth() - iAdditionMenuDepth <= 1)
                ProcessKeyEvent(true, 1);
        } else if (stateMachine->states.back()->isKindOf(1)) {
            ProcessKeyEvent(true, 2);
        }
    } else if (key == 4) {
        if (stateMachine->states.back()->isKindOf(16)) {
            if (MenuManager::getInstance()->getDepth() - iAdditionMenuDepth > 1)
                ProcessKeyEvent(true, 1);
            else
                ProcessKeyEvent(true, 3);
        } else if (stateMachine->states.back()->isKindOf(18)) {
            if (MenuManager::getInstance()->getDepth() - iAdditionMenuDepth > 1)
                ProcessKeyEvent(true, 1);
            else
                ProcessKeyEvent(true, 4);
        } else if (stateMachine->states.back()->isKindOf(1)) {
            ProcessKeyEvent(true, 2);
        } else if (stateMachine->states.back()->isKindOf(23)) {
            ProcessKeyEvent(true, 1);
        } else if (stateMachine->states.back()->isKindOf(22)) {
            ProcessKeyEvent(true, 1);
        }
    }
}


extern "C" int __android_log_print(int priority, const char* tag, const char* format, ...);

void Application::GlobalResumingUpdate()
{
    __android_log_print(4, "DINH.LETAN", "GlobalResumingUpdate:m_intStepTotal :%D ", resumeTextureCount);
    if (resumeElapsed < resumeTextureCount) {
        __android_log_print(4, "DINH.LETAN", "GlobalResumingUpdate:m_intSubStep :%D ", resumeFrame);
        if (stateMachine->states.back()->isKindOf(21)) {
            if (resumeFrame == 3)
                device->getVideoDriver()->getTextureManager()->reloadAllTextures();
        } else {
            device->getVideoDriver()->getTextureManager()->reloadTexture(resumeFrame);
        }
        ++resumeFrame;
        ++resumeElapsed;
        GlobalResumingDraw();
        if (resumeElapsed >= resumeTextureCount) {
            __android_log_print(4, "DINH.LETAN", "m_intStep == m_intStepTotal:m_intSubStep :%D ", resumeFrame);
            delete resumeSprite;
            resumeSprite = 0;
            if (stateMachine->states.back()->isKindOf(18)
                || stateMachine->states.back()->isKindOf(21))
        #if defined(__APPLE__)
        SoundManager::getInstance()->playLowFpsMusic(30, true); // iPad music id
#else
        SoundManager::getInstance()->playLowFpsMusic(29, true);
#endif
        }
    }
}


extern "C" int __android_log_print(int priority, const char* tag, const char* format, ...);
static const char applicationUpdateLoop[] WCH_SECTION(".rodata.application_update_loop") = "Loop @@@@@@@@@@@@@@@@@@@@";
static unsigned int s_frameUpdateStart;
static float s_frameTotalUpdateTime;
static unsigned int s_frameUpdateCount;
static float s_frameUpdateTime;

void Application::Update()
{
    if (!IsGlobalResumingOver()) {
        GlobalResumingUpdate();
        __android_log_print(4, "DINH.LETAN", applicationUpdateLoop);
        return;
    }
    irr::ITimer* timer = device->getTimer();
    unsigned int now = timer->getRealTime();
    if (!s_frameUpdateStart)
        s_frameUpdateStart = now;
    StateBase* state = stateMachine->states.back();
    _Update(now - lastUpdateTime);
    if (stateMachine->states.back() == state)
        _Draw();
    lastUpdateTime = now;
    s_frameTotalUpdateTime += static_cast<float>(timer->getRealTime() - now);
    ++s_frameUpdateCount;
    if (s_frameTotalUpdateTime >= 1500.0f) {
        s_frameUpdateTime = s_frameTotalUpdateTime / s_frameUpdateCount;
        s_frameUpdateStart = 0;
        s_frameUpdateCount = 0;
        s_frameTotalUpdateTime = 0.0f;
    }
}

#include "../hud/CHudManager.h"
#include "../core/NativeStdio.h"
static const char numberFormat[] WCH_SECTION(".rodata.application_number_format") = "%i";
void Application::displayNumberWithHUDSprite(int number, int horizontalAlign, int verticalAlign, const char* format)
{
    static const int frames[10] = {96,87,88,89,90,91,92,93,94,95};
    ASprite* sprite = hudManager->reviveSprite;
    if (!sprite)
        return;
    if (number < 0)
        number = 0;
    char buffer[12];
    if (format)
        sprintf(buffer,format,number);
    else
        sprintf(buffer,numberFormat,number);
    int width,height;
    GetScreenDimensions(width,height);
    if (verticalAlign < 0)
        height = 4;
    else if (verticalAlign > 0)
        height = height - 4 - sprite->GetFrameHeight(96);
    else
        height = (height - sprite->GetFrameHeight(96))/2;
    int textWidth = 0;
    int i = 0;
    char digit;
    while ((digit = buffer[i]) != 0) {
        textWidth += sprite->GetFrameWidth(frames[digit-'0']);
        ++i;
    }
    if (horizontalAlign < 0)
        width = 4;
    else if (horizontalAlign > 0)
        width = width-4-textWidth;
    else
        width = (width-textWidth)/2;
    i = 0;
    while ((digit = buffer[i]) != 0) {
        int frame = frames[digit-'0'];
        sprite->PaintFrame(frame,width,height,0);
        width += sprite->GetFrameWidth(frame);
        ++i;
    }
}


#include "../input/TouchScreenBase.h"
#include "../hud/CHudManager.h"
#include "../hud/MenuManager.h"
#include "../ui/GSInGameMenu.h"

template<> GSInGameMenu* StateMachine::pushState<GSInGameMenu>() __attribute__((weak));
extern int needInterruptReload;
static bool isFirstTime = true;
static const char applicationResumeTag[] WCH_SECTION(".rodata.application_resume_tag") = "m_stateMachine->wakeup();";
static const char applicationResumeMessage[] WCH_SECTION(".rodata.application_resume_message") = "m_stateMachine->wakeup() 111111111111111";
static const char applicationResumeMap[] WCH_SECTION(".rodata.application_resume_map") = "Map";

void Application::Resume()
{
    if (isFirstTime) {
        isFirstTime = false;
    } else if (needInterruptReload) {
        device->getVideoDriver()->getTextureManager()->unloadAllTextures();
        device->reinitDriver();
        if (!stateMachine->states.back()->isKindOf(21))
            StartGlobalResuming();
        StartGlobalResuming();
        if (stateMachine->states.back()->isKindOf(21))
            MenuManager::getInstance()->preloadGlyphs(true);
        needInterruptReload = 0;
    }

    if (PlayerTest::GetPlayer() && !(PlayerTest::GetPlayer()->flags240 & 1)
        && !hudManager->isLocked())
        PlayerTest::GetPlayer()->Stop();
    lastUpdateTime = device->getTimer()->getRealTime();
    touchScreen->clear();
    stateMachine->wakeup();
    __android_log_print(4, applicationResumeTag, applicationResumeMessage);
    if (hudManager->isMinimapVisible() && !hudManager->isLocked()) {
        stateMachine->pushState<GSInGameMenu>();
    } else if (MenuManager::getInstance()->isInGameMenu()) {
        MenuManager::getInstance()->popTo(applicationResumeMap, false, true);
    } else if (IsGlobalResumingOver()) {
        SoundManager::getInstance()->resumeAllSounds();
    }
}
#endif

Application* Application::GetInstance()
{
    static Application app;
    return &app;
}

#if defined(__APPLE__)
#include "../core/ASprite.h"
#include "../core/CCustomMaterialRenderer_VERTEX_COLOR_ALPHA.h"
#include "../core/EventManager.h"
#include "../core/FactoryFileSystem.h"
#include "../core/MemHint.h"
#include "../combat/WeaponManager.h"
#include "../hud/CHudManager.h"
#include "../hud/MenuManager.h"
#include "../input/AccelerometerBase.h"
#include "../input/TouchScreenIPhone.h"
#include "../meta/Achievements.h"
#include "../persistence/FileManager.h"
#include "../persistence/FileSystemIPhone.h"
#include "../persistence/StringManager.h"
#include "../rendering/GS3DStuff.h"
#include "../scripting/ScriptManager.h"
#include "../ui/GSInGameMenu.h"
#include "../ui/GSMainMenu.h"
#include "../ui/Preferences.h"
#include "../input/AnalogStick.h"
#include "../missions/SideMissionManager.h"

// The iPad application (0x1f11c-0x20490). Helpers called unknownXXXX are
// known only by their retail addresses.
extern "C" void unknown28dec(EventManager* manager);
extern "C" void unknown64c78(MiniMap* map, float horizontal, float vertical);
extern "C" void menuManagerTearDown(MenuManager* manager)
    __asm__("__ZN11MenuManager8tearDownEv");
int unknown4ee034 = 0;
extern "C" int unknown4ee234;
extern "C" bool unknown4ee140;
extern "C" int sprintf(char* buffer, const char* format, ...);
extern "C" void srand(unsigned int seed);

// -1 until the first frame runs the movie; the frame loop sets it to 1.
int unknown4ee024 = -1;

class AccelerometerIPhone : public AccelerometerBase {
public:
    AccelerometerIPhone();
    virtual ~AccelerometerIPhone();
    virtual void moved(float x, float y, float z);
};

// The iPad's event manager is 60 bytes and its touch screen 444; the class
// headers have the Android extents.
struct EventManagerExtent {};
inline void* operator new(unsigned long, EventManagerExtent) { return ::operator new(60); }
struct TouchScreenExtent {};
inline void* operator new(unsigned long, TouchScreenExtent) { return ::operator new(444); }

namespace {
// The iPad's vtable slot 12 of StateBase takes no argument (StateBase.h has
// the Android isKindOf(int) there).
class StateBaseView {
public:
    virtual void unknown0(); virtual void unknown1(); virtual void unknown2(); virtual void unknown3();
    virtual void unknown4(); virtual void unknown5(); virtual void unknown6(); virtual void unknown7();
    virtual void unknown8(); virtual void unknown9(); virtual void unknown10(); virtual void unknown11();
    virtual bool unknown12();
};

// MenuManager's four cursors (+0x78).
struct MenuCursorsView {
    unsigned char unknown0[0x78];
    struct { float x, y; int unknown8; int pressed; } cursors[4];
};
}

void Application::unknown1f11c(float& horizontal, float& vertical) const
{
    int width, height;
    GetScreenDimensions(width, height);
    horizontal = width / 1024.0f;
    vertical = height / 768.0f;
}

void Application::Pause()
{
    if (unknown4ee024 <= 0)
        return;
    MenuCursorsView* menu = reinterpret_cast<MenuCursorsView*>(MenuManager::getInstance());
    for (int i = 0; i < 4; ++i) {
        menu->cursors[i].x = menu->cursors[i].y = -1.0f;
        menu->cursors[i].pressed = 0;
    }
    if (touchScreen)
        touchScreen->clear();
    if (stateMachine)
        stateMachine->sleep();
    if (GSLoading::isGameLoaded()) {
        SaveGame save;
        save.SampleAndSave(SaveGame::GetDefaultFilename());
    }
    isInterrupt = true;
    if (SoundManager::s_soundManager)
        SoundManager::getInstance()->_beginInterruption();
}

void Application::_Update(int elapsed)
{
    ++frameCount;
    unknown4ee034 = elapsed;
    if (!gsLoading) {
        for (std::list<IUpdatable*>::iterator i = updatables.begin(); i != updatables.end(); ++i)
            (*i)->update(elapsed);
    }
    stateMachine->update(elapsed);
    if (reinterpret_cast<StateBaseView*>(stateMachine->states.back())->unknown12())
        return;
    MenuManager::getInstance();
    if (!gsLoading)
        MenuManager::getInstance()->update(stateMachine);
    device->getVideoDriver();
    device->getSceneManager()->getParameters();
}

void Application::_Draw()
{
    if (gsLoading)
        return;
    if (!stateMachine->isDrawable())
        return;
    irr::video::IVideoDriver* driver = device->getVideoDriver();
    irr::scene::ISceneManager* scene = device->getSceneManager();
    device->getGUIEnvironment();
    driver->setClearColor(irr::video::SColor(255, 0, 0, 0));
    driver->beginScene();
    driver->clearBuffers(3);
    scene->update(-123456.0f, false);
    if (drawAll)
        scene->drawAll(0);
    for (std::list<IDrawable*>::iterator i = sceneDrawables.begin(); i != sceneDrawables.end(); ++i)
        (*i)->draw();
    driver->beginScene2D();
    for (std::list<IDrawable*>::iterator i = hudDrawables.begin(); hudDrawables.end() != i; ++i) // operand order of the retail compare
        (*i)->draw2d();
    stateMachine->draw2d();
    ScriptManager::getInstance()->draw();
    SideMissionManager::draw();
    driver->draw2DRectangle(irr::video::SColor(0x1010101), irr::core::rect<int>(0, 0, 1, 1), 0);
    driver->endScene2D();
    MenuManager::getInstance()->draw(StateMachine::getInstance());
    driver->beginScene2D();
    if (unknown4ee234) {
        int width, height;
        GetScreenDimensions(width, height);
        driver->draw2DRectangle(irr::video::SColor(0xff000000), irr::core::rect<int>(0, 0, width, height), 0);
    }
    driver->endScene2D();
    driver->endScene();
    driver->swapBuffers(0);
}

void Application::InitIPhoneFileSystem()
{
    fileSystem = new FileSystemIPhone;
}

void Application::unknown1f808()
{
    SafeDelete(controlManager);
    UnRegisterForUpdate(eventManager);
    SafeDelete(eventManager);
}

void Application::unknown1f834()
{
    if (!eventManager) {
        eventManager = new (EventManagerExtent()) EventManager;
        RegisterForUpdate(eventManager);
    }
    if (!controlManager)
        controlManager = new CControlManager;
}

void Application::unknown1f890()
{
    stateMachine = StateMachine::getInstance();
    RegisterForDrawingInScene(stateMachine);
    eventManager = new (EventManagerExtent()) EventManager;
    RegisterForUpdate(eventManager);
    lastUpdateTime = device->getTimer()->getRealTime();
    srand(lastUpdateTime);
    targetFrameRate = 60;
#if defined(__APPLE__)
    stateMachine->switchState<GSLoading>(); // 0x20edc
#else
    stateMachine->switchState<GSMainMenu>();
#endif
}

void Application::unknown1f910(irr::IrrlichtDevice* newDevice)
{
    device = newDevice;
    newDevice->getFileSystem()->changeWorkingDirectoryTo(fileSystem->getResourcesPath());
    newDevice->setEventReceiver(this);
    irr::core::matrix4 transform;
    transform.setTranslation(irr::core::vector3d<float>(-0.375f, -0.375f, 0.0f));
    ASprite::s_global_transform = transform;
}

void Application::InitIPhone(irr::IrrlichtDevice* newDevice, float left, float top, float right, float bottom)
{
    touchScreen = new (TouchScreenExtent()) TouchScreenIPhone(left, top, right, bottom);
    accelerometer = new AccelerometerIPhone;
    RegisterForUpdate(touchScreen);
    RegisterForUpdate(accelerometer);
    unknown1f910(newDevice);
}

void Application::Quit()
{
    Preferences preferences;
    preferences.SampleAndSave(Preferences::GetDefaultFilename());
    stopSoundThread();
    unknown28dec(eventManager);
    if (!unknown4ee140) {
        SaveGame save;
        save.SampleAndSave(SaveGame::GetDefaultFilename());
    }
    UnRegisterForUpdate(SoundManager::getInstance());
    AchievementManager::s_achievementManager->clear();
    if (stateMachine)
        while (static_cast<int>(stateMachine->states.size()) > 0)
            stateMachine->popState();
    GS3DStuff::tearDown();
    SafeDelete(reinterpret_cast<AnalogStick*&>(unknown60)); // retail calls the analog stick's copy (0x206e4)
    delete[] static_cast<char*>(unknown52);
    unknown52 = 0;
    SafeDelete(accelerometer);
    SafeDelete(touchScreen);
    SafeDelete(fileSystem);
    SafeDelete(controlManager);
    SafeDelete(hudManager);
    SafeDelete(weaponManager);
    SafeDelete(stringManager);
    SafeDelete(eventManager);
    Vehicle::UnRegisterCarSoundsCallbacks();
    if (s_materialRenderer && !s_materialRenderer->drop())
        SafeDelete(s_materialRenderer);
    FileManager::Destroy();
    SafeDelete(promotion);
}

Application::Application()
    : fileSystem(0), touchScreen(0), accelerometer(0), unknown52(0), unknown60(0), stateMachine(0),
      controlManager(0), hudManager(0), weaponManager(0), defaultLanguage(0), unknown96(0.0f),
      unknown100(0), drawAll(false), soundNeedsInit(true), soundThreadPlaying(false)
{
    frameCount = 0;
    eventManager = 0;
    controlManager = 0;
}

Application::~Application()
{
    device->drop();
}

namespace {
inline void scrollMap(CHudManager* hud, float amount)
{
    if (hud->minimap)
        unknown64c78(hud->minimap, amount * 0.2f, 0.0f);
}

enum InputEventKind { KeyInputEvent = 2 };
// The iPad's mouse event kinds.
enum MouseInputKind { MiddlePressed = 2, MiddleReleased = 5, MouseWheel = 7 };

struct KeyInputEventView {
    int type;
    unsigned char unknown4[4];
    wchar_t character;
    int key;
    bool pressed;
    bool shift;
    bool control;
};
}

bool Application::OnEvent(const irr::SEvent& event)
{
    bool handled = false;
    for (std::list<irr::IEventReceiver*>::iterator i = eventReceivers.begin(); i != eventReceivers.end(); ++i)
        handled |= (*i)->OnEvent(event);
    if (event.type == KeyInputEvent) {
        const KeyInputEventView& key = reinterpret_cast<const KeyInputEventView&>(event);
        if (key.character == L'b' && key.pressed)
            device->getVideoDriver()->setOption(128, !device->getVideoDriver()->getOption(128));
        eventManager->raise(EvKeyboard(key.key, key.character, key.pressed, key.shift, key.control, false));
        return true;
    } else if (event.type == irr::SEvent::MouseInputEvent) {
        switch (event.mouse.event) {
        case MouseWheel: {
            eventManager->raise(EvMouseWheel(static_cast<int>(event.mouse.wheel)));
            scrollMap(GetInstance()->hudManager, event.mouse.wheel);
            break;
        }
        case MiddlePressed:
        case MiddleReleased:
            eventManager->raise(EvMouseButton(1, event.mouse.event == MiddlePressed,
                                     event.mouse.x, event.mouse.y));
            break;
        }
        return true;
    }
    return handled;
}

void Application::Resume()
{
    if (unknown4ee024 <= 0)
        return;
    if (PlayerTest::GetPlayer() && !(PlayerTest::GetPlayer()->flags240 & 1)
        && !hudManager->isLocked())
        PlayerTest::GetPlayer()->Stop();
    lastUpdateTime = device->getTimer()->getRealTime();
    if (touchScreen)
        touchScreen->clear();
    stateMachine->wakeup();
    isInterrupt = false;
    SoundManager::getInstance()->_endInterruption();
    if (hudManager->isMinimapVisible() && !hudManager->isLocked()) {
        stateMachine->pushState<GSInGameMenu>();
    } else if (MenuManager::getInstance()->isInGameMenu()) {
        MenuManager::getInstance()->popTo("Map", false, true);
    } else if (!gsLoading && !SoundManager::getInstance()->unknown144) {
        SoundManager::getInstance()->resumeAllSounds();
    }
}

void Application::unknown200ac()
{
    SafeDelete(controlManager);
    SafeDelete(weaponManager);
    SafeDelete(stringManager);
    ScriptManager::getInstance()->unload();
    UnRegisterForUpdate(hudManager);
    SafeDelete(hudManager);
    AchievementManager::s_achievementManager->clear();
    menuManagerTearDown(MenuManager::getInstance());
    FileManager::Destroy();
}

void Application::Init()
{
    if (!s_materialRenderer)
        s_materialRenderer = new (irr::DefaultMemHint) CCustomMaterialRenderer_VERTEX_COLOR_ALPHA(
            static_cast<irr::video::CCommonGLDriver*>(device->getVideoDriver()));
    if (!controlManager)
        controlManager = new CControlManager;
    weaponManager = new WeaponManager;
    stringManager = new StringManager;
    stringManager->loadPack(defaultLanguage);
    stringManager->switchPack(defaultLanguage);
    stringManager->loadStyles("./TextStyles.gmap");
    hudManager = new CHudManager;
    ScriptManager::getInstance()->setup();
    char version[16];
    // The second terminator is retail's: it keeps the format out of the
    // string-literal section (0x44ac3c is in __const).
    sprintf(version, "%i.%i.%ij\0", 1, 0, 0);
    promotion = new Unknownb8468;
    promotion->unknownb8470(GetInstance()->stringManager->currentPack, version);
    RegisterForUpdate(hudManager);
    AchievementManager* achievements = AchievementManager::s_achievementManager;
    achievements->load("./Achievements.gmap");
    achievements->init();
    FileManager::Init();
    MenuManager::getInstance()->setup(defaultLanguage == 5);
    Preferences preferences;
    if (!preferences.LoadAndApply(Preferences::GetDefaultFilename())) {
        MenuManager::getInstance()->enableAsianFont(defaultLanguage == 5);
        MenuManager::getInstance()->preloadGlyphs(true);
    }
}

void Application::Update()
{
    static unsigned int start;
    static float total;
    static unsigned int frames;
    static float average;
    irr::ITimer* timer = device->getTimer();
    const unsigned int now = timer->getRealTime();
    if (!start)
        start = now;
    StateBase* state = stateMachine->states.back();
    _Update(now - lastUpdateTime);
    StateBase* current = stateMachine->states.back(); // named: keeps the retail compare's operand order
    if (state == current)
        _Draw();
    lastUpdateTime = now;
    const unsigned int elapsed = timer->getRealTime() - now;
    total += elapsed;
    ++frames;
    if (total >= 1500.0f) {
        average = total / frames;
        frames = 0;
        start = 0;
        total = 0.0f;
    }
}
#else
Application::~Application()
{
}

#include "../persistence/FileSystemWin32.h"
#include "../input/TouchScreenWin32.h"
#include "../input/AccelerometerWin32.h"
#include "../ui/OptionGameSettings.h"

void Application::InitWin32(irr::IrrlichtDevice* newDevice)
{
    fileSystem = new FileSystemWin32;
    touchScreen = new TouchScreenWin32;
    accelerometer = new AccelerometerWin32;
    RegisterForUpdate(touchScreen);
    RegisterForIrrlichtEvents(static_cast<TouchScreenWin32*>(touchScreen));
    RegisterForUpdate(accelerometer);
    RegisterForIrrlichtEvents(static_cast<AccelerometerWin32*>(accelerometer));
    Init(newDevice);
    Menus::OptionGameSettings::SetOrientation(static_cast<int>(Menus::OptionGameSettings::GetOrientation()));
}

#include "../core/FactoryFileSystem.h"
#include "../core/EventManager.h"
#include "../hud/CHudManager.h"
#include "../persistence/StringManager.h"
#include "../persistence/FileManager.h"
#include "../ui/Preferences.h"
#include "../hud/MenuManager.h"
#include "../core/CCustomMaterialRenderer_VERTEX_COLOR_ALPHA.h"
#include "../core/MemHint.h"
#include "GSMoviePlayer.h"

extern const char* _IRR_REAL_RES_PATH_;
extern "C" void srand48(long seed);
template<> GSMoviePlayer* StateMachine::switchState<GSMoviePlayer>() __attribute__((weak));
static const char applicationTextStyles[] WCH_SECTION(".rodata.application_text_styles") = "./TextStyles.gmap";
static const char applicationAchievements[] WCH_SECTION(".rodata.application_achievements") = "./Achievements.gmap";

void Application::Init(irr::IrrlichtDevice* newDevice)
{
    device = newDevice;
    newDevice->getFileSystem()->changeWorkingDirectoryTo(_IRR_REAL_RES_PATH_);
    newDevice->setEventReceiver(this);
    irr::core::matrix4 transform;
    transform.setTranslation(irr::core::vector3d<float>(-0.375f, -0.375f, 0.0f));
    ASprite::s_global_transform = transform;
    eventManager = new EventManager;
    eventManager->groupCount = 0;
    for (int i = 0; i < 200; ++i) {
        eventManager->groups[i].eventID = -1;
        eventManager->groups[i].count = 0;
    }
    eventManager->pendingAttachCount = 0;
    eventManager->pendingDetachCount = 0;
    eventManager->queuedCount = 0;
    controlManager = new CControlManager;
    stateMachine = StateMachine::getInstance();
    weaponManager = new WeaponManager;
    stringManager = new StringManager;
    stringManager->loadPack(defaultLanguage);
    stringManager->switchPack(defaultLanguage);
    stringManager->loadStyles(applicationTextStyles);
    hudManager = new CHudManager;
    ScriptManager::getInstance()->setup();
    RegisterForUpdate(eventManager);
    RegisterForUpdate(hudManager);
    RegisterForDrawingInScene(stateMachine);
    lastUpdateTime = device->getTimer()->getRealTime();
    srand48(lastUpdateTime);
    targetFrameRate = 60;
    AchievementManager* achievements = AchievementManager::s_achievementManager;
    achievements->load(applicationAchievements);
    achievements->init();
    MenuManager::getInstance()->setup(defaultLanguage == 5);
    FileManager::Init();
    Preferences preferences;
    if (!preferences.LoadAndApply(Preferences::GetDefaultFilename())) {
        MenuManager::getInstance()->enableAsianFont(defaultLanguage == 5);
        MenuManager::getInstance()->preloadGlyphs(true);
    }
    stateMachine->switchState<GSMoviePlayer>();
    s_materialRenderer = new (irr::DefaultMemHint) CCustomMaterialRenderer_VERTEX_COLOR_ALPHA(
        static_cast<irr::video::CCommonGLDriver*>(newDevice->getVideoDriver()));
}

#include "../input/AccelerometerBase.h"
#include "../input/TouchScreenBase.h"
#include "../hud/CHudManager.h"
#include "../combat/WeaponManager.h"
#include "../persistence/StringManager.h"
#include "../persistence/FileSystemBase.h"
#include "../persistence/FileManager.h"
#include "../meta/Achievements.h"
#include "../rendering/GS3DStuff.h"
#include "../scripting/ScriptManager.h"
#include "../missions/Mission.h"
#include "../core/EventManager.h"
#include "../core/CCustomMaterialRenderer_VERTEX_COLOR_ALPHA.h"
void Application::Quit()
{
    if (GSLoading::isGameLoaded()
        && static_cast<Mission*>(ScriptManager::getInstance()->getMission())->getState() != 4) {
        SaveGame save;
        save.SampleAndSave(SaveGame::GetDefaultFilename());
    }
    stopSoundThread();
    UnRegisterForUpdate(SoundManager::getInstance());
    AchievementManager::s_achievementManager->clear();
    if (stateMachine)
        while (static_cast<int>(stateMachine->states.size()) > 0)
            stateMachine->popState();
    GS3DStuff::tearDown();
    // Concrete type is not recovered. The native ABI calls its deleting
    // destructor through vtable slot1 with the unchanged object receiver.
    if (unknown60) {
        typedef void (*DeletingDestructor)(void*);
        DeletingDestructor* table = *reinterpret_cast<DeletingDestructor**>(unknown60);
        table[1](unknown60);
    }
    unknown60 = 0;
    if (unknown52)
        ::operator delete(unknown52);
    unknown52 = 0;
    delete accelerometer;
    accelerometer = 0;
    delete touchScreen;
    touchScreen = 0;
    delete fileSystem;
    fileSystem = 0;
    SafeDelete(controlManager);
    delete hudManager;
    hudManager = 0;
    delete weaponManager;
    weaponManager = 0;
    delete stringManager;
    stringManager = 0;
    delete eventManager;
    eventManager = 0;
    Vehicle::UnRegisterCarSoundsCallbacks();
    if (device) {
        device->closeDevice();
        device->drop();
    }
    if (s_materialRenderer && !s_materialRenderer->drop()) {
        delete s_materialRenderer;
        s_materialRenderer = 0;
    }
    FileManager::Destroy();
}

#include "ApplicationListIterator.h"

void Application::_Update(int elapsed)
{
    typedef stlp_priv::_List_iterator<IUpdatable*, std::_Nonconst_traits<IUpdatable*> > iterator;
    iterator first(updatables._M_node._M_data.next);
    const double time = elapsed;
    iterator last(&updatables._M_node._M_data);
    for (; first != last; ++first)
        (*first)->update(time);
    stateMachine->update(time);
    MenuManager::getInstance()->update(stateMachine);
    device->getVideoDriver();
    device->getSceneManager()->getParameters();
}

#include "ApplicationListIterator.h"
#include "../scripting/ScriptManager.h"
void Application::_Draw()
{
    if (!stateMachine->isDrawable())
        return;
    irr::video::IVideoDriver* driver = device->getVideoDriver();
    irr::scene::ISceneManager* scene = device->getSceneManager();
    device->getGUIEnvironment();
    driver->setClearColor(irr::video::SColor(255, 0, 0, 0));
    driver->beginScene();
    driver->clearBuffers(3);
    scene->update(-123456.0f, false);
    if (drawAll)
        scene->drawAll(0);
    typedef stlp_priv::_List_iterator<IDrawable*, std::_Nonconst_traits<IDrawable*> > iterator;
    {
        iterator first(sceneDrawables._M_node._M_data.next);
        iterator last(&sceneDrawables._M_node._M_data);
        for (; first != last; ++first)
            (*first)->draw();
    }
    driver->beginScene2D();
    {
        iterator first(hudDrawables._M_node._M_data.next);
        iterator last(&hudDrawables._M_node._M_data);
        for (; first != last; ++first)
            (*first)->draw2d();
    }
    stateMachine->draw2d();
    ScriptManager::getInstance()->draw();
    driver->endScene2D();
    MenuManager::getInstance()->draw(StateMachine::getInstance());
    driver->endScene();
    driver->swapBuffers(0);
}

// Literal reconstruction of the observed Android platform stub.
// Its unconditional write to address zero is not resolved to any known field.
// Return type is provisional without a live call-site use.
void Application::InitIPhone(irr::IrrlichtDevice*, float, float, float, float)
{
    InitIPhoneFileSystem();
    *static_cast<bool*>(0) = true;
}

extern "C" int nativedetectPhoneLang();
Application::Application()
    : fileSystem(0), unknown96(0.0f), drawAll(false), soundNeedsInit(true),
      soundThreadPlaying(false)
{
    touchScreen=0;
    accelerometer=0;
    unknown52=0;
    unknown60=0;
    stateMachine=0;
    controlManager=0;
    hudManager=0;
    weaponManager=0;
    unknown100=0;
    defaultLanguage=nativedetectPhoneLang();
    unknown144[0]=0;
    lastPressedKey=-1;
}

namespace {
// Keyboard payload of irr::SEvent, which shares storage with the mouse payload.
// Event kinds handled by Application::OnEvent beyond the shared mouse prefix.
enum InputEventKind { KeyInputEvent = 2 };
enum MouseInputKind { RightPressed = 1, MiddlePressed = 2, RightReleased = 4, MiddleReleased = 5, MouseWheel = 7 };

struct KeyInputEventView {
    int type;
    unsigned char unknown4[4];
    wchar_t character;
    int key;
    bool pressed;
    bool shift;
    bool control;
};
}

bool Application::OnEvent(const irr::SEvent& event)
{
    bool handled = false;
    typedef stlp_priv::_List_iterator<irr::IEventReceiver*, std::_Nonconst_traits<irr::IEventReceiver*> > iterator;
    iterator first(eventReceivers._M_node._M_data.next);
    iterator last(&eventReceivers._M_node._M_data);
    for (; first != last; ++first)
        handled |= (*first)->OnEvent(event);
    if (event.type == KeyInputEvent) {
        const KeyInputEventView& key = reinterpret_cast<const KeyInputEventView&>(event);
        if (key.character == L'b' && key.pressed)
            device->getVideoDriver()->setOption(128, !device->getVideoDriver()->getOption(128));
        eventManager->raise(EvKeyboard(key.character, key.key, key.pressed,
                              key.shift, key.control));
        return true;
    } else if (event.type == irr::SEvent::MouseInputEvent) {
        switch (event.mouse.event) {
        case irr::SEvent::MouseMoved: {
            eventManager->raise(EvMouseMove(event.mouse.x, event.mouse.y));
            break;
        }
        case MouseWheel: {
            eventManager->raise(EvMouseWheel(static_cast<int>(event.mouse.wheel)));
            break;
        }
        case irr::SEvent::LeftPressed:
        case irr::SEvent::LeftReleased: {
            eventManager->raise(EvMouseButton(0, event.mouse.event == irr::SEvent::LeftPressed,
                                     event.mouse.x, event.mouse.y));
            break;
        }
        case MiddlePressed:
        case MiddleReleased: {
            eventManager->raise(EvMouseButton(1, event.mouse.event == MiddlePressed,
                                     event.mouse.x, event.mouse.y));
            break;
        }
        case RightPressed:
        case RightReleased: {
            eventManager->raise(EvMouseButton(2, event.mouse.event == RightPressed,
                                     event.mouse.x, event.mouse.y));
            break;
        }
        }
        return true;
    }
    return handled;
}
#endif

#if defined(__APPLE__)
// iPad: ASprite's inline width, emitted here, where the rectangle's body is unknown.
int ASprite::GetFrameWidth(int frame)
{
    return GetFrameBoundingRect(frame).right - GetFrameBoundingRect(frame).left;
}
#endif
