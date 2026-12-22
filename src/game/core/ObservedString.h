#ifndef WCH_CORE_OBSERVED_STRING_H
#define WCH_CORE_OBSERVED_STRING_H

#if defined(__APPLE__)
#include "MemHint.h"
#endif

namespace irr { namespace core {
template<class T> class irrAllocator;
template<class T, class A> class string;

// Only the observed 32-byte char-string prefix and copy path are recovered.
// Assignment and destruction remain native imports.
template<class A> class string<char,A> {
    char* array;
    unsigned int allocated;
    unsigned int used;
    unsigned char unknown12;
    char inlineBuffer[16];
    bool reference;
    unsigned char unknown30[2];
public:
    string(const char* source);
    const char* c_str() const { return array; }
    string(const string& source)
        : array(0), allocated(0), used(0), reference(false)
    {
        *this = source;
    }
#if defined(__APPLE__)
    // iPad 1.0.0: the default constructor is an out-of-line weak copy
    // (0x3e92c), the destructor an ordinary inline (0x3e8dc where not
    // inlined) and the C-string assignment a weak copy at 0x2b00.
    string() __attribute__((weak));
    ~string()
    {
        if (!reference && array && inlineBuffer != array)
            ::operator delete(array);
    }
    template<class B> string& operator=(const B* const c) __attribute__((weak));
#define WCH_IRR_STRING_EDITING 1
    // iPad 1.0.0 weak copies first emitted by Weapon.o (reallocate 0x80738,
    // append 0x807c8, subString 0x80860) and Vehicle.o (find 0x4b670).
    // Irrlicht's inline string(const B*) form; the tag keeps it apart from
    // the imported string(const char*) declaration above.
    struct FromText {};
    template<class B> string(FromText, const B* const c)
        : array(0), allocated(0), used(0), reference(false)
    {
        *this = c;
    }
    unsigned int size() const { return used - 1; }
    void reserve(unsigned int count)
    {
        if (count < allocated)
            return;
        reallocate(count);
    }
    template<class B> int find(const B* const str) const;
    void append(const char* const other);
    string subString(unsigned int begin, int length) const;
    template<class B> string operator+(const B* const c) const
    {
        string str(*this);
        str.append(c);
        return str;
    }
private:
    void reallocate(unsigned int new_size);
public:
#else
    ~string() __attribute__((weak));
#endif
    string& operator=(const string&) __attribute__((weak));
};

#if defined(__APPLE__)
template<class A> string<char,A>::string()
    : allocated(1), used(1), reference(false)
{
    array = inlineBuffer;
    inlineBuffer[0] = 0;
}

template<class A>
string<char,A>& string<char,A>::operator=(const string<char,A>& other)
{
    if (this == &other)
        return *this;
    if (array && array != inlineBuffer)
        ::operator delete(array);
    allocated = used = other.used;
    array = used <= 15 ? inlineBuffer
        : static_cast<char*>(::operator new(used, irr::DefaultMemHint));
    const char* p = other.array;
    for (unsigned int i = 0; i < used; ++i)
        array[i] = p[i];
    return *this;
}

template<class A>
void string<char,A>::reallocate(unsigned int new_size)
{
    char* old_array = array;
    array = new_size <= 15 ? inlineBuffer
        : static_cast<char*>(::operator new(new_size, irr::DefaultMemHint));
    allocated = new_size;
    unsigned int amount = used < new_size ? used : new_size;
    for (unsigned int i = 0; i < amount; ++i)
        array[i] = old_array[i];
    if (allocated < used)
        used = allocated;
    if (old_array && old_array != inlineBuffer)
        ::operator delete(old_array);
}

template<class A>
void string<char,A>::append(const char* const other)
{
    if (!other)
        return;
    unsigned int len = 0;
    const char* p = other;
    while (*p) {
        ++len;
        ++p;
    }
    if (used + len > allocated)
        reallocate(used + len);
    --used;
    ++len;
    for (unsigned int l = 0; l < len; ++l)
        array[l + used] = *(other + l);
    used += len;
}

template<class A>
string<char,A> string<char,A>::subString(unsigned int begin, int length) const
{
    if (length <= 0 || begin >= size())
        return string<char,A>(FromText(), "");
    if (length + begin > size())
        length = size() - begin;
    string<char,A> o;
    o.reserve(length + 1);
    for (int i = 0; i < length; ++i)
        o.array[i] = array[i + begin];
    o.array[length] = 0;
    o.used = o.allocated;
    return o;
}

template<class A> template<class B>
int string<char,A>::find(const B* const str) const
{
    if (str && *str) {
        unsigned int len = 0;
        while (str[len])
            ++len;
        if (len > used - 1)
            return -1;
        for (unsigned int i = 0; i < used - len; ++i) {
            unsigned int j = 0;
            while (str[j] && array[i + j] == str[j])
                ++j;
            if (!str[j])
                return i;
        }
    }
    return -1;
}

template<class A> template<class B>
string<char,A>& string<char,A>::operator=(const B* const c)
{
    if (!c) {
        if (!array) {
            array = inlineBuffer;
            allocated = 1;
        }
        used = 1;
        array[0] = 0;
        return *this;
    }
    if ((void*)c == (void*)array)
        return *this;
    unsigned int len = 0;
    while (c[len])
        ++len;
    ++len;
    char* oldArray = array;
    used = len;
    allocated = len;
    array = len <= 15 ? inlineBuffer
        : static_cast<char*>(::operator new(len, irr::DefaultMemHint));
    for (unsigned int l = 0; l < len; ++l)
        array[l] = c[l];
    if (oldArray && oldArray != inlineBuffer)
        ::operator delete(oldArray);
    return *this;
}
#endif
} }

#endif
