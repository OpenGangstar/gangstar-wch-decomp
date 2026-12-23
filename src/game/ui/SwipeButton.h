#ifndef WCH_UI_SWIPE_BUTTON_H
#define WCH_UI_SWIPE_BUTTON_H

#include "../hud/HudElement.h"

class SwipeButton : public HudElement {
public:
    SwipeButton(ASprite* sprite, int frame);
#if defined(__APPLE__)
    // iPad: weak inline; its base variant (0x88278) is called, never inlined.
    virtual inline ~SwipeButton() __attribute__((noinline));
#else
    virtual inline ~SwipeButton();
#endif
    virtual void update(double elapsed);
    virtual void draw2d() const;
    virtual void processTouch(long touch);
    virtual void processTouchRelease();
#if defined(__APPLE__)
    // Overrides of HudElement's iPad-only virtuals (0x88818, 0x8868c): the
    // element's centre is kept in ipadUnknown64/68.
    virtual void unknown56554(float dx, float dy);
    virtual void unknown56820();
#endif

protected:
    int swipeDirection;
};

inline SwipeButton::~SwipeButton() {}

#endif
