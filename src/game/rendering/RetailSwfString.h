#ifndef WCH_RENDERING_RETAIL_SWF_STRING_H
#define WCH_RENDERING_RETAIL_SWF_STRING_H

// Observed retail 16-byte gameswf string interface, shared by native callers.
// Method bodies and storage were initially preserved from menufx.cpp.
// The accessors below now follow the documented SDK helper chain; storage,
// constructor declarations and destructor behavior remain unchanged.
void SwfFree(void* buffer);
#if defined(__APPLE__) && defined(WCH_MENUFX_INLINE_ARRAY)
// iPad menufx calls strcpy even for "" (0x3e1120); under the other name GCC
// does not expand it.
extern "C" char* copyTuText(char* destination, const char* source) __asm__("_strcpy");
#endif

namespace gameswf {
class tu_string {
public:
#if defined(__APPLE__) && defined(WCH_MENUFX_INLINE_ARRAY)
    // iPad menufx: container.h's constructor is inline (no null test).
    explicit tu_string(const char* text)
    {
        m_local.m_size = 1;
        m_local.m_buffer[0] = 0;
        resize(static_cast<int>(__builtin_strlen(text)));
        copyTuText(get_buffer(), text);
    }
    tu_string(const char* text, int length)
    {
        m_local.m_size = 1;
        m_local.m_buffer[0] = 0;
        resize(length);
        __builtin_memcpy(get_buffer(), text, length);
        get_buffer()[length] = 0;
    }
    void resize(int newSize);
    // iPad menufx: container.h's assignment is inline too (0x3e06b0).
    void operator=(const tu_string& other)
    {
        if (this != &other) {
            resize(other.length());
            copyTuText(get_buffer(), other.get_buffer());
        }
    }
#elif defined(__APPLE__)
    // iPad callers branch directly to the out-of-line copy (0x91004).
    explicit tu_string(const char* text);
#else
    // The retail call resolves the constructor through the GOT.
    explicit tu_string(const char* text) __attribute__((long_call));
#endif
#if defined(__APPLE__)
    // Storage that an enclosing out-of-line constructor fills in.
    enum Unconstructed { unconstructed };
    explicit tu_string(Unconstructed) {}
#endif
#if defined(__APPLE__) && defined(WCH_MENUFX_INLINE_ARRAY)
    tu_string(const tu_string& other) __attribute__((long_call));
#elif defined(__APPLE__)
    tu_string(const tu_string& other);
    tu_string(const char* text, int length);
#else
    tu_string(const tu_string& other) __attribute__((long_call));
    tu_string(const char* text, int length) __attribute__((long_call));
#endif
    ~tu_string()
    {
        if (using_heap())
            SwfFree(m_heap.m_buffer);
    }

    // Adapted public-domain tu-testbed container.h accessor chain, retaining
    // the real retail tag-first 16-byte storage (upstream union differs).
    // Authentic container.h length()/size() API adapted to the retail
    // tag/heap-buffer-size encoding, which includes its terminating byte.
    int length() const
    {
        if (using_heap() == false)
            return static_cast<int>(m_local.m_size) - 1;
        else
            return m_heap.m_size - 1;
    }
    int size() const { return length(); }

    static int utf8_char_count(const char* buffer, int byteLength);
    int utf8_length() const { return utf8_char_count(get_buffer(), length()); }
    tu_string utf8_substring(int start, int end) const;

    operator const char*() const { return get_buffer(); }
    const char* c_str() const { return static_cast<const char*>(*this); }

private:
    char* get_buffer()
    {
        if (using_heap() == false)
            return m_local.m_buffer;
        return m_heap.m_buffer;
    }
    const char* get_buffer() const
    {
        return const_cast<tu_string*>(this)->get_buffer();
    }
    bool using_heap() const
    {
        // Compile-time proof over the actual class, not an assumed padding view.
        typedef char SizeIs16[sizeof(tu_string) == 16 ? 1 : -1];
        typedef char AlignmentIs4[__alignof__(tu_string) == 4 ? 1 : -1];
        typedef char LocalTagAt0[__builtin_offsetof(tu_string, m_local.m_size) == 0 ? 1 : -1];
        typedef char LocalBufferAt1[__builtin_offsetof(tu_string, m_local.m_buffer) == 1 ? 1 : -1];
        typedef char HeapTagAt0[__builtin_offsetof(tu_string, m_heap.m_all_ones) == 0 ? 1 : -1];
        typedef char HeapSizeAt4[__builtin_offsetof(tu_string, m_heap.m_size) == 4 ? 1 : -1];
        typedef char HeapCapacityAt8[__builtin_offsetof(tu_string, m_heap.m_capacity) == 8 ? 1 : -1];
        typedef char HeapPointerAt12[__builtin_offsetof(tu_string, m_heap.m_buffer) == 12 ? 1 : -1];
        bool result = m_heap.m_all_ones == static_cast<char>(~0);
        return result;
    }
    // Public-domain tu-testbed/container.h, b29f4cc842244eb8e1daf3b7c4d8ce2693c04853.
    // Natural 2008 tag-first union; 32-bit ARM offsets independently match retail.
    struct Local {
        char m_size;
        char m_buffer[15];
    };
    struct Heap {
        char m_all_ones;
        int m_size;
        int m_capacity;
        char* m_buffer;
    };
    union {
        Local m_local;
        Heap m_heap;
    };
};
// container.h -- Thatcher Ulrich <tu@tulrich.com> 31 July 2001.
// This source code has been donated to the Public Domain.
// Authentic tu_stringi composition; measured retail tu_string storage retained.
class tu_stringi {
public:
    tu_stringi(const char* str) : m_string(str) {}
    tu_stringi(const tu_string& str) : m_string(str) {}
    ~tu_stringi() {}
private:
    tu_string m_string;
};
#if defined(__APPLE__)
class as_object;
extern "C" {
void _ZN7gameswf8as_valueC1Ev(void* value);
void _ZN7gameswf8as_valueC1EPKc(void* value, const char* text);
void _ZN7gameswf8as_valueC1EPNS_9as_objectE(void* value, as_object* object);
void _ZN7gameswf8as_value9drop_refsEv(void* value);
double _ZNK7gameswf8as_value9to_numberEv(const void* value);
}
// iPad gameswf::as_value (32 bytes): the string follows the type and the
// destructor (0x36d294) is inline, so callers see drop_refs and SwfFree.
class IPadValue {
public:
    IPadValue() : m_string(tu_string::unconstructed) { _ZN7gameswf8as_valueC1Ev(this); }
    explicit IPadValue(const char* text) : m_string(tu_string::unconstructed)
    {
        _ZN7gameswf8as_valueC1EPKc(this, text);
    }
    explicit IPadValue(as_object* object) : m_string(tu_string::unconstructed)
    {
        _ZN7gameswf8as_valueC1EPNS_9as_objectE(this, object);
    }
    ~IPadValue() { _ZN7gameswf8as_value9drop_refsEv(this); }
    double to_number() const { return _ZNK7gameswf8as_value9to_numberEv(this); }

private:
    int m_type;
    tu_string m_string;
    void* m_object;
    void* m_property;
    int m_flags;
};
#endif
} // namespace gameswf

#endif
