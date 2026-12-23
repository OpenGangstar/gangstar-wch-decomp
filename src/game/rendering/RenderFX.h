#ifndef WCH_RENDERING_RENDER_FX_H
#define WCH_RENDERING_RENDER_FX_H

namespace irr { namespace video { class IVideoDriver; class ITexture; } }

class RenderFX;

namespace gameswf {
class filter;
class as_value;
class character;
class render_state;
// Enumerator names are still unknown.
enum orientation_mode {};
class player_context;
class player;
class tu_string;
class root;

class ref_counted {
public:
#if defined(__APPLE__)
    void add_ref() const;
#endif
    void drop_ref();
};

template <typename T>
class smart_ptr {
public:
    smart_ptr() : value(0) {}
    ~smart_ptr()
    {
        if (value)
            reinterpret_cast<ref_counted*>(value)->drop_ref();
    }
    T* get() const { return value; }
    T* operator->() const { return value; }
#if defined(__APPLE__) && defined(WCH_MENUFX_INLINE_ARRAY)
    // iPad menufx: smart_ptr.h's set_ref is inline.
    void set_ref(T* newValue)
    {
        if (value != newValue) {
            if (value)
                reinterpret_cast<ref_counted*>(value)->drop_ref();
            value = newValue;
            if (value)
                reinterpret_cast<ref_counted*>(value)->add_ref();
        }
    }
#else
    void set_ref(T* value) __attribute__((weak));
#endif

private:
    T* value;
};

}

#if defined(__APPLE__) && defined(WCH_MENUFX_INLINE_ARRAY)
// iPad menufx: Apple's <new> placement form (throw(), so the result is tested).
inline void* operator new(__SIZE_TYPE__, void* memory) throw() { return memory; }

namespace gameswf {
// tu-testbed's tu_free: the callers pass the block's size, which the iPad drops. The dead size
// arithmetic matters: the SSA names it frees decide the operand order of `index <= m_size_mask` in
// hash::begin() (~RenderFX 0x3e25d0 and 0x3e21b4).
inline void tu_free(void* ptr, unsigned int size)
{
    const unsigned int released = size;
    (void)released;
    SwfFree(ptr);
}
}
#endif

namespace gameswf {
template <typename T>
class array {
public:
    array() : elements(0), size(0), capacity(0) {}
#if defined(__APPLE__) && defined(WCH_MENUFX_INLINE_ARRAY)
    // iPad menufx: container.h clear() and release, inline.
    ~array()
    {
        resize(0);
        reserve(0);
    }
    // iPad menufx: gameswf's container.h resize is inline.
    void resize(int newSize)
    {
        const int oldSize = size;
        if (newSize != 0 && newSize > capacity)
            reserve(newSize + (newSize >> 1));
        for (int index = oldSize; index < newSize; ++index)
            new (elements + index) T();
        size = newSize;
    }
    void append(const T* values, int count)
    {
        const int oldSize = size;
        resize(oldSize + count);
        for (int index = 0; index < count; ++index)
            elements[oldSize + index] = values[index];
    }
#else
    ~array() {}
    void resize(int size) __attribute__((weak));
    void append(const T* values, int count) __attribute__((weak));
#endif
    void remove(int index) __attribute__((weak));
    void release_buffer() __attribute__((weak));
#if defined(__APPLE__) && defined(WCH_MENUFX_INLINE_ARRAY)
    // iPad menufx: container.h reserve, inline. The byte after the array
    // marks a fixed buffer.
    void reserve(int newCapacity)
    {
        if (*(reinterpret_cast<const bool*>(this) + 12))
            return;
        const int oldCapacity = capacity;
        capacity = newCapacity;
        if (newCapacity == 0) {
            if (elements)
                tu_free(elements, sizeof(T) * oldCapacity);
            elements = 0;
        } else if (elements == 0) {
            elements = static_cast<T*>(SwfAlloc(newCapacity * sizeof(T), swf::DefaultMemHint));
        } else {
            elements = static_cast<T*>(SwfRealloc(elements, newCapacity * sizeof(T),
                                                  oldCapacity * sizeof(T), swf::DefaultMemHint));
        }
    }
#elif defined(__APPLE__)
    void reserve(int capacity) __attribute__((weak));
#endif
    T* elements;
    int size;
    int capacity;
};

#if !defined(__APPLE__) || !defined(WCH_MENUFX_INLINE_ARRAY)
template <>
inline array<character*>::~array()
{
    release_buffer();
}
#endif

template<class T> struct string_hash_functor;

template<class Key, class Value, class Hash>
class hash {
public:
    hash() : m_table(0) {}
#if defined(__APPLE__) && defined(WCH_MENUFX_INLINE_ARRAY)
    // The same clear() again, on the table word itself: the iPad reloads and
    // tests it after an explicit clear() (~RenderFX 0x3e25d0).
    ~hash() { reinterpret_cast<TableWord*>(this)->clear(); }
#else
    ~hash() { clear(); }
#endif
#if defined(__APPLE__) && defined(WCH_MENUFX_INLINE_ARRAY)
    // iPad menufx: container.h hash::clear is inline.
    void clear()
    {
        if (m_table) {
            for (int index = 0, last = m_table->m_size_mask; index <= last; ++index) {
                entry* item = &E(index);
                if (item->is_empty() == false && item->is_tombstone() == false)
                    item->clear();
            }
            tu_free(m_table, sizeof(table) + sizeof(entry) * (m_table->m_size_mask + 1));
            m_table = 0;
        }
    }
#else
    void clear() __attribute__((weak));
#endif
    // Authentic tu-testbed container.h record declarations; algorithms remain native.
    struct entry {
        int m_next_in_chain;
        unsigned int m_hash_value;
        Key first;
        Value second;
#if defined(__APPLE__) && defined(WCH_MENUFX_INLINE_ARRAY)
        bool is_empty() const { return m_next_in_chain == -2; }
        bool is_tombstone() const { return m_hash_value == 0xFFFFFFFFu; }
        bool is_free() const { return is_empty() || is_tombstone(); }
        void clear()
        {
            first.~Key();
            second.~Value();
            m_next_in_chain = -2;
            m_hash_value = 0;
        }
#endif
    };
#if defined(__APPLE__) && defined(WCH_MENUFX_INLINE_ARRAY)
    // container.h hash iterators, as inlined into the iPad's ~RenderFX. The
    // const base and the const_cast in iterator are upstream's.
    struct const_iterator {
        const_iterator(const hash* table, int index) : m_hash(table), m_index(index) {}
        const entry& operator*() const { return m_hash->E(m_index); }
        const entry* operator->() const { return &(operator*()); }
        bool is_end() const
        {
            return m_hash == 0 || m_hash->m_table == 0 || m_index > m_hash->m_table->m_size_mask;
        }
        void operator++()
        {
            if (m_index <= m_hash->m_table->m_size_mask) {
                for (m_index++; m_index <= m_hash->m_table->m_size_mask; m_index++) {
                    if (m_hash->E(m_index).is_free() == false)
                        break;
                }
            }
        }
        bool operator==(const const_iterator& it) const
        {
            if (is_end() && it.is_end())
                return true;
            return m_hash == it.m_hash && m_index == it.m_index;
        }
        bool operator!=(const const_iterator& it) const { return !(*this == it); }
        const hash* m_hash;
        int m_index;
    };
    struct iterator : public const_iterator {
        iterator(hash* table, int index) : const_iterator(table, index) {}
        entry& operator*() const { return const_cast<hash*>(const_iterator::m_hash)->E(const_iterator::m_index); }
        entry* operator->() const { return &(operator*()); }
    };
    iterator begin()
    {
        if (m_table == 0)
            return iterator(0, 0);
        int index = 0;
        // is_free() written out: its boolean result would keep the empty-table exit in line.
        while (index <= m_table->m_size_mask && (E(index).is_empty() || E(index).is_tombstone()))
            index++;
        return iterator(this, index);
    }
    iterator end() { return iterator(0, 0); }
#endif

private:
    // Decompilation access view only, with no additional storage or engine code.
    friend class ::RenderFX;
    int find_index(const Key& key) const __attribute__((weak));
    struct table {
        int m_entry_count;
        int m_size_mask;
        // The variable-length entry payload follows this header.
    };
#if defined(__APPLE__) && defined(WCH_MENUFX_INLINE_ARRAY)
    struct TableWord {
        table* __attribute__((may_alias)) m_table;
        entry& E(int index) { return *(reinterpret_cast<entry*>(m_table + 1) + index); }
        void clear()
        {
            if (m_table) {
                for (int index = 0, last = m_table->m_size_mask; index <= last; ++index) {
                    entry* item = &E(index);
                    if (item->is_empty() == false && item->is_tombstone() == false)
                        item->clear();
                }
                tu_free(m_table, sizeof(table) + sizeof(entry) * (m_table->m_size_mask + 1));
                m_table = 0;
            }
        }
    };
    entry& E(int index) { return *(reinterpret_cast<entry*>(m_table + 1) + index); }
    const entry& E(int index) const { return *(reinterpret_cast<const entry*>(m_table + 1) + index); }
#endif
    table* m_table;
};
}

class RenderFX {
public:
#if defined(__APPLE__) && defined(WCH_MENUFX_INLINE_ARRAY)
    // iPad menufx: a base whose body clears y first gives retail's store order.
    struct ControllerPosition {
        ControllerPosition()
        {
            unknown4 = 0.0f;
            unknown0 = 0.0f;
            unknown8 = 0.0f;
        }
        float unknown0;
        float unknown4;
        float unknown8;
    };
    class Controller : public ControllerPosition {
#else
    class Controller {
#endif
    public:
        Controller();
#if defined(__APPLE__) && defined(WCH_MENUFX_INLINE_ARRAY)
        ~Controller() {}
#else
        ~Controller() __attribute__((long_call));
#endif
#if defined(__APPLE__) && defined(WCH_MENUFX_INLINE_ARRAY)
        void Reset()
        {
            first.set_ref(0);
            second.set_ref(0);
            third.set_ref(0);
            fourth.set_ref(0);
            fifth.set_ref(0);
        }
#else
        void Reset() __attribute__((long_call));
#endif

#if !defined(__APPLE__) || !defined(WCH_MENUFX_INLINE_ARRAY)
        float unknown0;
        float unknown4;
        float unknown8;
#endif
        int unknown12;
        gameswf::smart_ptr<gameswf::character> first;
        gameswf::smart_ptr<gameswf::character> second;
        gameswf::smart_ptr<gameswf::character> third;
        gameswf::smart_ptr<gameswf::character> fourth;
        gameswf::smart_ptr<gameswf::character> fifth;
        bool enabled;
    };

    RenderFX();
    virtual ~RenderFX();
    virtual void Load(const char* name, gameswf::player_context* context);
    virtual void Unload();
    virtual void Update(int elapsed, bool render);
    class SearchIndex {
    public:
#if defined(__APPLE__) && defined(WCH_MENUFX_INLINE_ARRAY)
        inline ~SearchIndex();
#else
        inline ~SearchIndex() __attribute__((noinline, long_call));
#endif
        void Init(RenderFX& owner);
        gameswf::character* Find(const char* name);
#if defined(__APPLE__) && defined(WCH_MENUFX_INLINE_ARRAY)
        __attribute__((always_inline)) inline void Clear();
#else
        void Clear() __attribute__((long_call));
#endif
        class Entry;

    private:
        gameswf::hash<gameswf::tu_string, gameswf::array<Entry>*,
                      gameswf::string_hash_functor<gameswf::tu_string> > entries;
    };
    SearchIndex* GetSearchIndex();
    class Event {
    public:
        gameswf::character* character;
        const char* characterName;
        int type;
        union {
            unsigned char unknown12[24];
            struct {
                float x;
                float y;
                float z;
                int unknown24;
#if defined(__APPLE__)
                int unknown28;
#else
                unsigned char unknown28[4];
#endif
                int controller;
            } payload;
        };
        bool consumed;
        char characterPath[256];
    };
    class EventListener {
    public:
        virtual void OnEvent(Event& event) = 0;
        virtual void OnFSCommand(const char* command, const char* args) = 0;
        virtual bool CanHandleEvent(Event& event);
    };
    void FSCommand(const char* command, const char* args);
    void SendEvent(Event& event);
    void SetEventListener(EventListener* listener);
    void SetInputBehavior(int behavior);
    void SetOrientation(gameswf::orientation_mode orientation);
    static void SetWireFrame(bool enabled);
    int PreloadGlyphs(const char* text, const char* fontName, int size, bool bold, bool italic, gameswf::filter* filter);
    int PreloadGlyphs(unsigned short* glyphs, int count, const char* fontName, int size, bool bold, bool italic, gameswf::filter* filter);
    void InitializeGlyphTextureCache(int width, int height);
    struct InitializationParameters;
    static gameswf::player_context* CreateContext(InitializationParameters& parameters);
    static void Initialize(InitializationParameters& parameters);
    static void Initialize(irr::video::IVideoDriver* driver);
    static void Finalize();
    static void DestroyContext(gameswf::player_context* context);
    static void ClearGlyphTextureCaches(gameswf::player_context* context);
    static void ClearFonts(gameswf::player_context* context);

    void SetBounds(int left, int top, int right, int bottom);
    void SetViewport(int x, int y, int width, int height);
    void PreRender();
    void BeginDisplay();
    void Render();
    void EndDisplay();
    void SetControllerEnabled(int index, bool enabled);
    void SetContext(gameswf::character* character);
    void SetCursor(const char* characterName, int index);
    bool InvokeASCallback(gameswf::character* character, const char* callback);
    bool InvokeASCallback(const char* characterName, const char* callback);
    gameswf::root* GetRoot() const;
    gameswf::root* GetFlashRoot() const;
    void SetTextBufferingEnabled(bool enabled);
    gameswf::character* Find(const char* name);
    gameswf::character* Find(const char* name, gameswf::character* parent);
    const gameswf::array<gameswf::character*>& FindCharacters(
        gameswf::character* parent, const char* name, int flags)
#if defined(__APPLE__) && defined(WCH_MENUFX_INLINE_ARRAY)
        __attribute__((noinline)) // iPad menufx: Find (0x3e01c0) calls it.
#endif
        ;
    bool PlayAnim(gameswf::character* character, const char* label, int flags);
    bool PlayAnim(const char* characterName, const char* label, int flags);
    bool GotoFrame(gameswf::character* character, const char* label, bool play);
    void GotoFrame(gameswf::character* character, int frame, bool play);
#if defined(__APPLE__)
    // The iPad's named-character overload returns nothing.
    void GotoFrame(const char* characterName, const char* label, bool play);
#else
    bool GotoFrame(const char* characterName, const char* label, bool play);
#endif
    void GotoFrame(const char* characterName, int frame, bool play);
    void SetEnabled(gameswf::character* character, bool enabled);
    void SetEnabled(const char* characterName, bool enabled);
    void SetTexture(const char* name, irr::video::ITexture* texture);
    void SetLocalVariable(const char* characterName, const char* variable, gameswf::as_value& value);
    void SetMember(const char* characterName, const char* member, int value);
    void SetMember(const char* characterName, const char* member, const char* value);
    void SetMember(const char* characterName, const char* member, gameswf::as_value& value);
    void TraceHierarchy(gameswf::character* character, int flags, int depth);
    void DBG_TraceContextInformation(gameswf::character* character);
    void SetVisible(const char* characterName, bool visible);
    bool RegisterDisplayCallback(const char* characterName, void (*callback)(gameswf::render_state&, void*), void* context);
    bool RegisterDisplayCallback(gameswf::character* character, void (*callback)(gameswf::render_state&, void*), void* context);
    bool IsAnimOver(const char* characterName);
    bool IsAnimOver(gameswf::character* character);
    int GetFrameCount(const char* characterName);
    int GetFrameCount(gameswf::character* character);
    const char* GetText(const char* characterName);
    const char* GetText(gameswf::character* character);
    void SetAlpha(const char* characterName, float alpha);
    float GetAlpha(gameswf::character* character) const;
    void SetPosition(const char* characterName, int x, int y);
    void SetPosition(gameswf::character* character, int x, int y);
    void SetColorFilter(const char* characterName, int filter, unsigned int color);
    void SetColorFilter(gameswf::character* character, int filter, unsigned int color);
    void SetColorTransform(const char* characterName, unsigned int multiply, unsigned int add);
    void SetColorTransform(gameswf::character* character, unsigned int multiply, unsigned int add);
    void SetText(const char* characterName, const char* text, bool option);
    void SetText(gameswf::character* character, const char* text, bool option);
    void FormatHTML(const char* characterName, const char* format, ...);
    void FormatText(const char* characterName, const char* format, ...);
    void FormatHTML(gameswf::character* character, const char* format, ...);
    void FormatText(gameswf::character* character, const char* format, ...);
    void ResetFocus(int flags);
    void SetFocus(gameswf::character* character, int flags);
    void SetFocus(const char* characterName, int flags);

private:
    friend class MenuFX;
    gameswf::array<gameswf::character*> matches;
    bool unknown16;
    SearchIndex searchIndex;
    gameswf::smart_ptr<gameswf::player> player;
    gameswf::smart_ptr<gameswf::root> root;
    gameswf::character* context;
    Controller controllers[4];
    int inputBehavior;
    EventListener* listener;

    static gameswf::player_context* s_default_context;
    void CollectCharacters(gameswf::character* parent, const char* name, int flags);
};

#endif
