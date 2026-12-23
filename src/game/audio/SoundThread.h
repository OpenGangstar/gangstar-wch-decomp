#ifndef WCH_AUDIO_SOUNDTHREAD_H
#define WCH_AUDIO_SOUNDTHREAD_H

#if defined(__APPLE__)
#include "../core/IPadThread.h"

// iPad only (vtable 0x4b8648, 16 bytes, a member of Application): the thread
// that keeps the menu music playing. Its real name is not known.
class UnknownA2d40 : public UnknownA2d44 {
public:
    UnknownA2d40();
    virtual ~UnknownA2d40();
    virtual void run();

private:
    bool paused; // +0xc
};
#endif

#endif
