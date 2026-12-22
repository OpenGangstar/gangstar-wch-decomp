#ifndef WCH_VEHICLES_VEHICLE_EVENTS_H
#define WCH_VEHICLES_VEHICLE_EVENTS_H

#include "../core/GameEventMethods.h"

class Vehicle;

class EvVehicleDeactivated : public IEvent {
public:
#if defined(__APPLE__)
    explicit EvVehicleDeactivated(Vehicle* vehicle) : IEvent(21), vehicle(vehicle) {}
#else
    explicit EvVehicleDeactivated(Vehicle* vehicle) : vehicle(vehicle) { eventID = 21; }
#endif
    Vehicle* vehicle;
    Vehicle* getTarget() const { return vehicle; }
    virtual ~EvVehicleDeactivated() __attribute__((used));
};

class EvVehicleDestroyed : public IEvent {
public:
    EvVehicleDestroyed() {}
    explicit EvVehicleDestroyed(Vehicle* value) : IEvent(20), vehicle(value) {}
    virtual ~EvVehicleDestroyed() __attribute__((used));
    Vehicle* getTarget() const { return vehicle; }
private:
    Vehicle* vehicle;
};

#endif
