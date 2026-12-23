/*
 * menufx
 *
 * Original file: menufx.cpp
 * Area:          rendering
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of menufx.cpp here, in the order they appear in the library.
 */

#include "../core/Sections.h"
#if defined(__APPLE__)
// iPad: gameswf's array methods are inline in this unit (RenderFX.h).
#define WCH_MENUFX_INLINE_ARRAY 1
namespace swf {
enum MemHint { DefaultMemHint = 0 };
}
void SwfFree(void* buffer);
void* SwfAlloc(unsigned int size, swf::MemHint hint);
void* SwfRealloc(void* buffer, unsigned int size, unsigned int oldSize, swf::MemHint hint);
#endif
#include "RenderFX.h"
#include "CharacterVisibility.h"
#include "FlashMatrix.h"
#include "../core/NativeStdio.h"
#include "../core/LocalStartupText.h"
#include "../ui/MenuState.h"

#if defined(__APPLE__)
// iPad: gameswf::character fields read here sit 16 bytes lower.
#define MENUFX_CHARACTER_OFFSET(offset) ((offset) - 16)
#else
#define MENUFX_CHARACTER_OFFSET(offset) (offset)
#endif

// The Android libc exposes stdin, stdout, and stderr as adjacent entries.
struct AndroidStdioEntry {
    unsigned char storage[84];
};

extern "C" {
extern AndroidStdioEntry __sF[];
int fputs(const char* text, NativeFile* file);
int fflush(NativeFile* file);
}

extern "C" int strcmp(const char* left, const char* right);
extern "C" int vsprintf(char* buffer, const char* format, __builtin_va_list arguments);

#if !defined(__APPLE__)
namespace swf {
enum MemHint { DefaultMemHint = 0 };
}
#endif
void* operator new(__SIZE_TYPE__ size, swf::MemHint hint);

void SwfFree(void* buffer);

extern "C" {
void _ZNK7gameswf11ref_counted7add_refEv(const gameswf::root* root);
void _ZN7gameswf11ref_counted8drop_refEv(gameswf::root* root);
void _ZN7gameswf4root18set_display_boundsEiiii(gameswf::root* root, int left, int top, int right, int bottom);
void _ZN7gameswf4root20set_display_viewportEiiii(gameswf::root* root, int x, int y, int width, int height);
void _ZN7gameswf4root13begin_displayEv(gameswf::root* root);
void _ZN7gameswf4root7displayEv(gameswf::root* root);
void _ZN7gameswf4root11end_displayEv(gameswf::root* root);
}

namespace { struct MovieRenderFX; }

namespace gameswf {
class tu_file {
public:
    tu_file(const char* name, const char* mode);

private:
    unsigned char storage[40];
};
typedef irr::video::ITexture* (*TextureLoader)(const char*, int, int);
typedef void (*FSCommandCallback)(character*, const char*, const char*);

class render_handler {
public:
    virtual ~render_handler();
};
render_handler* get_render_handler();
void set_render_handler(render_handler* handler);
void clears_tag_loaders();
void clear_shared_libs();
void clear_standard_fnames();
void clear_standard_method_map();
void clear_standard_property_map();
void clear_disasm();
void register_file_opener_callback(tu_file* (*callback)(const char*));
void register_fscommand_callback(FSCommandCallback callback);
void register_log_callback(void (*callback)(bool, const char*));
void register_texture_loader_callback(TextureLoader callback);
bool get_verbose_parse();
render_handler* create_render_handler_irrlicht(void* driver);
void standard_method_map_init();
void log_msg(const char* format, ...);

class texture_cache {
public:
    void reset();
};

class tu_string;
class font_entity;

struct glyph_provider {
#if defined(__APPLE__)
    // iPad: clear() is inline; the glyph hash comes before the cache.
    void clear()
    {
        glyphs.clear();
        if (cache)
            cache->reset();
    }
    glyph_provider(int width, int height, bool option);
    unsigned char prefix[16];
    hash<tu_string, smart_ptr<font_entity>, string_hash_functor<tu_string> > glyphs;
    texture_cache* cache;
#else
    void clear() __attribute__((weak, long_call));
    glyph_provider(int width, int height, bool option);
    unsigned char prefix[20];
    texture_cache* cache;
#endif
};

#if defined(__APPLE__)
class rect;
class bitmap_glyph_texture_cache : public texture_cache {
public:
    bitmap_glyph_texture_cache(int width, int height);
    void get_glyph_region(unsigned short code, void* textureData, int size, rect& bounds);
    unsigned char unknown0[56];
};
#endif

struct bitmap_glyph_provider {
#if defined(__APPLE__)
    void clear()
    {
        glyphs.clear();
        if (cache)
            cache->reset();
    }
#else
    void clear() __attribute__((weak, long_call));
#endif
#if defined(__APPLE__)
    // iPad: the constructor is inline (0x3df6a8); the cache is the last field.
    bitmap_glyph_provider(int width, int height, bool option) : option(option), cache(0)
    {
        if (width > 0 && height > 0)
            cache = new (swf::DefaultMemHint) bitmap_glyph_texture_cache(width, height);
    }
#else
    bitmap_glyph_provider(int width, int height, bool option) __attribute__((long_call));
#endif
    virtual ~bitmap_glyph_provider();
    virtual font_entity* get_font_entity_impl(const tu_string& name);
#if defined(__APPLE__)
    hash<tu_string, smart_ptr<font_entity>, string_hash_functor<tu_string> > glyphs;
    bool option;
#else
    unsigned char prefix[8];
#endif
    texture_cache* cache;
};

struct default_bitmap_glyph_provider : bitmap_glyph_provider {
    default_bitmap_glyph_provider(int width, int height, bool option)
        : bitmap_glyph_provider(width, height, option)
    {
    }

    virtual ~default_bitmap_glyph_provider();
    virtual font_entity* get_font_entity_impl(const tu_string& name);
};

class player_context {
public:
    player_context();
    virtual ~player_context();

    unsigned char unknown4[8];
    glyph_provider* outlineGlyphs;
    bitmap_glyph_provider* bitmapGlyphs;
    array<MovieRenderFX*> movies;
    unsigned char unknown32[4];
};

class filter_engine {
public:
    static filter_engine* s_instance;
    void run(root* movie);
};

class player {
public:
    root* get_root();
};

class cxform {
public:
    cxform();
    static cxform identity;

    float channels[4][2];
};

} // namespace gameswf

#include "RetailSwfString.h"
#include "RetailSwfValue.h"

namespace gameswf {

class as_object {
public:
    as_object* find_target(const as_value& name);
};

class root {
public:
    as_object* get_root_movie();
    void advance(float delta, bool render);
};

class edit_text_character {
public:
    void set_text_value(const tu_string& value, bool option);
};
}

#if defined(__APPLE__)
namespace {
// container.h array::operator[] and push_back, inline on the iPad.
template <typename T>
inline T& menufxElement(gameswf::array<T>& values, int index)
{
    return values.elements[index];
}
template <typename T>
inline void menufxPushBack(gameswf::array<T>& values, const T& value)
{
    const int size = values.size + 1;
    values.resize(size);
    menufxElement(values, size - 1) = value;
}
}
#endif

gameswf::tu_file* file_opener(const char*) __attribute__((visibility("hidden")));
void fs_callback(gameswf::character*, const char*, const char*) __attribute__((visibility("hidden")));
void fscommand_callback_handler(gameswf::character*, const char*, const char*) __attribute__((visibility("hidden")));
void log_callback(bool, const char*) __attribute__((visibility("hidden")));

#if defined(__APPLE__)
// iPad: Apple's libc reaches the standard streams through __stdoutp/__stderrp,
// read again for each call.
extern "C" NativeFile* __stdoutp;
extern "C" NativeFile* __stderrp;

void message_log(const char* text)
{
    if (gameswf::get_verbose_parse()) {
        fputs(text, __stdoutp);
        fflush(__stdoutp);
    }
}

void log_callback(bool error, const char* text)
{
    if (error) {
        message_log(text);
        fputs(text, __stderrp);
        fflush(__stderrp);
    } else {
        message_log(text);
    }
}
#else
void message_log(const char* text)
{
    if (gameswf::get_verbose_parse()) {
        NativeFile* output = reinterpret_cast<NativeFile*>(&__sF[1]);
        fputs(text, output);
        fflush(output);
    }
}

void log_callback(bool error, const char* text)
{
    if (error) {
        message_log(text);
        NativeFile* output = reinterpret_cast<NativeFile*>(&__sF[2]);
        fputs(text, output);
        fflush(output);
    } else {
        message_log(text);
    }
}
#endif

RenderFX::SearchIndex::~SearchIndex()
{
    Clear();
}

namespace {
// Prefix of the gameswf character vtable through display callback registration.
struct CharacterAnimationMethods {
    void (*firstMethods[2])();
    bool (*is)(const gameswf::character*, int);
    void (*beforeSetMember[4])();
    bool (*setMember)(gameswf::character*, const gameswf::tu_stringi&, const gameswf::as_value&);
    void (*beforePlayState[26])();
    void (*setPlayState)(gameswf::character*, int);
    void (*beforeGotoLabeledFrame)();
    bool (*gotoLabeledFrame)(gameswf::character*, const char*);
    void (*beforeFrameQueries[38])();
    int (*getCurrentFrame)(gameswf::character*);
    int (*getFrameCount)(gameswf::character*);
    void (*beforeGotoFrame[2])();
    void (*gotoFrame)(gameswf::character*, int);
    void (*beforeDisplayCallback[3])();
    void (*registerDisplayCallback)(gameswf::character*, void (*)(gameswf::render_state&, void*), void*);
};

inline const CharacterAnimationMethods& animationMethods(const gameswf::character* character)
{
    return **reinterpret_cast<const CharacterAnimationMethods* const*>(character);
}

struct MovieRenderFX {
#if defined(__APPLE__)
    // iPad: gameswf::player keeps the RenderFX user pointer at 0x58.
    unsigned char prefix[0x58];
#else
    unsigned char prefix[0x5c];
#endif
    RenderFX* renderFX;
};

struct MovieWeakReference {
    int references;
    bool alive;
};

struct CharacterMovie {
    unsigned char prefix[MENUFX_CHARACTER_OFFSET(0x70)];
    MovieWeakReference* reference;
    MovieRenderFX* movie;
};

struct RenderHandlerMethods {
    void (*beforeWireFrame[16])();
    void (*setWireFrame)(gameswf::render_handler*, bool);
    void (*beforeAntialiasing[14])();
    void (*setAntialiased)(gameswf::render_handler*, bool);
    void (*beforeOpen[6])();
    void (*open)(gameswf::render_handler*);
    void (*reset)(gameswf::render_handler*);
    void (*setOrientation)(gameswf::render_handler*, gameswf::orientation_mode);
};

inline const RenderHandlerMethods& renderHandlerMethods(const gameswf::render_handler* handler)
{
    return **reinterpret_cast<const RenderHandlerMethods* const*>(handler);
}

struct FlashCharacterRoot {
    unsigned char prefix[0x10];
    gameswf::root* flashRoot;
    unsigned char beforeTextBuffering[0x5d];
    bool textBufferingEnabled;
};

class DisplayRoot {
public:
    explicit DisplayRoot(gameswf::root* root) : root(root)
    {
        if (root)
            _ZNK7gameswf11ref_counted7add_refEv(root);
    }

    ~DisplayRoot()
    {
        if (root)
            _ZN7gameswf11ref_counted8drop_refEv(root);
    }

    gameswf::root* get() const { return root; }

private:
    gameswf::root* root;
};

struct CharacterTransform {
    unsigned char prefix[MENUFX_CHARACTER_OFFSET(0x9c)];
    gameswf::cxform color;
    bool hasColor;
    unsigned char beforeMatrix[0x23];
    gameswf::matrix placement;
    bool hasPlacement;
};

inline float finiteColor(float value)
{
    return value >= -__FLT_MAX__ && value <= __FLT_MAX__ ? value : 0.0f;
}

struct ColorFilterEntry {
    int type;
    unsigned char color[4];
    unsigned char unknown8[36];
};

struct CharacterFilters {
    unsigned char prefix[MENUFX_CHARACTER_OFFSET(0x11c)];
    ColorFilterEntry* filters;
    int count;
};

struct EditTextStorage {
    unsigned char prefix[MENUFX_CHARACTER_OFFSET(0x180)];
    gameswf::tu_string text;
};

struct SpriteEnabledState {
#if defined(__APPLE__)
    // iPad: sprite_instance keeps the enabled flag at 0x270.
    unsigned char prefix[0x270];
#else
    unsigned char prefix[0x2a4];
#endif
    bool enabled;
};

}

extern const char activateAnimation[] __attribute__((visibility("hidden"))) = "activated";
static const char focusOutAnimation[] = "focus_out";
extern const char disabledAnimation[] __attribute__((visibility("hidden"))) = "disabled";

void RenderFX::SetOrientation(gameswf::orientation_mode orientation)
{
    gameswf::render_handler* handler = gameswf::get_render_handler();
    renderHandlerMethods(handler).setOrientation(handler, orientation);
}

void RenderFX::SetWireFrame(bool enabled)
{
    gameswf::render_handler* handler = gameswf::get_render_handler();
    renderHandlerMethods(handler).setWireFrame(handler, enabled);
}

static const char deprecatedGlyphCache[] =
    "RenderFX::InitializeGlyphTextureCache(int width, int height) deprecated. "
    "Use RenderFX::Initialize(InitializationParameters& parameters) instead.\n";

void RenderFX::InitializeGlyphTextureCache(int, int)
{
    gameswf::log_msg(deprecatedGlyphCache);
}

struct RenderFX::InitializationParameters {
    irr::video::IVideoDriver* driver;
    gameswf::TextureLoader textureLoader;
    int outlineWidth;
    int outlineHeight;
    int bitmapWidth;
    int bitmapHeight;
    bool glyphOption;
};

gameswf::player_context* RenderFX::CreateContext(InitializationParameters& parameters)
{
    gameswf::player_context* context = new (swf::DefaultMemHint) gameswf::player_context;
    context->outlineGlyphs = new (swf::DefaultMemHint) gameswf::glyph_provider(
        parameters.outlineWidth, parameters.outlineHeight, parameters.glyphOption);
    context->bitmapGlyphs = new (swf::DefaultMemHint) gameswf::default_bitmap_glyph_provider(
        parameters.bitmapWidth, parameters.bitmapHeight, parameters.glyphOption);
    return context;
}

gameswf::player_context* RenderFX::s_default_context = 0;

void RenderFX::Initialize(InitializationParameters& parameters)
{
    if (s_default_context)
        return;

    gameswf::register_file_opener_callback(file_opener);
    gameswf::register_fscommand_callback(fs_callback);
    if (gameswf::get_verbose_parse())
        gameswf::register_log_callback(log_callback);
    gameswf::register_fscommand_callback(fscommand_callback_handler);

    gameswf::render_handler* handler = gameswf::create_render_handler_irrlicht(parameters.driver);
    gameswf::set_render_handler(handler);
    renderHandlerMethods(handler).open(handler);
    renderHandlerMethods(handler).setAntialiased(handler, true);

    if (parameters.textureLoader)
        gameswf::register_texture_loader_callback(parameters.textureLoader);
    gameswf::standard_method_map_init();
    s_default_context = CreateContext(parameters);
}

void RenderFX::Finalize()
{
    DestroyContext(s_default_context);
    s_default_context = 0;

    gameswf::render_handler* handler = gameswf::get_render_handler();
    if (handler) {
        delete handler;
        gameswf::set_render_handler(0);
    }
    gameswf::clears_tag_loaders();
    gameswf::clear_shared_libs();
    gameswf::clear_standard_fnames();
    gameswf::clear_standard_method_map();
    gameswf::clear_standard_property_map();
    gameswf::clear_disasm();
}

void RenderFX::DestroyContext(gameswf::player_context* context)
{
    delete context;
}

void RenderFX::ClearGlyphTextureCaches(gameswf::player_context* context)
{
    if (!context)
        context = s_default_context;

    if (context->outlineGlyphs && context->outlineGlyphs->cache)
        context->outlineGlyphs->cache->reset();
    if (context->bitmapGlyphs && context->bitmapGlyphs->cache)
        context->bitmapGlyphs->cache->reset();
}

void RenderFX::PreRender()
{
    DisplayRoot root(player->get_root());
    gameswf::filter_engine* engine = gameswf::filter_engine::s_instance;
    if (!engine)
        return;
    engine->run(root.get());
}

void RenderFX::SetBounds(int left, int top, int right, int bottom)
{
    DisplayRoot root(player->get_root());
    _ZN7gameswf4root18set_display_boundsEiiii(root.get(), left, top, right, bottom);
}

void RenderFX::SetViewport(int x, int y, int width, int height)
{
    DisplayRoot root(player->get_root());
    _ZN7gameswf4root20set_display_viewportEiiii(root.get(), x, y, width, height);
}

void RenderFX::BeginDisplay()
{
    DisplayRoot root(player->get_root());
    _ZN7gameswf4root13begin_displayEv(root.get());
}

void RenderFX::Render()
{
    DisplayRoot root(player->get_root());
    _ZN7gameswf4root7displayEv(root.get());
}

void RenderFX::EndDisplay()
{
    DisplayRoot root(player->get_root());
    _ZN7gameswf4root11end_displayEv(root.get());
}

static const char swfReadMode[] = "rb";

gameswf::tu_file* file_opener(const char* name)
{
    return new (swf::DefaultMemHint) gameswf::tu_file(name, swfReadMode);
}

void fs_callback(gameswf::character*, const char*, const char*)
{
}

void fscommand_callback_handler(gameswf::character* character, const char* command, const char* args)
{
    CharacterMovie& state = *reinterpret_cast<CharacterMovie*>(character);
    MovieRenderFX* movie = state.movie;
    if (movie) {
        MovieWeakReference* reference = state.reference;
        // Use the field address so GCC retains the separate reference guard.
        const unsigned int aliveAddress = reinterpret_cast<unsigned int>(reference) +
            __builtin_offsetof(MovieWeakReference, alive);
        if (!*reinterpret_cast<const bool*>(aliveAddress)) {
            if (reference) {
                if (--reference->references == 0)
                    delete reference;
                state.reference = 0;
            }
            state.movie = 0;
            movie = 0;
        }
    }
    movie->renderFX->FSCommand(command, args);
}

bool RenderFX::EventListener::CanHandleEvent(Event&)
{
    return true;
}

void RenderFX::FSCommand(const char* command, const char* args)
{
    EventListener* listener = this->listener;
    if (listener)
        listener->OnFSCommand(command, args);
}

void RenderFX::Unload()
{
    gameswf::render_handler* handler = gameswf::get_render_handler();
    if (handler)
        renderHandlerMethods(handler).reset(handler);

    root.set_ref(0);
    player.set_ref(0);
    SetContext(0);
    for (int index = 0; index < 4; ++index)
        controllers[index].Reset();
}

bool MenuFX::CanHandleEvent(RenderFX::Event& event)
{
    if (stateStack.size > 0)
        return GetStateHandler(event.character)->CanHandleEvent(event);
    return true;
}

void MenuFX::OnEvent(RenderFX::Event& event)
{
    if (stateStack.size > 0)
        GetStateHandler(event.character)->OnEvent(event);
}

MenuFX::State* MenuFX::GetState(const char* name)
{
    for (int index = 0; index < registeredStates.size; ++index) {
        State* state = registeredStates.elements[index];
        if (strcmp(state->name, name) == 0)
            return state;
    }
    return 0;
}

#if defined(__APPLE__)
extern "C" gameswf::as_object* _ZN7gameswf9as_object11find_targetERKNS_8as_valueE(void* object, const gameswf::IPadValue& path);
gameswf::character* RenderFX::Find(const char* name)
{
    gameswf::character* result = Find(name, context);
    if (result)
        return result;

    result = Find(name, reinterpret_cast<gameswf::character*>(
        reinterpret_cast<FlashCharacterRoot*>(root.get())->flashRoot));
    if (result)
        return result;

    gameswf::as_object* movie = root.get()->get_root_movie();
    gameswf::as_object* target = _ZN7gameswf9as_object11find_targetERKNS_8as_valueE(
        movie, gameswf::IPadValue(name));
    gameswf::character* character = reinterpret_cast<gameswf::character*>(target);
    if (character && animationMethods(character).is(character, 1))
        result = character;
    return result;
}
#else
gameswf::character* RenderFX::Find(const char* name)
{
    gameswf::character* result = Find(name, context);
    if (result)
        return result;

    result = Find(name, reinterpret_cast<gameswf::character*>(
        reinterpret_cast<FlashCharacterRoot*>(root.get())->flashRoot));
    if (result)
        return result;

    gameswf::as_object* target =
        root.get()->get_root_movie()->find_target(gameswf::as_value(name));
    gameswf::character* character = reinterpret_cast<gameswf::character*>(target);
    if (character && animationMethods(character).is(character, 1))
        result = character;
    return result;
}
#endif

void MenuFX::RegisterState(State* state, const char* characterName)
{
    state->menu = this;
    registeredStates.append(&state, 1);
    if (!characterName)
        characterName = state->name;
    gameswf::character* character = Find(characterName);
    state->firstCharacter.set_ref(character);
    setCharacterVisible(character, false);
    state->Create();
}

extern const char widgetButtonPrefix[] __attribute__((visibility("hidden"))) = "btn";
static const char missingMenuFormat[] = "menu %s not found";

void MenuFX::RegisterStates(State** states, int count)
{
    for (int index = 0; index < count; ++index) {
        states[index]->menu = this;
        registeredStates.append(states + index, 1);
    }
    for (int index = 0; index < count; ++index) {
        const char* name = states[index]->name;
        gameswf::character* character = Find(name);
        if (character) {
            states[index]->firstCharacter.set_ref(character);
            setCharacterVisible(character, false);
            states[index]->Create();
        } else {
            char message[32];
            sprintf(message, missingMenuFormat, name);
            message_log(message);
        }
    }

    const gameswf::array<gameswf::character*>& buttons = FindCharacters(context, widgetButtonPrefix, 0);
    for (int index = 0; index < buttons.size; ++index) {
        if (animationMethods(buttons.elements[index]).is(buttons.elements[index], 2))
            reinterpret_cast<SpriteEnabledState*>(buttons.elements[index])->enabled = true;
    }
}

void MenuFX::SetFocusDefault()
{
    const gameswf::array<gameswf::character*>& buttons = FindCharacters(context, widgetButtonPrefix, 3);
    if (buttons.size > 0)
        SetFocus(buttons.elements[0], 0);
    else
        ResetFocus(0);
}

void RenderFX::ResetFocus(int flags)
{
    SetFocus(static_cast<gameswf::character*>(0), flags);
}

extern const char widgetHideAnimation[] __attribute__((visibility("hidden"))) = "hide";
extern const char widgetShowAnimation[] __attribute__((visibility("hidden"))) = "show";

void MenuFX::SetMenu(const char* name, bool push)
{
    State* next = GetState(name);
    if (!next)
        return;

    int count = stateStack.size;
    if (count > 0) {
        --count;
        State* current = stateStack.elements[count];
        current->LostFocus();
        if (push && PlayAnim(current->firstCharacter.get(), focusOutAnimation, 0)) {
            current->unknown80 = 4;
        } else {
            if (!push)
                current->Hide();
            if (PlayAnim(current->firstCharacter.get(), widgetHideAnimation, 0))
                current->unknown80 = 2;
        }
        current->secondCharacter.set_ref(controllers[0].first.get());
    }

    if (!push)
        stateStack.resize(stateStack.size - 1);
    stateStack.append(&next, 1);
    setCharacterVisible(next->firstCharacter.get(), true);
    SetContext(next->firstCharacter.get());
    PlayAnim(next->firstCharacter.get(), widgetShowAnimation, 0);
    if (inputBehavior & 1)
        SetFocusDefault();
    next->Show();
    next->GotFocus();
    next->unknown80 = 1;
}

static const char focusInAnimation[] = "focus_in";

void MenuFX::PopMenu()
{
    topState()->LostFocus();
    topState()->Hide();
    PlayAnim(topState()->firstCharacter.get(), widgetHideAnimation, 0);
    topState()->unknown80 = 2;

    SetContext(reinterpret_cast<gameswf::character*>(
        reinterpret_cast<FlashCharacterRoot*>(root.get())->flashRoot));
    stateStack.resize(stateStack.size - 1);
    if (stateStack.size > 0) {
        setCharacterVisible(topState()->firstCharacter.get(), true);
        SetContext(topState()->firstCharacter.get());
        if (!PlayAnim(topState()->firstCharacter.get(), focusInAnimation, 0))
            PlayAnim(topState()->firstCharacter.get(), widgetShowAnimation, 0);
        if ((inputBehavior & 1) && topState()->secondCharacter.get()) {
            ResetFocus(0);
            SetFocus(topState()->secondCharacter.get(), 0);
        }
        topState()->GotFocus();
        topState()->unknown80 = 3;
    }
}

void MenuFX::SwitchMenu(const char* name)
{
    SetMenu(name, false);
}

void MenuFX::PushMenu(const char* name)
{
    SetMenu(name, true);
}

void MenuFX::Unload()
{
    RenderFX::Unload();
    registeredStates.resize(0);
    stateStack.resize(0);
}

void MenuFX::PopAll()
{
    if (stateStack.size > 0) {
        do {
            int index = stateStack.size;
            --index;
            stateStack.elements[index]->Hide();
            index = stateStack.size;
            --index;
            stateStack.elements[index]->unknown80 = 2;
            stateStack.resize(stateStack.size - 1);
        } while (stateStack.size > 0);
    }
    SetContext(reinterpret_cast<gameswf::character*>(
        reinterpret_cast<FlashCharacterRoot*>(root.get())->flashRoot));
}

void MenuFX::Update(int elapsed, bool render)
{
    RenderFX::Update(elapsed, render);
    if (stateStack.size > 0)
        topState()->Update(elapsed);

    for (int index = 0; index < registeredStates.size; ++index) {
        State* state = registeredStates.elements[index];
        if (state->unknown80 != 2 ||
            getCharacterPlayState(state->firstCharacter.get()) != 1 ||
            !isCharacterVisible(registeredStates.elements[index]->firstCharacter.get()))
            continue;

        for (int controller = 0; controller < 4; ++controller) {
            if (controllers[controller].fourth.get())
                goto nextState;
        }
        setCharacterVisible(registeredStates.elements[index]->firstCharacter.get(), false);
    nextState:
        ;
    }
}

void MenuFX::OnFSCommand(const char* command, const char* args)
{
    int count = stateStack.size;
    if (count > 0) {
        --count;
        stateStack.elements[count]->OnFSCommand(command, args);
    }
}

MenuFX::State* MenuFX::GetCurrentState()
{
    int count = stateStack.size;
    if (count <= 0)
        return 0;
    --count;
    return stateStack.elements[count];
}

bool MenuFX::IsStateInStack(State* state)
{
    for (int index = 0; index < stateStack.size; ++index) {
        if (stateStack.elements[index] == state)
            return true;
    }
    return false;
}

void RenderFX::SetEventListener(EventListener* listener)
{
    this->listener = listener;
}

inline RenderFX::Controller::Controller()
#if defined(__APPLE__)
    : unknown12(0), enabled(true)
{
}
#else
    : unknown12(0)
{
    unknown4 = 0.0f;
    unknown0 = 0.0f;
    unknown8 = 0.0f;
    enabled = true;
    Reset();
}
#endif

RenderFX::RenderFX()
    : unknown16(false), context(0),
      inputBehavior(0), listener(0)
{
}

MenuFX::MenuFX() : unknown220(false), unknown236(false)
{
    SetEventListener(this);
}

MenuFX::~MenuFX()
{
}

RenderFX::~RenderFX()
{
    Unload();
}

#if !defined(__APPLE__)
void RenderFX::Controller::Reset()
{
    first.set_ref(0);
    second.set_ref(0);
    third.set_ref(0);
    fourth.set_ref(0);
    fifth.set_ref(0);
}

RenderFX::Controller::~Controller()
{
}
#endif

void RenderFX::SetControllerEnabled(int index, bool enabled)
{
    controllers[index].enabled = enabled;
}

void RenderFX::SetInputBehavior(int behavior)
{
    inputBehavior = behavior;
}

void RenderFX::SetContext(gameswf::character* character)
{
    context = character;
}

gameswf::root* RenderFX::GetRoot() const
{
    return root.get();
}

gameswf::root* RenderFX::GetFlashRoot() const
{
    return reinterpret_cast<const FlashCharacterRoot*>(root.get())->flashRoot;
}

void RenderFX::SetTextBufferingEnabled(bool enabled)
{
    reinterpret_cast<FlashCharacterRoot*>(root.get())->textBufferingEnabled = enabled;
}

#if defined(__APPLE__)
bool RenderFX::GotoFrame(gameswf::character* character, const char* label, bool play)
{
    if (character && animationMethods(character).is(character, 2) && animationMethods(character).gotoLabeledFrame(character, label)) {
        animationMethods(character).setPlayState(character, !play);
        return true;
    }
    return false;
}
#else
bool RenderFX::GotoFrame(gameswf::character* character, const char* label, bool play)
{
    if (!character || !animationMethods(character).is(character, 2))
        return false;
    if (!animationMethods(character).gotoLabeledFrame(character, label))
        return false;
    animationMethods(character).setPlayState(character, !play);
    return true;
}
#endif

bool RenderFX::PlayAnim(gameswf::character* character, const char* label, int)
{
    return GotoFrame(character, label, true);
}

void RenderFX::SetEnabled(gameswf::character* character, bool enabled)
{
    if (!character || !animationMethods(character).is(character, 2))
        return;

    SpriteEnabledState& sprite = *reinterpret_cast<SpriteEnabledState*>(character);
    if (sprite.enabled != enabled) {
        if (enabled) {
            if (!PlayAnim(character, activateAnimation, 0))
                PlayAnim(character, focusOutAnimation, 0);
        } else {
            PlayAnim(character, disabledAnimation, 0);
        }
    }
    sprite.enabled = enabled;
}

void RenderFX::GotoFrame(gameswf::character* character, int frame, bool play)
{
    if (character && animationMethods(character).is(character, 2)) {
        animationMethods(character).gotoFrame(character, frame);
        animationMethods(character).setPlayState(character, !play);
    }
}

const gameswf::array<gameswf::character*>& RenderFX::FindCharacters(
    gameswf::character* parent, const char* name, int flags)
{
    gameswf::array<gameswf::character*>& matches =
        this->matches;
    matches.resize(0);
    CollectCharacters(parent, name, flags);
    return matches;
}

#if defined(__APPLE__)
// The iPad build expands GotoFrame(character*, int, bool) here.
void RenderFX::GotoFrame(const char* characterName, int frame, bool play)
{
    gameswf::character* character = Find(characterName);
    if (character && animationMethods(character).is(character, 2)) {
        animationMethods(character).gotoFrame(character, frame);
        animationMethods(character).setPlayState(character, !play);
    }
}
#else
void RenderFX::GotoFrame(const char* characterName, int frame, bool play)
{
    gameswf::character* character = Find(characterName);
    if (character)
        GotoFrame(character, frame, play);
}
#endif

#if defined(__APPLE__)
// The iPad build expands GotoFrame(character*, const char*, bool) here.
void RenderFX::GotoFrame(const char* characterName, const char* label, bool play)
{
    gameswf::character* character = Find(characterName);
    if (character && animationMethods(character).is(character, 2)
        && animationMethods(character).gotoLabeledFrame(character, label))
        animationMethods(character).setPlayState(character, !play);
}
bool RenderFX::PlayAnim(const char* characterName, const char* label, int)
{
    return GotoFrame(Find(characterName), label, true);
}
#else
bool RenderFX::GotoFrame(const char* characterName, const char* label, bool play)
{
    return GotoFrame(Find(characterName), label, play);
}

bool RenderFX::PlayAnim(const char* characterName, const char* label, int)
{
    return GotoFrame(characterName, label, true);
}
#endif

void RenderFX::SetEnabled(const char* characterName, bool enabled)
{
    SetEnabled(Find(characterName), enabled);
}

void RenderFX::SetVisible(const char* characterName, bool visible)
{
    gameswf::character* character = Find(characterName);
    if (character)
        setCharacterVisible(character, visible);
}

int RenderFX::GetFrameCount(gameswf::character* character)
{
    if (character && animationMethods(character).is(character, 2))
        return animationMethods(character).getFrameCount(character);
    return 0;
}

bool RenderFX::IsAnimOver(gameswf::character* character)
{
    if (!character || !animationMethods(character).is(character, 2))
        return false;

    // Retail queries both frames before repeating the calls for the comparison.
    animationMethods(character).getCurrentFrame(character);
    animationMethods(character).getFrameCount(character);
    const int current = animationMethods(character).getCurrentFrame(character);
    return current >= animationMethods(character).getFrameCount(character) - 1;
}

bool RenderFX::RegisterDisplayCallback(gameswf::character* character,
                                       void (*callback)(gameswf::render_state&, void*), void* context)
{
    if (!character)
        return false;
    animationMethods(character).registerDisplayCallback(character, callback, context);
    return true;
}

const char* RenderFX::GetText(gameswf::character* character)
{
    if (character && animationMethods(character).is(character, 30))
        return reinterpret_cast<const EditTextStorage*>(character)->text.c_str();
    return 0;
}

bool RenderFX::RegisterDisplayCallback(const char* characterName, void (*callback)(gameswf::render_state&, void*), void* context)
{
    return RegisterDisplayCallback(Find(characterName), callback, context);
}

bool RenderFX::IsAnimOver(const char* characterName)
{
    gameswf::character* character = Find(characterName);
    return character ? IsAnimOver(character) : 0;
}

int RenderFX::GetFrameCount(const char* characterName)
{
    gameswf::character* character = Find(characterName);
    return character ? GetFrameCount(character) : 0;
}

const char* RenderFX::GetText(const char* characterName)
{
    return GetText(Find(characterName));
}

float RenderFX::GetAlpha(gameswf::character* character) const
{
    return character ? reinterpret_cast<const CharacterTransform*>(character)->color.channels[3][0] : 0.0f;
}

void RenderFX::SetPosition(gameswf::character* character, int x, int y)
{
    if (!character)
        return;

    CharacterTransform* transform = reinterpret_cast<CharacterTransform*>(character);
    gameswf::matrix* original = &transform->placement;
    gameswf::matrix placement;
    placement.concatenate_translation(20.0f * x, 20.0f * y);
    placement.set_scale_rotation(original->get_x_scale(), original->get_y_scale(),
                                 original->get_rotation());
#if defined(__APPLE__)
    // iPad: a typed copy, so the flag store may move between its words.
    *original = placement;
    transform->hasPlacement = true;
#else
    memcpy(original, &placement, sizeof(placement));
    transform->hasPlacement = true;
#endif
}

void RenderFX::SetColorFilter(gameswf::character* character, int filter, unsigned int color)
{
    if (!character || filter < 0)
        return;

    CharacterFilters& filters = *reinterpret_cast<CharacterFilters*>(character);
    if (filter >= filters.count)
        return;

    ColorFilterEntry& entry = filters.filters[filter];
    if (entry.type == 0 || entry.type == 2) {
        entry.color[1] = color >> 8;
        entry.color[2] = color >> 16;
        entry.color[0] = color;
        entry.color[3] = color >> 24;
    }
}

void RenderFX::SetAlpha(const char* characterName, float alpha)
{
    gameswf::character* character = Find(characterName);
    if (character) {
        gameswf::cxform color = gameswf::cxform::identity;
        color.channels[3][0] = finiteColor(alpha);
        CharacterTransform& transform = *reinterpret_cast<CharacterTransform*>(character);
        transform.color = color;
        transform.hasColor = true;
    }
}

void RenderFX::SetPosition(const char* characterName, int x, int y)
{
    SetPosition(Find(characterName), x, y);
}

void RenderFX::SetColorFilter(const char* characterName, int filter, unsigned int color)
{
    SetColorFilter(Find(characterName), filter, color);
}

void RenderFX::SetColorTransform(const char* characterName, unsigned int multiply, unsigned int add)
{
    SetColorTransform(Find(characterName), multiply, add);
}

void RenderFX::SetText(gameswf::character* character, const char* text, bool option)
{
    if (character && animationMethods(character).is(character, 30)) {
        gameswf::tu_string value(text);
        reinterpret_cast<gameswf::edit_text_character*>(character)->set_text_value(value, option);
    }
}

void RenderFX::SetText(const char* characterName, const char* text, bool option)
{
#if defined(__APPLE__)
    // iPad: the character form's body is written out here.
    gameswf::character* character = Find(characterName);
    if (character && animationMethods(character).is(character, 30)) {
        gameswf::tu_string value(text);
        reinterpret_cast<gameswf::edit_text_character*>(character)->set_text_value(value, option);
    }
#else
    SetText(Find(characterName), text, option);
#endif
}

static char s_stringBuffer[8192];

void RenderFX::FormatHTML(const char* characterName, const char* format, ...)
{
    __builtin_va_list arguments;
    __builtin_va_start(arguments, format);
    vsprintf(s_stringBuffer, format, arguments);
    __builtin_va_end(arguments);
#if defined(__APPLE__)
    // iPad: SetText(const char*)'s Android body, written out.
    SetText(Find(characterName), s_stringBuffer, true);
#else
    SetText(characterName, s_stringBuffer, true);
#endif
}

void RenderFX::FormatText(const char* characterName, const char* format, ...)
{
    __builtin_va_list arguments;
    __builtin_va_start(arguments, format);
    vsprintf(s_stringBuffer, format, arguments);
    __builtin_va_end(arguments);
#if defined(__APPLE__)
    // iPad: SetText(const char*)'s Android body, written out.
    SetText(Find(characterName), s_stringBuffer, false);
#else
    SetText(characterName, s_stringBuffer, false);
#endif
}

void RenderFX::FormatHTML(gameswf::character* character, const char* format, ...)
{
    __builtin_va_list arguments;
    __builtin_va_start(arguments, format);
    vsprintf(s_stringBuffer, format, arguments);
    __builtin_va_end(arguments);
    SetText(character, s_stringBuffer, true);
}

void RenderFX::FormatText(gameswf::character* character, const char* format, ...)
{
    __builtin_va_list arguments;
    __builtin_va_start(arguments, format);
    vsprintf(s_stringBuffer, format, arguments);
    __builtin_va_end(arguments);
    SetText(character, s_stringBuffer, false);
}

void RenderFX::SetCursor(const char* characterName, int index)
{
    gameswf::character* character = Find(characterName);
    controllers[index].third.set_ref(character);
}

bool RenderFX::InvokeASCallback(const char* characterName, const char* callback)
{
    return InvokeASCallback(Find(characterName), callback);
}

void RenderFX::SetFocus(const char* characterName, int flags)
{
    SetFocus(Find(characterName), flags);
}

RenderFX::SearchIndex* RenderFX::GetSearchIndex()
{
    searchIndex.Init(*this);
    return &searchIndex;
}

static const char deprecatedInitialize[] =
    "RenderFX::Initialize(irr::video::IVideoDriver* videoDriver) deprecated. "
    "Use RenderFX::Initialize(InitializationParameters& parameters) instead.\n";

void RenderFX::Initialize(irr::video::IVideoDriver* driver)
{
    gameswf::log_msg(deprecatedInitialize);
    InitializationParameters parameters;
    parameters.textureLoader = 0;
    parameters.glyphOption = true;
    parameters.outlineWidth = 0;
    parameters.bitmapWidth = 0;
    parameters.driver = driver;
    parameters.bitmapHeight = 0;
    parameters.outlineHeight = 0;
    Initialize(parameters);
}

namespace gameswf {
int decode_next_unicode_character(const char** text);

template <>
class array<unsigned short> {
public:
    array() : elements(0), size(0), capacity(0), unknown12(false) {}
#if defined(__APPLE__)
    // iPad: the same inline container.h members as the general template.
    ~array()
    {
        resize(0);
        reserve(0);
    }
    void resize(int newSize)
    {
        const int oldSize = size;
        if (newSize != 0 && newSize > capacity)
            reserve(newSize + (newSize >> 1));
        // Leaving from the middle keeps the element-address operands in retail order.
        int index = oldSize;
        for (;;) {
            if (index >= newSize)
                break;
            new (elements + index++) unsigned short();
        }
        size = newSize;
    }
    void reserve(int newCapacity)
    {
        if (unknown12)
            return;
        const int oldCapacity = capacity;
        capacity = newCapacity;
        if (newCapacity == 0) {
            if (elements)
                SwfFree(elements);
            elements = 0;
        } else if (elements == 0) {
            elements = static_cast<unsigned short*>(SwfAlloc(newCapacity * sizeof(unsigned short), swf::DefaultMemHint));
        } else {
            elements = static_cast<unsigned short*>(SwfRealloc(
                elements, newCapacity * sizeof(unsigned short), oldCapacity * sizeof(unsigned short), swf::DefaultMemHint));
        }
    }
#else
    ~array() { release_buffer(); }
    void resize(int size) __attribute__((weak));
#endif
    void release_buffer() __attribute__((weak));

    unsigned short* elements;
    int size;
    int capacity;
    bool unknown12;
};
}

#if defined(__APPLE__)
int RenderFX::PreloadGlyphs(const char* text, const char* fontName, int size,
                            bool bold, bool italic, gameswf::filter* filter)
{
    gameswf::array<unsigned short> glyphs;
    // The chain of copies emits no code; it shifts SSA version numbers, which order the operands of the element address.
    struct FontRequest { const char* name; int size; };
    const FontRequest request0 = {fontName, size};
    const FontRequest request1 = request0, request2 = request1, request3 = request2, request4 = request3,
                      request5 = request4, request6 = request5, request7 = request6, request8 = request7,
                      request9 = request8, request10 = request9, request11 = request10, request12 = request11,
                      request13 = request12, request14 = request13, request15 = request14, request16 = request15,
                      request17 = request16;
    // The end flag lets GCC test the loop at the bottom, as retail does.
    struct EndFlag { bool value; } ended = {false};
    while (!ended.value) {
        const int codePoint = gameswf::decode_next_unicode_character(&text);
        if (codePoint) {
            const int index = glyphs.size;
            glyphs.resize(index + 1);
            // Two more no-code copies, for the same version numbering.
            struct Code { int value; } code0 = {codePoint};
            const Code code1 = code0;
            glyphs.elements[index] = code1.value;
        } else {
            ended.value = true;
        }
    }
    if (glyphs.size > 0)
        return PreloadGlyphs(glyphs.elements, glyphs.size, request17.name, request17.size, bold, italic, filter);
    return 0;
}
#else
int RenderFX::PreloadGlyphs(const char* text, const char* fontName, int size,
                            bool bold, bool italic, gameswf::filter* filter)
{
    gameswf::array<unsigned short> glyphs;
    while (int codePoint = gameswf::decode_next_unicode_character(&text)) {
        const int index = glyphs.size;
        glyphs.resize(index + 1);
        glyphs.elements[index] = codePoint;
    }
    if (glyphs.size > 0)
        return PreloadGlyphs(glyphs.elements, glyphs.size, fontName, size, bold, italic, filter);
    return 0;
}
#endif

namespace {
// Observed root-movie character pointer at +16 of the native root.
struct PreloadRootFields {
    unsigned char prefix[16];
    gameswf::character* rootCharacter;
};
// Observed RenderFX root smart pointer at +28; no full RenderFX layout is implied.
struct PreloadMovieFields {
    unsigned char prefix[28];
    PreloadRootFields* root;
};
// Retail glyph filter records are 44 bytes; filter internals remain native.
struct PreloadFilterRecord {
    unsigned char bytes[44];
};
// Observed retail font fields read when preloading text glyphs.
struct PreloadFontFields {
    unsigned char prefix[48];
    gameswf::tu_string name;
    const gameswf::tu_string& get_name() const { return name; }
    unsigned char unknown64[8];
    bool italic;
    bool bold;
};
// Observed retail edit-text fields read when preloading text glyphs.
struct PreloadTextFields {
    unsigned char prefix[MENUFX_CHARACTER_OFFSET(284)];
    gameswf::array<PreloadFilterRecord> filters;
    unsigned char unknown296[88];
    gameswf::tu_string text;
    unsigned char unknown400[40];
    float textHeight;
    PreloadFontFields* font;
};
inline gameswf::character* preloadRootCharacter(RenderFX* movie)
{
    return reinterpret_cast<PreloadMovieFields*>(movie)->root->rootCharacter;
}
inline gameswf::filter* preloadFilter(PreloadTextFields* text, int index)
{
    return reinterpret_cast<gameswf::filter*>(&text->filters.elements[index]);
}
inline gameswf::character* preloadCharacter(const gameswf::array<gameswf::character*>& characters, int index)
{
    return characters.elements[index];
}
}

#if defined(__APPLE__)
extern "C" int _ZN8RenderFX13PreloadGlyphsEv(RenderFX* movie)
{
    const gameswf::array<gameswf::character*>& characters = movie->FindCharacters(
        preloadRootCharacter(movie), 0, 0);
    for (int i = 0; i < characters.size; ++i) {
        if (animationMethods(characters.elements[i]).is(characters.elements[i], 30)) {
            PreloadTextFields* text = reinterpret_cast<PreloadTextFields*>(preloadCharacter(characters, i));
            for (int j = 0; j < text->filters.size; ++j) {
                const int offset = j * sizeof(PreloadFilterRecord);
                gameswf::filter* filter = reinterpret_cast<gameswf::filter*>(offset + reinterpret_cast<unsigned int>(text->filters.elements));
                movie->PreloadGlyphs(text->text.c_str(), text->font->get_name().c_str(), (int)(text->textHeight / 20.0f),
                                     text->font->bold, text->font->italic, filter);
            }
            movie->PreloadGlyphs(text->text.c_str(), text->font->get_name().c_str(), (int)(text->textHeight / 20.0f),
                                 text->font->bold, text->font->italic, 0);
        }
    }
    return 1;
}
#else
extern "C" int _ZN8RenderFX13PreloadGlyphsEv(RenderFX* movie)
{
    const gameswf::array<gameswf::character*>& characters = movie->FindCharacters(
        preloadRootCharacter(movie), 0, 0);
    for (int i = 0; i < characters.size; ++i) {
        if (animationMethods(characters.elements[i]).is(characters.elements[i], 30)) {
            PreloadTextFields* text = reinterpret_cast<PreloadTextFields*>(preloadCharacter(characters, i));
            for (int j = 0; j < text->filters.size; ++j) {
                gameswf::filter* filter = preloadFilter(text, j);
                movie->PreloadGlyphs(text->text.c_str(), text->font->name.c_str(), (int)(text->textHeight / 20.0f),
                                     text->font->bold, text->font->italic, filter);
            }
            movie->PreloadGlyphs(text->text.c_str(), text->font->name.c_str(), (int)(text->textHeight / 20.0f),
                                 text->font->bold, text->font->italic, 0);
        }
    }
    return 1;
}
#endif

namespace gameswf {

class bitmap_info;

namespace render {
bitmap_info* create_bitmap_info_texture(irr::video::ITexture* texture);
}

class character_def {
    unsigned char storage[32];
};

class bitmap_character : public character_def {
public:
    bitmap_character(player* owner, bitmap_info* bitmap) __attribute__((long_call));

private:
    bitmap_info* bitmap;
};

struct player_weak_ptr {
    struct proxy_ptr {
        MovieWeakReference* value;

        void clear()
        {
            if (value) {
                MovieWeakReference* previous = value;
                if (--previous->references == 0)
                    delete previous;
                value = 0;
            }
        }
    };

    mutable proxy_ptr proxy;
    mutable player* owner;

    void check_proxy() const
    {
        if (!owner)
            return;
        const unsigned int aliveAddress = reinterpret_cast<unsigned int>(proxy.value) +
            __builtin_offsetof(MovieWeakReference, alive);
        if (!*reinterpret_cast<const bool*>(aliveAddress)) {
            proxy.clear();
            owner = 0;
        }
    }

    player* get() const
    {
        check_proxy();
        return owner;
    }
};

struct character_texture_fields {
    struct VTable {
        void (*beforeReplaceMe[40])();
        void (*replaceMe)(character*, character_def*);
    };

    const VTable* methods;
    unsigned char unknown4[108];
    player_weak_ptr playerReference;
};

} // namespace gameswf

void RenderFX::SetTexture(const char* name, irr::video::ITexture* texture)
{
    gameswf::character* character = Find(name);
    if (!character)
        return;
    gameswf::bitmap_info* bitmap = gameswf::render::create_bitmap_info_texture(texture);
    gameswf::character_texture_fields& fields =
        *reinterpret_cast<gameswf::character_texture_fields*>(character);
    gameswf::player* owner = fields.playerReference.get();
    gameswf::bitmap_character* replacement = new (swf::DefaultMemHint) gameswf::bitmap_character(owner, bitmap);
    fields.methods->replaceMe(character, replacement);
}

void RenderFX::SetMember(const char* characterName, const char* member, int value)
{
    gameswf::as_value memberValue(value);
    SetMember(characterName, member, memberValue);
}

namespace gameswf {
class as_environment {
public:
    void set_local(const tu_string& name, const as_value& value);
};
}

void RenderFX::SetLocalVariable(const char* characterName, const char* variable, gameswf::as_value& value)
{
    gameswf::tu_string variableName(variable);
    gameswf::character* found = Find(characterName);
    gameswf::as_object* object = reinterpret_cast<gameswf::as_object*>(found);
    if (!found)
        object = root.get()->get_root_movie()->find_target(gameswf::as_value(characterName));

    gameswf::character* character = reinterpret_cast<gameswf::character*>(object);
    if (character && animationMethods(character).is(character, 2)) {
        gameswf::as_environment* environment = reinterpret_cast<gameswf::as_environment*>(
            reinterpret_cast<unsigned char*>(character) + 0x1c0);
        environment->set_local(variableName, value);
    }
}


void RenderFX::SetMember(const char* characterName, const char* member, const char* value)
{
    gameswf::as_value memberValue(value);
    SetMember(characterName, member, memberValue);
}


extern "C" {
const gameswf::matrix& _ZN7gameswf9character16get_world_matrixEv(gameswf::character* character);
}
gameswf::point GetLocalPosition(gameswf::character* character, float x, float y)
{
    gameswf::point input(x * 20.0f, y * 20.0f);
    gameswf::point result;
    gameswf::matrix world = _ZN7gameswf9character16get_world_matrixEv(character);
    gameswf::matrix inverse;
    inverse.set_inverse(world);
    inverse.transform(&result, input);
    return result;
}

bool CanHandleMouseEvent(gameswf::character* character);
bool sprite_can_handle_mouse_event_callback(gameswf::character* character)
{
    return CanHandleMouseEvent(character);
}

namespace {
inline void applyCharacterColor(gameswf::character* character, const gameswf::cxform& color)
{
    CharacterTransform& target = *reinterpret_cast<CharacterTransform*>(character);
    target.color = color;
    target.hasColor = true;
}
}

void RenderFX::SetColorTransform(gameswf::character* character, unsigned int multiply, unsigned int add)
{
    if (!character)
        return;
    gameswf::cxform color;
    color.channels[0][0] = finiteColor(static_cast<float>((multiply >> 16) & 255u) / 255.0f);
    color.channels[1][0] = finiteColor(static_cast<float>((multiply >> 8) & 255u) / 255.0f);
    color.channels[2][0] = finiteColor(static_cast<float>(multiply & 255u) / 255.0f);
    color.channels[3][0] = finiteColor(static_cast<float>(multiply >> 24) / 255.0f);
    color.channels[0][1] = finiteColor(static_cast<float>((add >> 16) & 255u));
    color.channels[1][1] = finiteColor(static_cast<float>((add >> 8) & 255u));
    color.channels[2][1] = finiteColor(static_cast<float>(add & 255u));
    color.channels[3][1] = finiteColor(static_cast<float>(add >> 24));
    applyCharacterColor(character, color);
}


class RenderFX::SearchIndex::Entry {
public:
    gameswf::character* character;
    char path[256];
};

namespace gameswf {
template <>
class array<RenderFX::SearchIndex::Entry> {
public:
    array() : elements(0), size(0), capacity(0), unknown12(false) {}
#if defined(__APPLE__)
    // iPad: the same inline container.h members as the general template.
    ~array()
    {
        resize(0);
        reserve(0);
    }
    void resize(int newSize)
    {
        const int oldSize = size;
        if (newSize != 0 && newSize > capacity)
            reserve(newSize + (newSize >> 1));
        for (int index = oldSize; index < newSize; ++index)
            new (elements + index) RenderFX::SearchIndex::Entry();
        size = newSize;
    }
    void reserve(int newCapacity)
    {
        if (unknown12)
            return;
        const int oldCapacity = capacity;
        capacity = newCapacity;
        if (newCapacity == 0) {
            if (elements)
                SwfFree(elements);
            elements = 0;
        } else if (elements == 0) {
            elements = static_cast<RenderFX::SearchIndex::Entry*>(
                SwfAlloc(newCapacity * sizeof(RenderFX::SearchIndex::Entry), swf::DefaultMemHint));
        } else {
            elements = static_cast<RenderFX::SearchIndex::Entry*>(
                SwfRealloc(elements, newCapacity * sizeof(RenderFX::SearchIndex::Entry),
                           oldCapacity * sizeof(RenderFX::SearchIndex::Entry), swf::DefaultMemHint));
        }
    }
#else
    ~array() { release_buffer(); }
    void release_buffer() __attribute__((long_call));
    void resize(int size) __attribute__((weak, long_call));
#endif
    void push_back(const RenderFX::SearchIndex::Entry& value)
    {
        const int index = size;
        resize(index + 1);
        elements[index] = value;
    }
    RenderFX::SearchIndex::Entry* elements;
    int size;
    int capacity;
    bool unknown12;
};
}

typedef gameswf::array<RenderFX::SearchIndex::Entry>* SearchEntryList;
extern "C" void _ZN7gameswf4hashINS_9tu_stringEPNS_5arrayIN8RenderFX11SearchIndex5EntryEEENS_19string_hash_functorIS1_EEE5clearEv(
    void* hash) __attribute__((long_call));

namespace {
// container.h hash iterator view over the SearchIndex entries table.
struct SearchHashEntry {
    int m_next_in_chain;
    unsigned int m_hash_value;
    unsigned char key[16];
    SearchEntryList second;
    bool is_empty() const { return m_next_in_chain == -2 || m_hash_value == 0xFFFFFFFFu; }
};
struct SearchHashTable {
    int m_entry_count;
    int m_size_mask;
};
struct SearchHash {
    SearchHashTable* m_table;
    SearchHashEntry& E(int index) { return *(reinterpret_cast<SearchHashEntry*>(m_table + 1) + index); }
};
struct SearchHashIterator {
    SearchHash* m_hash;
    int m_index;
    SearchHashIterator(SearchHash* hash, int index) : m_hash(hash), m_index(index) {}
    SearchHashEntry& operator*() const { return m_hash->E(m_index); }
    SearchHashEntry* operator->() const { return &m_hash->E(m_index); }
    void operator++()
    {
        const int mask = m_hash->m_table->m_size_mask;
        const int index = m_index;
        if (mask >= index) {
            m_index++;
            while (m_index <= m_hash->m_table->m_size_mask && m_hash->E(m_index).is_empty())
                m_index++;
        }
    }
    bool is_end() const
    {
        if (m_hash == 0 || m_hash->m_table == 0)
            return true;
        const int mask = m_hash->m_table->m_size_mask;
        const int index = m_index;
        return mask < index;
    }
    bool operator==(const SearchHashIterator& it) const
    {
        if (is_end() && it.is_end())
            return true;
        return m_hash == it.m_hash && m_index == it.m_index;
    }
    bool operator!=(const SearchHashIterator& it) const { return !(*this == it); }
};
inline SearchHashIterator searchBegin(SearchHash* hash)
{
    if (hash->m_table == 0)
        return SearchHashIterator(0, 0);
    int i0 = 0;
    while (i0 <= hash->m_table->m_size_mask && hash->E(i0).is_empty())
        i0++;
    return SearchHashIterator(hash, i0);
}
inline SearchHashIterator searchEnd() { return SearchHashIterator(0, 0); }
}

extern "C" char* strcat(char* destination, const char* source);

namespace {
struct SearchWeakProxy {
    int references;
    bool alive;
};

struct SearchCharacterFields {
    unsigned char unknown0[128];
    SearchWeakProxy* parentProxy;
    SearchCharacterFields* parent;
    gameswf::tu_string name;

    SearchCharacterFields* get_parent()
    {
        if (!parent)
            return 0;
        const unsigned int aliveAddress = reinterpret_cast<unsigned int>(parentProxy) +
            __builtin_offsetof(SearchWeakProxy, alive);
        if (!*reinterpret_cast<const bool*>(aliveAddress)) {
            if (parentProxy) {
                SearchWeakProxy* previous = parentProxy;
                if (--previous->references == 0)
                    delete previous;
                parentProxy = 0;
            }
            parent = 0;
        }
        return parent;
    }
};

inline SearchCharacterFields& searchFields(gameswf::character* character)
{
    return *reinterpret_cast<SearchCharacterFields*>(character);
}

inline const gameswf::tu_string& searchName(gameswf::character* character)
{
    const unsigned int address = reinterpret_cast<unsigned int>(character);
    return reinterpret_cast<const SearchCharacterFields*>(address)->name;
}
}

extern "C" void _ZN7gameswf4hashINS_9tu_stringEPNS_5arrayIN8RenderFX11SearchIndex5EntryEEENS_19string_hash_functorIS1_EEE3addERKS1_RKS7_(
    void* hash, const gameswf::tu_string& key, const SearchEntryList& value) __attribute__((long_call));

void RenderFX::SearchIndex::Init(RenderFX& owner)
{
    Clear();
    const gameswf::array<gameswf::character*>& characters = owner.FindCharacters(owner.context, 0, 4);
    for (int i = 0; i < characters.size; ++i) {
        gameswf::character* character = characters.elements[i];
        if (searchName(character).length() > 0) {
            SearchEntryList list = 0;
            const gameswf::tu_string& name = *reinterpret_cast<const gameswf::tu_string*>(reinterpret_cast<const char*>(character) + MENUFX_CHARACTER_OFFSET(136));
            const int index = entries.find_index(name);
            if (index >= 0) {
                list = reinterpret_cast<SearchHash*>(&entries)->E(index).second;
            } else {
                list = new (swf::DefaultMemHint) gameswf::array<Entry>();
                _ZN7gameswf4hashINS_9tu_stringEPNS_5arrayIN8RenderFX11SearchIndex5EntryEEENS_19string_hash_functorIS1_EEE3addERKS1_RKS7_(
                    this, name, list);
            }
            Entry entry;
            memset(&entry, 0, sizeof(entry));
            entry.character = character;
            const char* parts[32];
            int count = 0;
            for (SearchCharacterFields* part = &searchFields(entry.character); part; part = part->get_parent()) {
                if (*part->name.c_str())
                    parts[count++] = part->name.c_str();
            }
            strcpy(entry.path, "");
            while (count > 0) {
                --count;
                strcat(entry.path, parts[count]);
                if (count != 0)
                    strcat(entry.path, ".");
            }
            list->push_back(entry);
        }
    }
}

#if defined(__APPLE__)
void RenderFX::SearchIndex::Clear()
{
    typedef gameswf::hash<gameswf::tu_string, gameswf::array<Entry>*,
        gameswf::string_hash_functor<gameswf::tu_string> > Entries;
    for (Entries::iterator it = entries.begin(); it != entries.end(); ++it)
        delete it->second;
    entries.clear();
}
#else
void RenderFX::SearchIndex::Clear()
{
    SearchHash* hash = reinterpret_cast<SearchHash*>(&entries);
    for (SearchHashIterator it = searchBegin(hash); it != searchEnd(); ++it)
        delete it->second;
    _ZN7gameswf4hashINS_9tu_stringEPNS_5arrayIN8RenderFX11SearchIndex5EntryEEENS_19string_hash_functorIS1_EEE5clearEv(&entries);
}
#endif
extern "C" char* strrchr(const char*, int);

gameswf::character* RenderFX::SearchIndex::Find(const char* name)
{
    char component[128];
    const int nameLength = strlen(name);
    const char* suffix = strrchr(name, '.');
    suffix = suffix ? suffix + 1 : name;
    gameswf::tu_string key(suffix, name + nameLength - suffix);
    const int index = entries.find_index(key);
    if (index < 0)
        return 0;
    typedef gameswf::hash<gameswf::tu_string, gameswf::array<Entry>*,
        gameswf::string_hash_functor<gameswf::tu_string> > IndexHash;
    gameswf::array<Entry>* candidates =
        (reinterpret_cast<IndexHash::entry*>(entries.m_table + 1) + index)->second;
    for (int i = 0; i < candidates->size; ++i) {
        const Entry& entry = candidates->elements[i];
        const char* remainingPath = entry.path;
        const char* part = name;
        for (;;) {
            const char* end = strchr(part, '.');
            if (!end)
                end = part + nameLength;
            const int length = end - part;
            memcpy(component, part, length);
            component[length] = 0;
            const char* match = strstr(remainingPath, component);
            if (__builtin_expect(match != 0, 1)) {
                remainingPath = match + length;
                if (*remainingPath == 0)
                    return entry.character;
                part += length + 1;
            } else {
                break;
            }
        }
    }
    return 0;
}

static const char sendEventFocusIn[] WCH_SECTION(".rodata.renderfx_send_0") = "on_focus_in";
static const char sendEventFocusOut[] WCH_SECTION(".rodata.renderfx_send_1") = "on_focus_out";
static const char sendEventClicked[] WCH_SECTION(".rodata.renderfx_send_2") = "on_clicked";
static const char sendEventPress[] WCH_SECTION(".rodata.renderfx_send_4") = "onPress";
static const char sendEventRelease[] WCH_SECTION(".rodata.renderfx_send_6") = "onRelease";
static const char sendEventReleaseOutside[] WCH_SECTION(".rodata.renderfx_send_7") = "onReleaseOutside";
static const char sendEventRollOver[] WCH_SECTION(".rodata.renderfx_send_8") = "onRollOver";
static const char sendEventRollOut[] WCH_SECTION(".rodata.renderfx_send_9") = "onRollOut";

void RenderFX::SendEvent(Event& event)
{
    listener->OnEvent(event);
    if (event.consumed)
        return;
    switch (event.type) {
    case 0:
        InvokeASCallback(event.character, sendEventFocusIn);
        break;
    case 1:
        InvokeASCallback(event.character, sendEventFocusOut);
        break;
    case 2:
        InvokeASCallback(event.character, sendEventClicked);
        break;
    case 4:
        InvokeASCallback(event.character, sendEventPress);
        break;
    case 6:
        InvokeASCallback(event.character, sendEventRelease);
        break;
    case 7:
        InvokeASCallback(event.character, sendEventReleaseOutside);
        break;
    case 8:
        InvokeASCallback(event.character, sendEventRollOver);
        break;
    case 9:
        InvokeASCallback(event.character, sendEventRollOut);
        break;
    }
}

namespace {
// Only the observed root-movie pointer at +16 is exposed; no full root size.
struct ClearFontsRootFields {
    unsigned char prefix[16];
    gameswf::character* rootCharacter;
};
}

#if defined(__APPLE__)
void RenderFX::ClearFonts(gameswf::player_context* context)
{
    if (!context)
        context = s_default_context;
    if (context->outlineGlyphs)
        context->outlineGlyphs->clear();
    if (context->bitmapGlyphs)
        context->bitmapGlyphs->clear();
    for (int i = 0; i < context->movies.size; ++i) {
        RenderFX* movie = context->movies.elements[i]->renderFX;
        const gameswf::array<gameswf::character*>& characters = movie->FindCharacters(
            reinterpret_cast<ClearFontsRootFields*>(movie->root.get())->rootCharacter, 0, 0);
        for (int j = 0; j < characters.size; ++j) {
            if (animationMethods(characters.elements[j]).is(characters.elements[j], 30)) {
                gameswf::character* character = characters.elements[j];
                // Raw storage: the iPad destroys the string through its pointer.
                gameswf::tu_string* empty;
                unsigned int storage[4];
                empty = new (storage) gameswf::tu_string("");
                reinterpret_cast<gameswf::edit_text_character*>(character)->set_text_value(*reinterpret_cast<gameswf::tu_string*>(storage), false);
                empty->~tu_string();
            }
        }
    }
}
#else
void RenderFX::ClearFonts(gameswf::player_context* context)
{
    if (!context)
        context = s_default_context;
    if (context->outlineGlyphs)
        context->outlineGlyphs->clear();
    if (context->bitmapGlyphs)
        context->bitmapGlyphs->clear();
    for (int i = 0; i < context->movies.size; ++i) {
        RenderFX* movie = context->movies.elements[i]->renderFX;
        const gameswf::array<gameswf::character*>& characters = movie->FindCharacters(
            reinterpret_cast<ClearFontsRootFields*>(movie->root.get())->rootCharacter, 0, 0);
        for (int j = 0; j < characters.size; ++j) {
            if (animationMethods(characters.elements[j]).is(characters.elements[j], 30)) {
                gameswf::character* character = characters.elements[j];
                gameswf::tu_string empty(localStartupEmptyText);
                reinterpret_cast<gameswf::edit_text_character*>(character)->set_text_value(empty, false);
            }
        }
    }
}
#endif

namespace {


struct CharacterCollectionFields {
    unsigned char unknown0[MENUFX_CHARACTER_OFFSET(136)];
    gameswf::tu_string name;
    // Authentic get_name const-reference API, adapted to observed +136 view.
    const gameswf::tu_string& get_name() const { return name; }
    unsigned char unknown152[154];
    bool visible;
};

struct SpriteCollectionFields {
    unsigned char unknown0[MENUFX_CHARACTER_OFFSET(324)];
    gameswf::array<gameswf::character*> children;
};

} // namespace

void RenderFX::CollectCharacters(gameswf::character* character, const char* name, int flags)
{
    const CharacterCollectionFields& fields = *reinterpret_cast<const CharacterCollectionFields*>(character);
    bool visible = !(flags & 1) || fields.visible;
    if (animationMethods(character).is(character, 2) && (flags & 2) &&
        !reinterpret_cast<const SpriteEnabledState*>(character)->enabled)
        visible = false;
    if (!visible)
        return;

    if ((!name || strstr(const_cast<CharacterCollectionFields&>(fields).name.c_str(), name)) &&
        (!(flags & 4) || fields.get_name().size() != 0)) {
#if defined(__APPLE__)
        // iPad: container.h push_back, indexed from the new size.
        menufxPushBack(matches, character);
#else
        int index = matches.size;
        matches.resize(index + 1);
        matches.elements[index] = character;
#endif
    }

    if (animationMethods(character).is(character, 2)) {
        const gameswf::array<gameswf::character*>& children =
            reinterpret_cast<const SpriteCollectionFields*>(character)->children;
        for (int i = 0; i < children.size; ++i)
            CollectCharacters(children.elements[i], name, flags);
    }
}

namespace {

static const char foundChildFormat[] WCH_SECTION(".rodata.renderfx_found_child") =
    "Found child named %s\n";
static const char childSpriteMessage[] WCH_SECTION(".rodata.renderfx_child_sprite") =
    "child is a sprite ...";

} // namespace

void RenderFX::DBG_TraceContextInformation(gameswf::character* character)
{
    const gameswf::array<gameswf::character*>& children = FindCharacters(character, 0, 0);
    for (int i = 0; i < children.size; ++i) {
        const CharacterCollectionFields* child = reinterpret_cast<const CharacterCollectionFields*>(children.elements[i]);
        printf(foundChildFormat, child->get_name().c_str());
        gameswf::character* current = children.elements[i];
        if (animationMethods(current).is(current, 2))
            puts(childSpriteMessage);
    }
}

extern "C" const gameswf::cxform& _ZN7gameswf9character16get_world_cxformEv(gameswf::character*);

namespace {

static const char hierarchyStart[] WCH_SECTION(".rodata.renderfx_hierarchy_start") = "Hierarchy:\n";
static const char hierarchyIndent[] WCH_SECTION(".rodata.renderfx_hierarchy_indent") = "   ";
static const char hierarchyEdit[] WCH_SECTION(".rodata.renderfx_hierarchy_edit") = "%s edit: '%s' text='%s' @ 0x%x\n";
static const char hierarchyPlay[] WCH_SECTION(".rodata.renderfx_hierarchy_play") = "PLAY";
static const char hierarchyStop[] WCH_SECTION(".rodata.renderfx_hierarchy_stop") = "STOP";
static const char hierarchySprite[] WCH_SECTION(".rodata.renderfx_hierarchy_sprite") = "%s sprite: '%s' f=%d %s @ 0x%x\n";
static const char hierarchyCharacter[] WCH_SECTION(".rodata.renderfx_hierarchy_character") = "%s ch: '%s' @ 0x%x\n";

} // namespace

#if defined(__APPLE__)
// The iPad calls strcat itself; the other name keeps GCC from expanding it.
extern "C" char* appendText(char* destination, const char* source) __asm__("_strcat");
#endif
void RenderFX::TraceHierarchy(gameswf::character* character, int flags, int depth)
{
    if (!character)
        character = reinterpret_cast<gameswf::character*>(
            reinterpret_cast<const FlashCharacterRoot*>(root.get())->flashRoot);
    if (depth == 0)
        gameswf::log_msg(hierarchyStart);
    const CharacterCollectionFields& fields = *reinterpret_cast<const CharacterCollectionFields*>(character);
    if ((flags & 1) && (!fields.visible || _ZN7gameswf9character16get_world_cxformEv(character).channels[3][0] == 0.0f))
        return;

    char indent[256] = {};
    for (int i = 0; i < depth; ++i)
#if defined(__APPLE__)
        appendText(indent, hierarchyIndent);
#else
        memcpy(indent + strlen(indent), hierarchyIndent, sizeof(hierarchyIndent));
#endif

    if (animationMethods(character).is(character, 30)) {
        const char* name = fields.get_name().c_str();
        const char* text = reinterpret_cast<EditTextStorage*>(character)->text.c_str();
        gameswf::log_msg(hierarchyEdit, indent, name, text, character);
    } else if (animationMethods(character).is(character, 2)) {
        const char* name = fields.get_name().c_str();
        int frame = animationMethods(character).getCurrentFrame(character);
        int state = getCharacterPlayState(character);
        gameswf::log_msg(hierarchySprite, indent, name, frame,
                         state ? hierarchyPlay : hierarchyStop, character);
        const gameswf::array<gameswf::character*>& children =
            reinterpret_cast<const SpriteCollectionFields*>(character)->children;
        for (int i = 0; i < children.size; ++i)
            TraceHierarchy(children.elements[i], flags, depth + 1);
    } else {
        gameswf::log_msg(hierarchyCharacter, indent, fields.get_name().c_str(), character);
    }
}

template <class T>
static inline bool hasCharacter(const gameswf::smart_ptr<T>& pointer)
{
    return pointer.get() != 0;
}

void RenderFX::Update(int elapsed, bool render)
{
    DisplayRoot root(player->get_root());
    root.get()->advance(elapsed / 1000.0f, render);
    for (int index = 0; index < 4; ++index) {
        if (hasCharacter(controllers[index].fourth) && getCharacterPlayState(controllers[index].fourth.get()) == 1) {
            Event event;
            gameswf::character* character = controllers[index].fourth.get();
            event.payload.y = 0.0f;
            event.payload.x = 0.0f;
            event.payload.z = 0.0f;
            event.payload.unknown24 = 0;
            event.type = 2;
            event.character = character;
            event.characterName = reinterpret_cast<CharacterCollectionFields*>(character)->name.c_str();
            event.characterPath[0] = 0;
#if defined(__APPLE__)
            event.payload.unknown28 = 0;
#endif
            event.consumed = false;
            event.payload.controller = index;
            SendEvent(event);
            controllers[index].fourth.set_ref(0);
        }
    }
}

#if defined(__APPLE__)
void RenderFX::SetFocus(gameswf::character* character, int index)
{
    Event event;
    gameswf::character* previous = controllers[index].first.get();
    if (previous == character)
        return;
    if (previous && animationMethods(previous).is(previous, 2) &&
        reinterpret_cast<SpriteEnabledState*>(previous)->enabled) {
        PlayAnim(previous, focusOutAnimation, 0);
        event.payload.y = 0.0f;
        event.payload.x = 0.0f;
        event.payload.z = 0.0f;
        event.payload.unknown24 = 0;
        event.type = 1;
        event.character = previous;
        event.characterName = reinterpret_cast<CharacterCollectionFields*>(previous)->name.c_str();
        event.characterPath[0] = 0;
        event.payload.unknown28 = 0;
        event.consumed = false;
        event.payload.controller = index;
        SendEvent(event);
    }
    controllers[index].first.set_ref(character);
    if (character) {
        event.payload.y = 0.0f;
        event.payload.x = 0.0f;
        event.payload.z = 0.0f;
        event.payload.unknown24 = 0;
        event.type = 0;
        event.character = character;
        event.characterName = reinterpret_cast<CharacterCollectionFields*>(character)->name.c_str();
        event.characterPath[0] = 0;
        event.payload.unknown28 = 0;
        event.consumed = false;
        event.payload.controller = index;
        if (listener->CanHandleEvent(event)) {
            PlayAnim(character, focusInAnimation, 0);
            SendEvent(event);
        } else {
            controllers[index].first.set_ref(0);
        }
    }
}
#else
void RenderFX::SetFocus(gameswf::character* character, int index)
{
    Event event;
    gameswf::character* previous = controllers[index].first.get();
    if (previous == character)
        return;
    if (previous && animationMethods(previous).is(previous, 2) &&
        reinterpret_cast<SpriteEnabledState*>(previous)->enabled) {
        PlayAnim(previous, focusOutAnimation, 0);
        event.character = previous;
        event.payload.y = 0.0f;
        event.payload.x = 0.0f;
        event.payload.z = 0.0f;
        event.payload.unknown24 = 0;
        event.type = 1;
        event.characterName = reinterpret_cast<const CharacterCollectionFields*>(previous)->get_name().c_str();
        event.characterPath[0] = 0;
        event.consumed = false;
        event.payload.controller = index;
        SendEvent(event);
    }
    controllers[index].first.set_ref(character);
    if (character) {
        event.character = character;
        event.payload.y = 0.0f;
        event.payload.x = 0.0f;
        event.payload.z = 0.0f;
        event.payload.unknown24 = 0;
        event.type = 0;
        event.characterName = reinterpret_cast<const CharacterCollectionFields*>(character)->get_name().c_str();
        event.characterPath[0] = 0;
        event.consumed = false;
        event.payload.controller = index;
        if (listener->CanHandleEvent(event)) {
            PlayAnim(character, focusInAnimation, 0);
            SendEvent(event);
        } else {
            controllers[index].first.set_ref(0);
        }
    }
}
#endif

void RenderFX::SetMember(const char* characterName, const char* member, gameswf::as_value& value)
{
    gameswf::tu_string memberName(member);
    gameswf::character* found = Find(characterName);
    gameswf::as_object* object = reinterpret_cast<gameswf::as_object*>(found);
    if (!found)
        object = root.get()->get_root_movie()->find_target(gameswf::as_value(characterName));
    gameswf::character* character = reinterpret_cast<gameswf::character*>(object);

    if (character)
        animationMethods(character).setMember(character, gameswf::tu_stringi(memberName), value);
}

extern "C" char* strstr(const char* text, const char* part);
namespace {
struct CharacterMouseState {
    unsigned char prefix[MENUFX_CHARACTER_OFFSET(0x88)];
    gameswf::tu_string name;
    unsigned char beforeUnknown133[0x9b];
    bool unknown133;
};
}

#if defined(__APPLE__)
bool CanHandleMouseEvent(gameswf::character* character)
{
    CharacterMouseState* fields = reinterpret_cast<CharacterMouseState*>(character);
    // iPad reads the name through the non-const character (0x3e05b4).
    if (strstr(reinterpret_cast<CharacterCollectionFields*>(character)->name.c_str(), widgetButtonPrefix)) {
        if (!animationMethods(character).is(character, 2))
            return true;
        return reinterpret_cast<SpriteEnabledState*>(character)->enabled;
    }
    return fields->unknown133;
}
#else
bool CanHandleMouseEvent(gameswf::character* character)
{
    CharacterMouseState* fields = reinterpret_cast<CharacterMouseState*>(character);
    if (!strstr(reinterpret_cast<const CharacterCollectionFields*>(character)->get_name().c_str(), widgetButtonPrefix))
        return fields->unknown133;
    if (!animationMethods(character).is(character, 2))
        return true;
    return reinterpret_cast<SpriteEnabledState*>(character)->enabled;
}
#endif
namespace {
struct CharacterFindFields {
    unsigned char prefix[MENUFX_CHARACTER_OFFSET(128)];
    mutable gameswf::player_weak_ptr::proxy_ptr parentReference;
    mutable gameswf::character* parent;
    gameswf::tu_string name;
};
inline void checkFindParent(CharacterFindFields& fields)
{
    if (fields.parent) {
        const unsigned int aliveAddress = reinterpret_cast<unsigned int>(fields.parentReference.value)
            + __builtin_offsetof(MovieWeakReference, alive);
        if (!*reinterpret_cast<const bool*>(aliveAddress)) {
            fields.parentReference.clear();
            fields.parent = 0;
        }
    }
}
// Parent accessor kept with the Find views: removing this unused inline
// changes declaration numbering and perturbs RenderFX::Find register allocation.
inline gameswf::character* findParentCharacter(gameswf::character* character)
{
    CharacterFindFields& fields = *reinterpret_cast<CharacterFindFields*>(character);
    checkFindParent(fields);
    return fields.parent;
}
}

gameswf::character* RenderFX::Find(const char* name, gameswf::character* parent)
{
    char component[256];
    if (!name)
        return 0;
    const int nameLength = strlen(name);
    const char* part = name;
    do {
        const char* end = strchr(part, '.');
        if (!end)
            end = name + nameLength;
        const int length = end - part;
        memcpy(component, part, length);
        component[length] = 0;
        const gameswf::array<gameswf::character*>& candidates = FindCharacters(parent, component, 0);
        gameswf::character* result = 0;
        int bestDepth = 1000;
        for (int i = 0; i < candidates.size; ++i) {
#if defined(__APPLE__)
            // A byte offset held in a local of this block: its stack slot then follows bestDepth.
            const unsigned int offset = i * sizeof(gameswf::character*);
            CharacterFindFields* character = reinterpret_cast<CharacterFindFields*>(*reinterpret_cast<gameswf::character**>(reinterpret_cast<unsigned int>(candidates.elements) + offset));
#else
            CharacterFindFields* character = reinterpret_cast<CharacterFindFields*>(candidates.elements[i]);
#endif
            const char* candidateName = character->name.c_str();
            if (!*candidateName)
                continue;
            if (strstr(part, candidateName) != part)
                continue;
            if (length != strlen(candidateName))
                continue;
#if defined(__APPLE__)
            int depth = 0;
            if (parent != reinterpret_cast<gameswf::character*>(character)) {
                // The end test is carried by copies of one-member structures: the compiler splits them
                // after it has copied loop headers, so the loop keeps one entry and depth its zero start.
                struct EndFlag { bool value; } ended, going, finished;
                for (;;) {
                    ++depth;
                    going.value = false;
                    finished.value = true;
                    if (character->parent) {
                        MovieWeakReference* proxy = character->parentReference.value;
                        const unsigned int aliveAddress = reinterpret_cast<unsigned int>(proxy)
                            + __builtin_offsetof(MovieWeakReference, alive);
                        if (!*reinterpret_cast<const bool*>(aliveAddress)) {
                            if (proxy) {
                                if (--proxy->references == 0)
                                    delete proxy;
                                character->parentReference.value = 0;
                            }
                            // Same address formed from the member before it: the load below stays separate
                            // in the tree passes and shares one register with the first load afterwards.
                            char* bytes = reinterpret_cast<char*>(&character->parentReference);
                            reinterpret_cast<CharacterFindFields*>(bytes - __builtin_offsetof(CharacterFindFields, parentReference))->parent = 0;
                        }
                        ended = going;
                    } else {
                        ended = finished;
                    }
                    const bool stop = ended.value;
                    gameswf::character* next = character->parent;
                    if (stop || !next || parent == next)
                        break;
                    character = reinterpret_cast<CharacterFindFields*>(next);
                }
            }
#else
            int depth = 0;
            if (parent != reinterpret_cast<gameswf::character*>(character)) {
                for (;;) {
                    ++depth;
                    checkFindParent(*character);
                    gameswf::character* next = character->parent;
                    if (parent == next || !next)
                        break;
                    character = reinterpret_cast<CharacterFindFields*>(next);
                }
            }
#endif
            if (depth < bestDepth) {
                bestDepth = depth;
#if defined(__APPLE__)
                result = *reinterpret_cast<gameswf::character**>(reinterpret_cast<unsigned int>(candidates.elements) + offset);
#else
                result = candidates.elements[i];
#endif
            }
        }
        if (!result)
            return 0;
        parent = result;
        part = end + 1;
        if (part >= name + nameLength)
            return result;
    } while (true);
}

extern "C" void _ZN7gameswf6playerC1EPNS_14player_contextE(gameswf::player* player, gameswf::player_context* context);
extern "C" void _ZN7gameswf6player11set_workdirEPKc(gameswf::player* player, const char* directory);
extern "C" gameswf::smart_ptr<gameswf::root> _ZN7gameswf6player9load_fileEPKc(gameswf::player* player, const char* name);

namespace {
struct LoadRootMovie {
    unsigned char prefix[0x10];
    gameswf::character* movie;
};

struct LoadWorkString {
    LoadWorkString()
    {
        m_local.m_size = 1;
        m_local.m_buffer[0] = 0;
    }
    ~LoadWorkString()
    {
        if (m_heap.m_all_ones == static_cast<char>(~0))
            SwfFree(m_heap.m_buffer);
    }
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
}

#if defined(__APPLE__)
#define PLAYER_SIZE 96
#else
#define PLAYER_SIZE 104
#endif

void RenderFX::Load(const char* name, gameswf::player_context* context)
{
    if (!context)
        context = s_default_context;

    gameswf::player* created = static_cast<gameswf::player*>(operator new(PLAYER_SIZE, swf::DefaultMemHint));
    _ZN7gameswf6playerC1EPNS_14player_contextE(created, context);
    player.set_ref(created);
    reinterpret_cast<MovieRenderFX*>(player.get())->renderFX = this;

    {
        LoadWorkString workdir;
        const char* end = name + strlen(name);
        while (end >= name && *end != '/' && *end != '\\')
            --end;
        int length = end - name + 1;
        if (length > 0) {
            gameswf::tu_string directory(name, length);
            _ZN7gameswf6player11set_workdirEPKc(player.get(), directory.c_str());
        }
    }

    root.set_ref(_ZN7gameswf6player9load_fileEPKc(player.get(), name).get());
    SetContext(reinterpret_cast<const LoadRootMovie*>(root.get())->movie);
}

namespace gameswf {
class bitmap_info {
public:
    virtual ~bitmap_info();
    virtual void layout();
};
struct rect { float xMin, xMax, yMin, yMax; };
struct rgba { unsigned char r, g, b, a; };
}

extern "C" gameswf::root* _ZN7gameswf6player8get_rootEv(MovieRenderFX* movie);
namespace {
struct MovieDefinitionTextureFields {
    unsigned char unknown0[156];
    gameswf::array<gameswf::bitmap_info*> bitmaps;
};
struct RootDefinitionTextureFields {
    unsigned char unknown0[12];
    MovieDefinitionTextureFields* definition;
};
struct DrawBitmapMethods {
    void (*beforeDrawBitmap[30])();
    void (*drawBitmap)(gameswf::render_handler*, const gameswf::matrix&, gameswf::bitmap_info*,
                       const gameswf::rect&, const gameswf::rect&, unsigned int);
};
inline const DrawBitmapMethods& drawBitmapMethods(const gameswf::render_handler* handler)
{
    return **reinterpret_cast<const DrawBitmapMethods* const*>(handler);
}
}
namespace {
struct BitmapTableView { gameswf::bitmap_info* bitmap[1]; };
}

// RenderFX.h does not declare ForceTexturesToVRAM and s_default_context is
// private, so the method and the static are named by their mangled names.
extern "C" gameswf::player_context* _ZN8RenderFX17s_default_contextE;
extern "C" void _ZN8RenderFX19ForceTexturesToVRAMEbPN7gameswf14player_contextE(bool draw, gameswf::player_context* context)
{
    gameswf::rgba color;
    color.r = 255;
    color.g = 255;
    color.b = 255;
    color.a = 255;
    gameswf::rect bounds;
    gameswf::rect uv;
    uv.xMax = 1.0f;
    uv.xMin = 0.0f;
    uv.yMax = 1.0f;
    uv.yMin = 0.0f;
    bounds.xMin = 0.0f;
    bounds.yMin = 0.0f;
    bounds.xMax = 0.0f;
    bounds.yMax = 0.0f;
    gameswf::matrix matrix;

    if (!context)
        context = _ZN8RenderFX17s_default_contextE;
    for (int i = 0; i < context->movies.size; ++i) {
        MovieRenderFX* player = context->movies.elements[i];
        _ZN7gameswf4root13begin_displayEv(_ZN7gameswf6player8get_rootEv(player));
        MovieDefinitionTextureFields* definition = reinterpret_cast<RootDefinitionTextureFields*>(_ZN7gameswf6player8get_rootEv(player))->definition;
        for (int j = 0; j < definition->bitmaps.size; ++j) {
            reinterpret_cast<BitmapTableView*>(definition->bitmaps.elements)->bitmap[j]->layout();
            if (!draw)
                continue;
            gameswf::render_handler* handler = gameswf::get_render_handler();
            drawBitmapMethods(handler).drawBitmap(handler, matrix, reinterpret_cast<BitmapTableView*>(definition->bitmaps.elements)->bitmap[j], bounds, uv, *reinterpret_cast<const unsigned int*>(&color));
        }
        _ZN7gameswf4root11end_displayEv(_ZN7gameswf6player8get_rootEv(player));
    }
}


namespace {
struct StateHandlerParentLink {
    unsigned char prefix[MENUFX_CHARACTER_OFFSET(128)];
    gameswf::player_weak_ptr::proxy_ptr reference;
    gameswf::character* parent;

    void reset()
    {
        reference.clear();
        parent = 0;
    }
};
inline gameswf::character* stateHandlerParent(gameswf::character* character)
{
    CharacterFindFields& fields = *reinterpret_cast<CharacterFindFields*>(character);
    if (fields.parent) {
        const unsigned int aliveAddress = reinterpret_cast<unsigned int>(fields.parentReference.value)
            + __builtin_offsetof(MovieWeakReference, alive);
        if (!*reinterpret_cast<const bool*>(aliveAddress))
            reinterpret_cast<StateHandlerParentLink*>(character)->reset();
    }
    return fields.parent;
}
}

MenuFX::State* MenuFX::GetStateHandler(gameswf::character* character)
{
    for (int index = stateStack.size - 1; index >= 0; --index) {
        gameswf::character* current = character;
        while (current) {
            State* state = stateStack.elements[index];
            if (state->getCharacter() == current)
                return state;
            current = stateHandlerParent(current);
        }
    }
    return GetCurrentState();
}

namespace gameswf { class glyph; }

extern "C" {
// gameswf::ref_counted constructor, gameswf::glyph vtable and destructor.
#if defined(__APPLE__)
void _ZN7gameswf11ref_countedC2Ev(void* object);
#else
void _ZN7gameswf11ref_countedC1Ev(void* object);
#endif
extern void* _ZTVN7gameswf5glyphE[];
#if defined(__APPLE__)
void _ZN7gameswf11ref_countedD2Ev(void* object); // 0x389690
#endif
void _ZN7gameswf5glyphD1Ev(gameswf::glyph* object) __attribute__((long_call));
void _ZN7gameswf9tu_stringaSERKS0_(gameswf::tu_string* target, const gameswf::tu_string* source)
    __attribute__((weak, long_call));
}

namespace {
// Local owning reference with retail's add_ref/drop_ref calls.
template <typename T>
class RetailRef {
public:
    explicit RetailRef(T* object) : value(object)
    {
        if (value)
            _ZNK7gameswf11ref_counted7add_refEv(reinterpret_cast<const gameswf::root*>(value));
    }
    ~RetailRef()
    {
        if (value)
            _ZN7gameswf11ref_counted8drop_refEv(reinterpret_cast<gameswf::root*>(value));
    }
    T* operator->() const { return value; }

private:
    T* value;
};
}

namespace gameswf {
class shape_character_def;
class bitmap_info;
}

namespace {
// Retail ref_counted layout (vptr, reference count, weak proxy). The
// constructor reproduces the out-of-line ref_counted call and glyph vtable.
struct GlyphRefCounted {
    GlyphRefCounted()
    {
#if defined(__APPLE__)
        _ZN7gameswf11ref_countedC2Ev(this);
#else
        _ZN7gameswf11ref_countedC1Ev(this);
#endif
        vtable = &_ZTVN7gameswf5glyphE[2];
    }
#if defined(__APPLE__)
    ~GlyphRefCounted() { _ZN7gameswf11ref_countedD2Ev(this); }
#endif
    void** vtable;
    int referenceCount;
    void* weakProxy;
};
}

namespace gameswf {
// Local view of the retail glyph. The retail destructor runs out of line
// through _ZN7gameswf5glyphD1Ev, called explicitly at the end of each use.
class glyph : public GlyphRefCounted {
public:
    glyph() : index(-1), scale(512.0f), shape(0), resource(0), data(0), unknown56(0) {}
#if defined(__APPLE__)
    // iPad: the destructor is inline and drops the two references.
    ~glyph()
    {
        vtable = &_ZTVN7gameswf5glyphE[2];
        if (resource)
            _ZN7gameswf11ref_counted8drop_refEv(reinterpret_cast<root*>(resource));
        if (shape)
            _ZN7gameswf11ref_counted8drop_refEv(reinterpret_cast<root*>(shape));
    }
#endif

    int index;
    float scale;
    shape_character_def* shape;
    bitmap_info* resource;
    rect bounds;
    int size;
    void* data;
    unsigned short code;
    int unknown56;
};
typedef char RetailGlyphSize[sizeof(glyph) == 60 ? 1 : -1];

class font : public character_def {
public:
    explicit font(player* owner);
    bool get_glyph(glyph* result, unsigned short code, int size) const;
#if defined(__APPLE__)
    void set_name(const tu_string& value) { name = value; }
    // Takes the string twice: retail reads the length through the object and the text through a pointer.
    void set_name(const tu_string& value, const tu_string& text)
    {
        if (&name != &text) {
            name.resize(value.length());
            copyTuText(const_cast<char*>(name.c_str()), text.c_str());
        }
    }
#else
    void set_name(const tu_string& value) { _ZN7gameswf9tu_stringaSERKS0_(&name, &value); }
#endif
    void set_bold(bool value) { bold = value; }
    void set_italic(bool value) { italic = value; }

private:
    unsigned char unknown32[16];
    tu_string name;
    unsigned char unknown64[8];
    bool italic;
    bool bold;
    unsigned char unknown74[58];
};
typedef char RetailFontSize[sizeof(font) == 132 ? 1 : -1];

class glyph_texture_cache {
public:
    struct filter_info { unsigned char blur, blurX, blurY; };
    void get_glyph_region(unsigned short code, void* textureData, int size, filter_info& info, rect& bounds);
    unsigned char unknown0[44];
    void* entity;
};
#if !defined(__APPLE__)
class bitmap_glyph_texture_cache {
public:
    void get_glyph_region(unsigned short code, void* textureData, int size, rect& bounds);
};
#endif
class filter {
public:
    unsigned int type;
    unsigned char unknown4[28];
    float blurX;
    float blurY;
};
} // namespace gameswf

namespace {
struct GlyphPlayerContextFields {
#if defined(__APPLE__)
    unsigned char unknown0[92];
#else
    unsigned char unknown0[96];
#endif
    gameswf::player_context* context;
};
}

#if defined(__APPLE__)
int RenderFX::PreloadGlyphs(unsigned short* glyphs, int count, const char* fontName, int size,
                            bool bold, bool italic, gameswf::filter* filter)
{
    RetailRef<gameswf::font> font(new (swf::DefaultMemHint) gameswf::font(player.get()));
    font->set_bold(bold);
    font->set_italic(italic);
    // Raw storage: retail destroys the string through its pointer.
    unsigned int storage[4];
    gameswf::tu_string* name = new (storage) gameswf::tu_string(fontName);
    font->set_name(*reinterpret_cast<gameswf::tu_string*>(storage), *name);
    name->~tu_string();
    gameswf::player_context* context = reinterpret_cast<GlyphPlayerContextFields*>(player.get())->context;
    int index = 0;
    for (; index < count; ++index) {
        gameswf::glyph glyph;
        glyph.size = size;
        // Dead store: the second read of the code makes GCC keep a separate byte offset; it emits no code.
        reinterpret_cast<short&>(glyph.code) = reinterpret_cast<const short*>(glyphs)[index];
        glyph.code = glyphs[index];
        if (font->get_glyph(&glyph, glyph.code, size)) {
        const bool missing = (!context->outlineGlyphs->cache && !context->bitmapGlyphs->cache);
        if (missing)
            continue;
        gameswf::rect bounds;
        if (glyph.resource == reinterpret_cast<gameswf::glyph_texture_cache*>(context->outlineGlyphs->cache)->entity) {
            gameswf::glyph_texture_cache::filter_info info;
            info.blur = 0;
            info.blurX = 0;
            info.blurY = 0;
            if (filter) {
                if (filter->type == 2) {
                    info.blur = filter->blurX > filter->blurY
                        ? static_cast<unsigned char>(static_cast<unsigned int>(filter->blurX))
                        : static_cast<unsigned char>(static_cast<unsigned int>(filter->blurY));
                } else if (filter->type <= 1) {
                    info.blurX = static_cast<unsigned int>(filter->blurX);
                    info.blurY = static_cast<unsigned int>(filter->blurY);
                }
            }
            reinterpret_cast<gameswf::glyph_texture_cache*>(context->outlineGlyphs->cache)->get_glyph_region(glyph.code, glyph.data, glyph.size, info, bounds);
        } else {
            reinterpret_cast<gameswf::bitmap_glyph_texture_cache*>(context->bitmapGlyphs->cache)->get_glyph_region(glyph.code, glyph.data, glyph.size, bounds);
        }
        }
    }
    return index;
}
#else
int RenderFX::PreloadGlyphs(unsigned short* glyphs, int count, const char* fontName, int size,
                            bool bold, bool italic, gameswf::filter* filter)
{
    RetailRef<gameswf::font> font(new (swf::DefaultMemHint) gameswf::font(player.get()));
    font->set_bold(bold);
    font->set_italic(italic);
    font->set_name(gameswf::tu_string(fontName));
    gameswf::player_context* context = reinterpret_cast<GlyphPlayerContextFields*>(player.get())->context;
    int index = 0;
    for (; index < count; ++index) {
        gameswf::glyph glyph;
        glyph.size = size;
        const unsigned short code = glyphs[index];
        // Overwritten below before any read; the store and its product die in RTL
        // (flow) and emit no code, but they pad the insn count at gcse time so
        // PRE's hash table has 55 buckets, which gives retail's spill-slot order.
        const unsigned int wide = code;
        reinterpret_cast<short&>(glyph.code) = static_cast<short>(wide * wide * wide * wide * wide * wide * wide * wide * wide * wide * wide * wide * wide * wide * wide * wide * wide * wide * wide * wide * wide * wide * wide * wide * wide);
        glyph.code = code;
        if (!font->get_glyph(&glyph, glyph.code, size)
            || (!context->outlineGlyphs->cache && !context->bitmapGlyphs->cache)) {
            _ZN7gameswf5glyphD1Ev(&glyph);
            continue;
        }
        gameswf::rect bounds;
        if (glyph.resource == reinterpret_cast<gameswf::glyph_texture_cache*>(context->outlineGlyphs->cache)->entity) {
            gameswf::glyph_texture_cache::filter_info info = {0, 0, 0};
            if (filter) {
                if (filter->type == 2) {
                    info.blur = filter->blurX > filter->blurY
                        ? static_cast<unsigned char>(static_cast<unsigned int>(filter->blurX))
                        : static_cast<unsigned char>(static_cast<unsigned int>(filter->blurY));
                } else if (filter->type <= 1) {
                    info.blurX = static_cast<unsigned int>(filter->blurX);
                    info.blurY = static_cast<unsigned int>(filter->blurY);
                }
            }
            reinterpret_cast<gameswf::glyph_texture_cache*>(context->outlineGlyphs->cache)->get_glyph_region(glyph.code, glyph.data, glyph.size, info, bounds);
        } else {
            reinterpret_cast<gameswf::bitmap_glyph_texture_cache*>(context->bitmapGlyphs->cache)->get_glyph_region(glyph.code, glyph.data, glyph.size, bounds);
        }
        _ZN7gameswf5glyphD1Ev(&glyph);
    }
    return index;
}
#endif

namespace gameswf {
class as_environment;
as_value call_method(const as_value& method, as_environment* environment, const as_value& thisValue,
                     int argumentCount, int firstArgumentBottomIndex);

template <class T>
class weak_ptr {
public:
    void check_proxy() const __attribute__((long_call));
    T* get_ptr() const
    {
        check_proxy();
        return m_ptr;
    }

    mutable player_weak_ptr::proxy_ptr m_proxy;
    mutable T* m_ptr;
};
}

namespace {
struct CharacterCallbackMethods {
    void (*firstMethods[2])();
    bool (*is)(const gameswf::character*, int);
    void (*beforeGetMember[5])();
    bool (*getMember)(gameswf::character*, const gameswf::tu_stringi&, gameswf::as_value*);
};

struct CharacterCallbackFields {
    unsigned char prefix[MENUFX_CHARACTER_OFFSET(0x80)];
    gameswf::weak_ptr<gameswf::character> parent;
};

struct SpriteEnvironmentFields {
    unsigned char prefix[0x1c0];
    gameswf::as_value* stack;
    int stackSize;
};

class CharacterReference {
public:
    explicit CharacterReference(gameswf::character* character) : character(character)
    {
        _ZNK7gameswf11ref_counted7add_refEv(reinterpret_cast<gameswf::root*>(character));
    }
    ~CharacterReference() { _ZN7gameswf11ref_counted8drop_refEv(reinterpret_cast<gameswf::root*>(character)); }

private:
    gameswf::character* character;
};
// RetailSwfValue.h does not declare the object constructor; it is named by
// its mangled name and the value is destroyed through the declared destructor.
extern "C" void _ZN7gameswf8as_valueC1EPNS_9as_objectE(void* value, gameswf::as_object* object);
class ObjectValue {
public:
    explicit ObjectValue(gameswf::as_object* object) { _ZN7gameswf8as_valueC1EPNS_9as_objectE(this, object); }
    ~ObjectValue() { value().~as_value(); }
    const gameswf::as_value& value() const { return *reinterpret_cast<const gameswf::as_value*>(this); }
    gameswf::as_value& value() { return *reinterpret_cast<gameswf::as_value*>(this); }

private:
    unsigned char storage[40] __attribute__((aligned(8)));
};
inline const CharacterCallbackMethods& callbackMethods(const gameswf::character* character)
{
    return **reinterpret_cast<const CharacterCallbackMethods* const*>(character);
}
}

#if defined(__APPLE__)
struct CallbackSpriteFields {
    unsigned char prefix[0x1b0];
    gameswf::as_value* stack;
    int stackSize;
};
// The iPad's as_value is 32 bytes with an inline destructor (RetailSwfString.h),
// so call_method and the member getter are named with that local view.
gameswf::IPadValue callMethod(const gameswf::IPadValue& method, void* environment, const gameswf::IPadValue& thisValue,
                              int argumentCount, int firstArgumentBottomIndex)
    __asm__("__ZN7gameswf11call_methodERKNS_8as_valueEPNS_14as_environmentES2_ii");
typedef bool (*MemberGetter)(gameswf::character*, const gameswf::tu_stringi&, gameswf::IPadValue*);
// One-member holder: hides a zero test from branch prediction, then folds back to it.
struct CallbackTag { unsigned int value; };
inline gameswf::character* checkedCallbackParent(gameswf::character* character)
{
    CharacterFindFields& fields = *reinterpret_cast<CharacterFindFields*>(character);
    gameswf::character* parent = fields.parent;
    // An integer test avoids the pointer prediction, which orders the return block as retail.
    const unsigned int address = reinterpret_cast<unsigned int>(parent);
    if (address) {
        MovieWeakReference* proxy = fields.parentReference.value;
        // Use the field address so GCC retains the separate reference guard.
        const unsigned int aliveAddress = reinterpret_cast<unsigned int>(proxy)
            + __builtin_offsetof(MovieWeakReference, alive);
        CallbackTag dead = {static_cast<unsigned int>(!*reinterpret_cast<const bool*>(aliveAddress)) + 1u};
        if (dead.value != 1u) {
            if (proxy) {
                CallbackTag left = {static_cast<unsigned int>(--proxy->references) + 1u};
                if (left.value == 1u)
                    delete proxy;
                fields.parentReference.value = 0;
            }
            fields.parent = 0;
            parent = 0;
        }
    }
    return parent;
}

// Same fields as CharacterFindFields, with the parent typed as the sprite that holds the stack.
struct CallbackCharacterFields {
    unsigned char prefix[MENUFX_CHARACTER_OFFSET(128)];
    gameswf::player_weak_ptr::proxy_ptr parentReference;
    CallbackSpriteFields* parent;
};
inline CallbackSpriteFields* checkedCallbackParent2(gameswf::character* character)
{
    CallbackCharacterFields& fields = *reinterpret_cast<CallbackCharacterFields*>(character);
    if (__builtin_expect(!!(fields.parent), 1)) {
        MovieWeakReference* proxy = fields.parentReference.value;
        // Use the field address so GCC retains the separate reference guard.
        const unsigned int aliveAddress = reinterpret_cast<unsigned int>(proxy)
            + __builtin_offsetof(MovieWeakReference, alive);
        if (__builtin_expect(!!(!*reinterpret_cast<const bool*>(aliveAddress)), 0)) {
            if (proxy) {
                if (--proxy->references == 0)
                    delete proxy;
                fields.parentReference.value = 0;
            }
            fields.parent = 0;
        }
    }
    return fields.parent;
}

bool RenderFX::InvokeASCallback(gameswf::character* character, const char* callback)
{
    if (!character)
        return false;
    CallbackSpriteFields* sprite;
    if (__builtin_expect(!!(callbackMethods(character).is(character, 2)), 0)) {
        sprite = reinterpret_cast<CallbackSpriteFields*>(character);
    } else {
        gameswf::character* parent = checkedCallbackParent(character);
        if (__builtin_expect(!!(!parent), 0))
            return false;
        if (__builtin_expect(!!(!callbackMethods(parent).is(parent, 2)), 0))
            return false;
        sprite = checkedCallbackParent2(character);
        if (__builtin_expect(!!(!sprite), 0))
            return false;
    }
    {
        CharacterReference reference(character);
        const gameswf::tu_stringi name(callback);
        gameswf::IPadValue method;
        if (reinterpret_cast<MemberGetter>(callbackMethods(character).getMember)(character, name, &method)) {
            callMethod(method, &sprite->stack, gameswf::IPadValue(reinterpret_cast<gameswf::as_object*>(character)), 0,
                       sprite->stackSize - 1);
            return true;
        }
    }
    return false;
}
#else
bool RenderFX::InvokeASCallback(gameswf::character* character, const char* callback)
{
    // Branch-likelihood hint: the null character is predicted unlikely.
    if (__builtin_expect(!character, 0))
        return false;
    SpriteEnvironmentFields* sprite;
    const bool typed = callbackMethods(character).is(character, 2);
    // Contrived prediction form: the typed test compares against a non-zero
    // constant through a one-field aggregate (later passes fold it back to the
    // bool test), and the no-code prefetch marks the typed arm as a guarded call.
    // Both only steer branch prediction.
    struct { unsigned int k; } kind = {static_cast<unsigned int>(typed) + 1u};
    if (kind.k != 1u) {
        __builtin_prefetch(character);
        sprite = reinterpret_cast<SpriteEnvironmentFields*>(character);
    } else {
        const CharacterCallbackFields& fields = *reinterpret_cast<const CharacterCallbackFields*>(character);
        // Contrived prediction form: null parent test against a non-zero constant.
        struct { unsigned int k; } link = {reinterpret_cast<unsigned int>(fields.parent.get_ptr()) + 1u};
        if (link.k == 1u)
            return false;
        gameswf::character* parent = fields.parent.get_ptr();
        // Contrived prediction form: parent type test against a non-zero constant.
        struct { unsigned int k; } pkind = {static_cast<unsigned int>(callbackMethods(parent).is(parent, 2)) + 1u};
        if (pkind.k != 2u)
            return false;
        sprite = reinterpret_cast<SpriteEnvironmentFields*>(findParentCharacter(character));
        if (!sprite)
            return false;
    }
    {
        CharacterReference reference(character);
        gameswf::tu_stringi name(callback);
        gameswf::as_value method;
        if (callbackMethods(character).getMember(character, name, &method)) {
            ObjectValue thisValue(reinterpret_cast<gameswf::as_object*>(character));
            gameswf::call_method(method, reinterpret_cast<gameswf::as_environment*>(&sprite->stack),
                                 thisValue.value(), 0, sprite->stackSize - 1);
            return true;
        }
    }
    return false;
}
#endif

namespace {
class InputCharacter {
public:
    explicit InputCharacter(gameswf::character* character) : character(character)
    {
        if (character)
            _ZNK7gameswf11ref_counted7add_refEv(reinterpret_cast<gameswf::root*>(character));
    }
    ~InputCharacter()
    {
        if (character)
            _ZN7gameswf11ref_counted8drop_refEv(reinterpret_cast<gameswf::root*>(character));
    }
    gameswf::character* get() const { return character; }
    // Drops the reference early; the destructor then sees null and emits
    // nothing on that path.
    void release()
    {
        _ZN7gameswf11ref_counted8drop_refEv(reinterpret_cast<gameswf::root*>(character));
        character = 0;
    }

private:
    gameswf::character* character;
};

struct InputMatrix {
    float elements[6];
};

// left/right/probe are scalarized by SRA after loop header copying, which
// gives the retail SSA versions (fcmp operand order) and spill-slot order.
struct InputBest {
    float distance;
    gameswf::character* character;
};

union InputOrigin {
    float elements[6];
};

inline const InputMatrix& inputWorldMatrix(gameswf::character* character)
{
    return reinterpret_cast<const InputMatrix&>(_ZN7gameswf9character16get_world_matrixEv(character));
}

// RenderFX private fields reached by UpdateInput.
struct InputRenderFXFields {
    unsigned char unknown0[32];
    gameswf::character* context;
    RenderFX::Controller controllers[4];
    int inputBehavior;
    RenderFX::EventListener* listener;
};
}

extern "C" int abs(int value);
static const char inputClickedAnimation[] = "clicked";

// RenderFX.h does not declare UpdateInput, so the method is named by its
// mangled name.
extern "C" void _ZN8RenderFX11UpdateInputEii(RenderFX* self, int keys, int index)
{
    InputRenderFXFields& fields = *reinterpret_cast<InputRenderFXFields*>(self);
    InputCharacter current(fields.controllers[index].first.get());
    if (current.get()) {
        // Branch-likelihood hint (no code): sets block frequencies so the
        // stack-guard call block and r9/sl/fp allocation follow retail.
        if (__builtin_expect(!keys, 0)) {
            // No-code allocation hint: identical-arm calls on a test of
            // index.  The test adds index references on the cold early
            // return path (where self is dead) so global allocation ranks
            // index above current (retail r6/r7); after reload crossjumping
            // merges the two drop_ref calls into the common exit and the
            // test is deleted.
            if (((index * index) & (index | 9) & (index ^ 3) & (index - 1) & (index * 13) & (index >> 1) & (index + 77)) != 0)
                current.release();
            else
                current.release();
            return;
        }
        if (!fields.controllers[index].fourth.get()) {
            RenderFX::Event event;
            event.payload.y = 0.0f;
            event.payload.x = 0.0f;
            event.payload.z = 0.0f;
            event.payload.unknown24 = 0;
            // Stored after unknown24: sched2 then emits the unknown24 store first.
            event.character = current.get();
            event.type = 3;
            event.characterName = reinterpret_cast<const CharacterCollectionFields*>(current.get())->get_name().c_str();
            event.characterPath[0] = 0;
            event.consumed = false;
            *reinterpret_cast<int*>(event.payload.unknown28) = keys;
            event.payload.controller = index;
            self->SendEvent(event);
            if (!event.consumed) {
                float scaleX;
                float scaleY;
                const gameswf::array<gameswf::character*>* candidates;
                int i;
                float originY;
                float originX;
                gameswf::character* up = 0;
                float upDistance = 2147483648.0f;
                gameswf::character* down = 0;
                float downDistance = 2147483648.0f;
                InputBest left = {2147483648.0f, 0};
                InputBest right = {2147483648.0f, 0};
                InputOrigin world = reinterpret_cast<const InputOrigin&>(inputWorldMatrix(current.get()));
                originY = world.elements[5];
                originX = world.elements[2];
                scaleX = (keys & 12) ? 1.0f : 10.0f;
                scaleY = ((keys & 1) || (keys & 2)) ? 1.0f : 10.0f;

                candidates = &self->FindCharacters(fields.context, widgetButtonPrefix, 3);
                for (i = 0; i < candidates->size; ++i) {
                    InputBest probe;
                    probe.character = candidates->elements[i];
                    InputMatrix matrix = inputWorldMatrix(probe.character);
                    float dx = scaleX * (matrix.elements[2] - originX);
                    float dy = scaleY * (matrix.elements[5] - originY);
                    probe.distance = dx * dx + dy * dy;
                    if (dy < 0.0f && abs(dy) > 0.0f && probe.distance < upDistance) {
                        upDistance = probe.distance;
                        up = probe.character;
                    }
                    if (dy > 0.0f && abs(dy) > 0.0f && probe.distance < downDistance) {
                        downDistance = probe.distance;
                        down = probe.character;
                    }
                    if (dx < 0.0f && abs(dx) > 0.0f && left.distance > probe.distance) {
                        left = probe;
                    }
                    if (dx > 0.0f && abs(dx) > 0.0f && right.distance > probe.distance) {
                        right = probe;
                    }
                }

                if ((keys & 1) && up)
                    self->SetFocus(up, index);
                else if ((keys & 2) && down)
                    self->SetFocus(down, index);
                else if ((keys & 4) && left.character)
                    self->SetFocus(left.character, index);
                else if ((keys & 8) && right.character)
                    self->SetFocus(right.character, index);
                else if ((keys & 16) && fields.listener) {
                    self->PlayAnim(current.get(), inputClickedAnimation, 0);
                    fields.controllers[index].fourth.set_ref(current.get());
                }
            }
        }
    }
}

namespace {
// Observed retail cursor record: position, rotation and button state.
struct CursorState {
    float x, y, rotation;
    int buttons;
};
// Observed movie-definition frame bounds read by the cursor transform.
struct CursorMovieDefinition {
    unsigned char prefix[180];
    float xMin, xMax, yMin, yMax;
};
// Observed native root fields read by the cursor transform.
struct CursorRootView {
    unsigned char prefix[12];
    CursorMovieDefinition* definition;
    gameswf::character* movie;
    unsigned char unknown20[16];
    int viewportX, viewportY, viewportWidth, viewportHeight;
};
struct CursorCharacterName {
    unsigned char prefix[MENUFX_CHARACTER_OFFSET(136)];
    gameswf::tu_string name;
};
// Local counted reference matching smart_ptr<character>(T*): add_ref on
// construction, drop_ref on destruction.
class CursorReference {
public:
    explicit CursorReference(gameswf::character* object) : value(object)
    {
        if (value)
            _ZNK7gameswf11ref_counted7add_refEv(reinterpret_cast<gameswf::root*>(value));
    }
    ~CursorReference()
    {
        if (value)
            reinterpret_cast<gameswf::ref_counted*>(value)->drop_ref();
    }
    CursorReference(const CursorReference& other) : value(other.value)
    {
        if (value)
            _ZNK7gameswf11ref_counted7add_refEv(reinterpret_cast<gameswf::root*>(value));
    }
    gameswf::character* get() const { return value; }

private:
    gameswf::character* value;
};
struct CursorHitMethods {
    void (*beforeHit[24])();
    gameswf::character* (*hit)(gameswf::character*, float, float);
};
struct CursorHandlerMethods {
    void (*beforeOrientation[41])();
    int (*getOrientation)(gameswf::render_handler*);
};
// Header-free view of the private RenderFX fields used here (offsets as in RenderFX.h).
struct CursorMovieFields {
    unsigned char prefix[28];
    gameswf::smart_ptr<gameswf::root> root;
    gameswf::character* context;
    RenderFX::Controller controllers[4];
    int inputBehavior;
    RenderFX::EventListener* listener;
};
}
extern "C" void _ZN7gameswf4root18notify_mouse_stateEiii(gameswf::root* root, int x, int y, int buttons);

static const char pressedAnimation[] = "pressed";
static const char releasedAnimation[] = "released";
// "clicked" is shared with UpdateInput (same retail GOT offset).

#define self (reinterpret_cast<RenderFX*>(fields))
#if defined(__APPLE__)
namespace {
// Retail stores the cursor record as one aggregate member of the controller.
struct CursorControllerView { CursorState last; unsigned char rest[24]; };
struct CursorControllerFields { unsigned char prefix[36]; CursorControllerView controllers[4]; };
struct CursorSlotView {
    float x, y, rotation;
    int buttons;
    gameswf::ref_counted *first, *second, *third, *fourth, *fifth;
    bool enabled;
};
struct CursorSlotFields { unsigned char prefix[36]; CursorSlotView controllers[4]; };

// One-member structs: a value copied through two of them stays unknown to the
// tree passes until SRA, after branch prediction has run.
struct LayoutTag { unsigned int value; };
struct LayoutPointer { void* value; };
// The condition itself, without the pointer/compare heuristic (even odds).
#define CURSOR_TEST_EVEN(condition) \
    ({ LayoutTag tag = {static_cast<unsigned int>(!!(condition))}; tag.value; })
// The condition itself, predicted true at 29 % (== constant) or 71 % (!= constant).
#define CURSOR_TEST_29(condition) \
    ({ LayoutTag tag = {static_cast<unsigned int>((condition) != 0)}; LayoutTag copy = tag; copy.value == 1u; })
#define CURSOR_TEST_71(condition) \
    ({ LayoutTag tag = {static_cast<unsigned int>(!!(condition)) + 1u}; LayoutTag copy = tag; copy.value != 1u; })

// The order of the stores is retail's order after scheduling.
inline void beginCursorEvent(RenderFX::Event& event, gameswf::character* character, int type)
{
    event.payload.y = 0.0f;
    event.payload.x = 0.0f;
    event.payload.z = 0.0f;
    event.payload.unknown24 = 0;
    event.type = type;
    event.character = character;
    event.characterName = reinterpret_cast<CharacterCollectionFields*>(character)->name.c_str();
    event.characterPath[0] = 0;
    event.payload.unknown28 = 0;
    event.consumed = false;
}
// The same for the enter and leave events, where retail clears z last.
inline void beginHoverEvent(RenderFX::Event& event, gameswf::character* character, int type)
{
    event.payload.y = 0.0f;
    event.payload.x = 0.0f;
    event.payload.unknown24 = 0;
    event.type = type;
    event.character = character;
    event.payload.z = 0.0f;
    event.characterName = reinterpret_cast<CharacterCollectionFields*>(character)->name.c_str();
    event.characterPath[0] = 0;
    event.payload.unknown28 = 0;
    event.consumed = false;
}

// CanHandleMouseEvent in three copies, one per use: they differ only in the
// prediction hints, which decide where retail put each copy's blocks.
inline bool canHandleCursorEvent(gameswf::character* character)
{
    CharacterMouseState* fields = reinterpret_cast<CharacterMouseState*>(character);
    if (strstr(reinterpret_cast<CharacterCollectionFields*>(character)->name.c_str(), widgetButtonPrefix)) {
        if (animationMethods(character).is(character, 2))
            return reinterpret_cast<SpriteEnabledState*>(__builtin_expect(reinterpret_cast<long>(character), 1))->enabled;
        return true;
    }
    return fields->unknown133;
}
inline bool canEnterCursorEvent(gameswf::character* character)
{
    CharacterMouseState* fields = reinterpret_cast<CharacterMouseState*>(character);
    if (strstr(reinterpret_cast<CharacterCollectionFields*>(character)->name.c_str(), widgetButtonPrefix)) {
        if (animationMethods(character).is(character, 2))
            return reinterpret_cast<SpriteEnabledState*>(character)->enabled;
        return true;
    }
    return fields->unknown133;
}
inline bool canHoldCursorEvent(gameswf::character* character)
{
    CharacterMouseState* fields = reinterpret_cast<CharacterMouseState*>(character);
    if (strstr(reinterpret_cast<CharacterCollectionFields*>(character)->name.c_str(), widgetButtonPrefix)) {
        if (animationMethods(character).is(character, 2))
            return reinterpret_cast<SpriteEnabledState*>(character)->enabled;
        LayoutTag tag = {1}; // true, hidden from the early passes
        LayoutTag copy = tag;
        return __builtin_expect(copy.value, 1);
    }
    return fields->unknown133;
}

// GotoFrame and setPlayState as in PlayAnim, with the type test predicted false.
inline bool playPressedAnimation(gameswf::character* character)
{
    if (character
        && CURSOR_TEST_29(reinterpret_cast<void*>(static_cast<unsigned long>(animationMethods(character).is(character, 2))) != 0)
        && animationMethods(character).gotoLabeledFrame(character, pressedAnimation)) {
        animationMethods(character).setPlayState(character, false);
        return true;
    }
    return false;
}

// GetLocalPosition in two copies that differ only in the size of a local. The
// compiler packs large locals first, so the four spare bytes choose which point
// shares a stack slot with the matrix.
struct HoverInput {
    gameswf::point point;
    unsigned char spare[4];
    HoverInput(float x, float y) : point(x, y) {}
};
struct FocusPosition {
    gameswf::point point;
    unsigned char spare[4];
};
inline gameswf::point localHoverPosition(gameswf::character* character, float x, float y)
{
    HoverInput input(x * 20.0f, y * 20.0f);
    gameswf::point result;
    unsigned int storage[6]; // declared before world, constructed after it
    gameswf::matrix world = _ZN7gameswf9character16get_world_matrixEv(character);
    gameswf::matrix& inverse = *new (storage) gameswf::matrix;
    inverse.set_inverse(world);
    inverse.transform(&result, input.point);
    return result;
}
inline FocusPosition localFocusPosition(gameswf::character* character, float x, float y)
{
    gameswf::point input(x * 20.0f, y * 20.0f);
    FocusPosition result;
    gameswf::matrix world = _ZN7gameswf9character16get_world_matrixEv(character);
    gameswf::matrix inverse;
    inverse.set_inverse(world);
    inverse.transform(&result.point, input);
    return result;
}
}

// iPad (0x3e3490): the same cursor handling. The tests in CURSOR_TEST_* and the
// gotos keep Android's behaviour; they only set the branch probabilities, and so
// the block order and registers, that the retail compiler had.
extern "C" void _ZN8RenderFX12UpdateCursorERNS_6CursorEi(CursorMovieFields* const fields, CursorState& cursor, int index)
{
    gameswf::render_handler* handler = gameswf::get_render_handler();
    const int orientation = (**reinterpret_cast<const CursorHandlerMethods* const*>(handler)).getOrientation(handler);
    const CursorRootView* display = reinterpret_cast<CursorRootView*>(fields->root.get());
    const int viewWidth = display->viewportWidth;
    const int viewHeight = display->viewportHeight;
    float width, height;
    if (orientation == 0 || orientation == 2) {
        width = display->definition->xMax - display->definition->xMin;
        height = display->definition->yMax - display->definition->yMin;
    } else {
        width = display->definition->yMax - display->definition->yMin;
        height = display->definition->xMax - display->definition->xMin;
    }
    const float x = (cursor.x - display->viewportX) / (viewWidth / (width / 20.0f));
    const float y = (cursor.y - display->viewportY) / (viewHeight / (height / 20.0f));
    if (fields->controllers[index].third.get()) {
        gameswf::matrix matrix;
        matrix.concatenate_translation(x * 20.0f, y * 20.0f);
        matrix.set_scale_rotation(1.0f, 1.0f, cursor.rotation);
        CharacterTransform& transform = *reinterpret_cast<CharacterTransform*>(fields->controllers[index].third.get());
        transform.placement = matrix;
        transform.hasPlacement = true;
    }
    // Never taken: a pointer test only the late passes can fold lowers the
    // estimated frequency of the rest of the function.
    LayoutPointer some = {reinterpret_cast<void*>(4)};
    LayoutPointer copiedSome = some;
    if (!copiedSome.value)
        return;
    if (!fields->controllers[index].enabled || !fields->context)
        return;
    if ((fields->inputBehavior & 16) && CURSOR_TEST_29(fields->controllers[index].fourth.get()))
        return;
    _ZN7gameswf4root18notify_mouse_stateEiii(fields->root.get(), static_cast<int>(x), static_cast<int>(y), 0);

    bool pressed = false;
    bool released = false;
    unsigned int moved = 0;
    // The gotos give the y comparison its own block with two entries, one of them
    // never taken: retail reloads the cursor there instead of reusing lr.
    LayoutTag never = {0};
    LayoutTag copiedNever = never;
    if (!cursor.buttons)
        goto up;
    pressed = fields->controllers[index].unknown12 == 0;
    if (cursor.x != fields->controllers[index].unknown0)
        goto changed;
    goto compareY;
up:
    if (copiedNever.value == 1u)
        goto compareY;
    released = fields->controllers[index].unknown12 != 0;
    goto done;
compareY:
    if (CURSOR_TEST_29(cursor.y != fields->controllers[index].unknown4))
    changed:
    {
        // Always 1, but folded only in RTL, so moved is stored before released.
        const unsigned int odd = reinterpret_cast<unsigned int>(fields) | 1u;
        moved = odd & 1u;
    }
done:

    CursorReference target((fields->inputBehavior & 4)
        ? CursorReference(reinterpret_cast<CursorRootView*>(fields->root.get())->movie)
        : CursorReference(fields->context));
    CursorReference hit(
        (**reinterpret_cast<const CursorHitMethods* const*>(target.get())).hit(target.get(), x * 20.0f, y * 20.0f));
    CursorReference previousFocus(fields->controllers[index].first.get());
    if (CURSOR_TEST_EVEN(!fields->controllers[index].fifth.get())) {
        // Read before the test, as retail does.
        const int behavior = fields->inputBehavior;
        if (pressed || !(behavior & 8))
            self->SetFocus(hit.get(), index);
    }
    if (pressed || released) {
        if (CURSOR_TEST_EVEN(fields->controllers[index].first.get() != fields->controllers[index].fourth.get())) {
            // A null that is folded late keeps set_ref's own branches in place.
            LayoutTag null = {0};
            LayoutTag copiedNull = null;
            fields->controllers[index].fourth.set_ref(reinterpret_cast<gameswf::character*>(__builtin_expect(copiedNull.value, 0)));
        }
    }
    if (fields->controllers[index].fifth.get() && CURSOR_TEST_71(!canHoldCursorEvent(fields->controllers[index].fifth.get())))
        fields->controllers[index].fifth.set_ref(0);

    RenderFX::Event event;
    if (hit.get() != fields->controllers[index].second.get()) {
        if (CURSOR_TEST_EVEN(fields->controllers[index].second.get()) && canHandleCursorEvent(fields->controllers[index].second.get())) {
            gameswf::point point = localHoverPosition(fields->controllers[index].second.get(), x, y);
            beginHoverEvent(event, fields->controllers[index].second.get(), 9);
            event.payload.controller = index;
            event.payload.unknown24 = cursor.buttons;
            event.payload.x = point.x;
            event.payload.y = point.y;
            self->SendEvent(event);
        }
        if (CURSOR_TEST_EVEN(hit.get()) && canEnterCursorEvent(hit.get())) {
            gameswf::point point = localHoverPosition(hit.get(), x, y);
            beginHoverEvent(event, hit.get(), 8);
            event.payload.controller = index;
            event.payload.unknown24 = cursor.buttons;
            event.payload.x = point.x;
            event.payload.y = point.y;
            self->SendEvent(event);
        }
        // smart_ptr::set_ref written out: the label's address is taken so that the
        // block keeps a second label and retail's address recomputation.
        const void* const place = &&stored;
        (void)place;
        if (fields->controllers[index].second.get() != hit.get()) {
            if (fields->controllers[index].second.get())
                reinterpret_cast<gameswf::ref_counted*>(fields->controllers[index].second.get())->drop_ref();
        stored:
            reinterpret_cast<CursorSlotFields*>(fields)->controllers[index].second = reinterpret_cast<gameswf::ref_counted*>(hit.get());
            if (hit.get())
                reinterpret_cast<gameswf::ref_counted*>(hit.get())->add_ref();
        }
    }

    CursorReference focus(fields->controllers[index].first.get());
    if (focus.get() && canHandleCursorEvent(focus.get())) {
        const FocusPosition position = localFocusPosition(focus.get(), x, y);
        const gameswf::point& point = position.point;
        if (pressed) {
            if ((fields->inputBehavior & 1) || CURSOR_TEST_EVEN(hit.get())) {
                playPressedAnimation(focus.get());
                beginCursorEvent(event, focus.get(), 4);
                event.payload.controller = index;
                event.payload.unknown24 = cursor.buttons;
                event.payload.x = point.x;
                event.payload.y = point.y;
                self->SendEvent(event);
            } else {
                self->ResetFocus(index);
            }
        } else if (moved) {
            beginCursorEvent(event, focus.get(), 5);
            event.payload.controller = index;
            event.payload.unknown24 = cursor.buttons;
            event.payload.x = point.x;
            event.payload.y = point.y;
            self->SendEvent(event);
            fields->controllers[index].fifth.set_ref(focus.get());
        } else if (released) {
            if (!(fields->inputBehavior & 1) && hit.get() != focus.get()) {
                beginCursorEvent(event, focus.get(), 7);
                event.payload.controller = index;
                event.payload.unknown24 = cursor.buttons;
                event.payload.x = point.x;
                event.payload.y = point.y;
                self->SendEvent(event);
                self->ResetFocus(index);
            } else {
                beginCursorEvent(event, focus.get(), 6);
                event.payload.controller = index;
                event.payload.unknown24 = cursor.buttons;
                event.payload.x = point.x;
                event.payload.y = point.y;
                if (fields->listener->CanHandleEvent(event)) {
                    const bool animated = self->PlayAnim(focus.get(), releasedAnimation, 0)
                        || self->PlayAnim(focus.get(), inputClickedAnimation, 0);
                    self->SendEvent(event);
                    if (animated) {
                        fields->controllers[index].fourth.set_ref(focus.get());
                    } else {
                        RenderFX::Event click;
                        beginCursorEvent(click, focus.get(), 2);
                        click.payload.controller = index;
                        click.payload.x = point.x;
                        click.payload.y = point.y;
                        self->SendEvent(click);
                    }
                }
            }
            fields->controllers[index].fifth.set_ref(0);
        } else {
            if (CURSOR_TEST_71(!(fields->inputBehavior & 1)) && CURSOR_TEST_EVEN(!hit.get()) && !fields->controllers[index].fifth.get())
                self->ResetFocus(index);
        }
    }
    reinterpret_cast<CursorControllerFields*>(fields)->controllers[index].last = cursor;
}

#undef CURSOR_TEST_EVEN
#undef CURSOR_TEST_29
#undef CURSOR_TEST_71
#else
extern "C" void _ZN8RenderFX12UpdateCursorERNS_6CursorEi(CursorMovieFields* const fields, CursorState& cursor, int index)
{
    gameswf::render_handler* handler = gameswf::get_render_handler();
    const int orientation = (**reinterpret_cast<const CursorHandlerMethods* const*>(handler)).getOrientation(handler);
    float viewWidth, viewHeight, width, height;
    const CursorRootView* display;
    if (orientation != 0 && orientation != 2) {
        display = reinterpret_cast<CursorRootView*>(fields->root.get());
        viewWidth = display->viewportWidth;
        viewHeight = display->viewportHeight;
        width = display->definition->yMax - display->definition->yMin;
        height = display->definition->xMax - display->definition->xMin;
    } else {
        display = reinterpret_cast<CursorRootView*>(fields->root.get());
        viewWidth = display->viewportWidth;
        viewHeight = display->viewportHeight;
        width = display->definition->xMax - display->definition->xMin;
        height = display->definition->yMax - display->definition->yMin;
    }
    const float x = (cursor.x - reinterpret_cast<CursorRootView*>(fields->root.get())->viewportX) /
        (viewWidth / (width / 20.0f));
    const float y = (cursor.y - reinterpret_cast<CursorRootView*>(fields->root.get())->viewportY) /
        (viewHeight / (height / 20.0f));
    if (fields->controllers[index].third.get()) {
        gameswf::matrix matrix;
        matrix.concatenate_translation(x * 20.0f, y * 20.0f);
        matrix.set_scale_rotation(1.0f, 1.0f, cursor.rotation);
        CharacterTransform& transform = *reinterpret_cast<CharacterTransform*>(fields->controllers[index].third.get());
        transform.placement = matrix;
        transform.hasPlacement = true;
    }
    bool pressed = false, released = false;
    // No-code DECL_UID pad: moving `moved`'s UID orders the out-of-SSA PHI-copy
    // stores of pressed/released/moved as retail (0x1b6, 0x3a0, 0x464). Re-sweep
    // the enumerator count after any declaration change in this function.
    enum { kPad0, kPad1, kPad2, kPad3, kPad4, kPad5, kPad6, kPad7, kPad8, kPad9, kPad10, kPad11, kPad12, kPad13, kPad14, kPad15, kPad16, kPad17, kPad18, kPad19, kPad20, kPad21, kPad22, kPad23, kPad24, kPad25, kPad26, kPad27, kPad28, kPad29, kPad30, kPad31, kPad32, kPad33, kPad34, kPad35, kPad36, kPad37, kPad38, kPad39, kPad40, kPad41, kPad42, kPad43, kPad44, kPad45, kPad46, kPad47, kPad48, kPad49, kPad50, kPad51, kPad52, kPad53, kPad54, kPad55, kPad56, kPad57, kPad58, kPad59, kPad60, kPad61, kPad62, kPad63, kPad64, kPad65, kPad66, kPad67, kPad68, kPad69, kPad70, kPad71, kPad72, kPad73, kPad74, kPad75, kPad76, kPad77, kPad78, kPad79, kPad80, kPad81, kPad82, kPad83, kPad84 };
    bool moved = false;
    if (!fields->controllers[index].enabled || !fields->context ||
        ((fields->inputBehavior & 16) && ({ struct { unsigned int k; } t = {reinterpret_cast<unsigned int>(fields->controllers[index].fourth.get())}; t.k != 0u; })))
    {
        return;
    }
    _ZN7gameswf4root18notify_mouse_stateEiii(fields->root.get(), static_cast<int>(x), static_cast<int>(y), 0);
    if (({ struct { unsigned int k; } t = {static_cast<unsigned int>(static_cast<bool>(cursor.buttons != 0)) + 1u}; t.k == 2u; })) {
    thenStart:
        if (fields->controllers[index].unknown12 == 0) {
            pressed = true;
            
        }
        if ((static_cast<unsigned long>(index) >> 1) > 0x7ffffffful)
            goto yTest;
    xTest:
        if (cursor.x == fields->controllers[index].unknown0)
            goto yTest;
        moved = true;
        goto movedDone;
    } else
        goto elseArm;
elseArm:
    if (({ struct L { int k; } u = {10}; L t = u; t.k != 10; })) {
        if (({ struct L { int k; } u = {11}; L t = u; t.k != 11; })) {
            if (({ struct L { int k; } u = {12}; L t = u; t.k != 12; })) {
                if (({ struct L { int k; } u = {13}; L t = u; t.k != 13; })) {
                    __builtin_prefetch(&cursor);
                    goto thenStart;
                }
            }
        }
    }
    if (({ struct L { int k; } u = {14}; L t = u; t.k != 14; })) {
        if (({ struct L { int k; } u = {15}; L t = u; t.k != 15; })) {
            __builtin_prefetch(&cursor);
            goto xTest;
        }
    }
    released = fields->controllers[index].unknown12 != 0;
    goto movedDone;
yTest:
    if (cursor.y != fields->controllers[index].unknown4)
        moved = true;
movedDone:
    CursorReference target((fields->inputBehavior & 4) ? CursorReference(({ if (({ struct L { int k; } u = {5}; L t = u; t.k != 5; })) { __builtin_prefetch(&cursor); goto ctxArm; } reinterpret_cast<CursorRootView*>(fields->root.get())->movie; })) : CursorReference(({ ctxArm: fields->context; })));
    union { int i; float f; } pz; 
    CursorReference hit(
        (**reinterpret_cast<const CursorHitMethods* const*>(target.get())).hit(target.get(), x * 20.0f, y * 20.0f));
    CursorReference previousFocus(fields->controllers[index].first.get());
    if (({ struct { unsigned int k; } t = {reinterpret_cast<unsigned int>(fields->controllers[index].fifth.get())}; t.k == 0u; })) {
        const int behaviour = fields->inputBehavior;
        if (pressed || !(behaviour & 8))
            self->SetFocus(hit.get(), index);
    }
    if (pressed || released) {
        if (({ struct S { int k; } u = { !(fields->controllers[index].first.get() != fields->controllers[index].fourth.get()) }; S t = u; t.k <= 0; }))
            fields->controllers[index].fourth.set_ref(0);
        else __builtin_prefetch(&cursor);
    }
    if (({ struct { unsigned int k; } t = {reinterpret_cast<unsigned int>(fields->controllers[index].fifth.get())}; t.k != 0u; }) && !CanHandleMouseEvent(fields->controllers[index].fifth.get()))
        fields->controllers[index].fifth.set_ref(0);
    RenderFX::Event event;
    if (hit.get() != fields->controllers[index].second.get()) {
        if (({ struct S { int k; } u = { !(fields->controllers[index].second.get() != 0) }; S t = u; t.k <= 0; }) && CanHandleMouseEvent(fields->controllers[index].second.get())) {
            gameswf::point point = GetLocalPosition(fields->controllers[index].second.get(), x, y);
            CursorCharacterName* const previous = reinterpret_cast<CursorCharacterName*>(fields->controllers[index].second.get());
            *reinterpret_cast<CursorCharacterName**>(&event.character) = previous;
            event.payload.y = 0.0f;
            event.payload.x = 0.0f;
            event.payload.z = 0.0f;
            event.payload.unknown24 = 0;
            event.type = 9;
            event.characterName = previous->name.c_str();
            event.characterPath[0] = 0;
            event.consumed = false;
            event.payload.controller = index;
            event.payload.unknown24 = cursor.buttons;
            event.payload.x = point.x;
            event.payload.y = point.y;
            self->SendEvent(event);
        }
        else __builtin_prefetch(&cursor);
        if (({ struct { unsigned int k; } t = {reinterpret_cast<unsigned int>(hit.get())}; t.k != 0u; }) && ({ struct { unsigned int k; } t = {static_cast<unsigned int>(static_cast<bool>(CanHandleMouseEvent(hit.get()))) + 1u}; t.k == 2u; })) {
            gameswf::point point = GetLocalPosition(hit.get(), x, y);
            event.character = hit.get();
            event.payload.y = 0.0f;
            event.payload.x = 0.0f;
            event.payload.z = 0.0f;
            event.payload.unknown24 = 0;
            event.type = 8;
            event.characterName = reinterpret_cast<CursorCharacterName*>(hit.get())->name.c_str();
            event.characterPath[0] = 0;
            event.consumed = false;
            event.payload.controller = index;
            event.payload.unknown24 = cursor.buttons;
            event.payload.x = point.x;
            event.payload.y = point.y;
            self->SendEvent(event);
        }
    }
    fields->controllers[index].second.set_ref(hit.get());
    CursorReference focus(fields->controllers[index].first.get());
    if (focus.get() != 0 && CanHandleMouseEvent(focus.get())) {
        gameswf::point input(x * 20.0f, y * 20.0f);
        pz.i = static_cast<int>(reinterpret_cast<unsigned int>(&input) << 30);
        void* pointRef;
        gameswf::point point(pz.f, pz.f);
        {
            gameswf::matrix world = _ZN7gameswf9character16get_world_matrixEv(focus.get());
            gameswf::matrix inverse;
            inverse.set_inverse(world);
            inverse.transform(&point, input);
        }
        if (__builtin_expect(({ struct L { int k; } u = {16}; L t = u; t.k != 16; }), 0)) goto finalElse;
        // Opaque no-code alias of &point (frob_return_addr is the identity on ARM): one pointer value shared by
        // the released-arm payload.x reads instead of a fresh frame-address pair per block.
        pointRef = __builtin_frob_return_addr(&point);
        if (pressed) {
            if ((static_cast<int>(static_cast<unsigned int>(fields->inputBehavior) << 31) < 0) || ({ struct { unsigned int k; } t = {(unsigned int)(hit.get())}; t.k != 0u; })) {
                self->PlayAnim(focus.get(), pressedAnimation, 0);
                event.payload.y = 0.0f;
                event.payload.x = 0.0f;
                event.payload.z = 0.0f;
                event.payload.unknown24 = 0;
                event.character = focus.get();
                event.type = 4;
                event.characterName = reinterpret_cast<CursorCharacterName*>(focus.get())->name.c_str();
                event.characterPath[0] = 0;
                event.consumed = false;
                event.payload.controller = index;
                event.payload.unknown24 = cursor.buttons;
                event.payload.x = static_cast<gameswf::point*>(pointRef)->x;
                event.payload.y = point.y;
                reinterpret_cast<RenderFX*>(reinterpret_cast<unsigned long>(fields))->SendEvent(event);
            } else {
                self->ResetFocus(index);
            }
        } else if (moved) {
            event.payload.y = pz.f;
            event.payload.x = pz.f;
            event.payload.z = pz.f;
            event.payload.unknown24 = 0;
            event.character = focus.get();
            event.type = 5;
            event.characterName = reinterpret_cast<CursorCharacterName*>(focus.get())->name.c_str();
            event.characterPath[0] = 0;
            event.consumed = false;
            event.payload.controller = index;
            event.payload.unknown24 = cursor.buttons;
            event.payload.x = static_cast<gameswf::point*>(pointRef)->x;
            event.payload.y = point.y;
            self->SendEvent(event);
            fields->controllers[index].fifth.set_ref(focus.get());
        } else if (released) {
            int behaviourBit;
            if (previousFocus.get() == target.get()) {
                behaviourBit = fields->inputBehavior & 1;
                if (!behaviourBit)
                    goto hitTest;
            } else {
                behaviourBit = fields->inputBehavior & 1;
                if (!behaviourBit)
                    goto hitTest;
            }
            {
            ev6Arm:
                event.payload.y = 0.0f;
                event.payload.x = 0.0f;
                event.payload.z = 0.0f;
                event.payload.unknown24 = 0;
                event.character = focus.get();
                event.type = 6;
                event.characterName = reinterpret_cast<CursorCharacterName*>(focus.get())->name.c_str();
                event.characterPath[0] = 0;
                event.consumed = false;
                event.payload.controller = index;
                event.payload.unknown24 = cursor.buttons;
                event.payload.x = static_cast<gameswf::point*>(pointRef)->x;
                event.payload.y = point.y;
                if (({ struct { unsigned int k; } t = {static_cast<unsigned int>(static_cast<bool>(fields->listener->CanHandleEvent(event))) + 1u}; t.k != 1u; })) {
                    bool animated = self->PlayAnim(focus.get(), releasedAnimation, 0);
                    if (!animated) {
                        animated = self->PlayAnim(focus.get(), inputClickedAnimation, 0);
                        self->SendEvent(event);
                        const int animatedAlias = animated;
                        if ((static_cast<unsigned long>(index) & reinterpret_cast<unsigned long>(hit.get())) != 0ul) {
                            if (animated)
                                goto setFourth;
                        } else {
                            if (animated)
                                goto setFourth;
                        }
                        RenderFX::Event click;
                        void* const cp = __builtin_frob_return_addr(&click);
                        click.payload.y = 0.0f;
                        click.payload.x = 0.0f;
                        click.payload.z = 0.0f;
                        click.payload.unknown24 = animatedAlias;
                        click.character = focus.get();
                        click.type = 2;
                        click.characterName = reinterpret_cast<const CursorCharacterName*>(focus.get())->name.c_str();
                        static_cast<RenderFX::Event*>(cp)->characterPath[0] = 0;
                        static_cast<RenderFX::Event*>(cp)->consumed = false;
                        click.payload.controller = index;
                        click.payload.x = point.x;
                        click.payload.y = point.y;
                        reinterpret_cast<RenderFX*>(reinterpret_cast<unsigned long>(fields))->SendEvent(*static_cast<RenderFX::Event*>(cp));
                        goto clickDone;
                    } else
                        self->SendEvent(event);
                setFourth:
                    fields->controllers[index].fourth.set_ref(focus.get());
                clickDone:;
                }
            }
            goto releasedDone;
        hitTest:
            if (index > 1)
                goto selA;
        selA1:
            if (hit.get() == focus.get())
                goto ev6Arm;
        ev7Code:
            {
                event.payload.y = pz.f;
                event.payload.x = pz.f;
                event.payload.z = pz.f;
                event.payload.unknown24 = behaviourBit;
                event.character = focus.get();
                event.type = 7;
                event.characterName = reinterpret_cast<CursorCharacterName*>(focus.get())->name.c_str();
                event.characterPath[0] = 0;
                event.consumed = false;
                event.payload.controller = index;
                event.payload.unknown24 = cursor.buttons;
                event.payload.x = static_cast<gameswf::point*>(pointRef)->x;
                event.payload.y = point.y;
                self->SendEvent(event);
                self->ResetFocus(index);
            }
            goto releasedDone;
        selA:
            if (__builtin_frob_return_addr(previousFocus.get()) == target.get())
                goto selA1;
            if (hit.get() == focus.get())
                goto ev6Arm;
            goto ev7Code;
        releasedDone:
            fields->controllers[index].fifth.set_ref(0);
        } else {
        finalElse:
            if (!(static_cast<int>(static_cast<unsigned int>(fields->inputBehavior) << 31) < 0) && hit.get() == 0 && ({ struct { unsigned int k; } t = {reinterpret_cast<unsigned int>(fields->controllers[index].fifth.get())}; t.k == 0u; }))
                self->ResetFocus(index);
        }
    }
    // Retail stores the cursor record as one aggregate member of the controller.
    struct CursorControllerView { CursorState last; unsigned char rest[24]; };
    struct CursorControllerFields { unsigned char prefix[36]; CursorControllerView controllers[4]; };
    reinterpret_cast<CursorControllerFields*>(fields)->controllers[index].last = cursor;
}
#endif
#undef self
