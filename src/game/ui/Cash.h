#ifndef WCH_UI_CASH_H
#define WCH_UI_CASH_H

#include "../hud/HudElement.h"

class Cash : public HudElement {
public:
    Cash(ASprite*, int, int, int, int, int);
    virtual ~Cash();
    virtual void update(double elapsed);
    virtual void draw2d() const;
    void SetCash(int amount);
    int GetCash();
    void AlignLeft();
    void AlignRight();
    void SetPosition(int x, int y);

private:
    void align(bool left) __attribute__((always_inline));
    void drawCash(int amount, const int*, int& x, int y) const;

    int cash;
    int digitFrames[10];
    int firstFrame;
    int dollarFrame;
    int commaFrame;
    int periodFrame;
    int unknown116;
    int unknown120;
#if !defined(__APPLE__)
    // iPad (Cash ctor at 0x83f78, 192 bytes): no own position; SetPosition
    // (0x83cb0) stores floats into HudElement::unknown32/36.
    int positionX;
    int positionY;
#endif
    bool alignedLeft;
};

#endif
