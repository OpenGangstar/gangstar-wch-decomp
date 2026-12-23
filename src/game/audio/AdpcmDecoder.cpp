/*
 * AdpcmDecoder
 *
 * Original file: AdpcmDecoder.cpp
 * Area:          audio
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of AdpcmDecoder.cpp here, in the order they appear in the library.
 */

#include "AdpcmDecoder.h"

#if defined(__APPLE__)
// Weak, so that the function reaches both tables through non-lazy pointers, as
// retail does (0x46fd18 and 0x46fd28).
__attribute__((weak)) const signed char AdpcmDecoder::cAdpcmIndexTable[16] = {
    -1, -1, -1, -1, 2, 4, 6, 8,
    -1, -1, -1, -1, 2, 4, 6, 8
};

__attribute__((weak)) const short AdpcmDecoder::cAdpcmStepSizeTable[89] = {
    7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 19, 21, 23, 25, 28, 31,
    34, 37, 41, 45, 50, 55, 60, 66, 73, 80, 88, 97, 107, 118, 130,
    143, 157, 173, 190, 209, 230, 253, 279, 307, 337, 371, 408, 449,
    494, 544, 598, 658, 724, 796, 876, 963, 1060, 1166, 1282, 1411,
    1552, 1707, 1878, 2066, 2272, 2499, 2749, 3024, 3327, 3660,
    4026, 4428, 4871, 5358, 5894, 6484, 7132, 7845, 8630, 9493,
    10442, 11487, 12635, 13899, 15289, 16818, 18500, 20350, 22385,
    24623, 27086, 29794, 32767
};
#else
const unsigned char AdpcmDecoder::cAdpcmIndexTable[16] = {
    255, 255, 255, 255, 2, 4, 6, 8,
    255, 255, 255, 255, 2, 4, 6, 8
};

const short AdpcmDecoder::cAdpcmStepSizeTable[89] = {
    7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 19, 21, 23, 25, 28, 31,
    34, 37, 41, 45, 50, 55, 60, 66, 73, 80, 88, 97, 107, 118, 130,
    143, 157, 173, 190, 209, 230, 253, 279, 307, 337, 371, 408, 449,
    494, 544, 598, 658, 724, 796, 876, 963, 1060, 1166, 1282, 1411,
    1552, 1707, 1878, 2066, 2272, 2499, 2749, 3024, 3327, 3660,
    4026, 4428, 4871, 5358, 5894, 6484, 7132, 7845, 8630, 9493,
    10442, 11487, 12635, 13899, 15289, 16818, 18500, 20350, 22385,
    24623, 27086, 29794, 32767
};
#endif

short AdpcmDecoder::DecodeAdpcm(int code, AdpcmState* state)
{
    int sample = state->sample;
    int index = state->index;
    int step = cAdpcmStepSizeTable[index];
    int difference = step >> 3;
    if (code & 4) difference += step;
    if (code & 2) difference += step >> 1;
    if (code & 1) difference += step >> 2;

    if (code & 8) {
        sample -= difference;
        if (sample < -32768) sample = -32768;
    } else {
        sample += difference;
        if (sample > 32767) sample = 32767;
    }

    index += cAdpcmIndexTable[code];
    short result = sample;
    state->sample = result;
    if (index > 88) index = 88;
#if defined(__APPLE__)
    // The iPad's index table is signed and the index is clamped below too.
    index = index < 0 ? 0 : index;
#endif
    state->index = index;
    return result;
}
