/*
 * WantedMeter
 *
 * Original file: WantedMeter.cpp
 * Area:          missions
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of WantedMeter.cpp here, in the order they appear in the library.
 */

// Recovered translation-unit SDK startup callbacks.
#include "../core/Sections.h"
#include "../core/LocalSdkStartupStorage.h"
#include "WantedLevelManagerSingleton.h"
#include "../characters/AnimObject.h"
#include "WantedMeter.h"
#include "../ui/VirtualButton.h"
#include "../core/LocalStartupText.h"

void operator delete(void*) throw();
extern "C" {
static void __tcf_3() __attribute__((used));
}

extern void* __dso_handle;
extern "C" {
int __aeabi_atexit(void*, void (*)(void*), void*);
void* _ZN3irr4core6stringIcNS0_12irrAllocatorIcEEEaSIcEERS4_PKT_(void*, const char*) __attribute__((weak));
}

extern "C" {
static void __tcf_3()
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
    WCH_IPAD_SDK_STARTUP(__tcf_3)
#else
    if (initialize == 1) if (priority == 65535) {
        irr::scene::quake3::LocalStringStorage& value = irr::scene::quake3::irrEmptyStringc;
        value.array = 0;
        value.allocated = 0;
        value.used = 0;
        value.reference = false;
        _ZN3irr4core6stringIcNS0_12irrAllocatorIcEEEaSIcEERS4_PKT_(&value, localStartupEmptyText);
        __aeabi_atexit(0, reinterpret_cast<void (*)(void*)>(__tcf_3), &__dso_handle);
        new (irr::ps::vHalf) irr::ps::LocalVector3(0.5f, 0.5f, 0.5f);
    }
#endif
}

extern "C" {
static void _GLOBAL__I__ZN11WantedMeterC2EP7ASpritei() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN11WantedMeterC2EP7ASpritei;
static void _GLOBAL__I__ZN11WantedMeterC2EP7ASpritei()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}

void WantedMeter::draw2d() const
{
    if (!(flags & 1))
        return;
    const int level = WantedLevelManager::getInstance()->unknown8;
    for (int i = 0; i < level; ++i)
        stars[i]->Draw();
}

WantedMeter::~WantedMeter()
{
    for (int i = 0; i < 5; ++i)
        delete stars[i];
}

#include "WantedMeter.h"
#include "../ui/VirtualButton.h"
#include "../characters/AnimObject.h"

#if defined(__APPLE__)
void WantedMeter::update(double elapsed)
{
    if (!(flags & 1))
        return;

    int firstAnimation = frame;
    if (WantedLevelManager::getInstance()->unknown72 <= 0)
        firstAnimation += 5;

    for (int i = 0; i < 5; ++i) {
        stars[i]->SetAnim(firstAnimation + i);
        stars[i]->UpdateFrame(elapsed);
    }
}
#else
void WantedMeter::update(double)
{
    if (!(flags & 1))
        return;

    int firstAnimation = frame;
    if (__builtin_expect(WantedLevelManager::getInstance()->unknown72 <= 0, 1))
        firstAnimation += 5;

    for (int i = 0; i < 5; ++i) {
        stars[i]->SetAnim(firstAnimation + i);
        stars[i]->UpdateFrame();
    }
}
#endif

#include "../core/ASprite.h"

#if defined(__APPLE__)
WantedMeter::WantedMeter(ASprite* image, int animation)
    : HudElement(image, animation, true), wantedLevel(0), timer(0)
{
    for (int i = 0; i < 5; ++i) {
        AnimObject* star = new AnimObject;
        stars[i] = star;
        star->sprite = image;
        stars[i]->SetAnim(animation + i);
    }

    const int firstFrame = sprite->GetFrameFromAFrame(animation, 0);
    const PackedSpriteFrame* first =
        reinterpret_cast<const PackedSpriteFrame*>(sprite->GetFrame(firstFrame));
    const PackedSpriteFrameModule* firstPart =
        reinterpret_cast<const PackedSpriteFrameModule*>(sprite->GetFModule(first->firstModule));
    const int lastFrame = sprite->GetFrameFromAFrame(animation + 4, 0);
    const PackedSpriteFrame* last =
        reinterpret_cast<const PackedSpriteFrame*>(sprite->GetFrame(lastFrame));
    const PackedSpriteFrameModule* lastPart =
        reinterpret_cast<const PackedSpriteFrameModule*>(sprite->GetFModule(last->firstModule));
    const PackedSpriteModule* module = reinterpret_cast<const PackedSpriteModule*>(sprite->GetModule(lastPart->module));
    const short left = firstPart->x;
    const float x = left;
    const float y = firstPart->y;
    const float width = lastPart->x + module->width - left;
    const float right = x + width;
    const float height = module->height;
    const float bottom = y + height;
    touchRegion.coordinates[0] = x;
    touchRegion.coordinates[1] = y;
    touchRegion.coordinates[2] = right;
    touchRegion.coordinates[3] = bottom;
}
#else
WantedMeter::WantedMeter(ASprite* image, int animation)
    : HudElement(image, animation, true), wantedLevel(0), timer(0)
{
    for (int i = 0; i < 5; ++i) {
        AnimObject* star = new AnimObject;
        stars[i] = star;
        star->sprite = image;
        stars[i]->SetAnim(animation + i);
    }

    const int firstFrame = sprite->GetFrameFromAFrame(animation, 0);
    const SpriteFrame* first = sprite->GetFrame(firstFrame);
    const SpriteFrameModule* firstPart = sprite->GetFModule(first->firstModule);
    const int lastFrame = sprite->GetFrameFromAFrame(animation + 4, 0);
    const SpriteFrame* last = sprite->GetFrame(lastFrame);
    const SpriteFrameModule* lastPart = sprite->GetFModule(last->firstModule);
    const SpriteModule* module = sprite->GetModule(lastPart->module);
    const short left = firstPart->x;
    const float x = left;
    const float y = firstPart->y;
    float right = lastPart->x + module->width - left;
    const short height = module->height;
    right = x + right;
    // Stored again below; the extra use keeps the add in place so the
    // stores follow it as in retail. Flow removes this first store.
    touchRegion.coordinates[2] = right;
    touchRegion.coordinates[0] = x;
    touchRegion.coordinates[1] = y;
    touchRegion.coordinates[2] = right;
    const float heightFloat = height;
    touchRegion.coordinates[3] = y + heightFloat;
}
#endif
