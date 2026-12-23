/*
 * CSound
 *
 * Original file: CSound.cpp
 * Area:          audio
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of CSound.cpp here, in the order they appear in the library.
 */

#include "../core/Sections.h"
#include "CSound.h"
#include "SoundManager.h"

#if defined(__APPLE__)
#include "CSoundData.h"
#include "../core/Vector3.h"

ALSourcesPool* CSound::s_pALSourcesPool = 0;

CSound::CSound()
{
    unknown20 = 0;
    data = 0;
}

void CSound::InitStaticParameters(ALSourcesPool* pool) { s_pALSourcesPool = pool; }
int CSound::GetStatus() const { return status; }
CSoundData* CSound::GetSoundData() { return data; }

void ALSourcesPool::ReleaseALSource(unsigned int source)
{
    if (!source)
        return;
    int index = -1;
    for (int i = 0; i <= lastUsed && index <= -1; ++i)
        if (sources[i] == source)
            index = i;
    if (index < 0)
        return;
    if (firstFree > index)
        firstFree = index;
    if (index == lastUsed) {
        --lastUsed;
        while (lastUsed >= 0 && state[lastUsed] != 1)
            --lastUsed;
    }
    state[index] = 0;
}

unsigned int ALSourcesPool::GetALSource()
{
    if (firstFree >= capacity)
        return 0;
    if (state[firstFree] == -1)
        alGenSources(1, &sources[firstFree]);
    unsigned int source = sources[firstFree];
    state[firstFree] = 1;
    if (firstFree > lastUsed)
        lastUsed = firstFree;
    int i = firstFree + 1;
    while (i < capacity && state[i] == 1)
        ++i;
    firstFree = i;
    return source;
}

ALSourcesPool::ALSourcesPool(int maxCount, int preallocate)
    : capacity(maxCount), initialCount(preallocate)
{
    sources = new unsigned int[maxCount];
    state = new int[maxCount];
    alGenSources(preallocate, sources);
    int i = 0;
    for (; i < preallocate; ++i)
        state[i] = 0;
    for (int i = preallocate; i < maxCount; ++i) {
        state[i] = -1;
        sources[i] = 0;
    }
    firstFree = 0;
    lastUsed = -1;
}
#else
ALSourcesPool* CSound::s_pALSourcesPool;

CSound::CSound() {}

CSound::CSound(CSoundData* soundData)
    : data(soundData), unknown8(false), unknown9(true), status(4),
      unknown20(0), unknown24(0), unknown28(0), fadeActive(0),
      fadeRemaining(0), fadeDuration(0), unknown44(0)
{
}

void CSound::Init(CSoundData*) {}
void CSound::InitALSource() {}
void CSound::InitStaticParameters(ALSourcesPool* pool) { s_pALSourcesPool = pool; }
void CSound::UnInit() {}
int CSound::GetStatus() const { return status; }
void CSound::Play(bool, float, int) {}
void CSound::Stop(int) {}
void CSound::Pause() {}
void CSound::Resume() {}
void CSound::SetPosition(const irr::core::vector3d<float>&) {}
void CSound::Update(int) {}
void CSound::_performFade(int) {}
void CSound::QueueStreamBuffer(char*, int, int) {}
int CSound::GetProcessedBuffer() { return 0; }
void CSound::SetVolume(float) {}
void CSound::SetPitch(float) {}
CSoundData* CSound::GetSoundData() { return data; }

ALSourcesPool::ALSourcesPool(int, int) {}
ALSourcesPool::~ALSourcesPool() {}

CSound::~CSound() {}
#endif

float CSound::GetAbsoluteVolume() const
{
    float gain = volume * SoundManager::getInstance()->sfxVolume;
    if (fadeActive)
        gain = (float)fadeRemaining * gain / (float)fadeDuration;
    return gain;
}

#if defined(__APPLE__)
void CSound::SetPosition(const irr::core::vector3d<float>& position)
{
    irr::core::vector3d<float> p = SoundManager::convertVisual3DToSound3D(position);
    alSourcei(unknown20, AL_SOURCE_RELATIVE, 0);
    alSource3f(unknown20, AL_POSITION, p.X, p.Y, p.Z);
}

void CSound::SetPitch(float pitch)
{
    alSourcef(unknown20, AL_PITCH, pitch);
    WCH_AL_CHECK();
}

void CSound::SetVolume(float gain)
{
    volume = gain * SoundManager::getInstance()->sfxVolume;
    alSourcef(unknown20, AL_GAIN, volume);
    WCH_AL_CHECK();
}

int CSound::GetProcessedBuffer()
{
    int processed;
    alGetSourcei(unknown20, AL_BUFFERS_PROCESSED, &processed);
    WCH_AL_CHECK();
    return processed;
}

ALSourcesPool::~ALSourcesPool()
{
    for (int i = 0; i < capacity; ++i) {
        if (state[i] != -1) {
            alSourceStop(sources[i]);
            WCH_AL_CHECK();
            alSourcei(sources[i], AL_BUFFER, 0);
            WCH_AL_CHECK();
            alDeleteSources(1, &sources[i]);
            WCH_AL_CHECK();
        }
    }
    delete[] sources;
    sources = 0;
    delete[] state;
    state = 0;
}

CSound::~CSound()
{
    alSourceStop(unknown20);
    WCH_AL_CHECK();
    alSourcei(unknown20, AL_BUFFER, 0);
    WCH_AL_CHECK();
    s_pALSourcesPool->ReleaseALSource(unknown20);
}

void CSound::QueueStreamBuffer(char* samples, int index, int length)
{
    int state; // declared first: retail's frame puts it above the buffer
    unsigned int buffer = 0;
    if (index == -1) {
        alSourceUnqueueBuffers(unknown20, 1, &buffer);
        WCH_AL_CHECK();
        ++unknown24;
    } else {
        buffer = data->buffers[index];
    }
    CSoundData::BufferData(buffer, data->size == 1 ? AL_FORMAT_MONO16 : AL_FORMAT_STEREO16,
                           samples, length, data->channels);
    alSourceQueueBuffers(unknown20, 1, &buffer);
    WCH_AL_CHECK();
    alGetSourcei(unknown20, AL_SOURCE_STATE, &state);
    WCH_AL_CHECK();
    if (state != AL_PLAYING && index == -1) {
        int queued;
        alGetSourcei(unknown20, AL_BUFFERS_QUEUED, &queued);
        WCH_AL_CHECK();
        if (queued) {
            alSourcePlay(unknown20);
            WCH_AL_CHECK();
        }
    }
}

void CSound::_performFade(int elapsed)
{
    if (!fadeActive)
        return;
    fadeRemaining += fadeActive * elapsed;
    if (fadeActive > 0) {
        if (fadeRemaining >= fadeDuration)
            fadeActive = 0;
    } else if (fadeRemaining <= 0) {
        fadeActive = 0;
        Stop(0);
    }
    if (status != 0)
        return;
    alSourcef(unknown20, AL_GAIN, GetAbsoluteVolume());
    WCH_AL_CHECK();
}

void CSound::Update(int elapsed)
{
    int state;
    alGetSourcei(unknown20, AL_SOURCE_STATE, &state);
    int current = status;
    if (current == 0) {
        if (state == AL_PLAYING)
            _performFade(elapsed);
        else if (state == AL_STOPPED)
            Stop(current);
    } else if (current == 2 || current == 3) {
        if (state != AL_STOPPED)
            return;
        alSourcei(unknown20, AL_BUFFER, 0);
        WCH_AL_CHECK();
        if (--unknown28 > 0)
            return;
        status = 4;
        if (unknown44)
            unknown44();
        if (current == 3)
            Play(unknown8, volume, 0);
    }
}

void CSound::Resume()
{
    alSourcePlay(unknown20);
    WCH_AL_CHECK();
    status = 0;
}

void CSound::Pause()
{
    alSourcePause(unknown20);
    WCH_AL_CHECK();
    status = 1;
}

void CSound::Stop(int fade)
{
    unknown28 = 3;
    if (fade > 0) {
        fadeRemaining = fade;
        fadeDuration = fade;
        fadeActive = -1;
        return;
    }
    alSourceStop(unknown20);
    WCH_AL_CHECK();
    status = 2;
}

void CSound::Play(bool loop, float gain, int fade)
{
    if (status == 2) {
        status = 3;
        return;
    }
    unknown8 = loop;
    alSourcei(unknown20, AL_LOOPING, loop);
    WCH_AL_CHECK();
    if (fade > 0) {
        fadeActive = 1;
        fadeRemaining = 1;
        fadeDuration = fade;
    }
    volume = gain;
    alSourcef(unknown20, AL_GAIN, GetAbsoluteVolume());
    WCH_AL_CHECK();
    alSourcePlay(unknown20);
    WCH_AL_CHECK();
    status = 0;
}

void CSound::UnInit()
{
    alSourceStop(unknown20);
    WCH_AL_CHECK();
    alSourcei(unknown20, AL_BUFFER, 0);
    WCH_AL_CHECK();
    s_pALSourcesPool->ReleaseALSource(unknown20);
}

void CSound::Init(CSoundData* soundData)
{
    data = soundData;
    status = 4;
    unknown8 = false;
    unknown20 = 0;
    unknown24 = 0;
    fadeActive = 0;
    fadeRemaining = 0;
    fadeDuration = 0;
    unknown44 = 0;
    unknown28 = 0;
    unknown20 = s_pALSourcesPool->GetALSource();
    alSourceStop(unknown20);
    WCH_AL_CHECK();
    alSourcei(unknown20, AL_BUFFER, 0);
    WCH_AL_CHECK();
    alSourcef(unknown20, AL_REFERENCE_DISTANCE, 10.0f);
    alSourcef(unknown20, AL_MAX_DISTANCE, 80.0f);
    // Retail's constant is 0x3dcccccc, one ulp below 0.1f.
    alSourcef(unknown20, AL_ROLLOFF_FACTOR, 0.099999994f);
    alSourcei(unknown20, AL_SOURCE_RELATIVE, 1);
    alSource3f(unknown20, AL_POSITION, 0.0f, 0.0f, 0.0f);
}
#endif

// Recovered translation-unit SDK startup callbacks.
#include "../core/LocalSdkStartupStorage.h"
#include "../core/LocalStartupText.h"

void operator delete(void*) throw();
extern "C" {
static void __tcf_2() __attribute__((used));
}

extern void* __dso_handle;
extern "C" {
int __aeabi_atexit(void*, void (*)(void*), void*);
void* _ZN3irr4core6stringIcNS0_12irrAllocatorIcEEEaSIcEERS4_PKT_(void*, const char*) __attribute__((weak));
}

extern "C" {
static void __tcf_2()
{
    irr::scene::quake3::LocalStringStorage& value = irr::scene::quake3::irrEmptyStringc;
    if (!value.reference && value.array && value.array != WCH_LOCAL_INLINE_BUFFER(value))
        ::operator delete(value.array);
}
}

static void __static_initialization_and_destruction_0(int initialize, int priority) __attribute__((used));
static void __static_initialization_and_destruction_0(int initialize, int priority)
{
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
}

extern "C" {
static void _GLOBAL__I__ZN6CSound16s_pALSourcesPoolE() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN6CSound16s_pALSourcesPoolE;
static void _GLOBAL__I__ZN6CSound16s_pALSourcesPoolE()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}
