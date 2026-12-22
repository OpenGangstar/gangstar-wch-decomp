#ifndef WCH_CORE_SECTIONS_H
#define WCH_CORE_SECTIONS_H

/*
 * Section placement for each platform (docs/IPAD.md).
 *
 * The Android build places some constants and every static constructor
 * entry in named ELF sections so the verification links can put them at
 * their retail addresses. Mach-O has no such sections: constants stay in
 * the default section and constructor entries go to __mod_init_func, the
 * Mach-O equivalent of .init_array. These are macros only, so they add no
 * declaration to any translation unit.
 */
#if defined(__APPLE__)
#define WCH_SECTION(name)
#define WCH_INIT_ARRAY __attribute__((section("__DATA,__mod_init_func"), used))
#define WCH_LINKONCE_RODATA(name)
#else
#define WCH_SECTION(name) __attribute__((section(name)))
#define WCH_INIT_ARRAY __attribute__((section(".init_array"), used))
#define WCH_LINKONCE_RODATA(name) __attribute__((section(name)))
#endif

#endif
