#ifndef WCH_HUD_HUD_ELEMENT_H
#define WCH_HUD_HUD_ELEMENT_H
#include "../core/FrameInterfaces.h"
class ASprite;
#include "../core/TouchInterfaces.h"
// Four floats written by SetElemRegion; coordinate meanings remain provisional.
struct HudTouchRegion { float coordinates[4]; };
#include "../core/Rect.h"
// Recovered virtual slots and 56-byte extent. Coordinate meanings and the
// two zero-initialized fields at offsets 32/36 remain provisional.
class HudElement : public IUpdatable, public IDrawable, public ITouchable {
public:
    HudElement(ASprite*, int, bool);
    virtual ~HudElement();
    virtual void update(double);
    virtual void hide();
    virtual void show();
    virtual bool isVisible() const;
    virtual bool isBlinking() const;
    virtual irr::core::rect<float> getTouchRegion() const;
    virtual void reset();
    virtual void setHand(bool);
    virtual void processTouch(long);
    virtual void processTouchRelease();
    virtual bool isUsed() const;
    virtual void setUsed(bool);
    virtual void draw() const;
    virtual void draw2d() const;
    virtual int getDrawingLayer() const;
#if defined(__APPLE__)
    // iPad-only virtual slots 17-19 (HudElement vtable at 0x4b30a8) and
    // helpers. Their names are not known; each is named by its address.
    // 0x56554: if ipadUnknown105, moves unknown32/36 and the pending offset
    // ipadUnknown108/112 by (dx, dy).
    virtual void unknown56554(float dx, float dy);
    // 0x56820: if ipadUnknown105, applies the pending offset to touchRegion.
    virtual void unknown56820();
    // 0x564c8: restores touchRegion and unknown32/36 from their copies.
    virtual void unknown564c8();
    void unknown56470();
    void unknown564a8();
    void unknown564b4();
    // CHudManager::unknown4fed0 (0x4fed0) writes ipadUnknown105 directly.
    friend class CHudManager;
#endif
    void SetElemRegion(float, float, float, float);
    void blink(bool enabled, bool force);
    void updateBlinkTimer(int elapsed);
    void setWasInRegionLastFrame(bool value);
protected:
    unsigned int flags;
    HudTouchRegion touchRegion;
    float unknown32,unknown36;
#if defined(__APPLE__)
    // iPad layout (HudElement::HudElement at 0x56750, 120 bytes): copies of
    // touchRegion and unknown32/36 at 40, six floats at 64, and five more
    // fields after unknown52. Offsets in the names are the iPad's.
    HudTouchRegion ipadUnknown40;
    float ipadUnknown56, ipadUnknown60;
    float ipadUnknown64, ipadUnknown68, ipadUnknown72, ipadUnknown76, ipadUnknown80;
    float ipadUnknown84;
#endif
    bool wasInRegionLastFrame;
    unsigned char unknown41[3];
    ASprite* sprite;
    int frame;
    int unknown52;
#if defined(__APPLE__)
    bool ipadUnknown104;
    bool ipadUnknown105;
    float ipadUnknown108, ipadUnknown112;
    bool ipadUnknown116;
#endif
};
#endif
