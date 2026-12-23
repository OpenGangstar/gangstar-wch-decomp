#ifndef WCH_AUDIO_RADIO_H
#define WCH_AUDIO_RADIO_H

#include "../ui/SwipeButton.h"

class AnimObject;

class Radio : public SwipeButton {
public:
    Radio(ASprite* sprite, int frame, int stationAnimation, int value1,
          int value2, int disabledFrame, int mutedAnimation);
    virtual inline ~Radio();
    virtual inline void show();
    virtual void draw2d() const;
    virtual void processTouch(long touch);
#if defined(__APPLE__)
    virtual void update(double elapsed); // iPad 0x87ad0: moves the station names
#endif

private:
    friend class CControlManager;
    friend class CHudManager;
    AnimObject* animation;
    int stationAnimation;
    int unknown68;
    int unknown72;
    int disabledFrame;
    int mutedAnimation;
    unsigned int radioFlags;
#if defined(__APPLE__)
    // iPad (168 bytes): the station name slides out while the next slides in.
    int slideStep;    // +0x98: -5, 0 or 5 per update
    int slideOffset;  // +0x9c: 0..100
    int leavingFrame; // +0xa0
    int enteringFrame; // +0xa4
#endif
};

#endif
