/*
 * CSoundData
 *
 * Original file: CSoundData.cpp
 * Area:          audio
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of CSoundData.cpp here, in the order they appear in the library.
 */

// Recovered translation-unit SDK string startup callbacks.
#include "../core/Sections.h"
#include "CSoundData.h"

#if defined(__APPLE__)
#include "CSound.h"

// iPad: the pool, the OpenAL buffer handling and the pool's users, in retail order.
CSoundDataPool::~CSoundDataPool()
{
    for (int i = 0; i < capacity; ++i)
        delete slots[i];
    delete[] slots;
    slots = 0;
    delete[] state;
}

CSoundDataPool::CSoundDataPool(int maxCount, int preallocate)
    : capacity(maxCount), initialCount(preallocate)
{
    slots = new CSoundData*[maxCount];
    state = new int[maxCount];
    int i = 0;
    for (; i < preallocate; ++i) {
        state[i] = 0;
        slots[i] = new CSoundData;
    }
    for (int i = preallocate; i < maxCount; ++i) {
        state[i] = -1;
        slots[i] = 0;
    }
    firstFree = 0;
    lastUsed = -1;
}

void CSoundData::BufferData(unsigned int buffer, int format, const void* data, int size, int freq)
{
    alBufferData(buffer, format, data, size, freq);
    WCH_AL_CHECK();
}

CSoundData::~CSoundData()
{
    alDeleteBuffers(bufferCount, buffers);
    WCH_AL_CHECK();
    delete[] samples;
}

void CSoundData::UnInit()
{
    alDeleteBuffers(bufferCount, buffers);
    WCH_AL_CHECK();
    delete[] samples;
    samples = 0;
}

void CSoundDataPool::ReleaseSoundData(CSoundData* data)
{
    if (!data)
        return;
    data->UnInit();
    int index = -1;
    for (int i = 0; i <= lastUsed && index <= -1; ++i)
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

// iPad fields: format bit 1 static, bit 2 streamed; channels holds the
// OpenAL frequency and size the channel count (Android names kept).
void CSoundData::Init(int soundFormat, int rate, int frequency, int channelCount,
                      char* sampleData, int length)
{
    format = soundFormat;
    sampleRate = rate;
    channels = frequency;
    size = channelCount;
    samples = sampleData;
    bufferCount = 0;
    if (soundFormat & 1) {
        bufferCount = 1;
        alGenBuffers(1, buffers);
        WCH_AL_CHECK();
        BufferData(buffers[0], size == 1 ? AL_FORMAT_MONO16 : AL_FORMAT_STEREO16,
                   samples, length, channels);
    } else if (soundFormat & 2) {
        bufferCount = 4;
        alGenBuffers(4, buffers);
        WCH_AL_CHECK();
    }
}

CSoundData* CSoundDataPool::GetSoundData(int format, int rate, int channels,
                                       int size, char* samples, int flags)
{
    if (firstFree >= capacity)
        return 0;
    if (state[firstFree] == -1)
        slots[firstFree] = new CSoundData;
    CSoundData* data = slots[firstFree];
    state[firstFree] = 1;
    if (firstFree > lastUsed)
        lastUsed = firstFree;
    int i = firstFree + 1;
    while (i < capacity && state[i] == 1)
        ++i;
    firstFree = i;
    data->Init(format, rate, channels, size, samples, flags);
    return data;
}
#else
CSoundData::CSoundData() : samples(0), references(0) {}

CSoundData::CSoundData(int sampleFormat, int rate, int channelCount, int sampleSize,
                       char* sampleData, int, bool)
    : format(sampleFormat), sampleRate(rate), channels(channelCount),
      size(sampleSize), samples(sampleData), references(0)
{
}

void CSoundData::Init(int, int, int, int, char*, int) {}
void CSoundData::UnInit() {}
CSoundData::~CSoundData() {}

CSoundDataPool::CSoundDataPool(int maxCount, int preallocate)
    : capacity(maxCount), initialCount(preallocate)
{
    slots = new CSoundData*[maxCount];
    state = new int[maxCount];
    int i = 0;
    for (; i < preallocate; ++i) {
        state[i] = 0;
        slots[i] = new CSoundData;
    }
    for (int i = preallocate; i < maxCount; ++i) {
        state[i] = -1;
        slots[i] = 0;
    }
    firstFree = 0;
    lastUsed = -1;
}

CSoundDataPool::~CSoundDataPool()
{
    for (int i = 0; i < capacity; ++i)
        delete slots[i];
    delete[] slots;
    slots = 0;
    delete[] state;
}

CSoundData* CSoundDataPool::GetSoundData(int format, int rate, int channels,
                                       int size, char* samples, int flags)
{
    if (firstFree >= capacity)
        return 0;
    if (state[firstFree] == -1)
        slots[firstFree] = new CSoundData;
    CSoundData* data = slots[firstFree];
    state[firstFree] = 1;
    if (firstFree > lastUsed)
        lastUsed = firstFree;
    int i = firstFree + 1;
    while (i < capacity && state[i] == 1)
        ++i;
    firstFree = i;
    data->Init(format, rate, channels, size, samples, flags);
    return data;
}

void CSoundDataPool::ReleaseSoundData(CSoundData* data)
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

#endif

#include "../core/LocalStringStartupStorage.h"
#include "../core/LocalStartupText.h"

void operator delete(void*) throw();
extern "C" {
static void __tcf_0() __attribute__((used));
}

extern void* __dso_handle;
extern "C" {
int __aeabi_atexit(void*, void (*)(void*), void*);
void* _ZN3irr4core6stringIcNS0_12irrAllocatorIcEEEaSIcEERS4_PKT_(void*, const char*) __attribute__((weak));
}

extern "C" {
static void __tcf_0()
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
        __aeabi_atexit(0, reinterpret_cast<void (*)(void*)>(__tcf_0), &__dso_handle);
    }
}

extern "C" {
static void _GLOBAL__I__ZN10CSoundDataC2Ev() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN10CSoundDataC2Ev;
static void _GLOBAL__I__ZN10CSoundDataC2Ev()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}
