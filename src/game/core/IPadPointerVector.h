#ifndef WCH_CORE_IPAD_POINTER_VECTOR_H
#define WCH_CORE_IPAD_POINTER_VECTOR_H

#include "PointerVector.h"

#if defined(__APPLE__)
// iPad 1.0.0 links Apple's libstdc++ (GCC 4.2), not STLport: this is its
// std::vector for pointer elements, adapted from stl_vector.h, vector.tcc and
// stl_algobase.h (Copyright (C) 2001-2006 Free Software Foundation, Inc., GPL
// with the runtime exception). A partial specialisation keeps the retail
// names of the vector members. The members retail keeps out of line are
// noinline. Include it only where a unit's vectors are libstdc++'s.
extern "C" void* memmove(void* destination, const void* source, unsigned int size);
namespace std {
void __throw_bad_alloc() __attribute__((noreturn));
void __throw_length_error(const char*) __attribute__((noreturn));

// __copy<true, random_access_iterator_tag>::copy, for pointers.
template<class T> __attribute__((noinline)) inline T* __ipad_copy(T* first, T* last, T* result)
{
    memmove(result, first, sizeof(T) * (last - first));
    return result + (last - first);
}
// uninitialized_copy over trivial values.
template<class T> __attribute__((noinline)) inline T* __ipad_uninitialized_copy(T* first, T* last, T* result)
{
    return __ipad_copy(first, last, result);
}
// __copy_backward<true, random_access_iterator_tag>::copy_b.
template<class T> __attribute__((noinline)) inline T* __ipad_copy_backward(T* first, T* last, T* result)
{
    const long count = last - first;
    memmove(result - count, first, sizeof(T) * count);
    return result - count;
}

template<class T> class vector<T*, allocator<T*> > {
public:
    typedef unsigned long size_type;
    typedef T** iterator;
    typedef T** pointer;
    vector() : first(0), last(0), limit(0) {}
    ~vector()
    {
        if (first)
            ::operator delete(first);
    }
    iterator begin() { return first; }
    iterator end() { return last; }
    unsigned int size() const { return last - first; }
    void clear() { last = first; }
    size_type max_size() const { return static_cast<size_type>(-1) / sizeof(T*); }
    T*& operator[](unsigned int index) { return *(first + index); }
    __attribute__((noinline)) void push_back(T* const& value)
    {
        if (last != limit) {
            // The library's placement new is throw(): it tests the address.
            if (last != 0)
                *last = value;
            ++last;
        } else
            _M_insert_aux(last, value);
    }
    __attribute__((noinline)) void _M_insert_aux(iterator position, T* const& value)
    {
        if (last != limit) {
            if (last != 0)
                *last = *(last - 1);
            ++last;
            T* copy = value;
            __ipad_copy_backward(position, last - 2, last - 1);
            *position = copy;
        } else {
            const unsigned int oldSize = size();
            if (oldSize == max_size())
                __throw_length_error("vector::_M_insert_aux");
            unsigned int length = oldSize != 0 ? 2 * oldSize : 1;
            if (length < oldSize)
                length = max_size();
            pointer newFirst = _M_allocate(length);
            pointer newLast = __ipad_uninitialized_copy(first, position, newFirst);
            if (newLast != 0)
                *newLast = value;
            ++newLast;
            newLast = __ipad_uninitialized_copy(position, last, newLast);
            if (first)
                ::operator delete(first);
            first = newFirst;
            last = newLast;
            limit = newFirst + length;
        }
    }
private:
    // new_allocator<T*>::allocate.
    __attribute__((noinline)) pointer _M_allocate(size_type count, const void* = 0)
    {
        if (count > max_size())
            __throw_bad_alloc();
        return static_cast<pointer>(::operator new(count * sizeof(T*)));
    }
    T** first;
    T** last;
    T** limit;
};
}
#endif

#endif
