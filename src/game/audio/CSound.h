#ifndef WCH_AUDIO_CSOUND_H
#define WCH_AUDIO_CSOUND_H

namespace irr { namespace core { template<class T> class vector3d; } }

class CSoundData;

#if defined(__APPLE__)
// iPad CSound plays through OpenAL (Android's CSound is a set of stubs).
extern "C" {
int alGetError();
void alGenSources(int count, unsigned int* sources);
void alDeleteSources(int count, const unsigned int* sources);
void alSourcef(unsigned int source, int param, float value);
void alSource3f(unsigned int source, int param, float x, float y, float z);
void alSourcei(unsigned int source, int param, int value);
void alGetSourcei(unsigned int source, int param, int* value);
void alSourcePlay(unsigned int source);
void alSourceStop(unsigned int source);
void alSourcePause(unsigned int source);
void alSourceQueueBuffers(unsigned int source, int count, const unsigned int* buffers);
void alSourceUnqueueBuffers(unsigned int source, int count, unsigned int* buffers);
void alGenBuffers(int count, unsigned int* buffers);
void alDeleteBuffers(int count, const unsigned int* buffers);
void alBufferData(unsigned int buffer, int format, const void* data, int size, int freq);
int printf(const char*, ...);
}
#define AL_SOURCE_RELATIVE 0x202
#define AL_PITCH 0x1003
#define AL_POSITION 0x1004
#define AL_LOOPING 0x1007
#define AL_BUFFER 0x1009
#define AL_GAIN 0x100a
#define AL_SOURCE_STATE 0x1010
#define AL_PLAYING 0x1012
#define AL_PAUSED 0x1013
#define AL_STOPPED 0x1014
#define AL_BUFFERS_QUEUED 0x1015
#define AL_BUFFERS_PROCESSED 0x1016
#define AL_REFERENCE_DISTANCE 0x1020
#define AL_ROLLOFF_FACTOR 0x1021
#define AL_MAX_DISTANCE 0x1023
#define AL_FORMAT_MONO16 0x1101
#define AL_FORMAT_STEREO16 0x1103

// Reports each new OpenAL error once. The last error is this inline function's
// own static: a weak hidden symbol, which every audio unit addresses directly
// and the linker merges into one word (retail __data 0x4eebe4).
__attribute__((always_inline)) inline void checkAlError()
{
    static int lastError = 0;
    int error = alGetError();
    if (error != 0 && error != lastError)
        printf("ERROR: OpenAL %X\n", error);
    lastError = error;
}
#define WCH_AL_CHECK() checkAlError()

// A pool of OpenAL sources, laid out like the game's other pools.
class ALSourcesPool {
public:
    ALSourcesPool(int maxCount, int preallocate);
    ~ALSourcesPool();
    unsigned int GetALSource();
    void ReleaseALSource(unsigned int source);

private:
    unsigned int* sources;
    int capacity;
    int initialCount;
    int firstFree;
    int lastUsed;
    int* state;
};
#else
class ALSourcesPool {
public:
    ALSourcesPool(int, int);
    ~ALSourcesPool();
};
#endif

class CSound {
public:
    CSound();
    CSound(CSoundData* data);
    virtual ~CSound();
    virtual void Play(bool loop, float volume, int fade);
    virtual void Stop(int fade);
    virtual void Pause();
    virtual void Resume();
    virtual void SetPosition(const irr::core::vector3d<float>& position);
    virtual void Update(int elapsed);
    virtual void SetVolume(float volume);
    virtual void SetPitch(float pitch);

    void Init(CSoundData* data);
    void InitALSource();
    static void InitStaticParameters(ALSourcesPool* pool);
    void UnInit();
    int GetStatus() const;
    void _performFade(int elapsed);
    void QueueStreamBuffer(char* data, int buffer, int length);
    int GetProcessedBuffer();
    CSoundData* GetSoundData();
    float GetAbsoluteVolume() const;

    static ALSourcesPool* s_pALSourcesPool;

private:
    friend class StreamingSound;
#if defined(__APPLE__)
    friend class StaticSound;
#endif

    CSoundData* data;
    bool unknown8;
    bool unknown9;
    float volume;
    int status;
    int unknown20;
    int unknown24;
    int unknown28;
    int fadeActive;
    int fadeRemaining;
    int fadeDuration;
#if defined(__APPLE__)
    void (*unknown44)();
#else
    int unknown44;
#endif
};

#endif
