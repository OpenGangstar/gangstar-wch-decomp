#ifndef WCH_INPUT_CDRIVINGCONTROLHANDLER_H
#define WCH_INPUT_CDRIVINGCONTROLHANDLER_H

#include "IControlHandler.h"

class Vehicle;

// Recovered virtual interface. The member layout is still incomplete.
class CControlManager;

class CDrivingControlHandler : public IControlHandler {
    friend class CDrivingHud;
public:
    explicit CDrivingControlHandler(CControlManager* manager);
    void init();
    virtual ~CDrivingControlHandler();
    virtual void onEvent(const IEvent*, const EventManager*);
    virtual void activate();
    virtual void deactivate() __attribute__((noinline));
#if !defined(__APPLE__)
    virtual void releaseKeyboardKeys();
#endif

private:
    void handleAttackReleased();
    void handleAttackHeld();
    void handleAttackPressed();
#if defined(__APPLE__)
    void handleWeaponSwitched() __attribute__((noinline)); // iPad 0x4d198
#else
    void handleWeaponSwitched();
#endif
    void disableAccelerometer();
    template<bool (EventManager::*operation)(int, IEventReceiver*)>
    inline __attribute__((always_inline)) void updateDrivingEvents();
    unsigned char unknown4[4];
    Vehicle* vehicle;
    CControlManager* controlManager;
    bool unknown16;
    bool unknown17;
#if !defined(__APPLE__)
    // Android only: the iPad build has no debug camera word (44 bytes).
    int unknown20;
#endif
    float unknown24[6];
};

#endif
