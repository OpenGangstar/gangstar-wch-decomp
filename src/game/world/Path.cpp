/*
 * Path
 *
 * Original file: Path.cpp
 * Area:          world
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of Path.cpp here, in the order they appear in the library.
 */

// Recovered translation-unit SDK startup callbacks.
#if defined(__APPLE__)
// iPad: retail's unit compiled its own copy of these singletons; the guard
// pointer slots after its data stay (docs/IPAD.md, "Guard slots").
#include "../app/CGameFactory.h"
#endif
#include "../core/Sections.h"
#include "../core/LocalSdkStartupStorage.h"
#include "../core/LocalStartupText.h"
#include "Path.h"

#include "../world/ObjectData.h"
extern "C" irr::collada::CColladaFactory* _ZN12CGameFactory11getInstanceEv() __attribute__((weak));
static inline irr::collada::CColladaFactory* getPathGameFactory() { return _ZN12CGameFactory11getInstanceEv(); }

void operator delete(void*) throw();
extern "C" {
extern irr::collada::CColladaFactory _ZZN12CGameFactory11getInstanceEvE2gf __attribute__((weak));
void _ZN12CGameFactoryD1Ev(irr::collada::CColladaFactory*) __attribute__((weak));

static void __tcf_1() __attribute__((used));
static void __tcf_1()
{
    _ZN12CGameFactoryD1Ev(&_ZZN12CGameFactory11getInstanceEvE2gf);
}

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
static void _GLOBAL__I__ZN4PathC2Ei() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN4PathC2Ei;
static void _GLOBAL__I__ZN4PathC2Ei()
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

int Path::getSize() const
{
    return waypointCount;
}

bool Path::getWaypoint(int index, irr::core::vector3d<float>& position) const
{
    if (index >= waypointCount)
        return false;
    position = waypoints[index];
    return true;
}

Path::Path(int type) : Transformation(type)
{
}

Path::~Path()
{
    delete[] waypoints;
}

void Path::Load(const Structs::Path& data, irr::collada::CColladaFactory*)
{
    LevelObject::Load(data, getPathGameFactory());
    waypointCount = data.count / 3;
    waypoints = new irr::core::vector3d<float>[waypointCount];
    for (int i = 0; i < waypointCount; ++i) {
#if defined(__APPLE__)
        const int x = data.values[i * 3];
        const int y = data.values[i * 3 + 1];
        const int z = data.values[i * 3 + 2];
        waypoints[i] = irr::core::vector3d<float>(static_cast<float>(x), static_cast<float>(y), static_cast<float>(z));
#else
        const int* coordinates = data.values + i * 3;
        const int z = coordinates[2];
        const int x = coordinates[0];
        const int y = coordinates[1];
        irr::core::vector3d<float>& waypoint = waypoints[i];
        waypoint = irr::core::vector3d<float>(static_cast<float>(x), static_cast<float>(y), static_cast<float>(z));
#endif
    }
    delete[] data.values;
}
