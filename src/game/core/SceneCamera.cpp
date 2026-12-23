/*
 * SceneCamera
 *
 * Original file: SceneCamera.cpp
 * Area:          core
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of SceneCamera.cpp here, in the order they appear in the library.
 */

// Recovered translation-unit SDK startup callbacks.
#include "../core/Sections.h"
#include "../core/LocalSdkStartupStorage.h"
#include "../core/LocalStartupText.h"
#include "SceneCamera.h"
#include "../world/ObjectData.h"
#include "../app/CGameFactory.h"

void SceneCamera::init(LevelObject*, int)
{
}

void SceneCamera::debug(irr::video::IVideoDriver*)
{
}

void SceneCamera::update(float)
{
}

SceneCamera::SceneCamera(int type) : Camera(), Transformation(type), vector112()
{
    SceneCamera::init(0, 0);
}

SceneCamera::~SceneCamera()
{
}

void SceneCamera::Load(const Structs::SceneCamera& data)
{
    LevelObject::Load(data, CGameFactory::getInstance());
    Camera::position = GetPosition();
    const float x = static_cast<float>(data.unknown88.X);
    const float y = static_cast<float>(data.unknown88.Y);
    lookAt = irr::core::vector3d<float>(x, y, static_cast<float>(data.unknown88.Z));
}

void operator delete(void*) throw();
extern "C" {
static void __tcf_2() __attribute__((used));
}

extern void* __dso_handle;
extern "C" {
int __aeabi_atexit(void*, void (*)(void*), void*);
void* _ZN3irr4core6stringIcNS0_12irrAllocatorIcEEEaSIcEERS4_PKT_(void*, const char*) __attribute__((weak));
}

#include "IPadSdkStartup.h"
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
static void _GLOBAL__I__ZN11SceneCameraC2Ei() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN11SceneCameraC2Ei;
static void _GLOBAL__I__ZN11SceneCameraC2Ei()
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

namespace irr { namespace collada { class CColladaFactory; } }
