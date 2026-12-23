/*
 * AccelerometerIPhone
 *
 * Original file: AccelerometerIPhone.cpp
 * Area:          input
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of AccelerometerIPhone.cpp here, in the order they appear in the library.
 */

// Recovered translation-unit SDK string startup callbacks.
#include "../core/Sections.h"
#include "../core/LocalStringStartupStorage.h"
#include "../core/LocalStartupText.h"
#include "AccelerometerBase.h"

class AccelerometerIPhone : public AccelerometerBase {
public:
    AccelerometerIPhone();
    virtual ~AccelerometerIPhone();
    virtual void moved(float x, float y, float z);
};

AccelerometerIPhone::AccelerometerIPhone()
{
}

AccelerometerIPhone::~AccelerometerIPhone()
{
}

void AccelerometerIPhone::moved(float x, float y, float z)
{
    AccelerometerBase::moved(-x, -y, -z);
}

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
        __aeabi_atexit(0, reinterpret_cast<void (*)(void*)>(__tcf_0), &__dso_handle);
    }
}

extern "C" {
static void _GLOBAL__I__ZN19AccelerometerIPhoneC2Ev() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN19AccelerometerIPhoneC2Ev;
static void _GLOBAL__I__ZN19AccelerometerIPhoneC2Ev()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}
