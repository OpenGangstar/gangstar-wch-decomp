/*
 * Radio
 *
 * Original file: Radio.cpp
 * Area:          audio
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of Radio.cpp here, in the order they appear in the library.
 */

#include "../core/Sections.h"
#include "SoundManager.h"
#include "../core/ASprite.h"
#include "../characters/AnimObject.h"
#include "Radio.h"

void Radio::show()
{
    flags |= 1;
    if (SoundManager::getInstance()->flags & 0x20)
        animation->SetAnim(mutedAnimation);
    else
        animation->SetAnim(stationAnimation + SoundManager::getInstance()->radioStation);
}

Radio::~Radio() { delete animation; }

#if defined(__APPLE__)
// iPad (0x87ad0-0x88530): the radio is wired to the iPod player, and the
// station names slide when the station changes.
#include "../app/Application.h"
#include "../input/TouchScreenBase.h"
#include "IPodPlayer.h"

// ASprite's clip rectangle (private there).
struct SpriteClipView {
    unsigned char unknown0[36];
    int left, top, right, bottom;
    void set(int l, int t, int r, int b) { left = l; top = t; right = r; bottom = b; }
};

// Header inlines of SoundManager on the iPad (0x8841c, 0x884a4, 0x884e8).
inline void SoundManager::changeRadioStation(int station)
{
    if (flags & 1) {
        if ((flags & 0x120) == 0x20) {
            unknownd4990(ipadUnknown72);
        } else {
            stop(radioTrack, soundEntries[radioTrack].channel, 0);
            radioTrack = 124;
            unknown316fc(124, false, 2000, true);
            radioStation = station;
        }
    }
}

inline void SoundManager::lastRadioStation()
{
    if (flags & 1) {
        if ((flags & 0x120) == 0x20) {
            unknownd497c(ipadUnknown72);
        } else {
            int station = radioStation - 1;
            if (station < 0)
                station = radio.stationCount - 1;
            changeRadioStation(station);
        }
    }
}

inline void SoundManager::nextRadioStation()
{
    if (flags & 1) {
        if ((flags & 0x120) == 0x20) {
            unknownd4990(ipadUnknown72);
        } else {
            int station = radioStation + 1;
            if (station >= radio.stationCount)
                station = 0;
            changeRadioStation(station);
        }
    }
}

void Radio::update(double)
{
    if (slideStep != 0) {
        slideOffset += slideStep;
        if (slideStep > 0) {
            if (slideOffset > 99)
                slideStep = 0;
        } else if (slideOffset <= 0) {
            slideStep = 0;
        }
    }
    unknown56820();
}

void Radio::draw2d() const
{
    if (flags & 1) {
        const int x = static_cast<int>(unknown32);
        const int y = static_cast<int>(unknown36 + ipadUnknown84);
        if (radioFlags & 1) {
            sprite->PaintFrame(disabledFrame, x, y, 0);
        } else {
            SwipeButton::draw2d();
            ASprite* names = animation->sprite;
            SpriteClipView* clip = reinterpret_cast<SpriteClipView*>(names);
            if (SoundManager::getInstance()->flags & 0x20) {
                animation->Draw();
                return;
            }
            // Retail's block order: the test lies after the cases it selects.
            goto test;
        still:
            names->PaintFrame(unknown68 + SoundManager::getInstance()->radioStation, x, y, 0);
            return;
        sliding:
            if (slideStep < 0) {
                const int position = x + slideOffset;
                clip->set(75 - position, 0, 100, 50);
                names->PaintFrame(leavingFrame, position - 100, y, 0);
                clip->set(0, 0, 100 - position, 50);
                names->PaintFrame(enteringFrame, position, y, 0);
                clip->set(0, 0, -1, -1);
            } else {
                const int position = x + slideOffset;
                clip->set(75 - position, 0, 100, 50);
                names->PaintFrame(enteringFrame, position - 100, y, 0);
                clip->set(0, 0, 100 - position, 50);
                names->PaintFrame(leavingFrame, position, y, 0);
                clip->set(0, 0, -1, -1);
            }
            return;
        test:
            if (slideStep == 0)
                goto still;
            goto sliding;
        }
    }
}

Radio::Radio(ASprite* sprite, int frame, int firstStation, int value1,
             int value2, int disabled, int muted)
    : SwipeButton(sprite, frame), animation(new AnimObject), stationAnimation(firstStation),
      unknown68(value1), unknown72(value2), disabledFrame(disabled),
      mutedAnimation(muted), radioFlags(0), slideStep(0)
{
    unknown32 = 0.0f;
    unknown36 = 0.0f;
    animation->sprite = sprite;
}

void Radio::processTouch(long touch)
{
    if ((flags & 1) && !(radioFlags & 1)) {
        SwipeButton::processTouch(touch);
        if (swipeDirection & 2) {
            leavingFrame = unknown68 + SoundManager::getInstance()->radioStation;
            SoundManager::getInstance()->lastRadioStation();
            enteringFrame = unknown68 + SoundManager::getInstance()->radioStation;
            slideStep = -5;
            slideOffset = 100;
        } else if (swipeDirection & 4) {
            leavingFrame = unknown68 + SoundManager::getInstance()->radioStation;
            SoundManager::getInstance()->nextRadioStation();
            enteringFrame = unknown68 + SoundManager::getInstance()->radioStation;
            slideStep = 5;
            slideOffset = 0;
        }
        SoundManager::getInstance(); // retail ignores the result
    }
    const Point2D<short>* point = Application::GetInstance()->GetTouchScreen()->getTouchPoint(touch);
    if (point)
        unknown56554(point->x - ipadUnknown64, point->y - ipadUnknown68);
}
#else
void Radio::draw2d() const
{
    if (flags & 1) {
        if (radioFlags & 1) {
            sprite->PaintFrame(disabledFrame, 0, 0, 0);
        } else {
            SwipeButton::draw2d();
            animation->Draw();
        }
    }
}

Radio::Radio(ASprite* sprite, int frame, int firstStation, int value1,
             int value2, int disabled, int muted)
    : SwipeButton(sprite, frame), animation(new AnimObject), stationAnimation(firstStation),
      unknown68(value1), unknown72(value2), disabledFrame(disabled),
      mutedAnimation(muted), radioFlags(0)
{
    animation->sprite = sprite;
}

void Radio::processTouch(long touch)
{
    if (!(flags & 1) || (radioFlags & 1))
        return;
    SwipeButton::processTouch(touch);
    if (swipeDirection == 1)
        SoundManager::getInstance()->lastRadioStation();
    else if (swipeDirection == 2)
        SoundManager::getInstance()->nextRadioStation();
    if (!(SoundManager::getInstance()->flags & 0x20))
        animation->SetAnim(stationAnimation + SoundManager::getInstance()->radioStation);
}
#endif

// Recovered translation-unit SDK string startup callbacks.
#include "../core/LocalStringStartupStorage.h"
#include "../core/LocalStartupText.h"

void operator delete(void*) throw();
extern "C" {
static void __tcf_0() __attribute__((used));
}

extern void* __dso_handle;
extern "C" {
int __aeabi_atexit(void*, void (*)(void*), void*);
void* _ZN3irr4core6stringIcNS0_12irrAllocatorIcEEEaSIcEERS4_PKT_(void*, const char*) __attribute__((weak));
}

extern "C" {
static void __tcf_0()
{
    irr::scene::quake3::LocalStringStorage& value = irr::scene::quake3::irrEmptyStringc;
    if (!value.reference && value.array && value.array != WCH_LOCAL_INLINE_BUFFER(value))
        ::operator delete(value.array);
}
}

#include "../core/IPadSdkStartup.h"
static void __static_initialization_and_destruction_0(int initialize, int priority) __attribute__((used));
static void __static_initialization_and_destruction_0(int initialize, int priority)
{
#if defined(__APPLE__)
    WCH_IPAD_SDK_STARTUP(__tcf_0)
#else
    if (initialize == 1) if (priority == 65535) {
        irr::scene::quake3::LocalStringStorage& value = irr::scene::quake3::irrEmptyStringc;
        value.array = 0;
        value.allocated = 0;
        value.used = 0;
        value.reference = false;
        _ZN3irr4core6stringIcNS0_12irrAllocatorIcEEEaSIcEERS4_PKT_(&value, localStartupEmptyText);
        __aeabi_atexit(0, reinterpret_cast<void (*)(void*)>(__tcf_0), &__dso_handle);
    }
#endif
}

extern "C" {
static void _GLOBAL__I__ZN5RadioC2EP7ASpriteiiiiii() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN5RadioC2EP7ASpriteiiiiii;
static void _GLOBAL__I__ZN5RadioC2EP7ASpriteiiiiii()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}
