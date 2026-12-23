/*
 * ToggleButton
 *
 * Original file: ToggleButton.cpp
 * Area:          ui
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of ToggleButton.cpp here, in the order they appear in the library.
 */

// Recovered translation-unit SDK string startup callbacks.
#include "../core/Sections.h"
#include "ToggleButton.h"
#include "../core/ASprite.h"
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
static void _GLOBAL__I__ZN12ToggleButtonC2EP7ASpriteii() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN12ToggleButtonC2EP7ASpriteii;
static void _GLOBAL__I__ZN12ToggleButtonC2EP7ASpriteii()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}

void ToggleButton::processTouchRelease()
{
    if (flags & 1) {
        toggled = !toggled;
        VirtualButton::processTouchRelease();
    }
}

void ToggleButton::draw2d() const
{
    if (flags & 1) {
        if (toggled)
            HudElement::draw2d();
        else
            sprite->PaintFrame(inactiveFrame, 0, 0, 0);
    }
}

ToggleButton::ToggleButton(ASprite* sprite, int frame, int inactive)
    : VirtualButton(sprite, frame, static_cast<EvVButton::ButtonType::Type>(8), false),
      inactiveFrame(inactive), toggled(true)
{
}
