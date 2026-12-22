#ifndef WCH_CHARACTERS_NPC_VEHICLE_EVENT_H
#define WCH_CHARACTERS_NPC_VEHICLE_EVENT_H

#include "../core/GameEvents.h"

class Vehicle;

class EvNPCVehicle : public IEvent {
public:
    EvNPCVehicle(int type, Vehicle* vehicle) : IEvent(19), type(type), vehicle(vehicle) {}
#if defined(__APPLE__)
    // The iPad's destructor is inline (emitted weak where it is used).
    virtual ~EvNPCVehicle() {}
#else
    virtual ~EvNPCVehicle() __attribute__((used, long_call));
#endif

    int getType() const { return type; }
    const Vehicle* getVehicle() const { return vehicle; }

private:
    int type;
    Vehicle* vehicle;
};

#endif
