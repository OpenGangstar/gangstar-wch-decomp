#ifndef WCH_AUDIO_RADIOVOLUME_H
#define WCH_AUDIO_RADIOVOLUME_H

#if defined(__APPLE__)
#include "../ui/SwipeButton.h"

class AnimObject;

// iPad only (vtable 0x4b4e74, 160 bytes): the HUD's music volume control, a
// vertical drag over the radio's place. Its real name is not known.
// CHudManager.h declares only the part it uses.
class Unknown87ccc : public SwipeButton {
public:
    Unknown87ccc(ASprite* sprite, int frame, int firstAnimation, int lastAnimation, int disabledFrame);
    virtual inline ~Unknown87ccc();
    virtual inline void hide();
    virtual void show();
    virtual void processTouch(long touch);
    virtual void processTouchRelease();
    virtual void draw2d() const;

private:
    AnimObject* animation;    // +0x7c
    int unknown80;            // the constructor's frame
    int firstAnimation;       // +0x84: shown at full volume
    int lastAnimation;        // +0x88: shown at volume 0
    int disabledFrame;        // +0x8c
    unsigned int volumeFlags; // +0x90: bit 0 disables the control
    float volume;             // +0x94
    float shownVolume;        // +0x98
    float dragVolume;         // +0x9c: the change of the drag in progress
};
#endif

#endif
