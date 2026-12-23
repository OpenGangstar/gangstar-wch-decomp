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
