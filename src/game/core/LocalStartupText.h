#ifndef WCH_CORE_LOCAL_STARTUP_TEXT_H
#define WCH_CORE_LOCAL_STARTUP_TEXT_H

#include "Sections.h"

#if defined(__APPLE__)
// iPad: an ordinary literal; the linker pools it with the other strings.
#define localStartupEmptyText ""
#else
// One hidden empty string across linked TUs, matching the retail string pool.
// GNU ld selects one ordinary link-once section; no output is rewritten.
extern const char localStartupEmptyText[]
    __attribute__((weak, visibility("hidden")))
    WCH_LINKONCE_RODATA(".gnu.linkonce.r.localStartupEmptyText") = "";
#endif

#endif
