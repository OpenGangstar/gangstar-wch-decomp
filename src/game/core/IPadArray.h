// Copyright (C) 2002-2008 Nikolaus Gebhardt
// Altered excerpt of Irrlicht 1.4.2 irrArray.h and heapsort.h, for the terms see Array.h.
#ifndef WCH_CORE_IPAD_ARRAY_H
#define WCH_CORE_IPAD_ARRAY_H

// iPad only: the build keeps these array members weak and out of line. They are free
// templates here so that core/Array.h (shared with units that inline them) stays unchanged.
#if defined(__APPLE__)
#include "Array.h"

namespace irr { namespace core {
// array::~array()
template<class T>
__attribute__((noinline)) void arrayDestroy(array<T>& self)
{
    if (self.free_when_destroyed)
        ::operator delete(self.data);
}

// array::operator=(const array&)
template<class T>
__attribute__((noinline)) void arrayAssign(array<T>& self, const array<T>& other)
{
    if (self.data)
        ::operator delete(self.data);
    if (other.allocated == 0)
        self.data = 0;
    else
        self.data = static_cast<T*>(::operator new(other.allocated * sizeof(T), irr::DefaultMemHint));
    self.allocated = other.allocated;
    self.used = other.used;
    self.free_when_destroyed = other.free_when_destroyed;
    self.is_sorted = other.is_sorted;
    self.unknown16 = other.unknown16;
    for (unsigned int i = 0; i < other.used; ++i) {
        // allocator.construct(&data[i], other.data[i]), with both arrays read before the test
        T* const to = self.data + i;
        const T* const from = other.data;
        if (to)
            *to = from[i];
    }
}

template<class T>
__attribute__((noinline)) void heapsink(T* values, int element, int max)
{
    while ((element << 1) < max) {
        int j = element << 1;
        if (j + 1 < max && values[j] < values[j + 1])
            j = j + 1;
        if (values[element] < values[j]) {
            T t = values[j];
            values[j] = values[element];
            values[element] = t;
            element = j;
        } else
            return;
    }
}

template<class T>
__attribute__((noinline)) void heapsort(T* values, int size)
{
    T* virtualArray = values - 1;
    int virtualSize = size + 2;
    int i;
    for (i = (size - 1) / 2; i >= 0; --i)
        heapsink(virtualArray, i + 1, virtualSize - 1);
    for (i = size - 1; i >= 0; --i) {
        T t = values[0];
        values[0] = values[i];
        values[i] = t;
        heapsink(virtualArray, 1, i + 1);
    }
}

// array::binary_search(const T&, s32, s32) const
template<class T>
__attribute__((noinline)) int arrayBinarySearch(const array<T>& self, const T& element, int left, int right)
{
    if (!self.used)
        return -1;
    int m;
    do {
        m = (left + right) >> 1;
        if (element < self.data[m])
            right = m - 1;
        else
            left = m + 1;
    } while ((element < self.data[m] || self.data[m] < element) && left <= right);
    if (!(element < self.data[m]) && !(self.data[m] < element))
        return m;
    return -1;
}

// array::sort()
template<class T>
inline __attribute__((always_inline)) void arraySort(array<T>& self)
{
    if (!self.is_sorted && self.used > 1) {
        heapsort(self.data, self.used);
        self.is_sorted = true;
    }
}

// array::binary_search(const T&)
template<class T>
__attribute__((noinline)) int arrayBinarySearch(array<T>& self, const T& element)
{
    arraySort(self);
    return arrayBinarySearch(self, element, 0, self.used - 1);
}
} }
#endif

#endif
