#ifndef WCH_UI_GSBLOCKINGTUTORIAL_H
#define WCH_UI_GSBLOCKINGTUTORIAL_H

#include "../core/StateBase.h"

// Observed allocation extent, StateBase interface and constructor stores.
// Remaining callback bodies and field meanings are provisional.
class GSBlockingTutorial : public StateBase {
public:
    GSBlockingTutorial();
    virtual ~GSBlockingTutorial();
    virtual void ctor(const StateMachine*);
    virtual void dtor(const StateMachine*);
    virtual void update(StateMachine*);
#if !defined(__APPLE__)  // the iPad vtables keep StateBase::isKindOf (0x26830)
    virtual bool isKindOf(int kind) {
        if (kind == 2) return true;
        return StateBase::isKindOf(kind);
    }
#endif
private:
    int unknown4;
};

#endif
