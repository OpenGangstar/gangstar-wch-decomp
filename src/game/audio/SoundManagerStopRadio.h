#ifndef WCH_AUDIO_SOUND_MANAGER_STOP_RADIO_H
#define WCH_AUDIO_SOUND_MANAGER_STOP_RADIO_H

#if defined(__APPLE__)
#include "SoundManager.h"

// iPad 0x4b98c: SoundManager::stopRadio is a weak header inline, emitted beside
// playRadio in CDrivingControlHandler's range; with the iPod as the source the
// iPod player is paused instead. It has its own header because further
// declarations in SoundManager.h change the code of unrelated units.
extern "C" void unknownd49c0(struct IPodPlayer* object);

inline void SoundManager::stopRadio()
{
    if (flags & 1) {
        if (flags & 0x20)
            unknownd49c0(ipadUnknown72);
        else
            stop(radioTrack, soundEntries[radioTrack].channel, 2000);
        flags &= ~1u;
    }
}
#endif

#endif
