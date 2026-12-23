#ifndef WCH_HUD_HUD_ELEMENT_VECTOR_H
#define WCH_HUD_HUD_ELEMENT_VECTOR_H

#if defined(__APPLE__)
class HudElement;

// iPad 1.0.0 links Apple's libstdc++ (GCC 4.2): CHudManager's
// resettable elements are its
// std::vector<HudElement*>, adapted from stl_vector.h/vector.tcc
// (Copyright (C) 2001-2006 Free Software Foundation, Inc., GPL with the
// runtime exception). The members retail keeps out of line are noinline.
namespace std {
void __throw_bad_alloc() __attribute__((noreturn));
void __throw_length_error(const char*) __attribute__((noreturn));
}
extern "C" void* memmove(void* destination, const void* source, unsigned int size);
void* operator new(unsigned long size);
void operator delete(void* pointer) throw();
namespace hud_element_detail {
typedef HudElement* Pointer;
// std::__copy<true, random_access_iterator_tag>::copy, for pointers (0x50af0).
__attribute__((noinline)) inline Pointer* copy(Pointer* first, Pointer* last, Pointer* result)
{
    memmove(result, first, sizeof(Pointer) * (last - first));
    return result + (last - first);
}
// std::uninitialized_copy over trivial pointers (0x50b1c).
__attribute__((noinline)) inline Pointer* uninitialized_copy(Pointer* first, Pointer* last, Pointer* result)
{
    return copy(first, last, result);
}
// std::__copy_backward<true, random_access_iterator_tag>::copy_b (0x50b2c).
__attribute__((noinline)) inline Pointer* copy_backward(Pointer* first, Pointer* last, Pointer* result)
{
    const long count = last - first;
    memmove(result - count, first, sizeof(Pointer) * count);
    return result - count;
}
// new_allocator<HudElement*>::allocate (0x50a00).
struct Allocator {
    __attribute__((noinline)) Pointer* allocate(unsigned long count, const void* = 0)
    {
        if (count > max_size())
            std::__throw_bad_alloc();
        return static_cast<Pointer*>(::operator new(count * sizeof(Pointer)));
    }
    unsigned long max_size() const { return static_cast<unsigned long>(-1) / sizeof(Pointer); }
};
// _Vector_base<HudElement*>: owns the storage (0x509e4).
struct VectorBase : Allocator {
    Pointer* first;
    Pointer* last;
    Pointer* limit;
    VectorBase() : Allocator(), first(0), last(0), limit(0) {}
    __attribute__((noinline)) ~VectorBase()
    {
        if (first)
            ::operator delete(first);
    }
};
}
struct HudElementVector : hud_element_detail::VectorBase {
    typedef hud_element_detail::Pointer Pointer;
    __attribute__((noinline)) unsigned long size() const { return last - first; } // 0x5099c (size_t)
    Pointer& operator[](unsigned long index) { return *(first + index); }
    __attribute__((noinline)) void push_back(Pointer const& value) // 0x50c5c
    {
        if (last != limit) {
            // The library's placement new is throw(): it tests the address.
            if (last != 0)
                *last = value;
            ++last;
        } else
            _M_insert_aux(last, value);
    }
    __attribute__((noinline)) void _M_insert_aux(Pointer* position, Pointer const& value) // 0x50b5c
    {
        if (last != limit) {
            if (last != 0)
                *last = *(last - 1);
            ++last;
            Pointer copy = value;
            hud_element_detail::copy_backward(position, last - 2, last - 1);
            *position = copy;
        } else {
            const unsigned int oldSize = size();
            if (oldSize == max_size())
                std::__throw_length_error("vector::_M_insert_aux");
            unsigned int length = oldSize != 0 ? 2 * oldSize : 1;
            if (length < oldSize)
                length = max_size();
            Pointer* newFirst = allocate(length);
            Pointer* newLast = hud_element_detail::uninitialized_copy(first, position, newFirst);
            if (newLast != 0)
                *newLast = value;
            ++newLast;
            newLast = hud_element_detail::uninitialized_copy(position, last, newLast);
            if (first)
                ::operator delete(first);
            first = newFirst;
            last = newLast;
            limit = newFirst + length;
        }
    }
};
#endif

#endif
