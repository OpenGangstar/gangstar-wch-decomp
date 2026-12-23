#ifndef WCH_UI_GSIGCONTROLSMENU_H
#define WCH_UI_GSIGCONTROLSMENU_H

#if defined(__APPLE__)
#include "../core/GameEvents.h"
#include "../core/StateBase.h"

// iPad only (vtable 0x4b9fc4): the state of the in-game controls page, pushed
// by GS3DStuff::update. Its real name is not known. The second base follows
// from its vtable: a destructor, then one method without a result.
class Unknown4b9fc4 : public StateBase, public IEventReceiver {
public:
    Unknown4b9fc4();
    virtual ~Unknown4b9fc4();
    virtual void ctor(const StateMachine*);
    virtual void dtor(const StateMachine*);
    virtual void update(StateMachine*);
    virtual void draw(const StateMachine*);
    virtual void draw2d(const StateMachine*);
    virtual void onEvent(const IEvent*, const EventManager*);
};
#endif

#endif
