#ifndef WCH_INPUT_ANALOG_STICK_H
#define WCH_INPUT_ANALOG_STICK_H

#include "../hud/HudElement.h"

class AnalogStick : public HudElement {
public:
    enum Mode { Mode0, Mode1, Mode2, ModeForceWidth = 0x7fffffff };

    AnalogStick(ASprite*, int, int);
    virtual ~AnalogStick();
    void switchMode(Mode value);
    virtual void reset();
    virtual void update(double elapsed);
    virtual void draw2d() const;
    virtual void processTouch(long id);
    virtual void processTouchRelease();
#if defined(__APPLE__)
    // iPad-only HudElement slots 17-19, overridden at 0x554d8, 0x55008 and
    // 0x5505c: the stick also moves its rest position (ipadUnknown64/68).
    virtual void unknown56554(float dx, float dy);
    virtual void unknown56820();
    virtual void unknown564c8();
#endif

private:
    unsigned char unknown56[4];
    int stickRadius;
    float displacement;
    bool releasedHorizontal, releasedVertical;
    unsigned char unknown70[2];
    float displacementX;
    float displacementY;
    float magnitude;
#if defined(__APPLE__)
    // iPad: the draw origin is HudElement's unknown32/unknown36 (processTouch
    // 0x556d4 reads +0x20/+0x24); mode is at +0x9c (switchMode 0x55000).
    float drawPositionX, drawPositionY;
#define WCH_STICK_ORIGIN_X unknown32
#define WCH_STICK_ORIGIN_Y unknown36
#else
    float drawOriginX, drawOriginY, drawPositionX, drawPositionY;
#define WCH_STICK_ORIGIN_X drawOriginX
#define WCH_STICK_ORIGIN_Y drawOriginY
#endif
    Mode mode;
    int stickFrame;
};

#endif
