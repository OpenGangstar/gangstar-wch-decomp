#ifndef WCH_UI_VIRTUAL_BUTTON_EVENT_H
#define WCH_UI_VIRTUAL_BUTTON_EVENT_H

#include "../core/GameEvents.h"
#if defined(__APPLE__)
#include "../core/GameEventMethods.h" // retail inlines ~IEvent in every copy
#endif
#include "VirtualButton.h"
class EvVirtualButton : public IEvent {
public:
    enum Action { Pressed, Held, Released, Canceled, ForceWidth = 0x7fffffff };

#if defined(__APPLE__)
    // iPad: the base constructor stores the id, before the vtable.
    EvVirtualButton(Action action, EvVButton::ButtonType::Type type)
        : IEvent(13), action(action), buttonType(type) {}
#else
    EvVirtualButton(Action action, EvVButton::ButtonType::Type type)
        : action(action), buttonType(type)
    {
        eventID = 13;
    }
#endif

    virtual ~EvVirtualButton() {}

    Action getAction() const { return action; }
    EvVButton::ButtonType::Type getButtonType() const { return buttonType; }
private:
    Action action;
    EvVButton::ButtonType::Type buttonType;
};

#endif
