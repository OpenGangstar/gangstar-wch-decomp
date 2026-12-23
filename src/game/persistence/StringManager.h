#ifndef WCH_PERSISTENCE_STRING_MANAGER_H
#define WCH_PERSISTENCE_STRING_MANAGER_H

#include "../core/PointerVector.h"

namespace Structs { struct TextStyle; }

#if defined(__APPLE__)
// iPad 1.0.0 links Apple's libstdc++ (GCC 4.2): the styles are its
// std::vector<Structs::TextStyle*>, adapted from stl_vector.h/vector.tcc
// (Copyright (C) 2001-2006 Free Software Foundation, Inc., GPL with the
// runtime exception). The members retail keeps out of line are noinline.
namespace std {
void __throw_bad_alloc() __attribute__((noreturn));
void __throw_length_error(const char*) __attribute__((noreturn));
void __throw_out_of_range(const char*) __attribute__((noreturn));
}
extern "C" void* memmove(void* destination, const void* source, unsigned int size);
void* operator new(unsigned long size);
void operator delete(void* pointer) throw();
namespace text_style_detail {
typedef Structs::TextStyle* Pointer;
// std::__copy<true, random_access_iterator_tag>::copy, for pointers (0x85e28).
__attribute__((noinline)) inline Pointer* copy(Pointer* first, Pointer* last, Pointer* result)
{
    memmove(result, first, sizeof(Pointer) * (last - first));
    return result + (last - first);
}
// std::uninitialized_copy over trivial pointers (0x85e54).
__attribute__((noinline)) inline Pointer* uninitialized_copy(Pointer* first, Pointer* last, Pointer* result)
{
    return copy(first, last, result);
}
// std::__copy_backward<true, random_access_iterator_tag>::copy_b (0x85e64).
__attribute__((noinline)) inline Pointer* copy_backward(Pointer* first, Pointer* last, Pointer* result)
{
    const long count = last - first;
    memmove(result - count, first, sizeof(Pointer) * count);
    return result - count;
}
// new_allocator<Structs::TextStyle*>::allocate (0x85e94).
struct Allocator {
    __attribute__((noinline)) Pointer* allocate(unsigned long count, const void* = 0)
    {
        if (count > max_size())
            std::__throw_bad_alloc();
        return static_cast<Pointer*>(::operator new(count * sizeof(Pointer)));
    }
    unsigned long max_size() const { return static_cast<unsigned long>(-1) / sizeof(Pointer); }
};
// _Vector_base<Structs::TextStyle*>: owns the storage (0x85d74).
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
struct TextStyleVector : text_style_detail::VectorBase {
    typedef text_style_detail::Pointer Pointer;
    __attribute__((noinline)) unsigned long size() const { return last - first; } // 0x85d50 (size_t)
    void _M_range_check(unsigned long index) const
    {
        if (index >= size())
            std::__throw_out_of_range("vector::_M_range_check");
    }
    Pointer& operator[](unsigned long index) { return *(first + index); }
    // at() with _M_range_check inline (0x85ff0).
    __attribute__((noinline)) Pointer& at(unsigned long index)
    {
        _M_range_check(index);
        return (*this)[index];
    }
    // erase(begin(), end()) of trivial pointers: nothing moves.
    void clear() { last = first; }
    __attribute__((noinline)) void push_back(Pointer const& value) // 0x85fb4
    {
        if (last != limit) {
            // The library's placement new is throw(): it tests the address.
            if (last != 0)
                *last = value;
            ++last;
        } else
            _M_insert_aux(last, value);
    }
    __attribute__((noinline)) void _M_insert_aux(Pointer* position, Pointer const& value) // 0x85eb4
    {
        if (last != limit) {
            if (last != 0)
                *last = *(last - 1);
            ++last;
            Pointer copy = value;
            text_style_detail::copy_backward(position, last - 2, last - 1);
            *position = copy;
        } else {
            const unsigned int oldSize = size();
            if (oldSize == max_size())
                std::__throw_length_error("vector::_M_insert_aux");
            unsigned int length = oldSize != 0 ? 2 * oldSize : 1;
            if (length < oldSize)
                length = max_size();
            Pointer* newFirst = allocate(length);
            Pointer* newLast = text_style_detail::uninitialized_copy(first, position, newFirst);
            if (newLast != 0)
                *newLast = value;
            ++newLast;
            newLast = text_style_detail::uninitialized_copy(position, last, newLast);
            if (first)
                ::operator delete(first);
            first = newFirst;
            last = newLast;
            limit = newFirst + length;
        }
    }
};
#endif

// Partial interface observed by achievement stat formatting.
class StringManager {
public:
    StringManager();
    virtual ~StringManager();
    int loadPack(unsigned int pack);
    int loadPackSheet(unsigned int pack, unsigned int sheet);
#if defined(__APPLE__)
    bool isPackLoaded(unsigned int pack) const;
#else
    bool isPackLoaded(unsigned int pack) const __attribute__((noinline));
#endif
#if defined(__APPLE__)
    bool isPackSheetLoaded(unsigned int pack, unsigned int sheet) const;
#else
    bool isPackSheetLoaded(unsigned int pack, unsigned int sheet) const __attribute__((noinline));
#endif
    int getNumberOfLoadedPack() const;
    bool switchPack(unsigned int pack);
    void loadStyles(const char* name);
    void unloadPack(unsigned int pack);
    void unloadPackSheet(unsigned int pack, unsigned int sheet);
    const char* getString(int id) const;
    const char* formatAmount(int value, bool option1, bool option2) const;
private:
#if defined(__APPLE__)
public: // the iPad's Application::Init reads it
#endif
    unsigned int currentPack;
#if defined(__APPLE__)
private:
#endif
    void* packSheets[6][12];
    int unknown296;
#if defined(__APPLE__)
    TextStyleVector styles;
#else
    std::vector<Structs::TextStyle*> styles;
#endif
};

#endif
