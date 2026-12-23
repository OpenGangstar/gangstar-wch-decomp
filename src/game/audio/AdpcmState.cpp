/*
 * AdpcmState
 *
 * Original file: AdpcmState.cpp
 * Area:          audio
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of AdpcmState.cpp here, in the order they appear in the library.
 */

#include "AdpcmState.h"

#if defined(__APPLE__)
#include "AdpcmDecoder.h"

// iPad: the decoder's tables belong to this unit. They follow its constants
// (0x46fd18, 0x46fd28), and AdpcmDecoder::DecodeAdpcm (0x8a32c) reaches them
// through __nl_symbol_ptr, as a variable another unit defines.
const signed char AdpcmDecoder::cAdpcmIndexTable[16] = {
    -1, -1, -1, -1, 2, 4, 6, 8,
    -1, -1, -1, -1, 2, 4, 6, 8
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

AdpcmState::AdpcmState() : sample(-1), index(255)
{
}

AdpcmState::~AdpcmState()
{
}

#if defined(__APPLE__)
#define WCH_IPAD_STARTUP_ENTRY _GLOBAL__I_AdpcmState
#include "../core/IPadSdkStartupUnit.h"
#endif
