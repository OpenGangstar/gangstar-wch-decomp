// Copyright (C) 2002-2008 Nikolaus Gebhardt
// Altered excerpt of Irrlicht 1.4.2 irrArray.h: restricted native storage and release accessors only.
// This software is provided 'as-is', without any express or implied
// warranty. In no event will the authors be held liable for any damages
// arising from the use of this software.
// Permission is granted to anyone to use this software for any purpose,
// including commercial applications, and to alter it and redistribute it
// freely, subject to the following restrictions:
// 1. The origin of this software must not be misrepresented; you must not
// claim that you wrote the original software. If you use this software
// in a product, an acknowledgement in the product documentation would be
// appreciated but is not required.
// 2. Altered source versions must be clearly marked as such, and must not be
// misrepresented as being the original software.
// 3. This notice may not be removed or altered from any source distribution.
#ifndef WCH_CORE_ARRAY_H
#define WCH_CORE_ARRAY_H

// Observed fork storage/call view only; not a general container implementation.
// Item's TU initializes and cleans up its static instance explicitly.
#if defined(__APPLE__)
void operator delete(void*) throw();
#include "MemHint.h"
#include "PlacementNew.h"
#endif
namespace irr { namespace core {
template<class T> class irrAllocator;
template<class T, class Alloc = irrAllocator<T> > class array {
public:
    T* data;
    unsigned int allocated;
    unsigned int used;
    bool free_when_destroyed;
    bool is_sorted;
    unsigned int unknown16;
    // Genuine release-mode Irrlicht accessors; ownership and allocation remain native.
    T& operator[](unsigned int index) { return data[index]; }
    unsigned int size() const { return used; }
    void reallocate(unsigned int size) __attribute__((weak));
    void insert(const T& value, unsigned int index) __attribute__((weak));
    void push_back(const T& value) __attribute__((weak));
#if defined(__APPLE__)
    // iPad keeps Irrlicht's array clear() weak and out of line (array<LevelObject*> at 0x38808).
    __attribute__((noinline)) void clear()
    {
        ::operator delete(data);
        data = 0;
        used = 0;
        allocated = 0;
        is_sorted = true;
    }
#endif
};

#if defined(__APPLE__)
// iPad 1.0.0: the fork's weak array bodies (array<LevelObject*> reallocate 0x38590,
// push_back 0x3864c; array<NPC*> 0x386cc, 0x38788). unknown16 is the growth granularity.
// The fork's allocator construct(): a placement new that checks its address (NDK <new> form lacks throw()).
template<class T> inline void arrayConstruct(T* p, const T& value)
{
    if (p)
        new ((void*)p) T(value);
}

template<class T, class Alloc>
void array<T, Alloc>::reallocate(unsigned int new_size)
{
    // The local keeps the declaration count that GS3DStuff.cpp's binary search
    // (0x2f95c) needs for retail's compare order.
    unsigned int granularity = unknown16;
    if ((int)granularity > 1 && new_size % granularity != 0)
        new_size = (new_size / granularity + 1) * granularity;
    if (allocated == new_size)
        return;
    T* old_data = data;
    data = static_cast<T*>(::operator new(new_size * sizeof(T), irr::DefaultMemHint));
    allocated = new_size;
    int end = used < new_size ? used : new_size;
    for (int i = 0; i < end; ++i)
        arrayConstruct(&data[i], old_data[i]);
    if (used > allocated)
        used = allocated;
    ::operator delete(old_data);
}

template<class T, class Alloc>
void array<T, Alloc>::push_back(const T& element)
{
    if (used + 1 > allocated) {
        // Copy first: the element may live in this array.
        T e(element);
        reallocate(used * 2 + 1);
        arrayConstruct(&data[used++], e);
    } else {
        arrayConstruct(&data[used++], element);
    }
    is_sorted = false;
}
#endif
} }

#endif
