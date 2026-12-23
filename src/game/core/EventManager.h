#ifndef WCH_CORE_EVENT_MANAGER_H
#define WCH_CORE_EVENT_MANAGER_H

#include "GameEvents.h"
#include "FrameInterfaces.h"
#if defined(__APPLE__) && defined(WCH_EVENT_MANAGER_CONTAINERS)
#include "LibstdcxxContainers.h"
#endif

class EventManager : public IUpdatable {
public:
    void refresh();
    EventManager();
    virtual ~EventManager();
    virtual void update(double);
    void raise(const IEvent& event);
    void raise(const IEvent* event);
    void raiseAsync(const IEvent* event) const;
    bool detach(int eventID, IEventReceiver* receiver);
    bool attach(int eventID, IEventReceiver* receiver);

private:
    friend class Application;
    enum { Capacity = 200 };

    struct ListenerGroup {
        IEventReceiver* receivers[Capacity];
        int count;
        int eventID;
    };

    struct Registration {
        int eventID;
        IEventReceiver* receiver;
#if defined(__APPLE__)
        Registration() : eventID(0), receiver(0) {}
#endif
    };

    void _trace(const char*) const;
    bool _attach(int eventID, IEventReceiver* receiver);
    bool _detach(int eventID, IEventReceiver* receiver);
#if defined(__APPLE__)
    void clearListeners(); // iPad 0x28fd4; retail name unknown
#endif

#if defined(__APPLE__) && defined(WCH_EVENT_MANAGER_CONTAINERS)
    // iPad 1.0.0: libstdc++ containers instead of the fixed arrays (60 bytes).
    // Only EventManager.cpp sees them: Application.cpp has its own copies of
    // the list templates and still initialises the Android arrays.
    std::map<int, std::list<IEventReceiver*> > listeners;
    std::list<const IEvent*> queuedEvents;
    std::list<Registration> pendingAttaches;
    std::list<Registration> pendingDetaches;
    int dispatchDepth;
    bool enabled;
#else
    int dispatchDepth;
    ListenerGroup groups[Capacity];
    int groupCount;
    mutable const IEvent* queuedEvents[Capacity];
    mutable int queuedCount;
    Registration pendingAttaches[Capacity];
    int pendingAttachCount;
    Registration pendingDetaches[Capacity];
    int pendingDetachCount;
#endif
};

#endif
