/*
 * CCustomFileSystem
 *
 * Original file: CCustomFileSystem.cpp
 * Area:          core
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of CCustomFileSystem.cpp here, in the order they appear in the library.
 */

// Recovered translation-unit SDK string startup callbacks.
#include "../core/Sections.h"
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
static void _GLOBAL__I__ZNK17CCustomFileSystem15getAbsolutePathERKN3irr4core6stringIcNS1_12irrAllocatorIcEEEE() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZNK17CCustomFileSystem15getAbsolutePathERKN3irr4core6stringIcNS1_12irrAllocatorIcEEEE;
static void _GLOBAL__I__ZNK17CCustomFileSystem15getAbsolutePathERKN3irr4core6stringIcNS1_12irrAllocatorIcEEEE()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}

#include "CCustomFileSystem.h"
#include "ObservedString.h"

#if defined(__APPLE__)
#include "../rendering/GS3DStuff.h"

extern "C" {
char* strstr(const char*, const char*);
char* strcat(char*, const char*);
char* realpath(const char*, char*) __asm__("_realpath$DARWIN_EXTSN");
}

// iPad 1.0.0 resolves the real path. While a texture name suffix is set, an
// image whose suffixed variant exists is replaced by that variant.
irr::io::FilePath CCustomFileSystem::getAbsolutePath(
    const irr::io::FilePath& filename) const
{
    char resolved[4096];
    const char* path = 0;
    if (GS3DStuff::getTextureNameSuffix()) {
        const char* name = filename.c_str();
        const char* extension = strstr(name, ".tga");
        if (!extension)
            extension = strstr(name, ".png");
        if (!extension)
            extension = strstr(name, ".bmp");
        if (extension) {
            char variant[512];
            memcpy(variant, name, extension - name);
            variant[extension - name] = 0;
            strcat(variant, GS3DStuff::getTextureNameSuffix());
            strcat(variant, extension);
            path = realpath(variant, resolved);
        }
    }
    if (!path) {
        path = realpath(filename.c_str(), resolved);
        if (!path)
            path = filename.c_str();
    }
    return irr::io::FilePath(irr::io::FilePath::FromText(), path);
}
#else
irr::io::FilePath CCustomFileSystem::getAbsolutePath(
    const irr::io::FilePath& filename) const
{
    return filename;
}
#endif
