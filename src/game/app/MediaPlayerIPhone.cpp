/*
 * MediaPlayerIPhone
 *
 * Original file: MediaPlayerIPhone.cpp
 * Area:          app
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of MediaPlayerIPhone.cpp here, in the order they appear in the library.
 */

#include "../core/Sections.h"

// Observed call interface only; no payload or base layout is asserted.
class MediaPlayerIPhone {
public:
    MediaPlayerIPhone();
    void playMovie(const char* filename);
    void stopMovie();
    void _trace(const char* text) const;
};
namespace {
const char enterText[] WCH_SECTION(".rodata.media_player_enter") = "->MediaPlayerIPhone()";
const char leaveText[] WCH_SECTION(".rodata.media_player_leave") = "<-MediaPlayerIPhone()";
}
MediaPlayerIPhone::MediaPlayerIPhone()
{
    _trace(enterText);
    _trace(leaveText);
}

#include "../core/Logs.h"
namespace {
const char traceCategory[] WCH_SECTION(".rodata.media_player_category") = "MediaPlayerIPhone";
}
void MediaPlayerIPhone::_trace(const char* text) const
{
    Logs::trace(traceCategory, text);
}


void MediaPlayerIPhone::playMovie(const char*) {}
void MediaPlayerIPhone::stopMovie() {}
