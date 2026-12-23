#ifndef WCH_APP_GSLOADING_H
#define WCH_APP_GSLOADING_H

#include "../core/StateBase.h"

// Observed allocation extent, StateBase interface and constructor stores.
// Remaining callback bodies and field meanings are provisional.
class ASprite;

class GSLoading : public StateBase {
public:
    static bool isGameLoaded();
    static void LoadingPaused();
    static void LoadingResumed();
    static void setGameLoaded(bool);
    GSLoading();
    virtual ~GSLoading();
    virtual void ctor(const StateMachine*);
    virtual void dtor(const StateMachine*);
    virtual void update(StateMachine*);
    virtual void draw(const StateMachine*);
#if !defined(__APPLE__)  // the iPad vtables keep StateBase::isKindOf (0x26830)
    virtual bool isKindOf(int kind) {
        if (kind == 17) return true;
        return StateBase::isKindOf(kind);
    }
#endif
private:
    static bool s_bGameLoaded;
#if defined(__APPLE__)
    // iPad: the splash sprite belongs to the state, and loading starts with two
    // extra steps (-2 and -1).
    void unknown51294() __attribute__((noinline));
    ASprite* background;
    int step;
    int percent;
    bool unknown10;
#else
    int unknown4;
    int unknown8;
#endif
};

#endif
