#ifndef WCH_APP_APPLICATION_H
#define WCH_APP_APPLICATION_H
#include "../input/TouchScreenMouseEvent.h"
#include "ApplicationStorage.h"

class AccelerometerBase;
class StringManager;
class ASprite;
class StateMachine;
class IUpdatable;
class IDrawable;
class CCustomMaterialRenderer_VERTEX_COLOR_ALPHA;
typedef CCustomMaterialRenderer_VERTEX_COLOR_ALPHA CCustomMaterialRenderer;
class FileSystemBase;
class WeaponManager;
class CHudManager;
class CControlManager;
class TouchScreenBase;
class EventManager;
namespace irr { class IrrlichtDevice; class IEventReceiver; }

#if defined(__APPLE__)
// iPad classes known only from their constructors and destructors.
class Unknownb8468 {
public:
    Unknownb8468();
    ~Unknownb8468();
    void unknownb8470(unsigned int language, const char* version);
};
// Only its deleting destructor (vtable slot 1) is used.
class UnknownApplication60 {
public:
    virtual ~UnknownApplication60();
};
class UnknownA2d40 {
public:
    UnknownA2d40();
    ~UnknownA2d40();
    unsigned char unknown0[16];
};
#endif

// Historical partial-layout guidance, superseded by the recovered native extent below.
// Partial layout. Members at offsets 36, 40, 44, 68, 72, 76 and 80 are currently recovered.
// Do not instantiate or use sizeof until the complete class is recovered.
// Native extent 180 bytes; original constructor/destructor remain imports.
class Application : public irr::IEventReceiver {
public:
    Application();
    virtual ~Application();
    virtual bool OnEvent(const irr::SEvent& event);
    void Update();
    void _Update(int elapsed);
    void _Draw();
    void ProcessKeyEvent(bool pressed, int type);
    void appKeyReleased(int key);
    void appKeyPressed(int key);
    void displayNumberWithHUDSprite(int number, int horizontalAlign, int verticalAlign, const char* format);
    bool IsLogoOver();
    bool IsGlobalResumingOver();
    static Application* GetInstance();
    void SetIsDemoVersion(bool enabled);
    bool GetIsDemoVersion();
    static CCustomMaterialRenderer* GetMaterialRenderer();
    void SetDefaultLanguage(int language);
    void InitWin32(irr::IrrlichtDevice* device);
#if defined(__APPLE__)
    void Init(); // iPad 0x20110: the caller passes no argument
#else
    void Init(irr::IrrlichtDevice* device);
#endif
    void ReInitWin32(irr::IrrlichtDevice* newDevice);
    void ReInit(irr::IrrlichtDevice* newDevice);
    void InitIPhoneFileSystem();
    void dumpMonitoredPointers();
    void startMonitoring(void* pointer, const char* name);
    void stopMonitoring(void* pointer);
    void SetDrawAll(bool enabled);
    void Pause();
    void Resume();
    void Quit();
    void StartGlobalResuming();
    void GlobalResumingDraw();
    void GlobalResumingUpdate();
    void StartLogo();
    void LogoDraw();
    void LogoUpdate();
    void startSoundThread();
    void stopSoundThread();
    void UnRegisterForIrrlichtEvents(irr::IEventReceiver* receiver);
    void UnRegisterForDrawingOnHUD(IDrawable* drawable);
    void UnRegisterForDrawingInScene(IDrawable* drawable);
    void RegisterForIrrlichtEvents(irr::IEventReceiver* receiver);
    void RegisterForDrawingInScene(IDrawable* drawable);
    void RegisterForDrawingOnHUD(IDrawable* drawable);
    void RegisterForUpdate(IUpdatable* object);
    void UnRegisterForUpdate(IUpdatable* object);
    void GetScreenDimensions(int& width, int& height) const;
    inline irr::IrrlichtDevice* GetDevice() const { return device; }
    inline StringManager* GetStringManager() const { return stringManager; }
    inline FileSystemBase* GetFileSystem() const { return fileSystem; }
    inline CControlManager* GetControlManager() const { return controlManager; }
    inline CHudManager* GetHudManager() const { return hudManager; }
    inline WeaponManager* GetWeaponManager() const { return weaponManager; }
    inline TouchScreenBase* GetTouchScreen() const { return touchScreen; }
    inline EventManager* GetEventManager() const { return eventManager; }
#if defined(__APPLE__)
    // iPad-only methods; their names are not recovered (retail addresses).
    void unknown1f11c(float& horizontal, float& vertical) const;
    void unknown1f808();
    void unknown1f834();
    void unknown1f890();
    void unknown1f910(irr::IrrlichtDevice* newDevice);
    void unknown200ac();
#endif
private:
#if defined(__APPLE__) && defined(WCH_APPLICATION_UNIT)
    // Application.cpp sees the libstdc++ containers themselves; the other
    // units keep the Android sentinels, which have the same layout.
    std::list<IUpdatable*> updatables;
    std::list<IDrawable*> sceneDrawables;
    std::list<IDrawable*> hudDrawables;
    std::list<irr::IEventReceiver*> eventReceivers;
#else
    stlp_priv::_List_base<IUpdatable*, std::allocator<IUpdatable*> > updatables;
    stlp_priv::_List_base<IDrawable*, std::allocator<IDrawable*> > sceneDrawables;
    stlp_priv::_List_base<IDrawable*, std::allocator<IDrawable*> > hudDrawables;
    stlp_priv::_List_base<irr::IEventReceiver*, std::allocator<irr::IEventReceiver*> > eventReceivers;
#endif
    irr::IrrlichtDevice* device;
    FileSystemBase* fileSystem;
    TouchScreenBase* touchScreen;
public:
    // Recovered native pointer accessed by the platform bridge.
    AccelerometerBase* accelerometer;
private:
    void* unknown52;
    EventManager* eventManager;
#if defined(__APPLE__)
    UnknownApplication60* unknown60;
#else
    void* unknown60;
#endif
    StateMachine* stateMachine;
    StringManager* stringManager;
    CControlManager* controlManager;
    CHudManager* hudManager;
    WeaponManager* weaponManager;
    static CCustomMaterialRenderer* s_materialRenderer;
    int defaultLanguage;
    int targetFrameRate;
    unsigned int lastUpdateTime;
    float unknown96;
    int unknown100;
    bool drawAll;
    bool soundNeedsInit;
    bool demoVersion;
    unsigned char unknown107;
#if defined(__APPLE__)
    // iPad: a promotion object (constructor 0xb8468), the frame counter and a
    // 16-byte sound thread object (constructor 0xa2d40), then the sound flag
    // and the monitored pointers; the Android-only members follow.
    Unknownb8468* promotion;
    int frameCount;
    UnknownA2d40 soundThread;
    bool soundThreadPlaying;
    unsigned char unknown133[3];
#if defined(WCH_APPLICATION_UNIT)
    std::map<void*, const char*> monitoredPointers;
#else
    ApplicationMonitoredPointerStorage monitoredPointers;
#endif
#endif
#if !defined(__APPLE__)
    int resumeElapsed;
    int resumeFrame;
    unsigned int resumeInitialTextureCount;
    int resumeTextureCount;
    int logoFrame;
    int logoFrameCount;
    unsigned char unknown132[4];
    ASprite* resumeSprite;
    ASprite* logoSprite;
    unsigned char unknown144[4];
    int lastPressedKey;
    bool soundThreadPlaying;
    unsigned char unknown153[3];
    ApplicationMonitoredPointerStorage monitoredPointers;
#endif
public:
    // Return type inferred from platform API; original declaration is unproven.
    void InitIPhone(irr::IrrlichtDevice*, float, float, float, float);

};

#endif
