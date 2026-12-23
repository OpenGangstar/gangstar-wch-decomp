/*
 * The iPad's pthread wrapper (0xa2d44-0xa2e20).
 *
 * Neither the file name nor the class name is known. The Android build has no
 * such class and compiles nothing from this file.
 */
#if defined(__APPLE__)

#include "IPadThread.h"

UnknownA2d44::UnknownA2d44() : running(false), stopRequested(false), thread(0) {}

void UnknownA2d44::yield() { sched_yield(); }

void UnknownA2d44::join()
{
    if (running) {
        pthread_join(thread, 0);
        thread = 0;
    }
}

UnknownA2d44::~UnknownA2d44() { stop(); }

#define WCH_IPAD_STARTUP_ENTRY _GLOBAL__I_IPadThread
#include "../core/IPadSdkStartupUnit.h"
#endif
