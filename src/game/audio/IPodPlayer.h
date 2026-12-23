#ifndef WCH_AUDIO_IPOD_PLAYER_H
#define WCH_AUDIO_IPOD_PLAYER_H

/*
 * IPodPlayer (iPad only)
 *
 * Area: audio
 *
 * Retail 0xd4928-0xd4c48: the C++ front of the iPod music player that
 * SoundManager keeps at +0x48. The class name is unknown, so its members carry
 * their addresses. The object behind it (0xd4c4c-0xd51b8) is Objective-C and
 * is not recovered. Retail has these members in a unit of their own; they are
 * weak and noinline so that SoundManager.cpp, which emits them here, calls them
 * as it calls functions of another unit (no inlining, no tail calls).
 */
#if defined(__APPLE__)
#define WCH_IPOD_MEMBER __attribute__((__weak__, noinline))

struct IPodPlayerImplementation {
    void* player;                // MPMusicPlayerController
    bool supported;
    bool initialized;
    void* playlists;             // array of MPMediaPlaylist
    unsigned int nameLimit;
};

struct IPodPlayer {
    IPodPlayerImplementation* implementation;
    int state;                   // 0 playing, 1 stopped, 2 paused
    int playlist;                // selected playlist, -1 without one
};

extern "C" {
void unknownd4c4c(IPodPlayerImplementation* self, float volume);
void unknownd4c50(IPodPlayerImplementation* self, int index);
int unknownd4d40(IPodPlayerImplementation* self);
void unknownd4d74(IPodPlayerImplementation* self);
void unknownd4da0(IPodPlayerImplementation* self);
void unknownd4dcc(IPodPlayerImplementation* self);
void unknownd4df8(IPodPlayerImplementation* self);
void unknownd4e24(IPodPlayerImplementation* self);
void unknownd4e50(IPodPlayerImplementation* self);
void unknownd4eb8(IPodPlayerImplementation* self);
void unknownd5010(IPodPlayerImplementation* self, int index, char* name);

// The volatile read keeps GCC from proving this pure, which would drop the call whose result SoundManager::update ignores.
WCH_IPOD_MEMBER bool unknownd4928(const IPodPlayer* self)
{
    return (*const_cast<IPodPlayerImplementation* const volatile*>(&self->implementation))->supported;
}
WCH_IPOD_MEMBER bool unknownd4934(const IPodPlayer* self) { return self->implementation->initialized; }
WCH_IPOD_MEMBER void unknownd4940(const IPodPlayer* self, int index, char* name) { unknownd5010(self->implementation, index, name); }
WCH_IPOD_MEMBER int unknownd4954(const IPodPlayer* self) { return unknownd4d40(self->implementation); }
WCH_IPOD_MEMBER void unknownd4968(IPodPlayer* self, float volume) { unknownd4c4c(self->implementation, volume); }
WCH_IPOD_MEMBER void unknownd497c(IPodPlayer* self) { unknownd4d74(self->implementation); }
WCH_IPOD_MEMBER void unknownd4990(IPodPlayer* self) { unknownd4da0(self->implementation); }

WCH_IPOD_MEMBER void unknownd49a4(IPodPlayer* self)
{
    self->state = 1;
    unknownd4dcc(self->implementation);
}

WCH_IPOD_MEMBER void unknownd49c0(IPodPlayer* self)
{
    self->state = 2;
    unknownd4df8(self->implementation);
}

WCH_IPOD_MEMBER void unknownd49dc(IPodPlayer* self)
{
    self->state = 0;
    unknownd4e24(self->implementation);
}

WCH_IPOD_MEMBER void unknownd49f8(IPodPlayer* self) { unknownd4e50(self->implementation); }
WCH_IPOD_MEMBER void unknownd4a0c(IPodPlayer* self) { unknownd4eb8(self->implementation); }

WCH_IPOD_MEMBER void unknownd4a20(IPodPlayer* self, int index)
{
    self->playlist = index < 0 ? -1 : index;
    self->playlist = index < unknownd4d40(self->implementation) ? self->playlist : -1;
    unknownd4c50(self->implementation, index);
}
}

#endif

#endif
