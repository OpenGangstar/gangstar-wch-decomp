#ifndef WCH_UI_SLIDE_CONTROL_H
#define WCH_UI_SLIDE_CONTROL_H

#include "../hud/HudElement.h"

class SlideControl : public HudElement {
public:
    enum SlideControlMode { Horizontal, Vertical };
    SlideControl(ASprite*, int, int, SlideControlMode);
#if defined(__APPLE__)
    // iPad: weak inline; its base variant (0x87314) is called, never inlined.
    __attribute__((noinline)) virtual ~SlideControl() {}
#else
    virtual ~SlideControl();
#endif
    virtual void update(double elapsed);
    virtual void reset();
    virtual void processTouch(long touch);
    virtual void processTouchRelease();
    virtual void draw2d() const;
#if defined(__APPLE__)
    // 0x8693c: also moves the knob's centre, then stores unknown32/36's copies.
    virtual void unknown56554(float dx, float dy);
    // 0x86784: applies the pending offset to touchRegion.
    virtual void unknown56820();
#endif

private:
    int minimumX, maximumX, minimumY, maximumY;
    int mode;
    float unknown76;
    float unknown80;
    float unknown84;
#if defined(__APPLE__)
    // The iPad keeps the knob's centre in the base class (+0x40, +0x44).
#define knobCenterX ipadUnknown64
#define knobCenterY ipadUnknown68
#else
    float knobCenterX, knobCenterY;
#endif
    union { bool releasedUp; bool upward; };
    union { bool releasedRight; bool rightward; };
    bool horizontal;
    unsigned char unknown99;
    int handleFrame;
};

#endif
