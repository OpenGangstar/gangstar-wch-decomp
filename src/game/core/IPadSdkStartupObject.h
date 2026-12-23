/*
 * iPad: the startup code (IPadSdkStartup.h) of a unit whose own static objects
 * the compiler constructs. Include it before those objects are defined: the
 * constructor below is then the first part of the unit's compiler-generated
 * __static_initialization_and_destruction_0.
 */
#if defined(__APPLE__)
#include "IPadSdkStartup.h"

void operator delete(void*) throw();
extern void* __dso_handle;
extern "C" {
int __cxa_atexit(void (*)(void*), void*, void*);
void* _ZN3irr4core6stringIcNS0_12irrAllocatorIcEEEaSIcEERS4_PKT_(void*, const char*) __attribute__((weak));
static void __tcf_100() // numbered apart from the callbacks the compiler generates
{
    irr::scene::quake3::LocalStringStorage& value = irr::scene::quake3::irrEmptyStringc;
    if (!value.reference && value.array && value.array != WCH_LOCAL_INLINE_BUFFER(value))
        ::operator delete(value.array);
}
}

namespace {
struct IPadSdkStartup {
    __attribute__((always_inline)) IPadSdkStartup()
    {
        const int initialize = 1;
        const int priority = 65535;
        WCH_IPAD_SDK_STARTUP(__tcf_100)
    }
};
IPadSdkStartup ipadSdkStartup;
}
#endif
