#ifndef WCH_INPUT_STICK_RELEASE_EVENTS_H
#define WCH_INPUT_STICK_RELEASE_EVENTS_H

#include "../core/EventManager.h"

class EvStickReleased : public IEvent {
    float first, second;
public:
#if defined(__APPLE__)
    // The iPad passes the event ID to IEvent's constructor.
    EvStickReleased(float x, float y) : IEvent(8), first(x), second(y) {}
#else
    EvStickReleased(float x, float y) : first(x), second(y) { eventID = 8; }
#endif
    virtual ~EvStickReleased() __attribute__((used)) {}
};

class EvLeftRightStickReleased : public IEvent {
    bool first; float second;
public:
#if defined(__APPLE__)
    // The iPad passes the event ID to IEvent's constructor.
    EvLeftRightStickReleased(bool active, float value) : IEvent(10), first(active), second(value) {}
#else
    EvLeftRightStickReleased(bool active, float value) : first(active), second(value) { eventID = 10; }
#endif
    virtual ~EvLeftRightStickReleased() __attribute__((used)) {}
};

class EvUpDownStickReleased : public IEvent {
    bool first; float second;
public:
#if defined(__APPLE__)
    // The iPad passes the event ID to IEvent's constructor.
    EvUpDownStickReleased(bool active, float value) : IEvent(12), first(active), second(value) {}
#else
    EvUpDownStickReleased(bool active, float value) : first(active), second(value) { eventID = 12; }
#endif
    virtual ~EvUpDownStickReleased() __attribute__((used)) {}
};

#endif
