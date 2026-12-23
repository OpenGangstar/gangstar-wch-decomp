#ifndef WCH_AUDIO_CSOUND_DATA_H
#define WCH_AUDIO_CSOUND_DATA_H

class CSoundData {
public:
#if defined(__APPLE__)
    // iPad: inline (retail has no out-of-line copy; the pools build it in place).
    CSoundData() : samples(0), bufferCount(0) {}
    static void BufferData(unsigned int buffer, int format, const void* data, int size, int freq);
#else
    CSoundData();
#endif
    CSoundData(int format, int sampleRate, int channels, int size,
               char* samples, int, bool);
    virtual ~CSoundData();
    void Init(int, int, int, int, char*, int);
    void UnInit();

    int format;
    int sampleRate;
    int channels;
    int size;
    char* samples;
#if defined(__APPLE__)
    // iPad (44 bytes): the OpenAL buffers of the sound (1 static, 4 streamed).
    unsigned int buffers[4];
    int bufferCount;
#else
    int references;
#endif
};

class CSoundDataPool {
public:
    CSoundDataPool(int capacity, int initialCount);
    ~CSoundDataPool();
    CSoundData* GetSoundData(int format, int rate, int channels, int size,
                             char* samples, int flags);
    void ReleaseSoundData(CSoundData* data);

private:
    CSoundData** slots;
    int capacity;
    int initialCount;
    int firstFree;
    int lastUsed;
    int* state;
};

#endif
