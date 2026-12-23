#ifndef WCH_UI_GSINGAMEMENU_H
#define WCH_UI_GSINGAMEMENU_H

#include "../core/StateBase.h"

// Observed allocation extent, StateBase interface and constructor stores.
// Remaining callback bodies and field meanings are provisional.
class GSInGameMenu : public StateBase {
public:
    GSInGameMenu();
    static void skipFadeIn();
    virtual ~GSInGameMenu();
    virtual void draw(const StateMachine*);
    virtual void ctor(const StateMachine*);
    virtual void dtor(const StateMachine*);
    virtual void update(StateMachine*);
    virtual void draw2d(const StateMachine*);
#if !defined(__APPLE__)  // the iPad vtables keep StateBase::isKindOf (0x26830)
    virtual bool isKindOf(int kind) {
        if (kind == 16) return true;
        return StateBase::isKindOf(kind);
    }
#endif
private:
    static bool s_skipFadeIn;
#if defined(__APPLE__)
    // iPad __data byte 0x4eef46: set while an in-game menu state exists.
    static bool s_unknown4eef45;
    static bool s_unknown4eef46;
#endif

    unsigned int unknown4;
    unsigned int unknown8;
    unsigned int unknown12;
    unsigned int unknown16;
};

#endif
