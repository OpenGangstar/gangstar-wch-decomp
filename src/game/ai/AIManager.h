#ifndef WCH_AI_AI_MANAGER_H
#define WCH_AI_AI_MANAGER_H

#include "../core/GameEvents.h"
#if defined(__APPLE__) && defined(WCH_AI_MANAGER_CONTAINERS)
#include "../core/LibstdcxxContainers.h"
#endif

class Vehicle;
class NPC;
namespace gameloft { namespace ai {
// Only the state value observed by Race is named here.
// Other observed values remain numeric in reconstructed switches until their
// original names are known.
// The range marker preserves the retail signed 32-bit enum comparisons; it is
// an ABI declaration, not a claimed gameplay state.
enum StateID {
    RaceDriving = 1,
    StateIDForceSignedWidth = -2147483647 - 1
};
} }

// Partial call interface and observed 24-byte singleton layout.
class AIManager : public IEventReceiver {
public:
    virtual ~AIManager();
    virtual void onEvent(const IEvent*, const EventManager*);
    static AIManager* getInstance() __attribute__((weak, used));
    void clean();
    void removeAI(Vehicle* vehicle);
    void removeAI(NPC* npc);
    void addAI(Vehicle* vehicle, gameloft::ai::StateID state);
    void addAI(NPC* npc, gameloft::ai::StateID state);

private:
    AIManager();
    struct ReceiverList {
        ReceiverList() : next(this), previous(this) {}
        ~ReceiverList();
        void removeForTarget(const void* target);
        void clearOwnedReceivers();
        void append(IEventReceiver* receiver);

        ReceiverList* next;
        ReceiverList* previous;
    };
    struct ReceiverNode;
#if defined(__APPLE__) && defined(WCH_AI_MANAGER_CONTAINERS)
    // iPad 1.0.0: libstdc++ lists (only AIManager.cpp sees them).
    std::list<IEventReceiver*> firstList;
    std::list<IEventReceiver*> secondList;
#else
    ReceiverList firstList;
    ReceiverList secondList;
#endif
    int unknown20;
};

#endif
