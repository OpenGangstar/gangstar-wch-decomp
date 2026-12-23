/*
 * Irrlicht
 *
 * Original file: Irrlicht.cpp
 * Area:          app
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of Irrlicht.cpp here, in the order they appear in the library.
 */

#include "../core/Sections.h"
#include "../core/Matrix4.h"
#include "../core/MemHint.h"
#include "../core/PlacementNew.h"

namespace irr {
namespace core { extern matrix4 IdentityMatrix; }
}

void IrrFree(void*);
void* IrrAlloc(unsigned int, irr::MemHint);
void* IrrAlloc(unsigned int, irr::MemHint, int, const char*, int);

void operator delete[](void* pointer, irr::MemHint, int, const char*, int) throw() { IrrFree(pointer); }
void operator delete(void* pointer, irr::MemHint, int, const char*, int) throw() { IrrFree(pointer); }
extern "C" int irr_free(void* pointer) { IrrFree(pointer); return 0; }
void operator delete[](void* pointer, irr::MemHint) throw() { IrrFree(pointer); }
void operator delete(void* pointer, irr::MemHint) throw() { IrrFree(pointer); }
void* operator new[](__SIZE_TYPE__ size, irr::MemHint hint, int type, const char* file, int line)
{
    return IrrAlloc(size, hint, type, file, line);
}
void* operator new(__SIZE_TYPE__ size, irr::MemHint hint, int type, const char* file, int line)
{
    return IrrAlloc(size, hint, type, file, line);
}
extern "C" void* irr_malloc(unsigned int size) { return IrrAlloc(size, irr::DefaultMemHint); }
void* operator new[](__SIZE_TYPE__ size, irr::MemHint hint) { return IrrAlloc(size, hint); }
void* operator new(__SIZE_TYPE__ size, irr::MemHint hint) { return IrrAlloc(size, hint); }

#if defined(__APPLE__)
// iPad 1.0.0: the empty string and the identity matrix are constructed at startup
// (0x1cd2c), both in place. Elsewhere the same constructors are out-of-line copies.
#include "../core/LocalStringStartupStorage.h"
extern "C" void* memset(void*, int, __SIZE_TYPE__);
void operator delete(void*) throw();
struct IdentityMatrixStorage {
    float M[16];
    bool definitelyIdentity;
};
IdentityMatrixStorage identityMatrixStorage __asm__("__ZN3irr4core14IdentityMatrixE"); // 0x4f1de4

extern void* __dso_handle;
extern "C" {
int __cxa_atexit(void (*)(void*), void*, void*);
static void __tcf_0() __attribute__((used));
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
    // The hint only ranks the registers of `initialize` and the matrix (r5, r4).
    if (__builtin_expect(initialize == 1, 1)) if (priority == 65535) {
        irr::scene::quake3::LocalStringStorage& value = irr::scene::quake3::irrEmptyStringc;
        value.used = 1;
        value.allocated = 1;
        value.reference = false;
        value.array = value.inlineBuffer;
        value.inlineBuffer[0] = 0;
        __cxa_atexit(reinterpret_cast<void (*)(void*)>(__tcf_0), 0, &__dso_handle);
        IdentityMatrixStorage& matrix = identityMatrixStorage;
        matrix.definitelyIdentity = false;
        memset(matrix.M, 0, sizeof(matrix.M));
        matrix.M[0] = matrix.M[5] = matrix.M[10] = matrix.M[15] = 1.0f;
        matrix.definitelyIdentity = true;
    }
}

extern "C" {
static void _GLOBAL__I__ZnwmN3irr7MemHintE() __attribute__((used));
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZnwmN3irr7MemHintE;
static void _GLOBAL__I__ZnwmN3irr7MemHintE()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}
#else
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
        new (&irr::core::IdentityMatrix) irr::core::matrix4;
    }
}

extern "C" {
static void _GLOBAL__I__ZnwjN3irr7MemHintE() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZnwjN3irr7MemHintE;
static void _GLOBAL__I__ZnwjN3irr7MemHintE()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}
#endif
