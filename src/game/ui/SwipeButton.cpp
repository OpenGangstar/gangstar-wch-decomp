/*
 * SwipeButton
 *
 * Original file: SwipeButton.cpp
 * Area:          ui
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of SwipeButton.cpp here, in the order they appear in the library.
 */

#include "../core/Sections.h"
#include "SwipeButton.h"
#if defined(__APPLE__)
#include "VirtualButton.h" // the packed sprite records
#endif
#include "../app/Application.h"
#include "../core/ASprite.h"
#include "../input/TouchScreenBase.h"

void SwipeButton::processTouchRelease() {}

#if defined(__APPLE__)
void SwipeButton::draw2d() const
{
    if (flags & 1)
        sprite->PaintFrame(frame, static_cast<int>(unknown32), static_cast<int>(unknown36 + ipadUnknown84), 0);
}
#else
void SwipeButton::draw2d() const
{
    if (flags & 1)
        sprite->PaintFrame(frame, 0, 0, 0);
}
#endif

#if defined(__APPLE__)
void SwipeButton::processTouch(long touch)
{
    if (flags & 1) {
        TouchScreenBase* screen = Application::GetInstance()->GetTouchScreen();
        screen->getTouchPoint(touch); // retail ignores the result
        int direction = screen->getSwipeDirection(touch);
        if (direction != 0 && !ipadUnknown105) {
            swipeDirection = direction;
            screen->clearTouchPoint(touch);
        } else {
            swipeDirection = 0;
        }
    }
}

void SwipeButton::unknown56820()
{
    if (ipadUnknown105) {
        const float dx = ipadUnknown108, dy = ipadUnknown112;
        touchRegion.coordinates[0] += dx;
        touchRegion.coordinates[1] += dy;
        touchRegion.coordinates[2] += dx;
        touchRegion.coordinates[3] += dy;
        ipadUnknown108 = 0.0f;
        ipadUnknown112 = 0.0f;
    }
}

void SwipeButton::unknown56554(float dx, float dy)
{
    if (ipadUnknown105) {
        ipadUnknown64 += dx;
        ipadUnknown68 += dy;
        const float y = unknown36 + dy;
        unknown32 += dx;
        unknown36 = y;
        ipadUnknown108 += dx;
        ipadUnknown112 += dy;
        unknown564b4();
    }
}
#else
void SwipeButton::processTouch(long touch)
{
    if (flags & 1) {
        TouchScreenBase* screen = Application::GetInstance()->GetTouchScreen();
        int direction = screen->getSwipeDirection(touch);
        if (direction == 0) {
            swipeDirection = 0;
        } else {
            swipeDirection = direction;
            screen->clearTouchPoint(touch);
        }
    }
}
#endif

void SwipeButton::update(double)
{
    if (flags & 1) {
        long touch = Application::GetInstance()->GetTouchScreen()->getTouchIDInitiatedInRegion(
            reinterpret_cast<const irr::core::rect<float>&>(touchRegion));
        if (touch != -1)
            processTouch(touch);
    }
}

#if defined(__APPLE__)
SwipeButton::SwipeButton(ASprite* image, int firstFrame)
    : HudElement(image, firstFrame, false), swipeDirection(0)
{
    const PackedSpriteFrame* entry = reinterpret_cast<const PackedSpriteFrame*>(sprite->GetFrame(firstFrame));
    const PackedSpriteFrameModule* part =
        reinterpret_cast<const PackedSpriteFrameModule*>(sprite->GetFModule(entry->firstModule));
    const PackedSpriteModule* module = reinterpret_cast<const PackedSpriteModule*>(sprite->GetModule(part->module));
    const float x = part->x;
    const float y = part->y;
    const float width = module->width;
    const float right = x + width;
    const float height = module->height;
    const float bottom = y + height;
    touchRegion.coordinates[0] = x;
    touchRegion.coordinates[1] = y;
    touchRegion.coordinates[2] = right;
    touchRegion.coordinates[3] = bottom;
    ipadUnknown68 = (bottom + y) * 0.5f;
    ipadUnknown64 = (x + right) * 0.5f;
    unknown32 = 0.0f;
    unknown36 = 0.0f;
    ipadUnknown72 = ipadUnknown64;
    ipadUnknown76 = ipadUnknown68;
}
#else
SwipeButton::SwipeButton(ASprite* image, int firstFrame)
    : HudElement(image, firstFrame, false), swipeDirection(0)
{
    const SpriteFrame* entry = sprite->GetFrame(firstFrame);
    const SpriteFrameModule* part = sprite->GetFModule(entry->firstModule);
    const SpriteModule* module = sprite->GetModule(part->module);
    const float x = part->x;
    const float y = part->y;
    const float width = module->width;
    const short height = module->height;
    const float right = x + width;
    touchRegion.coordinates[0] = x;
    touchRegion.coordinates[1] = y;
    touchRegion.coordinates[2] = right;
    const float heightFloat = height;
    touchRegion.coordinates[3] = y + heightFloat;
}
#endif

// Recovered translation-unit SDK startup callbacks.
#include "../core/LocalSdkStartupStorage.h"
#include "../core/LocalStartupText.h"

void operator delete(void*) throw();
extern "C" {
static void __tcf_2() __attribute__((used));
}

extern void* __dso_handle;
extern "C" {
int __aeabi_atexit(void*, void (*)(void*), void*);
void* _ZN3irr4core6stringIcNS0_12irrAllocatorIcEEEaSIcEERS4_PKT_(void*, const char*) __attribute__((weak));
}

extern "C" {
static void __tcf_2()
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
    WCH_IPAD_SDK_STARTUP(__tcf_2)
#else
    if (initialize == 1) if (priority == 65535) {
        irr::scene::quake3::LocalStringStorage& value = irr::scene::quake3::irrEmptyStringc;
        value.array = 0;
        value.allocated = 0;
        value.used = 0;
        value.reference = false;
        _ZN3irr4core6stringIcNS0_12irrAllocatorIcEEEaSIcEERS4_PKT_(&value, localStartupEmptyText);
        __aeabi_atexit(0, reinterpret_cast<void (*)(void*)>(__tcf_2), &__dso_handle);
        new (irr::ps::vHalf) irr::ps::LocalVector3(0.5f, 0.5f, 0.5f);
    }
#endif
}

extern "C" {
static void _GLOBAL__I__ZN11SwipeButtonC2EP7ASpritei() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN11SwipeButtonC2EP7ASpritei;
static void _GLOBAL__I__ZN11SwipeButtonC2EP7ASpritei()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}
