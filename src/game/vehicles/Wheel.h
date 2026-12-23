#ifndef WCH_VEHICLES_WHEEL_H
#define WCH_VEHICLES_WHEEL_H

#include "../hud/HudElement.h"

class Wheel : public HudElement {
public:
    Wheel(ASprite*, int);
    virtual ~Wheel();
    virtual void update(double);
    virtual void setHand(bool);
    virtual void processTouch(long);
    virtual void processTouchRelease();
    virtual void draw2d() const;
private:
    void setAnchor(float x, float y) { unknown32 = x; unknown36 = y; }
    bool positiveDirection;
    float displacement;
#if defined(__APPLE__)
    // iPad (constructor 0x57160, 0x94 bytes): the wheel turns by the angle swept
    // around its centre, which HudElement keeps at 64/68.
    unsigned int maximumDisplacement;
    float centerX;
    float centerY;
    float angle;
    int previousTouchX;
    int previousTouchY;
#else
    float centerX;
    float centerY;
    unsigned int maximumDisplacement;
    float previousTouchX;
    float previousTouchY;
#endif
};

#endif
