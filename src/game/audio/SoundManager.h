#ifndef WCH_AUDIO_SOUND_MANAGER_H
#define WCH_AUDIO_SOUND_MANAGER_H

#include "../core/FrameInterfaces.h"
#include "../ai/RadioStationController.h"

namespace irr { namespace core { template<class T> class vector3d; } }

// Partial call interface and observed byte at 140; not a complete manager.
class CSound;
class CSoundData;
class CSoundDataPool;
class CMSWavPool;

class SoundManager : public IUpdatable {
public:
    SoundManager();
    virtual ~SoundManager();
    virtual void update(double elapsed);
    static SoundManager* s_soundManager;
    void clear();
    void toggleSound();
    static SoundManager* getInstance() __attribute__((weak));
    int playEx(int id, const irr::core::vector3d<float>* position, bool flag,
                float value1, int value2, bool flag2, float value3, void (*callback)());
    void init();
    void unInit();
#if defined(__APPLE__)
    void _beginInterruption();
    void _endInterruption();
    void unknown72698(); // empty in retail; called when the in-game menu closes
#endif
    void useIPodRadio();
    void useBuiltInRadio();
    bool canUseIPod() const;
    void initIPod();
    void cleanupIPod();
    bool iPodIsInitialized() const;
    int getPlaylistCount() const;
    void getPlaylistName(int index, char* name) const;
    int getPlaylistIndexFromString(const char* name) const;
    int getCurPlaylist() const;
    void setPlaylist(int index);
    void setListenerPos(const irr::core::vector3d<float>& position,
                        const irr::core::vector3d<float>& direction,
                        const irr::core::vector3d<float>& up);
    int _getSoundId(int resourceId);
    int _getResId(int soundId);
    int _getSoundType(int soundId);
    void disableMusic();
    void enableMusic();
    int getNumRadioStations() const;
    void setVolume(int id, int channel, float volume);
    static irr::core::vector3d<float> convertVisual3DToSound3D(const irr::core::vector3d<float>& position);
    void setPitch(int resourceId, int channel, float pitch);
    void setSourcePos(int resourceId, int channel, const irr::core::vector3d<float>& position);
    void stopAllMusic();
    void stopAllSounds();
    void pauseAllSounds();
    void stopLowFpsMusic();
    void stop(int id, int channel, int flags);
    void resume(int id);
    void pause(int id);

    void playLowFpsMusic(int id, bool loop);
    void pauseLowFpsMusic();
    void _cleanupLowFpsMusic();
    void setLowFpsMusicVolume(float volume);
    void resumeLowFpsMusic();
    void resumeAllSounds();
    bool isLowFpsMusicPlaying() const;
    void playRadio(int station);
    void stopRadio();
    void changeRadioStation(int station);
    void lastRadioStation();
    void nextRadioStation();
    int _getRadioTrack(int station);
    void _resetFrequencies();
    static const int s_playFreqs[3];

    bool isSoundPlaying(int resourceId);
    bool isSoundPlaying(int resourceId, int channel);
    int getNumberOfAllocatedSounds();
    int getNumberOfPlayingSounds();

    static int playSoundCallback(int id, bool loop, float volume, float pitch);
    static int s_soundsPlaying;
    void endCutscene();
    void beginCutscene();
    bool isRestrictedSfx(int id) const;
    int playPriorityAudio(int id, bool loop);
    void allocBuffers();
    CSoundData* _getSoundData(int soundId);
    void setSfxVolume(float volume);
    void setMusicVolume(float volume);
    static void setPitchCallback(int id, int channel, float pitch);
    static void setVolumeCallback(int id, int channel, float volume);
    static void stopSoundCallback(int id, int channel);
    static bool isSoundPlayingCallback(int id, int channel);

    struct SoundEntry {
        SoundEntry():type(0),channel(-1),data(0) {}
        int type;
        int channel;
        CSoundData* data;
    };

#if defined(__APPLE__)
    // iPad layout (SoundManager::SoundManager at 0x73474): one more word at
    // 0x4, at 0x34 and at 0x48, and one at the end (0xa0).
    int ipadUnknown4;
#endif
    unsigned char unknown4[8];
    CMSWavPool* wavPool;
    unsigned char unknown16[8];
    CSoundDataPool* soundDataPool;
    unsigned char unknown28[8];
    CSound*** soundSlots;
    CSound* lowFpsSound;
    CSoundData* lowFpsData;
#if defined(__APPLE__)
    int ipadUnknown52;
#endif
    int radioTrack;
    int radioStation;
    unsigned int flags;
    float unknown60;
#if defined(__APPLE__)
    struct IPodPlayer* ipadUnknown72; // iPad: the iPod music player (IPodPlayer.h; class name unknown)
#endif
    int frequencyCount;
    int frequenciesRemaining;
    int* trackFrequencies;
    bool previousJingle;
    unsigned char unknown77[7];
    SoundEntry* soundEntries;
    float sfxVolume;
    float playbackVolume;
    float effectsPlaybackVolume;
    int soundCount;
    int resourceIdBase;
    RadioStationController radio;
    bool unknown140;
    unsigned char unknown141[3];
#if defined(__APPLE__)
    int unknown144; // iPad: the audio interruption depth (signed tests)
#else
    unsigned int unknown144;
#endif
#if defined(__APPLE__)
    float ipadUnknown160;
#endif

#if defined(__APPLE__)
    // iPad 0x316fc: a header inline that -Os keeps out of line (it lies
    // among the weak functions of its first user). Android's callers write
    // its body out. Its name is not known.
    int unknown316fc(int id, bool flag, int value2, bool flag2);
#endif
};

#if defined(__APPLE__)
// On the iPad getInstance is a weak definition in this header, not inline:
// every user emits it, callers call it, and it reaches s_soundManager through
// a non-lazy pointer. The linked copy (0x20a48) lies among Application.cpp's
// weak functions.
SoundManager* SoundManager::getInstance()
{
    if (!s_soundManager)
        s_soundManager = new SoundManager;
    return s_soundManager;
}

inline int SoundManager::unknown316fc(int id, bool flag, int value2, bool flag2)
{
    unknown140 = true;
    const int channel = playEx(id, 0, flag, 1.0f, value2, flag2, 1.0f, 0);
    unknown140 = false;
    return channel;
}

// iPad 0xd49dc: an unnamed member of the object at SoundManager+0x48 (sets its +4 to 0,
// then calls 0xd4e24 on its first word). Placeholder until the class is known.
extern "C" void unknownd49dc(struct IPodPlayer* object);

// iPad 0x4b84c: playRadio is a header inline on the iPad (weak copy emitted in Vehicle's range).
inline void SoundManager::playRadio(int station)
{
    if (!(flags & 1)) {
        if ((flags & 0x120) == 0x20)
            unknownd49dc(ipadUnknown72);
        else {
            if (station != -1)
                radioStation = station;
            radioTrack = _getRadioTrack(radioStation);
            if (!(flags & 16))
                unknown316fc(radioTrack, false, 2000, true);
        }
        flags |= 1;
    }
}
#endif

#endif
