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
#if defined(__APPLE__)
    // On the iPad every user emits the (empty) destructor and the vtable.
    virtual ~EvVehicleDeactivated() {}
#else
    virtual ~EvVehicleDeactivated() __attribute__((used));
#endif
};

class EvVehicleDestroyed : public IEvent {
public:
    EvVehicleDestroyed() {}
    explicit EvVehicleDestroyed(Vehicle* value) : IEvent(20), vehicle(value) {}
#if defined(__APPLE__)
    virtual ~EvVehicleDestroyed() {}
#else
    virtual ~EvVehicleDestroyed() __attribute__((used));
#endif
    Vehicle* getTarget() const { return vehicle; }
private:
    Vehicle* vehicle;
};

#endif
