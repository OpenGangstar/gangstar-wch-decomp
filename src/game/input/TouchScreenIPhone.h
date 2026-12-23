#ifndef WCH_INPUT_TOUCH_SCREEN_IPHONE_H
#define WCH_INPUT_TOUCH_SCREEN_IPHONE_H

#include "TouchScreenBase.h"
#if defined(__APPLE__)
// iPad 1.0.0: the Cocoa view hands its touches to the four functions below, so
// the class receives no Irrlicht events (one base, 444 bytes).
class TouchScreenIPhone : public TouchScreenBase {
public:
    TouchScreenIPhone(float left, float top, float right, float bottom);
    virtual ~TouchScreenIPhone();
    virtual short getLeftBound() const;
    virtual short getRightBound() const;
    virtual short getTopBound() const;
    virtual short getBottomBound() const;
    virtual long getTouchIDInRegion(const irr::core::rect<float>& region) const;
    virtual bool isRegionPressed(const irr::core::rect<float>& region) const;

    // One UITouch each: location, timestamp, tap count, previous location and
    // the touch itself as the external ID. Called with the cancelled (0x28ac4),
    // began (0x28b74), moved (0x28c24) and ended (0x28cd4) touches.
    void unknown28ac4(float x, float y, double timestamp, int tapCount, float previousX, float previousY, long touch);
    void unknown28b74(float x, float y, double timestamp, int tapCount, float previousX, float previousY, long touch);
    void unknown28c24(float x, float y, double timestamp, int tapCount, float previousX, float previousY, long touch);
    void unknown28cd4(float x, float y, double timestamp, int tapCount, float previousX, float previousY, long touch);

private:
    short left, right, top, bottom;
};
#else
#include "TouchScreenMouseEvent.h"

class TouchScreenIPhone : public TouchScreenBase, public irr::IEventReceiver {
public:
    TouchScreenIPhone(float left, float top, float right, float bottom);
    virtual ~TouchScreenIPhone();
    virtual bool OnEvent(const irr::SEvent& event);
    virtual short getLeftBound() const;
    virtual short getRightBound() const;
    virtual short getTopBound() const;
    virtual short getBottomBound() const;
    virtual long getTouchIDInRegion(const irr::core::rect<float>& region) const;
    virtual bool isRegionPressed(const irr::core::rect<float>& region) const;

private:
    short left, right, top, bottom;
};
#endif

#endif
