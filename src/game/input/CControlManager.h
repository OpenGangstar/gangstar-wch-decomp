#ifndef WCH_INPUT_CCONTROLMANAGER_H
#define WCH_INPUT_CCONTROLMANAGER_H

class IControlHandler;
class GS3DStuff;

// Partial retail layout. Do not instantiate.
class CControlManager {
    friend class CDrivingHud;
public:
    CControlManager();
    ~CControlManager();
    void init() __attribute__((noinline));
    void lock();
    void unlock();
    void enterCombat();
    void exitCombat();
    void enterSniping(bool changeCamera);
    void exitSniping(bool restoreCamera);
    void enterCar(bool changeCamera);
    void exitCar(bool restoreCamera);
#if defined(__APPLE__)
    // iPad 1.0.0 only (0x4ccfc, called by PlayerTest::initDriving): sets the
    // on-foot handler's +0xc flag and, when clearing it, the player's four
    // movement keys.
    void unknown4ccfc(bool enabled);
#endif
    bool isLocked() const;
    void setCameraProxy(GS3DStuff* proxy);
    void update();
    void resetCombatTimestamp() { combatTimestamp = 0; }
    void resetStickState() { unknown28[2] = 0; }
    static bool s_cameraTutorial, s_sniperTutorial;
#if defined(__APPLE__)
    // iPad 1.0.0 only (0x4ee57a): the tutorial page of weapon type 9 was shown.
    static bool s_rocketTutorial;
#endif

private:
    friend class SniperControlHandler;
    friend class COnFootControlHandler;

    IControlHandler* activeHandler;
    IControlHandler* onFootHandler;
    IControlHandler* drivingHandler;
    IControlHandler* sniperHandler;
    GS3DStuff* cameraProxy;
    bool locked;
    unsigned int combatTimestamp;
    int unknown28[4];
    bool unknown44;
    bool unknown45;
    bool unknown46;
};

#endif
