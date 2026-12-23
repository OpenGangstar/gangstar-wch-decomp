#ifndef WCH_INPUT_SNIPERCONTROLHANDLER_H
#define WCH_INPUT_SNIPERCONTROLHANDLER_H

#include "IControlHandler.h"

// Recovered virtual interface. The member layout is still incomplete.
class CControlManager;
class EvStickMove;

class SniperControlHandler : public IControlHandler {
public:
    explicit SniperControlHandler(CControlManager* manager);
    void init();
    virtual ~SniperControlHandler();
    virtual void onEvent(const IEvent*, const EventManager*);
    virtual void activate();
    virtual void deactivate() __attribute__((noinline));
#if !defined(__APPLE__)
    virtual void releaseKeyboardKeys();
#endif
    void handleStickMove(EvStickMove*) __attribute__((noinline));
    void handleStickReleased(bool) __attribute__((noinline));
    void handleExitSightReleased() __attribute__((noinline));
    void handleAttackReleased() __attribute__((noinline));
    void handleAttackHeld() __attribute__((noinline));
    void handleAttackPressed() __attribute__((noinline));

private:
#if !defined(__APPLE__)
    void onKeyboardEvent(const IEvent* event);
#endif
    inline __attribute__((always_inline)) void resetInput();
    unsigned char unknown4[4];
    CControlManager* controlManager;
#if !defined(__APPLE__)
    // The iPad build has no keyboard input and no input-state word (12 bytes).
    int unknown12;
#endif
};

#endif
