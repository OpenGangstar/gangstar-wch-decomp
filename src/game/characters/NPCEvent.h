#ifndef WCH_CHARACTERS_NPC_EVENT_H
#define WCH_CHARACTERS_NPC_EVENT_H

#include "../core/GameEventMethods.h"

class NPC;

class EvNPC : public IEvent {
public:
    enum State { Targeted = 3, Untargeted = 4, Death = 14, DeathFlag512 = 19 };

    EvNPC(State state, NPC* npc) : IEvent(16), state(state), npc(npc) {}
    virtual ~EvNPC() {}
    int getState() const { return state; }
    const NPC* getNPC() const { return npc; }

private:
    int state;
    NPC* npc;
};

class EvNPCDeath : public IEvent {
public:
#if defined(__APPLE__)
    // iPad 1.0.0: NPC::die stores the id before the target (base initialiser).
    explicit EvNPCDeath(NPC* npc) : IEvent(17), npc(npc) {}
#else
    explicit EvNPCDeath(NPC* npc) : npc(npc) { eventID = 17; }
#endif
    NPC* getTarget() const { return npc; }
    virtual ~EvNPCDeath() {}

private:
    NPC* npc;
};

#endif
