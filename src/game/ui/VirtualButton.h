#ifndef WCH_UI_VIRTUAL_BUTTON_H
#define WCH_UI_VIRTUAL_BUTTON_H

#include "../hud/HudElement.h"

struct EvVButton {
    struct ButtonType {
        enum Type { ForceWidth = 0x7fffffff };
    };
};

class VirtualButton : public HudElement {
public:
    VirtualButton(ASprite*, int, EvVButton::ButtonType::Type, bool);
    virtual ~VirtualButton() __attribute__((long_call));
    virtual void update(double);
    virtual void processTouch(long);
    virtual void processTouchRelease();
#if defined(__APPLE__)
    // The iPad also overrides slot 17 (0x56bec); not written yet.
    virtual void unknown56820();
    virtual void unknown564c8();
#endif

private:
    EvVButton::ButtonType::Type buttonType;
#if defined(__APPLE__)
    // iPad layout (VirtualButton::VirtualButton at 0x56c58, 140 bytes): the
    // region's centre and its copy. Offsets in the names are the iPad's.
    float ipadUnknown124, ipadUnknown128;
    float ipadUnknown132, ipadUnknown136;
#endif
};

#endif
