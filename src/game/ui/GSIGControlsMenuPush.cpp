/*
 * StateMachine::pushState for the in-game controls state (iPad only, 0x3109c).
 *
 * Retail's weak copy lies in GS3DStuff.cpp's range, whose update() pushes the
 * state. It is instantiated in a file of its own: GS3DStuff.cpp's other
 * functions change with the number of its declarations, and beside the state's
 * constructor the call would go to the constructor's other entry.
 */
#if defined(__APPLE__)

#include "GSIGControlsMenu.h"
#include "../ai/StateMachine.h"

template Unknown4b9fc4* StateMachine::pushState<Unknown4b9fc4>();

#endif
