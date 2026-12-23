#ifndef WCH_UI_GSMAINMENU_H
#define WCH_UI_GSMAINMENU_H

#include "../core/StateBase.h"

// Observed allocation extent, StateBase interface and constructor stores.
// Remaining callback bodies and field meanings are provisional.
class GSMainMenu : public StateBase {
public:
    GSMainMenu();
    virtual ~GSMainMenu();
    virtual void draw(const StateMachine*);
    virtual void draw2d(const StateMachine*);
    virtual void ctor(const StateMachine*);
    virtual void dtor(const StateMachine*);
    virtual void update(StateMachine*);
#if !defined(__APPLE__)  // the iPad vtables keep StateBase::isKindOf (0x26830)
    virtual bool isKindOf(int kind) {
        if (kind == 18) return true;
        return StateBase::isKindOf(kind);
    }
#endif
private:
    unsigned int unknown4;
    unsigned int unknown8;
    unsigned int unknown12;
    unsigned int unknown16;
};

#if defined(__APPLE__)
// iPad only (vtable 0x4b89a4, constructor 0xa909c, 8 bytes): the state behind
// the main menu's fourth button; its name is not known (see GSMainMenu.cpp).
class Unknown4b89a4 : public StateBase {
public:
    Unknown4b89a4();
    virtual ~Unknown4b89a4();
    virtual void ctor(const StateMachine*);
    virtual void dtor(const StateMachine*);
    virtual void update(StateMachine*);
    virtual void draw(const StateMachine*);
    virtual bool isKindOf(int) { return true; }
private:
    bool unloaded;
};
#endif

#endif
