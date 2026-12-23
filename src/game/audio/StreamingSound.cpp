/*
 * StreamingSound
 *
 * Original file: StreamingSound.cpp
 * Area:          audio
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of StreamingSound.cpp here, in the order they appear in the library.
 */

#include "../core/Sections.h"
#include "CSound.h"
#include "CSoundData.h"
#include "CSoundDecoderADPCM.h"
#include "CSoundDecoderMSWAV.h"
#include "SoundBuffersPool.h"
#include "../core/NativeStdio.h"
#include "../persistence/FileManager.h"

extern "C" const char* _ZN11FileManager10GetDvdNameEPKc(const char* name) __attribute__((weak));

#include "StreamingSound.h"
#if defined(__APPLE__)
// The iPad keeps these in __data: explicitly zero-initialized.
CSoundBuffers* StreamingSound::s_pBuffersPool = 0;
CMSWavPool* StreamingSound::s_pMsWavPool = 0;
#else
CSoundBuffers* StreamingSound::s_pBuffersPool;
CMSWavPool* StreamingSound::s_pMsWavPool;
#endif

void StreamingSound::InitStaticParameters(CSoundBuffers* buffers, CMSWavPool* wavPool)
{
    s_pBuffersPool = buffers;
    s_pMsWavPool = wavPool;
}

#if defined(__APPLE__)
#include "ISoundDecoder.h"

// iPad: the source is emptied, then four buffers are decoded and queued.
void StreamingSound::SaturateBuffersAndFlush()
{
    int i;
    alSourcei(unknown20, AL_BUFFER, 0);
    WCH_AL_CHECK();
    decodedChunks = 0;
    decodedSamples = 0;
    for (i = 0; i != 4; ++i) { // retail tests i != 4
        bool decoded = UpdateDecoding();
        while (!decoded)
            decoded = UpdateDecoding();
        Flush(i);
    }
}

void StreamingSound::Update(int elapsed)
{
    int state;
    alGetSourcei(unknown20, AL_SOURCE_STATE, &state);
    int current = status;
    if (current == 0) {
        if (state == AL_PLAYING) {
            flags &= ~2u;
            _performFade(elapsed);
        }
        if (flags & 4) {
            _SaturateAndFlushLite();
            streamState = 1;
            flags &= ~4u;
            flags |= 2;
        } else if (flags & 2) {
            if (--streamState > 0)
                return;
            alSourcePlay(unknown20);
            flags &= ~2u;
            return;
        } else if (state == AL_PAUSED) {
            flags |= 2;
            streamState = 2;
            return;
        } else if (state == AL_STOPPED) {
            bool more = decoder->HasMoreData();
            if (!(flags & 1) && !more) {
                Stop(current);
            } else if (more) {
                alSourcei(unknown20, AL_BUFFER, 0);
                WCH_AL_CHECK();
                flags |= 4;
                return;
            }
        }
    } else if (current == 2 || current == 3) {
        if (state != AL_STOPPED)
            return;
        alSourcei(unknown20, AL_BUFFER, 0);
        WCH_AL_CHECK();
        if (--unknown28 <= 0) {
            status = 4;
            if (unknown44)
                unknown44();
            if (current == 3)
                Play(flags & 1, volume, 0);
        }
    } else {
        return;
    }
    if (status != 0)
        return;
    bool decoded = UpdateDecoding();
    if (GetProcessedBuffer() > 0) {
        while (!decoded)
            decoded = UpdateDecoding();
        Flush(-1);
    }
}
#else
void StreamingSound::SaturateBuffersAndFlush() {}
void StreamingSound::Update(int) {}
#endif

void StreamingSound::Play(bool loop, float volume, int fade)
{
    if (status == 2) {
        status = 3;
    } else {
        decoder->GoTo(0);
        SaturateBuffersAndFlush();
        CSound::Play(false, volume, fade);
        if (loop)
            flags |= 1;
        else
            flags &= ~1u;
    }
}

StreamingSound::StreamingSound(int size)
    : decoder(0), bufferSize(size), flags(0), streamState(0), localBufferCount(0)
{
    if (!s_pBuffersPool)
        for (int i = 0; i < 5; ++i)
            buffers[i] = new char[bufferSize];
}

#include "StreamingSoundPool.h"

CStreamingPool::~CStreamingPool()
{
    for (int i = 0; i < capacity; ++i)
        delete slots[i];
    delete[] slots;
    slots = 0;
    delete[] state;
}

CStreamingPool::CStreamingPool(int maxCount, int preallocate)
    : capacity(maxCount), initialCount(preallocate)
{
    slots = new StreamingSound*[maxCount];
    state = new int[maxCount];
    int i = 0;
    for (; i < preallocate; ++i) {
        state[i] = 0;
        slots[i] = new StreamingSound(32656);
    }
    for (int i = preallocate; i < maxCount; ++i) {
        state[i] = -1;
        slots[i] = 0;
    }
    firstFree = 0;
    lastUsed = -1;
}

void CStreamingPool::ReleaseStreamingSound(StreamingSound* data)
{
    if (!data)
        return;
    data->UnInit();
    int index = -1;
#if defined(__APPLE__)
    for (int i = 0; i <= lastUsed && index <= -1; ++i)
#else
    for (int i = 0; i <= lastUsed && index < 0; ++i)
#endif
        if (slots[i] == data)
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

StreamingSound* CStreamingPool::GetStreamingSound(CSoundData* soundData)
{
    if (firstFree >= capacity)
        return 0;
    if (state[firstFree] == -1)
        slots[firstFree] = new StreamingSound(32656);
    StreamingSound* data = slots[firstFree];
    state[firstFree] = 1;
    if (firstFree > lastUsed)
        lastUsed = firstFree;
    int i = firstFree + 1;
    while (i < capacity && state[i] == 1)
        ++i;
    firstFree = i;
    data->Init(soundData);
    return data;
}

void StreamingSound::UnInit()
{
    if (s_pBuffersPool)
        for (int i = 0; i < 5; ++i)
            s_pBuffersPool->ReleaseSoundBuffer(buffers[i]);

    if (data->format & 0x20000)
        delete decoder;
    else if (data->format & 0x40000)
        s_pMsWavPool->ReleaseMSWAVDecoder(static_cast<CSoundDecoderMSWAV*>(decoder));

    CSound::UnInit();
    flags = 0;
}

StreamingSound::~StreamingSound()
{
    if (!s_pBuffersPool)
        for (int i = 0; i < 5; ++i)
            delete[] buffers[i];

    if (data) {
        if (data->format & 0x20000)
            delete decoder;
        if (localBufferCount)
            for (int i = 0; i < 5; ++i)
                delete[] buffers[i];
    }
}

void StreamingSound::Flush(int buffer)
{
    QueueStreamBuffer(buffers[bufferIndex], buffer, decodedSamples * data->size * 2);
    decodedChunks = 0;
    decodedSamples = 0;
    bufferIndex = (bufferIndex + 1) % 5;
}

bool StreamingSound::UpdateDecoding()
{
    if (decodedChunks < decodesPerBuffer) {
        int samples = decodedSamples;
        int offset = data->size * samples * 2;
        int count = decoder->Decode(reinterpret_cast<short*>(buffers[bufferIndex] + offset),
                                    samplesPerDecode, flags & 1);
        decodedSamples = samples + count;
        ++decodedChunks;
    }
    return decodedChunks >= decodesPerBuffer;
}

void StreamingSound::_SaturateAndFlushLite()
{
    char silence[32656];
    memset(silence, 0, sizeof(silence));
    for (int i = 0; i < 3; ++i)
        QueueStreamBuffer(silence, i, sizeof(silence));
    decodedChunks = 0;
    decodedSamples = 0;
    while (!UpdateDecoding()) {}
    Flush(3);
}

StreamingSound::StreamingSound(CSoundData* soundData, int decodeRate)
    : CSound(soundData), decoder(0), bufferSize(0), bufferIndex(0), flags(0),
      streamState(0), localBufferCount(decodeRate)
{
#if defined(__APPLE__)
    const char* fileName = FileManager::s_mgr->_GetName(data->sampleRate);
    const char* name = FileManager::s_mgr->_GetDvdName(FileManager::s_mgr->_GetId(fileName));
#else
    const char* name = _ZN11FileManager10GetDvdNameEPKc(FileManager::s_mgr->_GetName(data->sampleRate));
#endif
    if (soundData->format & 0x20000)
        decoder = new CSoundDecoderADPCM(name);
    else if (soundData->format & 0x40000)
        decoder = new CSoundDecoderMSWAV(name);

    samplesPerDecode = data->channels / (localBufferCount ? localBufferCount : 22);
    samplesPerDecode = decoder->GetNumSamplesPerDecode(samplesPerDecode);
    decodesPerBuffer = 4;
    bufferSize = samplesPerDecode * data->size * 8;
    for (int i = 0; i < 5; ++i)
        buffers[i] = new char[bufferSize];
    status = 4;
}

void StreamingSound::Init(CSoundData* soundData)
{
    CSound::Init(soundData);
    bufferIndex = 0;
    decoder = 0;
    flags = 0;
    streamState = 0;
#if defined(__APPLE__)
    const char* fileName = FileManager::s_mgr->_GetName(data->sampleRate);
    const char* name = FileManager::s_mgr->_GetDvdName(FileManager::s_mgr->_GetId(fileName));
#else
    const char* name = _ZN11FileManager10GetDvdNameEPKc(FileManager::s_mgr->_GetName(data->sampleRate));
#endif
    if (soundData->format & 0x20000)
        decoder = new CSoundDecoderADPCM(name);
    else if (soundData->format & 0x40000)
        decoder = s_pMsWavPool->GetMSWAVDecoder(name);

    samplesPerDecode = data->channels / 22;
    samplesPerDecode = decoder->GetNumSamplesPerDecode(samplesPerDecode);
    decodesPerBuffer = 4;
    if (s_pBuffersPool)
        for (int i = 0; i < 5; ++i)
            buffers[i] = s_pBuffersPool->GetSoundBuffer();
    status = 4;
}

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
static void _GLOBAL__I__ZN14StreamingSound14s_pBuffersPoolE() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN14StreamingSound14s_pBuffersPoolE;
static void _GLOBAL__I__ZN14StreamingSound14s_pBuffersPoolE()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}
