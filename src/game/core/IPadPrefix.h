/*
 * The iPad build's prefix header (an Xcode precompiled prefix), included
 * before every translation unit of the iPad build (tools/ipad_reuse.py
 * passes it with -include). The Android build never includes it.
 */
#ifndef WCH_IPAD_PREFIX_H
#define WCH_IPAD_PREFIX_H

#if defined(__APPLE__)
// Spellings the shared source needs only for Android's Thumb code: calls
// beyond a BL's range, and prefetch hints that keep a value alive there and
// emit nothing on ARMv5. On ARMv7 the hint would be a real pld.
#define long_call
#define __builtin_prefetch(...) ((void)0)
#endif

#if defined(__APPLE__) && !defined(WCH_MEMORY_UNIT)
// Every delete[] site of the iPad's game code tests the pointer and calls
// the game's operator delete (0xe238) directly, never operator delete[]
// (0xe250, Memory.cpp's out-of-line definition, which branches to it): the
// game's operator delete[] is inline everywhere else. It frees exactly as
// the out-of-line one does.
void operator delete(void*) throw();
inline void operator delete[](void* memory) throw()
{
    ::operator delete(memory);
}
#endif

#endif
