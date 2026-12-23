/*
 * AccelerometerBase
 *
 * Original file: AccelerometerBase.cpp
 * Area:          input
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of AccelerometerBase.cpp here, in the order they appear in the library.
 */

// Recovered translation-unit SDK startup callbacks.
#include "../core/Sections.h"
#include "../core/LocalSdkStartupStorage.h"
#include "../core/LocalStartupText.h"
#include "../core/GameEventMethods.h"
#include "AccelerometerBase.h"
#include "../core/Logs.h"
#include "../app/Application.h"
#include "../core/EventManager.h"

AccelerometerBase::AccelerometerBase()
{
    x = y = z = 0.0f;
    angleX = angleY = angleZ = 0.0f;
    _calcAngles();
    clear();
}

AccelerometerBase::~AccelerometerBase()
{
}

void AccelerometerBase::update(double)
{
    clear();
}

void AccelerometerBase::clear()
{
    baselineX = x;
    baselineY = y;
    baselineZ = z;
    minX = maxX = z;
}

static const char traceCategory[] = "AccelerometerBase";

void AccelerometerBase::_trace(const char* message) const
{
    Logs::trace(traceCategory, message);
}

// Event declarations for the recovered destructor and vtable layout.
class EvAcceleration : public IEvent {
public:
    EvAcceleration(float sampleX, float sampleY, float sampleZ)
#if defined(__APPLE__)
        : IEvent(6), x(sampleX), y(sampleY), z(sampleZ)
    {
    }
#else
        : x(sampleX), y(sampleY), z(sampleZ)
    {
        eventID = 6;
    }
#endif

    virtual ~EvAcceleration() __attribute__((used)) {}

private:
    float x;
    float y;
    float z;
};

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


struct Float {
    static const float EPSILON;
    static const float HALF_PI;
};
extern "C" float atan2f(float, float);
extern "C" float fabsf(float);

// The iPad's angles go through the double atan2.
#if defined(__APPLE__)
extern "C" double atan2(double, double);
#define ACCEL_ATAN2(y, x) static_cast<float>(atan2(y, x))
#else
#define ACCEL_ATAN2(y, x) atan2f(y, x)
#endif

void AccelerometerBase::_calcAngles()
{
    angleX = curX;
    if (fabsf(x) < Float::EPSILON)
        curX = angleX > 0.0f ? Float::HALF_PI : -Float::HALF_PI;
    else
        curX = ACCEL_ATAN2(y, x);
    angleY = curY;
    if (fabsf(y) < Float::EPSILON)
        curY = angleY > 0.0f ? Float::HALF_PI : -Float::HALF_PI;
    else
        curY = ACCEL_ATAN2(z, y);
    angleZ = curX;
    if (fabsf(z) < Float::EPSILON)
        curZ = angleZ > 0.0f ? Float::HALF_PI : -Float::HALF_PI;
    else
        curZ = ACCEL_ATAN2(x, z);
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
        __aeabi_atexit(0, reinterpret_cast<void (*)(void*)>(__tcf_2), &__dso_handle);
        new (irr::ps::vHalf) irr::ps::LocalVector3(0.5f, 0.5f, 0.5f);
    }
}

extern "C" {
static void _GLOBAL__I__ZN17AccelerometerBaseC2Ev() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN17AccelerometerBaseC2Ev;
static void _GLOBAL__I__ZN17AccelerometerBaseC2Ev()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}

void AccelerometerBase::moved(float sampleX, float sampleY, float sampleZ)
{
    x = sampleX;
    y = sampleY;
    z = sampleZ;
    minX = *(sampleX < minX ? &sampleX : &minX);
    maxX = *(sampleX > maxX ? &sampleX : &maxX);
    minY = *(sampleY < minY ? &sampleY : &minY);
    maxY = *(sampleY > maxY ? &sampleY : &maxY);
    minZ = *(sampleZ < minZ ? &sampleZ : &minZ);
    maxZ = *(sampleZ > maxZ ? &sampleZ : &maxZ);
    _calcAngles();
    Application::GetInstance()->GetEventManager()->raise(EvAcceleration(x, y, z));
}
