#ifndef WCH_UI_ANIMATED_BUTTON_H
#define WCH_UI_ANIMATED_BUTTON_H

#include "VirtualButton.h"

class AnimObject;

class AnimatedButton : public VirtualButton {
public:
    AnimatedButton(ASprite*, int, EvVButton::ButtonType::Type);
    virtual ~AnimatedButton();
    virtual void update(double elapsed);
    virtual void draw2d() const;
    void setAnim(int animation);
#if defined(__APPLE__)
    // The iPad passes the weapon's silver and gold skin flags (0x55e6c).
    void setWeaponAnim(int weapon, bool silver, bool gold);
#else
    void setWeaponAnim(int weapon);
#endif
    void grayOut(bool gray);

private:
    AnimObject* animationObject;
};

#endif
