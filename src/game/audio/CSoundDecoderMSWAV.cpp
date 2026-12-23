/*
 * CSoundDecoderMSWAV
 *
 * Original file: CSoundDecoderMSWAV.cpp
 * Area:          audio
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of CSoundDecoderMSWAV.cpp here, in the order they appear in the library.
 */

#if defined(__APPLE__)
// Darwin calls a weak function through a non-lazy pointer, and emits a weak
// definition as a coalesced symbol called the same way. The iPad calls these
// functions directly, so its build has none of the Android build's weak
// attributes: the empty macro leaves __attribute__(()) (no attribute).
#define weak
#endif
#include "../core/Sections.h"
#include "CSoundDecoderMSWAV.h"
#include "CSoundDecoderMSADPCM.h"
#include "CSoundDecoderPCM.h"
#include "../core/NativeStdio.h"

static const char wavReadMode[] WCH_SECTION(".rodata.wav_read_mode") = "rb";
static const char unknownWavFormat[] WCH_SECTION(".rodata.wav_unknown_format") =
    "CSoundDecoderMSWAV::CSoundDecoderMSWAV: asked to decompess unknown format: %i\n";

int CSoundDecoderMSWAV::GetSamplingRate() const { return decoder->GetSamplingRate(); }
int CSoundDecoderMSWAV::GetChannel() const { return decoder->GetChannel(); }
int CSoundDecoderMSWAV::GetPCMSize() const { return decoder->GetPCMSize(); }
int CSoundDecoderMSWAV::GetNbEffectiveSamples() const { return decoder->GetNbEffectiveSamples(); }
int CSoundDecoderMSWAV::GetTotalSamples() const { return decoder->GetTotalSamples(); }
bool CSoundDecoderMSWAV::HasMoreData() const { return decoder->HasMoreData(); }

CSoundDecoderMSWAV::CSoundDecoderMSWAV()
    : file(0), riff(), format()
{
}

#if defined(__APPLE__)
CMSAdpcmPool* CSoundDecoderMSWAV::s_msAdpcmPool = 0;
CPcmPool* CSoundDecoderMSWAV::s_msPcmPool = 0;
#else
CPcmPool* CSoundDecoderMSWAV::s_msPcmPool;
CMSAdpcmPool* CSoundDecoderMSWAV::s_msAdpcmPool;
#endif

void CSoundDecoderMSWAV::InitStaticParameters(CPcmPool* pcmPool, CMSAdpcmPool* adpcmPool)
{
    s_msPcmPool = pcmPool;
    s_msAdpcmPool = adpcmPool;
}

int CSoundDecoderMSWAV::Decode(short* output, int count, bool loop)
{
    return decoder->Decode(output, count, loop);
}

void CSoundDecoderMSWAV::GoTo(int position) { decoder->GoTo(position); }
int CSoundDecoderMSWAV::GetNumSamplesPerDecode(int count) { return decoder->GetNumSamplesPerDecode(count); }

CMSWavPool::~CMSWavPool()
{
    for (int i = 0; i < capacity; ++i)
        delete slots[i];
    delete[] slots;
    slots = 0;
    delete[] state;
}

CMSWavPool::CMSWavPool(int maxCount, int preallocate)
    : capacity(maxCount), initialCount(preallocate)
{
    slots = new CSoundDecoderMSWAV*[maxCount];
    state = new int[maxCount];
    int i = 0;
    for (; i < preallocate; ++i) {
        state[i] = 0;
        slots[i] = new CSoundDecoderMSWAV;
    }
    for (int i = preallocate; i < maxCount; ++i) {
        state[i] = -1;
        slots[i] = 0;
    }
    firstFree = 0;
    lastUsed = -1;
}

void CSoundDecoderMSWAV::UnInit()
{
    if (format.tag == 17)
        s_msAdpcmPool->ReleaseMSADPCMDecoder(static_cast<CSoundDecoderMSADPCM*>(decoder));
    else if (format.tag == 1)
        s_msPcmPool->ReleasePCMDecoder(static_cast<CSoundDecoderPCM*>(decoder));
    if (file)
        fclose(file);
}

void CMSWavPool::ReleaseMSWAVDecoder(CSoundDecoderMSWAV* data)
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

void CSoundDecoderMSWAV::Init(const char* filename)
{
    file = fopen(filename, wavReadMode);
    fread(&riff, sizeof(riff), 1, file);
    fread(&format, sizeof(format), 1, file);
#if defined(__APPLE__)
    switch (format.tag) {
    case 17:
        decoder = s_msAdpcmPool->GetMSADPCMDecoder(reinterpret_cast<__sFILE*>(file), &riff, &format);
        break;
    case 1:
        decoder = s_msPcmPool->GetPCMDecoder(reinterpret_cast<__sFILE*>(file), &riff, &format);
        break;
    default:
        printf(unknownWavFormat, format.tag);
    }
#else
    switch (format.tag) {
    case 1:
        decoder = s_msPcmPool->GetPCMDecoder(reinterpret_cast<__sFILE*>(file), &riff, &format);
        break;
    case 17:
        decoder = s_msAdpcmPool->GetMSADPCMDecoder(reinterpret_cast<__sFILE*>(file), &riff, &format);
        break;
    default:
        printf(unknownWavFormat, format.tag);
    }
#endif
}

CSoundDecoderMSWAV* CMSWavPool::GetMSWAVDecoder(const char* filename)
{
    if (firstFree >= capacity)
        return 0;
    if (state[firstFree] == -1)
        slots[firstFree] = new CSoundDecoderMSWAV;
    CSoundDecoderMSWAV* data = slots[firstFree];
    state[firstFree] = 1;
    if (firstFree > lastUsed)
        lastUsed = firstFree;
    int i = firstFree + 1;
    while (i < capacity && state[i] == 1)
        ++i;
    firstFree = i;
    data->Init(filename);
    return data;
}

CSoundDecoderMSWAV::CSoundDecoderMSWAV(const char* filename)
    : file(0), riff(), format()
{
    file = fopen(filename, wavReadMode);
    fread(&riff, sizeof(riff), 1, file);
    fread(&format, sizeof(format), 1, file);
#if defined(__APPLE__)
    switch (format.tag) {
    case 17:
        decoder = s_msAdpcmPool->GetMSADPCMDecoder(reinterpret_cast<__sFILE*>(file), &riff, &format);
        break;
    case 1:
        decoder = s_msPcmPool->GetPCMDecoder(reinterpret_cast<__sFILE*>(file), &riff, &format);
        break;
    default:
        printf(unknownWavFormat, format.tag);
    }
#else
    switch (format.tag) {
    case 1:
        decoder = new CSoundDecoderPCM(reinterpret_cast<__sFILE*>(file), &riff, &format);
        break;
    case 17:
        decoder = new CSoundDecoderMSADPCM(reinterpret_cast<__sFILE*>(file), &riff, &format);
        break;
    default:
        printf(unknownWavFormat, format.tag);
    }
#endif
}

CSoundDecoderMSWAV::~CSoundDecoderMSWAV()
{
    if (file)
        fclose(file);
}

#if defined(__APPLE__)
#define WCH_IPAD_STARTUP_ENTRY _GLOBAL__I_CSoundDecoderMSWAV
#include "../core/IPadSdkStartupUnit.h"
#endif
