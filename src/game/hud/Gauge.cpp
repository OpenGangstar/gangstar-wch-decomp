/*
 * Gauge
 *
 * Original file: Gauge.cpp
 * Area:          hud
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of Gauge.cpp here, in the order they appear in the library.
 */

#include "../core/Sections.h"
#include "Gauge.h"
#include "../core/ASprite.h"
#if defined(__APPLE__)
#include "../ui/VirtualButton.h" // the packed sprite records
#endif

void Gauge::update(double) {}

void Gauge::setPercentage(float percentage)
{
    const float width = fillWidth;
    fillRight = static_cast<int>(width - width * percentage);
}

#if defined(__APPLE__)
void Gauge::draw2d() const
{
    HudElement::draw2d();
    // The iPad draws both frames at the element's position.
    const int x = static_cast<int>(unknown32);
    const int y = static_cast<int>(unknown36);
    if (!hideFill) {
        sprite->setClip(fillLeft, 0, fillRight, -1);
        sprite->PaintFrame(fillFrame, x, y, 0);
        sprite->setClip(0, 0, -1, -1);
    }
    sprite->PaintFrame(overlayFrame, x, y, 0);
}
#else
void Gauge::draw2d() const
{
    HudElement::draw2d();
    if (!hideFill) {
        sprite->setClip(fillLeft, 0, fillRight, -1);
        sprite->PaintFrame(fillFrame, 0, 0, 0);
        sprite->setClip(0, 0, -1, -1);
    }
    sprite->PaintFrame(overlayFrame, 0, 0, 0);
}
#endif

Gauge::~Gauge() {}

#if defined(__APPLE__)
Gauge::Gauge(ASprite* image, int firstFrame, int fill, int overlay)
    : HudElement(image, firstFrame, false)
{
    fillLeft = 0;
    fillRight = -1;
    blinkElapsed = 0.0;
    hideFill = false;
    fillFrame = fill;
    overlayFrame = overlay;
    const PackedSpriteFrame* entry = reinterpret_cast<const PackedSpriteFrame*>(sprite->GetFrame(frame));
    const PackedSpriteFrameModule* part =
        reinterpret_cast<const PackedSpriteFrameModule*>(sprite->GetFModule(entry->firstModule));
    const PackedSpriteModule* module = reinterpret_cast<const PackedSpriteModule*>(sprite->GetModule(part->module));
    fillWidth = module->width;
    unknown32 = 0.0f;
    unknown36 = 0.0f;
}
#else
Gauge::Gauge(ASprite* image, int firstFrame, int fill, int overlay)
    : HudElement(image, firstFrame, false)
{
    fillRight = -1;
    blinkElapsed = 0.0;
    hideFill = false;
    fillLeft = 0;
    fillFrame = fill;
    overlayFrame = overlay;
    const SpriteFrame* entry = sprite->GetFrame(frame);
    const SpriteFrameModule* part = sprite->GetFModule(entry->firstModule);
    const SpriteModule* module = sprite->GetModule(part->module);
    fillWidth = module->width;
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
static void _GLOBAL__I__ZN5GaugeC2EP7ASpriteiii() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN5GaugeC2EP7ASpriteiii;
static void _GLOBAL__I__ZN5GaugeC2EP7ASpriteiii()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}
