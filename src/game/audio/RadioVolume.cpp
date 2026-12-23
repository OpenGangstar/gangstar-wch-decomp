/*
 * The HUD's music volume control (iPad only, 0x87b14-0x88600).
 *
 * The class name is not known. Retail built it in the same unit as Radio
 * (the two classes' functions alternate); it has its own file here because
 * the Android build has no such class and compiles nothing from this file.
 */
#if defined(__APPLE__)

#include "RadioVolume.h"
#include "SoundManager.h"
#include "../app/Application.h"
#include "../characters/AnimObject.h"
#include "../core/ASprite.h"
#include "../input/TouchScreenBase.h"

// 0x883b8: an inline member of SoundManager in retail; its name is not known.
inline void unknown883b8(SoundManager* self, float volume, bool apply)
{
    self->ipadUnknown160 = volume;
    if (apply && SoundManager::getInstance()->radioTrack != -1)
        self->setVolume(self->radioTrack, self->soundEntries[self->radioTrack].channel, volume);
    self->setMusicVolume(self->ipadUnknown160);
}

void Unknown87ccc::processTouchRelease()
{
    if (!(flags & 1) || (volumeFlags & 1))
        return;
    volume += dragVolume;
    if (volume < 0.0f)
        volume = 0.0f;
    else if (volume > 1.0f)
        volume = 1.0f;
    dragVolume = 0.0f;
    show();
}

void Unknown87ccc::show()
{
    unknown883b8(SoundManager::getInstance(), volume, true);
    flags |= 1;
    if (SoundManager::getInstance()->radioTrack != -1) {
        if (shownVolume != volume) {
            shownVolume = volume;
            unknown883b8(SoundManager::getInstance(), volume, true);
        }
        const int range = lastAnimation - firstAnimation;
        animation->SetAnim(firstAnimation + range - static_cast<int>(range * volume));
    }
}

Unknown87ccc::Unknown87ccc(ASprite* sprite, int frame, int first, int last, int disabled)
    : SwipeButton(sprite, frame), animation(new AnimObject), unknown80(frame), firstAnimation(first),
      lastAnimation(last), disabledFrame(disabled), volumeFlags(0), volume(1.0f), shownVolume(-1.0f),
      dragVolume(0.0f)
{
    animation->sprite = sprite;
}

void Unknown87ccc::draw2d() const
{
    if (flags & 1) {
        if (volumeFlags & 1) {
            sprite->PaintFrame(disabledFrame, static_cast<int>(unknown32),
                static_cast<int>(unknown36 + ipadUnknown84), 0);
        } else {
            SwipeButton::draw2d();
            animation->Draw();
        }
    }
}

void Unknown87ccc::processTouch(long touch)
{
    if ((flags & 1) && !(volumeFlags & 1)) {
        const int range = lastAnimation - firstAnimation;
        const Point2D<short>* point = Application::GetInstance()->GetTouchScreen()->getTouchPoint(touch);
        const Point2D<short>* first = Application::GetInstance()->GetTouchScreen()->getFirstTouchPoint(touch);
        dragVolume = (first->y - point->y) * 0.02f;
        float value = volume + dragVolume;
        if (value < 0.0f)
            value = 0.0f;
        else if (value > 1.0f)
            value = 1.0f;
        if (SoundManager::getInstance()->flags & 0x20) {
        used: // retail's block order: the first branch holds the shared end
            flags |= 2;
            return;
        }
        unknown883b8(SoundManager::getInstance(), value, true);
        animation->SetAnim(firstAnimation + range - static_cast<int>(range * value));
        goto used;
    }
}

inline void Unknown87ccc::hide()
{
    flags &= ~3u;
    wasInRegionLastFrame = false;
    volume = SoundManager::getInstance()->playbackVolume;
    shownVolume = -1.0f;
}

inline Unknown87ccc::~Unknown87ccc() { delete animation; }

#define WCH_IPAD_STARTUP_ENTRY _GLOBAL__I_RadioVolume
#include "../core/IPadSdkStartupUnit.h"
#endif
