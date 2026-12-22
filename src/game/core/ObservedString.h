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
