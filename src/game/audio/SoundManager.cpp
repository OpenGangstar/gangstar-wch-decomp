/*
 * SoundManager
 *
 * Original file: SoundManager.cpp
 * Area:          audio
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of SoundManager.cpp here, in the order they appear in the library.
 */

// Recovered translation-unit SDK startup callbacks.
#if defined(__APPLE__)
// Darwin calls a weak function through a non-lazy pointer, and emits a weak
// definition as a coalesced symbol called the same way. The iPad calls these
// functions directly, so its build has none of the Android build's weak
// attributes: the empty macro leaves __attribute__(()) (no attribute).
#define weak
#endif
#include "../core/Sections.h"
#include "SoundManager.h"
#include "CSound.h"
#include "../core/Vector3.h"
#include "../core/Randomizer.h"
#include "CSoundData.h"
#include "CSoundDecoderMSWAV.h"
#include "../persistence/FileManager.h"
#include "../app/NativeMedia.h"
#include "../core/LocalSdkStartupStorage.h"
#include "../core/LocalStartupText.h"

#if defined(__APPLE__)
SoundManager* SoundManager::s_soundManager = 0;
#else
SoundManager* SoundManager::s_soundManager;
#endif

#if !defined(__APPLE__)
SoundManager* SoundManager::getInstance()
{
    if (!s_soundManager)
        s_soundManager = new SoundManager;
    return s_soundManager;
}
#endif

void SoundManager::clear()
{
    delete this;
    s_soundManager = 0;
}

void SoundManager::toggleSound()
{
    if (flags & 2)
        unInit();
    else
        init();
}

#if defined(__APPLE__)
// iPad: the audio session and the OpenAL device and context.
extern "C" {
typedef void (*AudioSessionInterruptionListener)(void* clientData, unsigned int state);
int AudioSessionInitialize(void* runLoop, void* runLoopMode,
                           AudioSessionInterruptionListener listener, void* clientData);
int AudioSessionSetActive(unsigned char active);
int AudioSessionGetProperty(unsigned int id, unsigned int* size, void* data);
int AudioSessionSetProperty(unsigned int id, unsigned int size, const void* data);
void* alcOpenDevice(const char* name);
void* alcCreateContext(void* device, const int* attributes);
unsigned char alcMakeContextCurrent(void* context);
void alcProcessContext(void* context);
void alcSuspendContext(void* context);
void alDistanceModel(int model);
unsigned int sleep(unsigned int seconds);
}
#include "IPodPlayer.h"
// iPad 0xd4b70: constructor of the 12-byte object kept at +0x48 (class unknown).
extern "C" void unknownd4b70(void* object);
#include "../app/Application.h"

// iPad 0x72698 (name unknown): empty.
void SoundManager::unknown72698() {}

// iPad 0x726c0 (name unknown): the end of an audio interruption.
void SoundManager::_endInterruption()
{
    if (!(flags & 512))
        return;
    if (--unknown144 > 0)
        return;
    unsigned int otherAudioPlaying;
    unsigned int size = 4;
    AudioSessionGetProperty('othr', &size, &otherAudioPlaying);
    unsigned int category = 'ambi';
    AudioSessionSetProperty('acat', 4, &category);
    AudioSessionSetActive(1);
    alcMakeContextCurrent(*reinterpret_cast<void**>(&ipadUnknown52));
    alcProcessContext(*reinterpret_cast<void**>(&ipadUnknown52));
    if (otherAudioPlaying && !(flags & 1024))
        flags |= 256;
    else
        flags &= ~0x500u;
    sleep(1);
    flags &= ~512u;
    Application::GetInstance()->RegisterForUpdate(this);
}

// iPad 0x72a18: pauses every sound (the radio's channel 36 is stopped) and the iPod radio.
void SoundManager::pauseAllSounds()
{
    if (flags & 2) {
        flags |= 128;
        for (int id = 0; id < soundCount; ++id) {
            for (int channel = 0; channel < 4; ++channel) {
                CSound* sound = soundSlots[id][channel];
                if (sound) {
                    if (id == 36)
                        sound->Stop(0);
                    else
                        sound->Pause();
                }
            }
        }
        if ((flags & 1) && !(flags & 256)) {
            if (!(flags & 32))
                flags |= 64;
            else
                unknownd49c0(ipadUnknown72);
        }
    }
}

// iPad 0x72ad8 (name unknown): the start of an audio interruption.
void SoundManager::_beginInterruption()
{
    int busy = flags & 512;
    if (busy)
        return;
    if (++unknown144 <= 0)
        return;
    pauseAllSounds();
    AudioSessionSetActive(busy);
    alcMakeContextCurrent(reinterpret_cast<void*>(busy));
    alcSuspendContext(*reinterpret_cast<void**>(&ipadUnknown52));
    flags |= 512;
    Application::GetInstance()->UnRegisterForUpdate(this);
}

// iPad 0x72b3c (name unknown): the audio session's interruption listener.
static void soundInterruptionListener(void* clientData, unsigned int state)
{
    if (state == 1)
        static_cast<SoundManager*>(clientData)->_beginInterruption();
    else if (state == 0)
        static_cast<SoundManager*>(clientData)->_endInterruption();
}

void SoundManager::init()
{
    int active = flags & 2;
    if (active)
        return;
    ipadUnknown4 = active;
    AudioSessionInitialize(reinterpret_cast<void*>(active), reinterpret_cast<void*>(active),
                           soundInterruptionListener, this);
    void* device = alcOpenDevice(reinterpret_cast<const char*>(active));
    *reinterpret_cast<void**>(&ipadUnknown52) = alcCreateContext(device, reinterpret_cast<const int*>(active));
    if (playbackVolume > 0.0f) {
        unsigned int category = 'medi';
        AudioSessionSetProperty('acat', 4, &category);
        AudioSessionSetActive(1);
    }
    flags |= 512;
    ++unknown144;
    _endInterruption();
    alDistanceModel(0xd004);
    ALSourcesPool* sources = new ALSourcesPool(30, 1);
    *reinterpret_cast<ALSourcesPool**>(&unknown28[4]) = sources;
    CSound::InitStaticParameters(sources);
    flags |= 2;
    IPodPlayer* object = static_cast<IPodPlayer*>(operator new(sizeof(IPodPlayer)));
    unknownd4b70(object);
    ipadUnknown72 = object;
}
#else
void SoundManager::init()
{
    if (!(flags & 2))
        flags |= 2;
}
#endif

#if !defined(__APPLE__)
// iPad's unInit is a large OpenAL teardown (0x73c28) whose body is not
// recovered yet: on Apple it stays an external call.
void SoundManager::unInit() {}
#endif
#if defined(__APPLE__)
extern "C" {
int puts(const char*);
void alListener3f(int parameter, float x, float y, float z);
void alListenerfv(int parameter, const float* values);
}

void SoundManager::useIPodRadio()
{
    if (unknownd4934(ipadUnknown72))
        flags |= 32;
    else
        puts("SoundManager::useIPodRadio::Attempt to use iPod on unsupported firmware");
}
void SoundManager::useBuiltInRadio()
{
    unknownd49f8(ipadUnknown72);
    flags &= ~32u;
}
bool SoundManager::canUseIPod() const { return unknownd4928(ipadUnknown72); }
void SoundManager::initIPod() { unknownd4a0c(ipadUnknown72); }
int SoundManager::getPlaylistCount() const { return unknownd4954(ipadUnknown72); }
void SoundManager::getPlaylistName(int index, char* name) const { unknownd4940(ipadUnknown72, index, name); }
void SoundManager::setPlaylist(int index) { unknownd4a20(ipadUnknown72, index); }
void SoundManager::setListenerPos(const irr::core::vector3d<float>& position,
                                  const irr::core::vector3d<float>& direction,
                                  const irr::core::vector3d<float>& up)
{
    const irr::core::vector3d<float> converted = convertVisual3DToSound3D(position);
    alListener3f(0x1004, converted.X, converted.Y, converted.Z);
    const float orientation[6] = { direction.X, direction.Y, direction.Z, up.X, up.Y, up.Z };
    alListenerfv(0x100f, orientation);
}
#else
void SoundManager::useIPodRadio() {}
void SoundManager::useBuiltInRadio() { flags &= ~32u; }
bool SoundManager::canUseIPod() const { return false; }
void SoundManager::initIPod() {}
void SoundManager::cleanupIPod() {}
bool SoundManager::iPodIsInitialized() const { return false; }
int SoundManager::getPlaylistCount() const { return -1; }
void SoundManager::getPlaylistName(int, char*) const {}
int SoundManager::getPlaylistIndexFromString(const char*) const { return -1; }
int SoundManager::getCurPlaylist() const { return -1; }
void SoundManager::setPlaylist(int) {}
void SoundManager::setListenerPos(const irr::core::vector3d<float>&,
                                  const irr::core::vector3d<float>&,
                                  const irr::core::vector3d<float>&) {}
#endif
int SoundManager::_getSoundId(int resourceId) { return resourceId - resourceIdBase; }
int SoundManager::_getResId(int soundId) { return soundId + resourceIdBase; }
int SoundManager::_getSoundType(int soundId) { return soundEntries[soundId].type; }
void SoundManager::disableMusic() { flags |= 256; }
void SoundManager::enableMusic() { flags &= ~256u; }
int SoundManager::getNumRadioStations() const { return radio.stationCount; }

extern "C" {
void nativePlaySoundBig(int id, float volume, bool loop);
void nativeSetVolumeBig(int id, float volume);
void nativeStopSoundBig(int id);
void nativeResumeSoundBig(int id);
void nativePauseSoundBig(int id);
}

#if defined(__APPLE__)
// iPad plays the low-fps music as an ordinary sound through the singleton.
void SoundManager::playLowFpsMusic(int id, bool loop)
{
    getInstance()->unknown316fc(id, loop, 0, true);
}
#else
void SoundManager::playLowFpsMusic(int id, bool loop)
{
    if (flags & 2)
        nativePlaySoundBig(id, playbackVolume, loop);
}
#endif

void SoundManager::pauseLowFpsMusic()
{
    if ((flags & 2) && lowFpsSound)
        lowFpsSound->Pause();
}

void SoundManager::_cleanupLowFpsMusic()
{
    if ((flags & 2) && lowFpsSound) {
        delete lowFpsSound;
        delete lowFpsData;
        lowFpsSound = 0;
    }
}

void SoundManager::setLowFpsMusicVolume(float volume)
{
    if ((flags & 2) && lowFpsSound)
        lowFpsSound->SetVolume(volume);
}

void SoundManager::resumeLowFpsMusic()
{
    if ((flags & 2) && lowFpsSound && lowFpsSound->GetStatus() == 1)
        lowFpsSound->Resume();
}

bool SoundManager::isLowFpsMusicPlaying() const
{
#if defined(__APPLE__)
    // iPad: the low-fps music is sound 30 of the CSound table.
    return SoundManager::getInstance()->isSoundPlaying(30);
#else
    if (lowFpsSound && (lowFpsSound->GetStatus() == 0 || lowFpsSound->GetStatus() == 1)) {
        lowFpsSound->GetStatus();
        return true;
    }
    return false;
#endif
}

#if defined(__APPLE__)
// The iPad drives its own CSound objects instead of the Android native layer.
void SoundManager::setVolume(int id, int channel, float volume)
{
    if (flags & 2) {
        int soundId = _getSoundId(id);
        if (channel <= -1)
            return;
        CSound* sound = soundSlots[soundId][channel];
        if (sound)
            sound->SetVolume(volume);
    }
}
#else
void SoundManager::setVolume(int id, int, float volume)
{
    if (flags & 2)
        nativeSetVolumeBig(id, volume);
}
#endif

void SoundManager::stopAllMusic()
{
    if (flags & 2)
        nativeStopAllSounds();
}

#if defined(__APPLE__)
// iPad 0x73bac: stops the low-fps music, every sound and the iPod radio.
// (Android's stopAllMusic has the same body; which name 0x73bac carries is unproven.)
void SoundManager::stopAllSounds()
{
    if (flags & 2) {
        stopLowFpsMusic();
        for (int id = 0; id < soundCount; ++id)
            for (int channel = 0; channel < 4; ++channel) {
                CSound* sound = soundSlots[id][channel];
                if (sound)
                    sound->Stop(0);
            }
        unknownd49a4(ipadUnknown72);
    }
}
#else
void SoundManager::stopAllSounds()
{
    if (flags & 2)
        nativeStopAllSounds();
}
#endif

#if !defined(__APPLE__)
void SoundManager::pauseAllSounds()
{
    if (flags & 2) {
        flags |= 128;
        nativeStopAllSounds();
    }
}
#endif

#if defined(__APPLE__)
// iPad stops the low-fps music (sound 30) on every channel through the singleton.
void SoundManager::stopLowFpsMusic()
{
    getInstance()->stop(30, -1, 0);
}
#else
void SoundManager::stopLowFpsMusic()
{
    if (flags & 2)
        nativeStopAllSounds();
}
#endif

#if defined(__APPLE__)
void SoundManager::stop(int id, int channel, int fade)
{
    if (flags & 2) {
        const int index = _getSoundId(id);
        if (index >= 0 && index < soundCount) {
            if (channel < 0) {
                for (int i = 0; i < 4; ++i)
                    if (soundSlots[index][i])
                        soundSlots[index][i]->Stop(fade);
            } else if (soundSlots[index][channel]) {
                soundSlots[index][channel]->Stop(fade);
            }
        }
    }
}
#else
void SoundManager::stop(int id, int, int)
{
    if (flags & 2)
        nativeStopSoundBig(id);
}
#endif

#if defined(__APPLE__)
void SoundManager::resume(int id)
{
    if (flags & 2) {
        const int index = _getSoundId(id);
        for (int i = 0; i < 4; ++i)
            if (soundSlots[index][i] && soundSlots[index][i]->GetStatus() == 1)
                soundSlots[index][i]->Resume();
    }
}
#else
void SoundManager::resume(int id)
{
    if (flags & 2)
        nativeResumeSoundBig(id);
}
#endif

void SoundManager::pause(int id)
{
    if (flags & 2)
        nativePauseSoundBig(id);
}

#if !defined(__APPLE__)
void SoundManager::playRadio(int station)
{
    if (!(flags & 1)) {
        if (station != -1)
            radioStation = station;
        radioTrack = _getRadioTrack(radioStation);
        nativePlaySoundBig(radioTrack, playbackVolume, false);
        flags |= 1;
    }
}
#endif

// iPad: these four are weak inlines (SoundManagerStopRadio.h and Radio.cpp).
#if !defined(__APPLE__)
void SoundManager::stopRadio()
{
    if (flags & 1) {
        stop(radioTrack, soundEntries[radioTrack].channel, 2000);
        flags &= ~1u;
    }
}

void SoundManager::changeRadioStation(int station)
{
    if (flags & 1) {
        stop(radioTrack, soundEntries[radioTrack].channel, 0);
        radioTrack = 124;
        unknown140 = true;
        playEx(124, 0, false, 1.0f, 2000, true, 1.0f, 0);
        unknown140 = false;
        radioStation = station;
    }
}

void SoundManager::lastRadioStation()
{
    if (flags & 1) {
        int station = radioStation - 1;
        if (station < 0)
            station = radio.stationCount - 1;
        changeRadioStation(station);
    }
}

void SoundManager::nextRadioStation()
{
    if (flags & 1) {
        int station = radioStation + 1;
        if (station >= radio.stationCount)
            station = 0;
        changeRadioStation(station);
    }
}
#endif

#if defined(__APPLE__)
bool SoundManager::isSoundPlaying(int resourceId)
{
    if (flags & 2) {
        int soundId = _getSoundId(resourceId);
        for (int channel = 0; channel < 4; ++channel) {
            CSound* sound = soundSlots[soundId][channel];
            if (sound) {
                int status = sound->GetStatus();
                if (status == 0 || status == 1)
                    return true;
            }
        }
    }
    return false;
}
#else
bool SoundManager::isSoundPlaying(int resourceId)
{
    if (flags & 2) {
        int soundId = _getSoundId(resourceId);
        for (int channel = 0; channel < 4; ++channel) {
            CSound* sound = soundSlots[soundId][channel];
            if (sound && static_cast<unsigned int>(sound->GetStatus()) <= 1)
                return true;
        }
    }
    return false;
}
#endif

int SoundManager::getNumberOfAllocatedSounds()
{
    int count = 0;
    for (int id = 0; id < soundCount; ++id)
        for (int channel = 0; channel < 4; ++channel)
            if (soundSlots[id][channel])
                ++count;
    return count;
}

bool SoundManager::isSoundPlaying(int resourceId, int channel)
{
    if (flags & 2) {
        int soundId = _getSoundId(resourceId);
        CSound* sound = soundSlots[soundId][channel];
        if (sound) {
            int status = sound->GetStatus();
            bool playing = false;
            if (status == 0 || status == 1)
                playing = true;
            return playing;
        }
    }
    return false;
}

int SoundManager::getNumberOfPlayingSounds()
{
    int count = 0;
    if (flags & 2) {
        for (int id = 0; id < soundCount; ++id)
            for (int channel = 0; channel < 4; ++channel)
                if (soundSlots[id][channel] && soundSlots[id][channel]->GetStatus() != 4)
                    count++;
    }
    return count;
}

void SoundManager::setPitch(int resourceId, int channel, float pitch)
{
    if (flags & 2) {
        int soundId = _getSoundId(resourceId);
        CSound* sound = soundSlots[soundId][channel];
        if (sound)
            sound->SetPitch(pitch);
    }
}

void SoundManager::setSourcePos(int resourceId, int channel,
                                const irr::core::vector3d<float>& position)
{
    if (flags & 2) {
        int soundId = _getSoundId(resourceId);
        CSound* sound = soundSlots[soundId][channel];
        if (sound)
            sound->SetPosition(position);
    }
}

namespace irr { namespace core {
template<class Scalar, class T>
vector3d<T> operator*(Scalar scalar, const vector3d<T>& vector) __attribute__((weak));
} }

irr::core::vector3d<float> SoundManager::convertVisual3DToSound3D(
    const irr::core::vector3d<float>& position)
{
    return 0.01f * position;
}

#if defined(__APPLE__)
extern "C" int sched_yield();
extern "C" int _ZN12SoundManager14_getReadySoundEi(SoundManager* self, int id);
namespace {
// CSound's flag at 9 and callback at 44 are private; set them through a view.
struct SoundPlayView {
    unsigned char unknown0[9];
    bool unknown9;
    unsigned char unknown10[34];
    void (*callback)();
};
}

int SoundManager::playEx(int id, const irr::core::vector3d<float>* position, bool loop,
                          float volume, int fade, bool flag2, float pitch, void (*callback)())
{
    while (unknown141[0])
        sched_yield();
    if (!(flags & 2))
        return -1;
    const int soundId = _getSoundId(id);
    if ((flags & 256) && (soundEntries[soundId].type & 0x400000))
        return -1;
    const int channel = _ZN12SoundManager14_getReadySoundEi(this, soundId);
    if (channel == -1)
        return -1;
    reinterpret_cast<SoundPlayView*>(soundSlots[soundId][channel])->unknown9 = flag2;
    if (position) {
        const irr::core::vector3d<float> soundPosition = convertVisual3DToSound3D(*position);
        soundSlots[soundId][channel]->SetPosition(soundPosition);
    }
    soundSlots[soundId][channel]->SetPitch(pitch);
    reinterpret_cast<SoundPlayView*>(soundSlots[soundId][channel])->callback = callback;
    float gain;
    if (soundEntries[soundId].type & 0x400000)
        gain = volume * playbackVolume;
    else
        gain = volume * effectsPlaybackVolume;
    soundSlots[soundId][channel]->Play(loop, gain, fade);
    return channel;
}
#else
int SoundManager::playEx(int id, const irr::core::vector3d<float>*, bool loop,
                          float volume, int, bool, float, void (*)())
{
    if (flags & 2) {
        float gain;
        if (soundEntries[id].type & 0x400000)
            gain = volume * playbackVolume;
        else
            gain = volume * effectsPlaybackVolume;
        nativePlaySoundBig(id, gain, loop);
    }
    return true;
}
#endif

void SoundManager::setPitchCallback(int id, int channel, float pitch)
{
    if (channel >= 0)
        getInstance()->setPitch(id, channel, pitch);
}

void SoundManager::setVolumeCallback(int id, int channel, float volume)
{
    if (channel >= 0) {
        SoundManager* manager = getInstance();
        float gain = volume * 0.01f * getInstance()->effectsPlaybackVolume;
        manager->setVolume(id, channel, gain);
    }
}

void SoundManager::stopSoundCallback(int id, int channel)
{
    if (channel >= 0) {
        getInstance()->setVolume(id, channel, 0.0f);
        getInstance()->stop(id, channel, 0);
    }
}

bool SoundManager::isSoundPlayingCallback(int id, int channel)
{
    if (channel >= 0)
        return getInstance()->isSoundPlaying(id, channel);
    return false;
}

#if defined(__APPLE__)
// The iPad defines it zero-initialised: retail keeps it in __data.
int SoundManager::s_soundsPlaying = 0;
#else
int SoundManager::s_soundsPlaying;
#endif

void soundEndCallback()
{
    if (SoundManager::s_soundsPlaying > 0)
        SoundManager::getInstance()->endCutscene();
}

int SoundManager::playSoundCallback(int id, bool loop, float volume, float pitch)
{
    SoundManager* manager = getInstance();
    float gain = volume * 0.01f * getInstance()->effectsPlaybackVolume;
    return manager->playEx(id, 0, loop, gain, 0, pitch != 0.0f, 1.0f, 0);
}

SoundManager::~SoundManager()
{
    unInit();
    delete[] soundEntries;
    for (int i = 0; i < 4; ++i)
        delete[] soundSlots[i];
    delete[] soundSlots;
    delete[] trackFrequencies;
}

int SoundManager::_getRadioTrack(int station)
{
    if (!frequenciesRemaining)
        _resetFrequencies();
    int index = irr::os::Randomizer::rand() % frequenciesRemaining;
    int type = trackFrequencies[index];
    if (type == 2) {
        if (previousJingle) {
            if (frequenciesRemaining == 1) {
                _resetFrequencies();
                index = irr::os::Randomizer::rand() % frequenciesRemaining;
                type = trackFrequencies[index];
            }
            if (type == 2) {
                ++index;
                if (index >= frequenciesRemaining)
                    index = 0;
                type = trackFrequencies[index];
            }
            previousJingle = false;
        } else {
            previousJingle = true;
        }
    }
    --frequenciesRemaining;
    for (; index < frequenciesRemaining; ++index)
        trackFrequencies[index] = trackFrequencies[index + 1];
    switch (type) {
    case 0:
        return radio.selectRandomSong(station);
    case 1:
        return radio.selectRandomAd();
    default:
        return radio.selectRandomJingle(station);
    }
}

void SoundManager::_resetFrequencies()
{
    int index = 0;
    int end = s_playFreqs[0];
    for (; index < end; ++index)
        trackFrequencies[index] = 0;
    end += s_playFreqs[1];
    for (; index < end; ++index)
        trackFrequencies[index] = 1;
    end += s_playFreqs[2];
    for (; index < end; ++index)
        trackFrequencies[index] = 2;
    frequenciesRemaining = frequencyCount;
}

const int SoundManager::s_playFreqs[3] = {3, 1, 2};

int SoundManager::playPriorityAudio(int id, bool loop)
{
    getInstance()->beginCutscene();
    return getInstance()->playEx(id, 0, loop, 1.0f, 0, true, 1.0f, soundEndCallback);
}

CSoundData* SoundManager::_getSoundData(int soundId)
{
    int resourceId = _getResId(soundId);
    int type = _getSoundType(soundId);
    const char* name = FileManager::s_mgr->_GetDvdName(resourceId);
    // The retail caller must supply an entry with an ADPCM or WAV codec flag.
    CSoundData* result;
    if (type & 0x20000) {
        result = soundDataPool->GetSoundData(type, resourceId, 22050, 2, 0, 0);
    } else if (type & 0x40000) {
        ISoundDecoder* decoder = wavPool->GetMSWAVDecoder(name);
        if (!decoder)
            return 0;
        int rate = decoder->GetSamplingRate();
        int channels = decoder->GetChannel();
        if (type & 1) {
            char* samples = new char[decoder->GetPCMSize()];
            decoder->Decode(reinterpret_cast<short*>(samples), decoder->GetTotalSamples(), false);
            int sampleCount = decoder->GetNbEffectiveSamples();
            int interleavedSamples = channels * sampleCount;
            int byteCount = static_cast<unsigned int>(interleavedSamples) << 1;
            result = soundDataPool->GetSoundData(type, resourceId, rate, channels, samples, byteCount);
        } else {
            result = soundDataPool->GetSoundData(type, resourceId, rate, channels, 0, 0);
        }
        wavPool->ReleaseMSWAVDecoder(static_cast<CSoundDecoderMSWAV*>(decoder));
    }
    return result;
}

void SoundManager::allocBuffers()
{
    for (int id = 0; id < soundCount; ++id)
        if (_getSoundType(id) & 0x100000)
            soundEntries[id].data = _getSoundData(id);
}

#if defined(__APPLE__)
void SoundManager::setSfxVolume(float volume)
{
    if (volume < 0.0f)
        effectsPlaybackVolume = 0.0f;
    else if (volume > 1.0f)
        effectsPlaybackVolume = 1.0f;
    else
        effectsPlaybackVolume = volume;

    if (flags & 2) {
        for (int id = 0; id < soundCount; ++id)
            if (!(soundEntries[id].type & 0x400000))
                for (int channel = 0; channel < 4; ++channel)
                    if (soundSlots[id][channel])
                        soundSlots[id][channel]->SetVolume(effectsPlaybackVolume);
    }
}
#else
void SoundManager::setSfxVolume(float volume)
{
    if (volume < 0.0f)
        effectsPlaybackVolume = 0.0f;
    else if (volume > 1.0f)
        effectsPlaybackVolume = 1.0f;
    else
        effectsPlaybackVolume = volume;

    if (flags & 2) {
        for (int id = 0; id < soundCount; ++id)
            if (!(soundEntries[id].type & 0x400000))
                nativeSetVolumeBig(id, effectsPlaybackVolume);
    }
}
#endif

#if defined(__APPLE__)
// iPad 0xd4968: the volume member of the object at +0x48 (class unknown).
extern "C" int puts(const char*);

void SoundManager::setMusicVolume(float volume)
{
    if ((flags & 256) && playbackVolume <= 0.0f && volume > 0.0f) {
        puts("changing category");
        _beginInterruption();
        unsigned int category = 'medi';
        AudioSessionSetProperty('acat', 4, &category);
        AudioSessionSetActive(1);
        _endInterruption();
        flags &= ~256u;
    }
    if (volume < 0.0f)
        playbackVolume = 0.0f;
    else {
        float limited = volume;
        if (volume > 1.0f)
            limited = 1.0f;
        playbackVolume = limited;
    }
    ipadUnknown160 = playbackVolume;
    if (flags & 2) {
        unknownd4968(ipadUnknown72, playbackVolume);
        for (int id = 0; id < soundCount; ++id)
            if (soundEntries[id].type & 0x400000)
                for (int channel = 0; channel < 4; ++channel) {
                    CSound* sound = soundSlots[id][channel];
                    if (sound)
                        sound->SetVolume(playbackVolume);
                }
        isLowFpsMusicPlaying(); // iPad: its low-fps volume update is empty
    }
}
#else
void SoundManager::setMusicVolume(float volume)
{
    if (volume < 0.0f)
        playbackVolume = 0.0f;
    else if (volume > 1.0f)
        playbackVolume = 1.0f;
    else
        playbackVolume = volume;

    if (flags & 2) {
        for (int id = 0; id < soundCount; ++id)
            if (soundEntries[id].type & 0x400000)
                nativeSetVolumeBig(id, playbackVolume);
        if (isLowFpsMusicPlaying())
            setLowFpsMusicVolume(playbackVolume);
    }
}
#endif

#if defined(__APPLE__)
// The iPad's restricted sound ids (0x72548).
bool SoundManager::isRestrictedSfx(int id) const
{
    return id == 242 || id == 123 || id == 106 || id == 119 ||
           id == 111 || id == 103 || id == 167 || id == 159 ||
           id == 157 || id == 168 || id == 163 || id == 165 ||
           id == 160 || id == 158 || id == 164 || id == 162 ||
           id == 161 || id == 166 || id == 181 || id == 173 ||
           id == 179 || id == 180 || id == 169 || id == 170 ||
           id == 176 || id == 178 || id == 172 || id == 171 ||
           id == 177 || id == 175 || id == 190 || id == 182 ||
           id == 186 || id == 183 || id == 191 || id == 187 ||
           id == 189 || id == 192 || id == 193 || id == 184 ||
           id == 185 || id == 188 || id == 198 || id == 208 ||
           id == 203 || id == 209 || id == 200 || id == 205 ||
           id == 194 || id == 199 || id == 195 || id == 206 ||
           id == 202;
}
#else
bool SoundManager::isRestrictedSfx(int id) const
{
    return id == 241 || id == 123 || id == 106 || id == 119 ||
           id == 111 || id == 103 || id == 167 || id == 159 ||
           id == 157 || id == 168 || id == 163 || id == 165 ||
           id == 160 || id == 158 || id == 164 || id == 162 ||
           id == 161 || id == 166 || id == 180 || id == 173 ||
           id == 174 || id == 181 || id == 169 || id == 170 ||
           id == 177 || id == 179 || id == 172 || id == 171 ||
           id == 178 || id == 176 || id == 190 || id == 182 ||
           id == 186 || id == 183 || id == 191 || id == 187 ||
           id == 189 || id == 192 || id == 193 || id == 184 ||
           id == 185 || id == 188 || id == 197 || id == 208 ||
           id == 203 || id == 209 || id == 199 || id == 205 ||
           id == 194 || id == 198 || id == 195 || id == 206 ||
           id == 202;
}
#endif

extern bool bIsInCutscene;

#if defined(__APPLE__)
// iPad 0xd49c0: the pause counterpart of unknownd49dc on the object at +0x48.

void SoundManager::beginCutscene()
{
    ++s_soundsPlaying;
    if (!(flags & 16)) {
        flags |= 16;
        for (int id = 0; id < soundCount; ++id) {
            if ((soundEntries[id].type & 0x400000) || isRestrictedSfx(id)) {
                for (int channel = 0; channel < 4; ++channel)
                    if (soundSlots[id][channel])
                        soundSlots[id][channel]->SetVolume(0.0f);
            }
        }
        if ((flags & 1) && (flags & 32))
            unknownd49c0(ipadUnknown72);
    }
}
#else
void SoundManager::beginCutscene()
{
    stop(radioTrack, -1, 0);
    bIsInCutscene = true;
    ++s_soundsPlaying;
    if (!(flags & 16)) {
        flags |= 16;
        for (int id = 0; id < soundCount; ++id) {
            if ((soundEntries[id].type & 0x400000) || isRestrictedSfx(id)) {
                for (int channel = 0; channel < 4; ++channel)
                    if (soundSlots[id][channel])
                        nativeSetVolumeBig(id, 0.0f);
            }
        }
    }
    stop(radioTrack, -1, 0);
}
#endif

void SoundManager::endCutscene()
{
    if (flags & 16) {
        if (--s_soundsPlaying == 0) {
            flags &= ~0x50u;
            for (int id = 0; id < soundCount; ++id) {
                if ((soundEntries[id].type & 0x400000) && !(flags & 256)) {
                    if (id == radioTrack) {
#if defined(__APPLE__)
                        // iPad: a missing slot falls through to the volume test.
                        if (!(flags & 1) && soundEntries[id].channel >= 0 &&
                            soundSlots[id][soundEntries[id].channel])
                            soundSlots[id][soundEntries[id].channel]->Stop(0);
                        else if (soundEntries[id].channel != -1 &&
                                 soundSlots[id][soundEntries[id].channel])
                            soundSlots[id][soundEntries[id].channel]->SetVolume(playbackVolume);
#else
                        if (!(flags & 1) && soundEntries[id].channel >= 0) {
                            if (soundSlots[id][soundEntries[id].channel])
                                soundSlots[id][soundEntries[id].channel]->Stop(0);
                        } else if (soundEntries[id].channel != -1) {
                            if (soundSlots[id][soundEntries[id].channel])
                                soundSlots[id][soundEntries[id].channel]->SetVolume(playbackVolume);
                        }
#endif
                    } else {
                        for (int channel = 0; channel < 4; ++channel)
                            if (soundSlots[id][channel])
                                soundSlots[id][channel]->SetVolume(playbackVolume);
                    }
                } else if (isRestrictedSfx(id)) {
                    for (int channel = 0; channel < 4; ++channel)
                        if (soundSlots[id][channel])
                            soundSlots[id][channel]->SetVolume(effectsPlaybackVolume);
                }
            }
#if defined(__APPLE__)
            // iPad resumes the iPod radio.
            if ((flags & 1) && (flags & 32))
                unknownd49dc(ipadUnknown72);
#endif
        }
    }
}

void SoundManager::resumeAllSounds()
{
    if (flags & 2) {
        flags &= ~128u;
#if !defined(__APPLE__)
        resumeLowFpsMusic();
#endif
        for (int id = 0; id < soundCount; ++id) {
            if (id != radioTrack) {
                for (int channel = 0; channel < 4; ++channel) {
                    CSound* sound = soundSlots[id][channel];
                    if (sound) {
                        if ((soundEntries[id].type & 0x400000) && (flags & 256))
                            sound->Stop(0);
                        else if (sound->GetStatus() == 1)
                            soundSlots[id][channel]->Resume();
                    }
                }
            }
        }
        if ((flags & 1) && !(flags & 256)) {
#if defined(__APPLE__)
            // iPad resumes the iPod radio, restarting it after a stop.
            if (flags & 32) {
                if (flags & 64) {
                    stop(radioTrack, -1, 0);
                    flags &= ~64u;
                }
                unknownd49dc(ipadUnknown72);
            } else if (flags & 64)
                flags &= ~64u;
#else
            if (flags & 64)
                flags &= ~64u;
#endif
        } else {
            flags &= ~64u;
        }
    }
}

void operator delete(void*) throw();
extern "C" {
static void __tcf_2() __attribute__((used));
}

extern void* __dso_handle;
extern "C" {
int __aeabi_atexit(void*, void (*)(void*), void*);
void* _ZN3irr4core6stringIcNS0_12irrAllocatorIcEEEaSIcEERS4_PKT_(void*, const char*) __attribute__((weak));
}

#include "../core/IPadSdkStartup.h"
static void __static_initialization_and_destruction_0(int initialize, int priority) __attribute__((used));
static void __static_initialization_and_destruction_0(int initialize, int priority)
{
#if defined(__APPLE__)
    WCH_IPAD_SDK_STARTUP(__tcf_2)
#else
    if (initialize == 1) if (priority == 65535) {
        irr::scene::quake3::LocalStringStorage& value = irr::scene::quake3::irrEmptyStringc;
        value.array = 0;
        value.allocated = 0;
        value.used = 0;
        value.reference = false;
        _ZN3irr4core6stringIcNS0_12irrAllocatorIcEEEaSIcEERS4_PKT_(&value, localStartupEmptyText);
        __aeabi_atexit(0, reinterpret_cast<void (*)(void*)>(__tcf_2), &__dso_handle);
        new (irr::ps::vHalf) irr::ps::LocalVector3(0.5f, 0.5f, 0.5f);
    }
#endif
}

extern "C" {
static void _GLOBAL__I__ZN12SoundManager15s_soundsPlayingE() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN12SoundManager15s_soundsPlayingE;
static void _GLOBAL__I__ZN12SoundManager15s_soundsPlayingE()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}

extern "C" {
static void __tcf_2()
{
    irr::scene::quake3::LocalStringStorage& value = irr::scene::quake3::irrEmptyStringc;
    if (!value.reference && value.array && value.array != WCH_LOCAL_INLINE_BUFFER(value))
        ::operator delete(value.array);
}
}

#if defined(__APPLE__)
// Darwin's size_t is unsigned long: only this prototype is the builtin.
extern "C" void* memset(void*, int, __SIZE_TYPE__);
#else
extern "C" void* memset(void*, int, unsigned int);
#endif
#include "SoundBuffersPool.h"
#include "CSoundDecoderPCM.h"
#include "CSoundDecoderMSADPCM.h"
#include "StaticSoundPool.h"
#include "StreamingSoundPool.h"
#include "StreamingSound.h"
extern "C" int strncmp(const char*,const char*,unsigned int);
extern "C" int strcmp(const char*,const char*);
#if defined(__APPLE__)
// Only this return type is GCC's builtin, whose purity changes the schedule around the call.
extern "C" char* strrchr(const char*,int);
#else
extern "C" const char* strrchr(const char*,int);
#endif
static const char memorySoundPrefix[] WCH_SECTION(".rodata.memorySoundPrefix")="mem_";
static const char musicSoundPrefix[] WCH_SECTION(".rodata.musicSoundPrefix")="m_";
static const char swavSuffix[] WCH_SECTION(".rodata.swavSuffix")="_swav";
static const char wavSuffix[] WCH_SECTION(".rodata.wavSuffix")="_wav";

#if defined(__APPLE__)
SoundManager::SoundManager()
    : lowFpsSound(0),lowFpsData(0),radioTrack(-1),radioStation(0),flags(0),unknown60(0.0f),ipadUnknown72(0),
      frequencyCount(s_playFreqs[0]+s_playFreqs[1]+s_playFreqs[2]),frequenciesRemaining(frequencyCount),
      trackFrequencies(new int[frequencyCount]),previousJingle(false),sfxVolume(1.0f),
      playbackVolume(0.8f),effectsPlaybackVolume(0.8f),soundCount(0),resourceIdBase(-1),
      unknown140(false),ipadUnknown160(0)
{
    unknown141[0]=false;
    unknown144=0;
    _resetFrequencies();
    soundCount=FileManager::s_mgr->_GetResIdsFromDvdFolder(localStartupEmptyText,0,0);
    int ids[512];
    FileManager::s_mgr->_GetResIdsFromDvdFolder(localStartupEmptyText,ids,512);
    resourceIdBase=ids[0];
    soundSlots=new CSound**[soundCount];
    for(int i=0;i<soundCount;++i) {
        soundSlots[i]=new CSound*[4];
        CSound** channels=soundSlots[i];
        memset(channels,0,4*sizeof(CSound*));
    }
    soundEntries=new SoundEntry[soundCount];
    for(int i=0;i<soundCount;++i) {
        const char* name=FileManager::s_mgr->_GetName(ids[i]);
        if(!strncmp(name,memorySoundPrefix,4))soundEntries[i].type=0x300001;
        else if(!strncmp(name,musicSoundPrefix,2))soundEntries[i].type=0x400002;
        else soundEntries[i].type=2;
        const char* suffix=strrchr(name,'_');
        if(!strcmp(suffix,swavSuffix))soundEntries[i].type|=0x20000;
        else if(!strcmp(suffix,wavSuffix))soundEntries[i].type|=0x40000;
    }
    *reinterpret_cast<CSoundBuffers**>(&unknown28[0])=new CSoundBuffers(150,1,32656);
    soundDataPool=new CSoundDataPool(30,1);
    *reinterpret_cast<CStaticSoundsPool**>(&unknown4[4])=new CStaticSoundsPool(30,1);
    wavPool=new CMSWavPool(30,1);
    StreamingSound::InitStaticParameters(*reinterpret_cast<CSoundBuffers**>(&unknown28[0]),wavPool);
    *reinterpret_cast<CStreamingPool**>(&unknown4[0])=new CStreamingPool(30,1);
    *reinterpret_cast<CPcmPool**>(&unknown16[0])=new CPcmPool(30,1);
    *reinterpret_cast<CMSAdpcmPool**>(&unknown16[4])=new CMSAdpcmPool(30,1);
    CSoundDecoderMSWAV::InitStaticParameters(*reinterpret_cast<CPcmPool**>(&unknown16[0]),*reinterpret_cast<CMSAdpcmPool**>(&unknown16[4]));
    *reinterpret_cast<unsigned int*>(&unknown28[4])=0;
}
#else
SoundManager::SoundManager()
    : lowFpsSound(0),lowFpsData(0),radioTrack(-1),radioStation(0),flags(0),unknown60(0.0f),
      frequencyCount(s_playFreqs[0]+s_playFreqs[1]+s_playFreqs[2]),frequenciesRemaining(frequencyCount),
      trackFrequencies(new int[frequencyCount]),previousJingle(false),sfxVolume(1.0f),
      playbackVolume(0.8f),effectsPlaybackVolume(0.8f),soundCount(0),resourceIdBase(-1),
      unknown140(false)
{
    unknown141[0]=false;
    unknown144=0;
    _resetFrequencies();
    soundCount=FileManager::s_mgr->_GetResIdsFromDvdFolder(localStartupEmptyText,0,0);
    int ids[512];
    FileManager::s_mgr->_GetResIdsFromDvdFolder(localStartupEmptyText,ids,512);
    resourceIdBase=ids[0];
    soundSlots=new CSound**[soundCount];
    for(int i=0;i<soundCount;++i) {
        soundSlots[i]=new CSound*[4];
        CSound** channels=soundSlots[i];
        memset(channels,0,4*sizeof(CSound*));
    }
    soundEntries=new SoundEntry[soundCount];
    for(int i=0;i<soundCount;++i) {
        const char* name=FileManager::s_mgr->_GetName(ids[i]);
        if(!strncmp(name,memorySoundPrefix,4))soundEntries[i].type=0x300001;
        else if(!strncmp(name,musicSoundPrefix,2))soundEntries[i].type=0x400002;
        else soundEntries[i].type=2;
        const char* suffix=strrchr(name,'_');
        if(!strcmp(suffix,swavSuffix))soundEntries[i].type|=0x20000;
        else if(!strcmp(suffix,wavSuffix))soundEntries[i].type|=0x40000;
    }
    *reinterpret_cast<CSoundBuffers**>(&unknown28[0])=new CSoundBuffers(150,1,32656);
    soundDataPool=new CSoundDataPool(30,1);
    *reinterpret_cast<CStaticSoundsPool**>(&unknown4[4])=new CStaticSoundsPool(30,1);
    wavPool=new CMSWavPool(30,1);
    StreamingSound::InitStaticParameters(*reinterpret_cast<CSoundBuffers**>(&unknown28[0]),wavPool);
    *reinterpret_cast<CStreamingPool**>(&unknown4[0])=new CStreamingPool(30,1);
    *reinterpret_cast<CPcmPool**>(&unknown16[0])=new CPcmPool(30,1);
    *reinterpret_cast<CMSAdpcmPool**>(&unknown16[4])=new CMSAdpcmPool(30,1);
    CSoundDecoderMSWAV::InitStaticParameters(*reinterpret_cast<CPcmPool**>(&unknown16[0]),*reinterpret_cast<CMSAdpcmPool**>(&unknown16[4]));
    *reinterpret_cast<unsigned int*>(&unknown28[4])=0;
}
#endif

#include "StaticSound.h"
extern "C" bool nativeIsMediaPlaying(int);
namespace {
struct SoundSlotRowView { CSound* sound[4]; };
struct SoundSlotRowHolder { SoundSlotRowView* row; };
// CSound::unknown9 is private; read it through a layout view.
struct SoundReadyFlagView { unsigned char unknown0[9]; bool unknown9; };
}
// SoundManager.h does not declare _getReadySound; adding the declaration
// changes Menus::ServiceMissions::GotFocus, so the method is defined through
// its mangled name.
#if defined(__APPLE__)
extern "C" int _ZN12SoundManager14_getReadySoundEi(SoundManager* self, int id)
{
    int attempts = 3;
    // Loop and later code address the tables through different expressions, so retail's repeated reads stay.
    for (;;) {
        ++reinterpret_cast<SoundManager::SoundEntry*>(reinterpret_cast<char*>(self->soundEntries) + id * 12)->channel;
        if (reinterpret_cast<SoundManager::SoundEntry*>(reinterpret_cast<char*>(self->soundEntries) + id * 12)->channel > 3)
            reinterpret_cast<SoundManager::SoundEntry*>(reinterpret_cast<char*>(self->soundEntries) + id * 12)->channel = 0;
        // The same field reached through the pools at +0x8: only the RTL passes see that this read and the
        // one after the loop are equal, so one register (r12) serves all the slot table reads, as in retail.
        char* pools = reinterpret_cast<char*>(&self->unknown4[0]);
        CSound* slot = (*reinterpret_cast<CSound***>(reinterpret_cast<char*>(reinterpret_cast<SoundManager*>(pools - 8)->soundSlots) + id * 4))[reinterpret_cast<SoundManager::SoundEntry*>(reinterpret_cast<char*>(self->soundEntries) + id * 12)->channel];
        if (!slot || reinterpret_cast<SoundReadyFlagView*>(slot)->unknown9)
            break;
        if (!--attempts)
            return -1;
    }
    const int channel = self->soundEntries[id].channel;
    CSound* ready = self->soundSlots[id][channel];
    if (ready) {
        ready->Stop(0);
        if (self->soundEntries[id].type & 2)
            return channel;
        if (self->soundEntries[id].type & 1)
            return channel;
        delete self->soundSlots[id][channel];
        self->soundSlots[id][channel] = 0;
    }
    int type = self->_getSoundType(id);
    CSound* sound;
    if (type & 1)
        sound = (*reinterpret_cast<CStaticSoundsPool**>(&self->unknown4[4]))->GetStaticSound(self->soundEntries[id].data);
    else if (type & 2) {
        CSoundData* data = self->_getSoundData(id);
        if (!data)
            return -1;
        sound = (*reinterpret_cast<CStreamingPool**>(&self->unknown4[0]))->GetStreamingSound(data);
    } else
        sound = 0;
    self->soundSlots[id][channel] = sound;
    return channel;
}
#else
extern "C" int _ZN12SoundManager14_getReadySoundEi(SoundManager* self, int id)
{
    int attempts = 3;
    int channel;
    do {
        ++self->soundEntries[id].channel;
        if (self->soundEntries[id].channel > 3)
            self->soundEntries[id].channel = 0;
        channel = self->soundEntries[id].channel;
        CSound* slot = (reinterpret_cast<SoundSlotRowHolder*>(self->soundSlots) + id)->row->sound[channel];
        if (!slot || reinterpret_cast<SoundReadyFlagView*>(slot)->unknown9)
            goto readySound;
    } while (--attempts);
    return -1;
readySound:
    CSound* ready = self->soundSlots[id][channel];
    if (ready) {
        ready->Stop(0);
        if (self->soundEntries[id].type & 2)
            return channel;
        if (self->soundEntries[id].type & 1)
            return channel;
        delete self->soundSlots[id][channel];
        self->soundSlots[id][channel] = 0;
    }
    int type = self->_getSoundType(id);
    CSound* sound;
    if (type & 1)
        sound = (*reinterpret_cast<CStaticSoundsPool**>(&self->unknown4[4]))->GetStaticSound(self->soundEntries[id].data);
    else if (type & 2) {
        CSoundData* data = self->_getSoundData(id);
        if (!data)
            return -1;
        sound = (*reinterpret_cast<CStreamingPool**>(&self->unknown4[0]))->GetStreamingSound(data);
    } else
        sound = 0;
    self->soundSlots[id][channel] = sound;
    return channel;
}
#endif

namespace {
struct SoundSlotTableView { CSound** row[1]; };
}
#if defined(__APPLE__)
void SoundManager::update(double elapsed)
{
    if (flags & 2) {
        ipadUnknown4 = static_cast<int>(ipadUnknown4 + elapsed);
        if (ipadUnknown4 > 500) {
            ipadUnknown4 = 0;
            canUseIPod();
        }
        unsigned int otherAudioPlaying;
        unsigned int size = 4;
        AudioSessionGetProperty('othr', &size, &otherAudioPlaying);
        if (!otherAudioPlaying)
            flags |= 1024;
        unknown141[0] = true;
        if (lowFpsSound) {
            if ((flags & 256) && lowFpsSound->GetStatus() == 0)
                lowFpsSound->Pause();
            else if (!(flags & 256) && lowFpsSound->GetStatus() == 1)
                lowFpsSound->Resume();
            else if (lowFpsSound->GetStatus() != 4)
                lowFpsSound->Update(static_cast<int>(elapsed));
        }
        bool radioStarted = false;
        for (int i = 0; i < soundCount; ++i) {
            if ((flags & 1) && !(flags & 160) && radioTrack == i && !radioStarted && !(flags & 256) &&
                (soundEntries[i].channel == -1 || !soundSlots[i][soundEntries[i].channel] ||
                 soundSlots[i][soundEntries[i].channel]->GetStatus() == 4 ||
                 soundSlots[i][soundEntries[radioTrack].channel]->GetStatus() == 1) && !(flags & 16)) {
                if (soundEntries[radioTrack].channel == -1 || !soundSlots[i][soundEntries[radioTrack].channel] ||
                    soundSlots[i][soundEntries[radioTrack].channel]->GetStatus() == 4) {
                    radioTrack = _getRadioTrack(radioStation);
                    unknown141[0] = false;
                    unknown316fc(radioTrack, false, 0, true);
                    unknown141[0] = true;
                    radioStarted = true;
                } else if (soundSlots[i][soundEntries[radioTrack].channel]->GetStatus() == 1) {
                    resume(radioTrack);
                }
            } else {
                for(int j=0;j<4;++j) {
                    if(soundSlots[i][j]) {
                        soundSlots[i][j]->Update(static_cast<int>(elapsed));
                        if(soundSlots[i][j]->GetStatus()==4) {
                            int type=_getSoundType(i);
                            if(type&2) {
                                CSoundData* data=soundSlots[i][j]->GetSoundData();
                                soundDataPool->ReleaseSoundData(data);
                                (*reinterpret_cast<CStreamingPool**>(&unknown4[0]))->ReleaseStreamingSound(reinterpret_cast<StreamingSound*>(soundSlots[i][j]));
                                soundSlots[i][j]=0;
                            } else if(type&1) {
                                (*reinterpret_cast<CStaticSoundsPool**>(&unknown4[4]))->ReleaseStaticSound(reinterpret_cast<StaticSound*>(soundSlots[i][j]));
                                soundSlots[i][j]=0;
                            } else {
                                delete soundSlots[i][j];
                                soundSlots[i][j]=0;
                            }
                        }
                    }
                }
            }
        }
        unknown141[0] = false;
    }
}
#else
void SoundManager::update(double elapsed)
{
    if(flags&2u) {
        unknown141[0]=true;
        if(lowFpsSound) {
            if((flags&256u) && lowFpsSound->GetStatus()==0)
                lowFpsSound->Pause();
            else if(!(flags&256u) && lowFpsSound->GetStatus()==1)
                lowFpsSound->Resume();
            else if(lowFpsSound->GetStatus()==4)
                _cleanupLowFpsMusic();
            else
                lowFpsSound->Update(static_cast<int>(elapsed));
        }
        for(int i=0;i<soundCount;++i) {
            if((flags&1u) && !nativeIsMediaPlaying(radioTrack) && !(flags&128u)) {
                radioTrack=_getRadioTrack(radioStation);
                unknown140=true;
                playEx(radioTrack,0,false,1.0f,0,true,1.0f,0);
                unknown140=false;
            } else {
                for(int j=0;j<4;++j) {
                    if(soundSlots[i][j]) {
                        soundSlots[i][j]->Update(static_cast<int>(elapsed));
                        if(soundSlots[i][j]->GetStatus()==4) {
                            int type=_getSoundType(i);
                            if(type&2) {
                                CSoundData* data=soundSlots[i][j]->GetSoundData();
                                soundDataPool->ReleaseSoundData(data);
                                (*reinterpret_cast<CStreamingPool**>(&unknown4[0]))->ReleaseStreamingSound(reinterpret_cast<StreamingSound*>(soundSlots[i][j]));
                                soundSlots[i][j]=0;
                            } else if(type&1) {
                                (*reinterpret_cast<CStaticSoundsPool**>(&unknown4[4]))->ReleaseStaticSound(reinterpret_cast<StaticSound*>(soundSlots[i][j]));
                                soundSlots[i][j]=0;
                            } else {
                                delete soundSlots[i][j];
                                reinterpret_cast<SoundSlotTableView*>(soundSlots)->row[i][j]=0;
                            }
                        }
                    }
                }
            }
        }
        unknown141[0]=false;
    }
}
#endif

#if defined(__APPLE__)
// iPad 0xd4c48: destructor of the object at +0x48 (class unknown).
extern "C" void unknownd4c48(void* object);
extern "C" {
void* alcGetCurrentContext();
void* alcGetContextsDevice(void* context);
void alcDestroyContext(void* context);
unsigned char alcCloseDevice(void* device);
}

// iPad 0x73c28: releases every sound and pool, then the OpenAL context and device.
void SoundManager::unInit()
{
    if (!(flags & 2))
        return;
    stopAllSounds();
    void* context = alcGetCurrentContext();
    alcSuspendContext(context);
    for (int id = 0; id < soundCount; ++id) {
        if (soundEntries[id].data) {
            soundDataPool->ReleaseSoundData(soundEntries[id].data);
            soundEntries[id].data = 0;
        }
        int type = soundEntries[id].type;
        for (int channel = 0; channel < 4; ++channel) {
            CSound* sound = soundSlots[id][channel];
            if (!sound)
                continue;
            if (type & 2) {
                CSoundData* data = sound->GetSoundData();
                soundDataPool->ReleaseSoundData(data);
                (*reinterpret_cast<CStreamingPool**>(&unknown4[0]))->ReleaseStreamingSound(
                    static_cast<StreamingSound*>(soundSlots[id][channel]));
                soundSlots[id][channel] = 0;
            } else if (type & 1) {
                (*reinterpret_cast<CStaticSoundsPool**>(&unknown4[4]))->ReleaseStaticSound(
                    static_cast<StaticSound*>(sound));
                soundSlots[id][channel] = 0;
            } else {
                delete sound;
                soundSlots[id][channel] = 0;
            }
        }
    }
    delete *reinterpret_cast<CPcmPool**>(&unknown16[0]);
    delete *reinterpret_cast<CMSAdpcmPool**>(&unknown16[4]);
    delete wavPool;
    delete *reinterpret_cast<CSoundBuffers**>(&unknown28[0]);
    delete *reinterpret_cast<CStreamingPool**>(&unknown4[0]);
    delete *reinterpret_cast<CStaticSoundsPool**>(&unknown4[4]);
    delete soundDataPool;
    delete *reinterpret_cast<ALSourcesPool**>(&unknown28[4]);
    void* device = alcGetContextsDevice(context);
    alcMakeContextCurrent(0);
    alcDestroyContext(context);
    alcCloseDevice(device);
    void* object = ipadUnknown72; // delete of the unknown class: destructor, then operator delete
    if (object) {
        unknownd4c48(object);
        operator delete(object);
    }
    flags &= ~2u;
}
#endif
