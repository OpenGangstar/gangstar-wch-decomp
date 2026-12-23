#ifndef WCH_UI_VIRTUAL_BUTTON_H
#define WCH_UI_VIRTUAL_BUTTON_H

#include "../hud/HudElement.h"

struct EvVButton {
    struct ButtonType {
        enum Type { ForceWidth = 0x7fffffff };
    };
};

#if defined(__APPLE__)
// The iPad reads sprite records unaligned: its ASprite structures are packed.
struct __attribute__((packed)) PackedSpriteFrame {
    short moduleCount;
    unsigned char unknown2[18];
    short firstModule;
};
struct __attribute__((packed)) PackedSpriteFrameModule {
    unsigned short module;
    short x;
    short y;
};
struct __attribute__((packed)) PackedSpriteModule {
    unsigned char unknown0[6];
    short width;
    short height;
};
#endif

class VirtualButton : public HudElement {
public:
    VirtualButton(ASprite*, int, EvVButton::ButtonType::Type, bool);
#if defined(__APPLE__)
    // iPad: weak inline; its base variant (0x562bc) is called, never inlined.
    __attribute__((noinline)) virtual ~VirtualButton() {}
#else
    virtual ~VirtualButton() __attribute__((long_call));
#endif
    virtual void update(double);
    virtual void processTouch(long);
    virtual void processTouchRelease();
#if defined(__APPLE__)
    virtual void unknown56554(float dx, float dy);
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
