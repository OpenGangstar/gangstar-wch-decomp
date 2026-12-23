/*
 * The iPad's sound thread (0xa2bfc-0xa2d44).
 *
 * The file name is not known. The Android build has no such class and
 * compiles nothing from this file.
 */
#if defined(__APPLE__)

#include "SoundThread.h"
#include "SoundManager.h"

void UnknownA2d40::run()
{
    while (!stopRequested) {
        while (paused)
            yield();
        if (!(SoundManager::getInstance()->flags & 0x100)
            && !SoundManager::getInstance()->isSoundPlaying(30))
            SoundManager::getInstance()->unknown316fc(30, true, 0, true);
        while (SoundManager::getInstance()->unknown140)
            yield();
        SoundManager::getInstance()->update(0.0);
        yield();
    }
    running = false;
}

UnknownA2d40::~UnknownA2d40() {}

UnknownA2d40::UnknownA2d40() : paused(false) {}

#define WCH_IPAD_STARTUP_ENTRY _GLOBAL__I_SoundThread
#include "../core/IPadSdkStartupUnit.h"
#endif
