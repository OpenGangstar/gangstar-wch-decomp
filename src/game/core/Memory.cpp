/*
 * Memory
 *
 * Original file: Memory.cpp
 * Area:          core
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of Memory.cpp here, in the order they appear in the library.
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
static void _GLOBAL__I__Z11CustomAllocj() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__Z11CustomAllocj;
static void _GLOBAL__I__Z11CustomAllocj()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}

#if defined(__APPLE__)
// The iPad's game code frees through its own operator delete (0xe238), which
// calls free() directly; SwfFree (0xe250) and operator delete[] (0x86478)
// branch to it. The iPad binary has no CustomFree or IrrFree.
extern "C" void free(void*);

void operator delete(void* memory) throw()
{
    if (memory)
        free(memory);
}

void SwfFree(void* buffer)
{
    ::operator delete(buffer);
}

void operator delete[](void* memory) throw()
{
    ::operator delete(memory);
}
#else
extern "C" void nativeFree(void*);

void CustomFree(void* memory) __attribute__((noinline));

void CustomFree(void* memory)
{
    if (memory)
        nativeFree(memory);
}

void CustomFree(void* buffer);

void SwfFree(void* buffer)
{
    CustomFree(buffer);
}

void CustomFree(void* buffer);

void IrrFree(void* buffer)
{
    CustomFree(buffer);
}

#endif

void* CustomAlloc(unsigned int size) __attribute__((noinline));

#if defined(__APPLE__)
extern "C" void* malloc(__SIZE_TYPE__ size);
#define nativeMalloc malloc
#else
extern "C" void* nativeMalloc(unsigned int size);
#endif

void* CustomAlloc(unsigned int size)
{
    if (size)
        return nativeMalloc(size);
    return 0;
}

namespace swf { enum MemHint { DefaultMemHint = 0 }; }
void* CustomAlloc(unsigned int size);
void* SwfAlloc(unsigned int size, swf::MemHint, const char*, int)
{
    return CustomAlloc(size);
}

void* CustomAlloc(unsigned int size);

void* SwfAlloc(unsigned int size, swf::MemHint)
{
    return CustomAlloc(size);
}

#include "MemHint.h"
void* CustomAlloc(unsigned int size);
void* IrrAlloc(unsigned int size, irr::MemHint)
{
    return CustomAlloc(size);
}

#include "MemHint.h"

void* CustomAlloc(unsigned int size);

void* IrrAlloc(unsigned int size, irr::MemHint, int, const char*, int)
{
    return CustomAlloc(size);
}
