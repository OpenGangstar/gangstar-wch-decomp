/*
 * The iPad build's prefix header (an Xcode precompiled prefix), included
 * before every translation unit of the iPad build (tools/ipad_reuse.py
 * passes it with -include). The Android build never includes it.
 */
#ifndef WCH_IPAD_PREFIX_H
#define WCH_IPAD_PREFIX_H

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
