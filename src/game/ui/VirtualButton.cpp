/*
 * VirtualButton
 *
 * Original file: VirtualButton.cpp
 * Area:          ui
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of VirtualButton.cpp here, in the order they appear in the library.
 */

#if defined(__APPLE__)
// The build gives this unit default visibility; retail's is hidden. The
// sprite class keeps its default so its statics stay ordinary imports.
#include "../core/ASprite.h"
#pragma GCC visibility push(hidden)
#endif
#include "../core/Sections.h"
#include "VirtualButton.h"
#include "VirtualButtonEvent.h"
#include "../app/Application.h"
#include "../core/ASprite.h"
#include "../core/GameEventMethods.h"
#include "../input/TouchScreenBase.h"
#include "../core/EventManager.h"
#include "VirtualButtonDestructor.h"

#if defined(__APPLE__)
extern "C" void _ZNK11Application12unknown1f11cERfS0_(const Application*, float&, float&); // screen size over 1024x768
void VirtualButton::update(double)
{
    if (flags & 1) {
        TouchScreenBase* screen = Application::GetInstance()->GetTouchScreen();
        float scaleX, scaleY;
        _ZNK11Application12unknown1f11cERfS0_(Application::GetInstance(), scaleX, scaleY);
        float left = touchRegion.coordinates[0];
        irr::core::rect<float> region(touchRegion.coordinates[0], touchRegion.coordinates[1], touchRegion.coordinates[2], touchRegion.coordinates[3]);
        left *= scaleX;
        region.UpperLeftCorner.X = left;
        region.UpperLeftCorner.Y *= scaleY;
        region.LowerRightCorner.X *= scaleX;
        region.LowerRightCorner.Y *= scaleY;
        const long id = screen->getTouchIDInitiatedInRegion(region);
        if (id != -1)
            processTouch(id);
        else if (isUsed())
            processTouchRelease();
        wasInRegionLastFrame = screen->getTouchIDInRegion(region) != -1;
    }
}
#else
void VirtualButton::update(double)
{
    if (flags & 1) {
        TouchScreenBase* screen = Application::GetInstance()->GetTouchScreen();
        const irr::core::rect<float>& region = reinterpret_cast<const irr::core::rect<float>&>(touchRegion);
        const long id = screen->getTouchIDInitiatedInRegion(region);
        if (id != -1)
            processTouch(id);
        else if (isUsed())
            processTouchRelease();
        wasInRegionLastFrame = screen->getTouchIDInRegion(region) != -1;
    }
}
#endif

#if defined(__APPLE__)
VirtualButton::VirtualButton(ASprite* image, int firstFrame, EvVButton::ButtonType::Type type, bool hand)
    : HudElement(image, firstFrame, hand), buttonType(type), ipadUnknown124(0.0f), ipadUnknown128(0.0f),
      ipadUnknown132(0.0f), ipadUnknown136(0.0f)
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
    const float centerY = (bottom + y) * 0.5f;
    ipadUnknown124 = (x + right) * 0.5f;
    ipadUnknown128 = centerY;
    ipadUnknown40.coordinates[0] = touchRegion.coordinates[0];
    ipadUnknown40.coordinates[1] = touchRegion.coordinates[1];
    ipadUnknown40.coordinates[2] = touchRegion.coordinates[2];
    ipadUnknown40.coordinates[3] = touchRegion.coordinates[3];
    ipadUnknown56 = unknown32;
    ipadUnknown60 = unknown36;
    ipadUnknown132 = ipadUnknown124;
    ipadUnknown136 = centerY;
}
#else
VirtualButton::VirtualButton(ASprite* image, int firstFrame, EvVButton::ButtonType::Type type, bool hand)
    : HudElement(image, firstFrame, hand), buttonType(type)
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
static void _GLOBAL__I__ZN13VirtualButtonC2EP7ASpriteiN9EvVButton10ButtonType4TypeEb() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN13VirtualButtonC2EP7ASpriteiN9EvVButton10ButtonType4TypeEb;
static void _GLOBAL__I__ZN13VirtualButtonC2EP7ASpriteiN9EvVButton10ButtonType4TypeEb()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}

extern "C" {
static void __tcf_2()
{
    irr::scene::quake3::LocalStringStorage& value = irr::scene::quake3::irrEmptyStringc;
    if (!value.reference && value.array && value.array != WCH_LOCAL_INLINE_BUFFER(value))
        ::operator delete(value.array);
}
}


#if defined(__APPLE__)
void VirtualButton::processTouchRelease()
{
    if ((flags & 1) && (flags & 2)) {
        // The iPad never destroys these events (trivial storage reuse).
        unsigned int released[sizeof(EvVirtualButton) / sizeof(unsigned int)];
        unsigned int canceled[sizeof(EvVirtualButton) / sizeof(unsigned int)];
        if (wasInRegionLastFrame) {
            EventManager* events = Application::GetInstance()->GetEventManager();
            events->raise(*new (released) EvVirtualButton(EvVirtualButton::Released, buttonType));
        } else {
            EventManager* events = Application::GetInstance()->GetEventManager();
            events->raise(*new (canceled) EvVirtualButton(EvVirtualButton::Canceled, buttonType));
        }
        flags &= ~2u;
    }
    unknown56820();
}
#else
void VirtualButton::processTouchRelease()
{
    if ((flags & 1) && (flags & 2)) {
        if (wasInRegionLastFrame) {
            EventManager* events = Application::GetInstance()->GetEventManager();
            events->raise(EvVirtualButton(EvVirtualButton::Released, buttonType));
        } else {
            EventManager* events = Application::GetInstance()->GetEventManager();
            events->raise(EvVirtualButton(EvVirtualButton::Canceled, buttonType));
        }
        flags &= ~2u;
    }
}
#endif

#if defined(__APPLE__)
void VirtualButton::processTouch(long touch)
{
    if (flags & 1) {
        const Point2D<short>* point = Application::GetInstance()->GetTouchScreen()->getTouchPoint(touch);
        unknown56554(point->x - ipadUnknown124, point->y - ipadUnknown128);
        // The iPad never destroys these events (trivial storage reuse).
        unsigned int held[sizeof(EvVirtualButton) / sizeof(unsigned int)];
        unsigned int pressed[sizeof(EvVirtualButton) / sizeof(unsigned int)];
        if (flags & 2) {
            EventManager* events = Application::GetInstance()->GetEventManager();
            events->raise(*new (held) EvVirtualButton(EvVirtualButton::Held, buttonType));
        } else {
            EventManager* events = Application::GetInstance()->GetEventManager();
            events->raise(*new (pressed) EvVirtualButton(EvVirtualButton::Pressed, buttonType));
            flags |= 2u;
        }
    }
}
#else
void VirtualButton::processTouch(long)
{
    if (flags & 1) {
        if (flags & 2) {
            EventManager* events = Application::GetInstance()->GetEventManager();
            events->raise(EvVirtualButton(EvVirtualButton::Held, buttonType));
        } else {
            EventManager* events = Application::GetInstance()->GetEventManager();
            events->raise(EvVirtualButton(EvVirtualButton::Pressed, buttonType));
            flags |= 2u;
        }
    }
}
#endif

#if defined(__APPLE__)
void VirtualButton::unknown56554(float dx, float dy)
{
    if (ipadUnknown105) {
        ipadUnknown124 += dx;
        ipadUnknown128 += dy;
        const float y = unknown36 + dy;
        unknown32 += dx;
        unknown36 = y;
        ipadUnknown108 += dx;
        ipadUnknown112 += dy;
        unknown564b4();
    }
}

void VirtualButton::unknown56820()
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

void VirtualButton::unknown564c8()
{
    HudElement::unknown564c8();
    ipadUnknown124 = ipadUnknown132;
    ipadUnknown128 = ipadUnknown136;
}
#endif
