#ifndef WCH_INPUT_ICONTROLHANDLER_H
#define WCH_INPUT_ICONTROLHANDLER_H

#include "../core/EventManager.h"
#include "../app/Application.h"

class IControlHandler : public IEventReceiver {
public:
#if defined(__APPLE__)
    // iPad: derived destructors inline this (they store its vtable after
    // deactivate, e.g. 0x99d20); the out-of-line copy is 0x4d9cc. A
    // non-empty body keeps that vtable store when inlined (an empty one drops it).
    virtual ~IControlHandler() __attribute__((used)) { (void)this; }
#else
    virtual ~IControlHandler() __attribute__((used, noinline)) {}
#endif
    virtual void activate() = 0;
    virtual void deactivate() = 0;
#if !defined(__APPLE__)
    // The iPad's handler vtables end at deactivate (0x4b2d50 is 28 bytes).
    virtual void releaseKeyboardKeys() = 0;
#endif

protected:
    template<bool (EventManager::*operation)(int, IEventReceiver*)>
    inline __attribute__((always_inline)) void updateOnFootEvents()
    {
        EventManager* events = Application::GetInstance()->GetEventManager();
        (events->*operation)(7, this);
        (events->*operation)(8, this);
        (events->*operation)(13, this);
        (events->*operation)(0, this);
    }
};

#endif
