/*
 * EventManager
 *
 * Original file: EventManager.cpp
 * Area:          scripting
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of EventManager.cpp here, in the order they appear in the library.
 */

#if defined(__APPLE__)
#define WCH_EVENT_MANAGER_CONTAINERS 1
#endif
#include "../core/EventManager.h"

#if defined(__APPLE__)
// iPad 1.0.0 keeps the listeners in a std::map of std::lists.
// Retail clears the eight bytes with one doubleword store before filling them.
union RegistrationWords {
    long long zero;
    struct {
        int eventID;
        IEventReceiver* receiver;
    } value;
};

// iPad 0x28de0 and 0x28dec: let raise() deliver events, or stop it (retail
// names unknown; the callers declare them the same way).
struct EventManagerEnabledView {
    unsigned char unknown0[0x38];
    bool enabled;
};
extern "C" void unknown28de0(EventManager* manager)
{
    reinterpret_cast<EventManagerEnabledView*>(manager)->enabled = true;
}
extern "C" void unknown28dec(EventManager* manager)
{
    reinterpret_cast<EventManagerEnabledView*>(manager)->enabled = false;
}

EventManager::EventManager() : dispatchDepth(0), enabled(true) {}

bool EventManager::detach(int eventID, IEventReceiver* receiver)
{
    RegistrationWords entry;
    entry.zero = 0;
    entry.value.eventID = eventID;
    entry.value.receiver = receiver;
    pendingDetaches.push_back(reinterpret_cast<Registration&>(entry));
    return true;
}

bool EventManager::attach(int eventID, IEventReceiver* receiver)
{
    RegistrationWords entry;
    entry.zero = 0;
    entry.value.eventID = eventID;
    entry.value.receiver = receiver;
    pendingAttaches.push_back(reinterpret_cast<Registration&>(entry));
    return true;
}

EventManager::~EventManager()
{
    queuedEvents.clear();
}

void EventManager::clearListeners()
{
    listeners.clear();
}

bool EventManager::_detach(int eventID, IEventReceiver* receiver)
{
    std::map<int, std::list<IEventReceiver*> >::iterator group = listeners.find(eventID);
    if (group != listeners.end()) {
        for (std::list<IEventReceiver*>::iterator i = group->second.begin(); i != group->second.end(); ++i) {
            if (*i == receiver) {
                group->second.erase(i);
                if (group->second.empty())
                    listeners.erase(eventID);
                return true;
            }
        }
    }
    return false;
}

bool EventManager::_attach(int eventID, IEventReceiver* receiver)
{
    std::map<int, std::list<IEventReceiver*> >::iterator group = listeners.find(eventID);
    if (group == listeners.end()) {
        listeners[eventID].push_back(receiver);
    } else {
        for (std::list<IEventReceiver*>::iterator i = group->second.begin(); i != group->second.end(); ++i)
            if (*i == receiver)
                return false;
        group->second.push_back(receiver);
    }
    return true;
}

void EventManager::refresh()
{
    if (dispatchDepth > 0)
        return;
    for (std::list<Registration>::iterator i = pendingDetaches.begin(); i != pendingDetaches.end(); ++i)
        _detach(i->eventID, i->receiver);
    pendingDetaches.clear();
    for (std::list<Registration>::iterator i = pendingAttaches.begin(); i != pendingAttaches.end(); ++i)
        _attach(i->eventID, i->receiver);
    pendingAttaches.clear();
}

void EventManager::raise(const IEvent& event)
{
    if (!enabled)
        return;
    refresh();
    ++dispatchDepth;
    std::map<int, std::list<IEventReceiver*> >::const_iterator group = listeners.find(event.getEventID());
    if (group != listeners.end()) {
        for (std::list<IEventReceiver*>::const_iterator i = group->second.begin(); i != group->second.end(); ++i)
            if (*i)
                (*i)->onEvent(&event, this);
    }
    --dispatchDepth;
}

void EventManager::raise(const IEvent* event)
{
    raise(*event);
}

void EventManager::update(double)
{
    while (queuedEvents.size() > 0) {
        const IEvent* event = queuedEvents.front();
        raise(event);
        delete event;
        queuedEvents.pop_front();
    }
}
#else

EventManager::EventManager() : dispatchDepth(0) {}

void EventManager::_trace(const char*) const {}

bool EventManager::attach(int eventID, IEventReceiver* receiver)
{
    Registration& entry = pendingAttaches[pendingAttachCount];
    entry.receiver = receiver;
    entry.eventID = eventID;
    ++pendingAttachCount;
    return true;
}

bool EventManager::detach(int eventID, IEventReceiver* receiver)
{
    Registration& entry = pendingDetaches[pendingDetachCount];
    entry.receiver = receiver;
    entry.eventID = eventID;
    ++pendingDetachCount;
    return true;
}

void EventManager::raiseAsync(const IEvent* event) const
{
    queuedEvents[queuedCount++] = event;
}

bool EventManager::_attach(int eventID, IEventReceiver* receiver)
{
    int index = -1;
    for (int i = 0; i < groupCount; ++i) {
        if (groups[i].eventID == eventID) {
            index = i;
            break;
        }
    }
    if (index < 0) {
        groups[groupCount].eventID = eventID;
        groups[groupCount].receivers[0] = receiver;
        groups[groupCount].count = 1;
        ++groupCount;
        return true;
    }
    ListenerGroup& g = groups[index];
    for (int j = 0; j < g.count; ++j)
        if (g.receivers[j] == receiver)
            return false;
    g.receivers[g.count] = receiver;
    ++g.count;
    return true;
}

void EventManager::refresh()
{
    if (dispatchDepth > 0)
        return;

    for (int i = 0; i < pendingDetachCount; ++i)
        _detach(pendingDetaches[i].eventID, pendingDetaches[i].receiver);
    pendingDetachCount = 0;

    for (int i = 0; i < pendingAttachCount; ++i)
        _attach(pendingAttaches[i].eventID, pendingAttaches[i].receiver);
    pendingAttachCount = 0;
}

void EventManager::raise(const IEvent& event)
{
    refresh();
    ++dispatchDepth;
    for (int i = 0; i < groupCount; ++i) {
        if (groups[i].eventID == event.getEventID()) {
            for (int j = 0; j < groups[i].count; ++j)
                groups[i].receivers[j]->onEvent(&event, this);
            break;
        }
    }
    --dispatchDepth;
}

void EventManager::raise(const IEvent* event)
{
    raise(*event);
}

void EventManager::update(double)
{
    // Retail rereads the first slot and count after dispatch.
    while (queuedCount > 0) {
        const IEvent* event = queuedEvents[0];
        raise(event);
        delete event;
    }
}

EventManager::~EventManager()
{
    queuedCount = 0;
}

bool EventManager::_detach(int eventID, IEventReceiver* receiver)
{
    int index = -1;
    for (int i = 0; i < groupCount; ++i) {
        if (groups[i].eventID == eventID) {
            index = i;
            break;
        }
    }
    if (index < 0)
        return false;
    for (int j = 0; j < groups[index].count; ++j) {
        if (groups[index].receivers[j] == receiver) {
            for (int k = j; k < groups[index].count - 1; ++k)
                groups[index].receivers[k] = groups[index].receivers[k + 1];
            groups[index].receivers[groups[index].count] = 0;
            --groups[index].count;
            if (groups[index].count == 0) {
                for (int k = index; k < groupCount - 1; ++k)
                    groups[k] = groups[k + 1];
                groups[groupCount].eventID = -1;
                groups[groupCount].count = 0;
                --groupCount;
            }
            return true;
        }
    }
    return false;
}
#endif

#if defined(__APPLE__)
#define WCH_IPAD_STARTUP_ENTRY _GLOBAL__I_EventManager
#include "../core/IPadSdkStartupUnit.h"
#endif
