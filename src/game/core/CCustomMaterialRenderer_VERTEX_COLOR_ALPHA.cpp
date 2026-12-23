#include "../core/Sections.h"
#include "Material.h"
#include "VideoDriver.h"
#include "CCustomMaterialRenderer_VERTEX_COLOR_ALPHA.h"

/*
 * CCustomMaterialRenderer_VERTEX_COLOR_ALPHA
 *
 * Original file: CCustomMaterialRenderer_VERTEX_COLOR_ALPHA.cpp
 * Area:          core
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of CCustomMaterialRenderer_VERTEX_COLOR_ALPHA.cpp here, in the order they appear in the library.
 */

// Recovered translation-unit SDK string startup callbacks.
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

#include "IPadSdkStartup.h"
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
static void _GLOBAL__I__ZN42CCustomMaterialRenderer_VERTEX_COLOR_ALPHA13onSetMaterialERKN3irr5video9SMaterialES4_bPNS1_25IMaterialRendererServicesE() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN42CCustomMaterialRenderer_VERTEX_COLOR_ALPHA13onSetMaterialERKN3irr5video9SMaterialES4_bPNS1_25IMaterialRendererServicesE;
static void _GLOBAL__I__ZN42CCustomMaterialRenderer_VERTEX_COLOR_ALPHA13onSetMaterialERKN3irr5video9SMaterialES4_bPNS1_25IMaterialRendererServicesE()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}


#include "CCustomMaterialRenderer_VERTEX_COLOR_ALPHA.h"

bool CCustomMaterialRenderer_VERTEX_COLOR_ALPHA::isTransparent() const
{
    return false;
}

unsigned int CCustomMaterialRenderer_VERTEX_COLOR_ALPHA::getVertexAttributeMask() const
{
    return 0x15u;
}


#if defined(__APPLE__)
extern "C" void glTexEnvi(unsigned int, unsigned int, int);
// iPad 0xc6028: an inline member of the engine's driver, emitted here.
inline void irr::video::CCommonGLDriver::unknownc6028(int value)
{
    int& mode = textureEnvironment[activeTexture - 0x84c0].mode;
    if (mode != value) {
        glTexEnvi(0x2300, 0x2200, value);
        mode = value;
    }
}

void CCustomMaterialRenderer_VERTEX_COLOR_ALPHA::onUnsetMaterial()
{
    driver->unknownc6028(0x2100);
}

void CCustomMaterialRenderer_VERTEX_COLOR_ALPHA::onSetMaterial(const irr::video::SMaterial& material,
    const irr::video::SMaterial& previous, bool reset, irr::video::IMaterialRendererServices*)
{
    driver->setTexture(0, material.layers[0].texture);
    driver->setBasicRenderStates(material, previous, reset);
    driver->unknownc6028(0x2101);
}
#else
extern "C" void glTexEnvi(unsigned int, unsigned int, int);
void CCustomMaterialRenderer_VERTEX_COLOR_ALPHA::onSetMaterial(const irr::video::SMaterial& material,
    const irr::video::SMaterial& previous, bool reset, irr::video::IMaterialRendererServices*)
{
    driver->setTexture(0, material.layers[0].texture);
    driver->setBasicRenderStates(material, previous, reset);
    int& mode = driver->textureEnvironment[driver->activeTexture - 0x84c0].mode;
    if (mode != 0x2101) {
        glTexEnvi(0x2300, 0x2200, 0x2101);
        mode = 0x2101;
    }
}

extern "C" void glTexEnvi(unsigned int, unsigned int, int);
void CCustomMaterialRenderer_VERTEX_COLOR_ALPHA::onUnsetMaterial()
{
    int& mode=driver->textureEnvironment[driver->activeTexture-0x84c0].mode;
    if (mode != 0x2100) {
        glTexEnvi(0x2300, 0x2200, 0x2100);
        mode=0x2100;
    }
}
#endif
