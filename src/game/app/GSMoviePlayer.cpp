/*
 * GSMoviePlayer
 *
 * Original file: GSMoviePlayer.cpp
 * Area:          app
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of GSMoviePlayer.cpp here, in the order they appear in the library.
 */

#include "../core/Sections.h"
#include "GSMoviePlayer.h"
#include "NativeMedia.h"
#include "../ai/StateMachine.h"
#include "GSSplash.h"

#include "../core/LocalSdkStartupStorage.h"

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

GSMoviePlayer::GSMoviePlayer() {}

void GSMoviePlayer::ctor(const StateMachine*) {}

void GSMoviePlayer::dtor(const StateMachine*) {}

void GSMoviePlayer::update(StateMachine* machine)
{
    nativeStopAllSounds();
    nativeLoadMovie("intro.mp4");
    machine->switchState<GSSplash>();
}

static void __static_initialization_and_destruction_0(int initialize, int priority) __attribute__((used));
static void __static_initialization_and_destruction_0(int initialize, int priority)
{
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
}

extern "C" {
static void _GLOBAL__I__ZN13GSMoviePlayerC2Ev() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN13GSMoviePlayerC2Ev;
static void _GLOBAL__I__ZN13GSMoviePlayerC2Ev()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}

extern "C" {
static void __tcf_3()
{
    irr::scene::quake3::LocalStringStorage& value = irr::scene::quake3::irrEmptyStringc;
    if (!value.reference && value.array && value.array != WCH_LOCAL_INLINE_BUFFER(value))
        ::operator delete(value.array);
}
}

GSMoviePlayer::~GSMoviePlayer() {}
