/*
 * iPad: the complete startup code of a unit whose Android form has none
 * (docs: IPadSdkStartup.h). Include it once, at the end of the unit, after
 * defining WCH_IPAD_STARTUP_ENTRY as the unit's _GLOBAL__I_ name.
 */
#if defined(__APPLE__)
#include "Sections.h"
#include "IPadSdkStartup.h"

void operator delete(void*) throw();
extern void* __dso_handle;
extern "C" {
int __cxa_atexit(void (*)(void*), void*, void*);
void* _ZN3irr4core6stringIcNS0_12irrAllocatorIcEEEaSIcEERS4_PKT_(void*, const char*) __attribute__((weak));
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
    WCH_IPAD_SDK_STARTUP(__tcf_0)
}

extern "C" {
static void WCH_IPAD_STARTUP_ENTRY() __attribute__((used));
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = WCH_IPAD_STARTUP_ENTRY;
static void WCH_IPAD_STARTUP_ENTRY()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}
#endif
