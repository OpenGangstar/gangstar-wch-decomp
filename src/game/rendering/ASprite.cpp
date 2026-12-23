/*
 * ASprite
 *
 * Original file: ASprite.cpp
 * Area:          rendering
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of ASprite.cpp here, in the order they appear in the library.
 */

#include "../core/Sections.h"
#include "../core/ASprite.h"
#include "../core/ASpriteData.h"
#include "../core/Matrix4.h"
#include "../core/Rct.h"
#include "../core/SceneNode.h"
#include "../core/IrrlichtDevice.h"
#include "../core/VideoDriver.h"
#include "../app/Application.h"
#include "../persistence/IFileStream.h"
#include "../persistence/FileSystemBase.h"

struct SpriteAnimation {
    short count;
    short firstFrame;
    unsigned char unknown4[8];
};

struct SpriteData {
    unsigned char unknown0[12];
    int frameCount;
    unsigned char unknown16[16];
    unsigned int modules;
    unsigned char unknown36[4];
    unsigned int frames;
    unsigned int frameModules;
    unsigned int animations;
    unsigned int animationFrames;
};

template<class T>
bool Rct<T>::isIntersecting(T x, T y) const
{
    return left <= x && x <= right && top <= y && y <= bottom;
}

template bool Rct<int>::isIntersecting(int, int) const;

irr::video::SColor* ASprite::s_global_color;

int ASprite::GetTransformFromFlags(unsigned int flags)
{
    if (flags & 16) {
        if (flags & 32)
            return 2;
        return 1;
    }
    if (flags & 32)
        return 3;
    return 0;
}

ASprite::ASprite()
    : data(0), ownsData(false), texture(0), unknown32(false), unknown33(true),
      unknown36(0), unknown40(0), unknown44(-1), unknown48(-1)
{
}

ASprite::ASprite(const ASprite& other)
    : data(0), ownsData(false), texture(0), unknown32(false), unknown33(true),
      unknown36(0), unknown40(0), unknown44(-1), unknown48(-1)
{
    data = other.data;
}

void ASprite::_trace(const char*) const {}
#if defined(__APPLE__)
// iPad (0x24bd4): the loaded blob is byte-swapped in place.
void ASprite::_setPtr(unsigned char* bytes)
{
    data = reinterpret_cast<SpriteData*>(bytes);
    if (bytes)
        reinterpret_cast<ASpriteData*>(bytes)->Swap();
}
#else
void ASprite::_setPtr(unsigned char* bytes) { data = reinterpret_cast<SpriteData*>(bytes); }
#endif

ASprite::ASprite(unsigned char* bytes)
    : data(0), ownsData(false), texture(0), unknown32(false), unknown33(true),
      unknown36(0), unknown40(0), unknown44(-1), unknown48(-1)
{
    _setPtr(bytes);
}

int ASprite::GetModuleIdx(const char*) { return -1; }
void ASprite::MakeImage(int, unsigned int) {}

void ASprite::_erasePtr()
{
    if (ownsData) {
        delete[] reinterpret_cast<unsigned char*>(data);
        data = 0;
        ownsData = false;
    }
    data = 0;
}

ASprite::ASprite(IFileStream* stream)
    : data(0), ownsData(true), texture(0), unknown32(false), unknown33(true),
      unknown36(0), unknown40(0), unknown44(-1), unknown48(-1)
{
    unsigned long long savedPosition = stream->tell();
    stream->seek(0);
    unsigned char* bytes = new unsigned char[stream->size()];
    stream->read(bytes, stream->size());
    stream->seek(savedPosition);
    _setPtr(bytes);
}

extern "C" unsigned int strcspn(const char* text, const char* delimiters);
static const char textureExtensionDelimiter[] WCH_SECTION(".rodata.sprite_extension") = ".";

ASprite::ASprite(const char* name)
    : data(0), ownsData(true), texture(0), unknown32(false), unknown33(true),
      unknown36(0), unknown40(0), unknown44(-1), unknown48(-1)
#if defined(__APPLE__)
      , ipadUnknown52(1.0f), ipadUnknown56(1.0f)
#endif
{
    Application* app = Application::GetInstance();
    IFileStream* stream = app->GetFileSystem()->openResource(name);
    if (!stream)
        return;

    unsigned char* bytes = new unsigned char[stream->size()];
    stream->read(bytes, stream->size());
    app->GetFileSystem()->closeFile(stream);
    _setPtr(bytes);

    if (texture) {
        app->GetDevice()->getVideoDriver()->removeTexture(texture);
        texture = 0;
    }

    char textureName[80];
    int length = strcspn(name + 1, textureExtensionDelimiter);
    int extension = length + 1;
#if defined(__APPLE__)
    // iPad: a plain loop, tested at the top.
    for (int i = 0; i <= extension; ++i)
        textureName[i] = name[i];
#else
    if (extension >= 0) {
        int i = 0;
        do {
            textureName[i] = name[i];
            ++i;
        } while (i != length + 2);
    }
#endif

#if defined(__APPLE__)
#define WCH_SUFFIX_POSITION(offset) (length + 1 + (offset)) // iPad counts from the delimiter's length
#else
#define WCH_SUFFIX_POSITION(offset) (extension + (offset))
#endif
    textureName[extension + 1] = 'b';
    textureName[WCH_SUFFIX_POSITION(2)] = 'm';
    textureName[WCH_SUFFIX_POSITION(3)] = 'p';
    textureName[WCH_SUFFIX_POSITION(4)] = 0;
    texture = app->GetDevice()->getVideoDriver()->getTexture(textureName);
    if (!texture) {
        textureName[extension + 1] = 'p';
        textureName[WCH_SUFFIX_POSITION(2)] = 'n';
        textureName[WCH_SUFFIX_POSITION(3)] = 'g';
        textureName[WCH_SUFFIX_POSITION(4)] = 0;
        texture = app->GetDevice()->getVideoDriver()->getTexture(textureName);
        if (!texture) {
            textureName[extension + 1] = 't';
            textureName[WCH_SUFFIX_POSITION(2)] = 'g';
            textureName[WCH_SUFFIX_POSITION(3)] = 'a';
            textureName[WCH_SUFFIX_POSITION(4)] = 0;
            texture = app->GetDevice()->getVideoDriver()->getTexture(textureName);
            if (!texture) {
                textureName[extension + 1] = 'p';
                textureName[WCH_SUFFIX_POSITION(2)] = 's';
                textureName[WCH_SUFFIX_POSITION(3)] = 'd';
                textureName[WCH_SUFFIX_POSITION(4)] = 0;
                texture = app->GetDevice()->getVideoDriver()->getTexture(textureName);
            }
        }
    }
}
#undef WCH_SUFFIX_POSITION

ASprite::~ASprite()
{
    if (texture) {
        Application::GetInstance()->GetDevice()->getVideoDriver()->removeTexture(texture);
        texture = 0;
    }
    _erasePtr();
}

const unsigned char* ASprite::GetAFrame(int index) const
{
    return reinterpret_cast<const unsigned char*>(data) + data->animationFrames + index * 9;
}

int ASprite::GetFrameHeight(int frame)
{
    return GetFrameBoundingRect(frame).bottom - GetFrameBoundingRect(frame).top;
}

#if !defined(__APPLE__) // iPad: emitted by Application.cpp
int ASprite::GetFrameWidth(int frame)
{
    return GetFrameBoundingRect(frame).right - GetFrameBoundingRect(frame).left;
}
#endif

int ASprite::GetModuleFromAFrame(int frame, int module) const
{
    const char* bytes = reinterpret_cast<const char*>(data);
    const SpriteFrame* entry = reinterpret_cast<const SpriteFrame*>(bytes + (data->frames + frame * 28));
    int index = entry->firstModule + module;
    return *reinterpret_cast<const unsigned short*>(bytes + (data->frameModules + index * 8));
}

const SpriteBounds& ASprite::GetFrameBoundingRect(int frame) const
{
    return GetFrame(frame)->bounds;
}

#if defined(__APPLE__)
// iPad: animation and animation-frame records are read through packed views (byte loads).
struct __attribute__((packed)) PackedSpriteAnimation { short count, firstFrame; };
struct __attribute__((packed)) PackedSpriteAFrame { unsigned short frame, time; };

int ASprite::GetFrameFromAFrame(int animation, int frame) const
{
    const char* bytes = reinterpret_cast<const char*>(data);
    const PackedSpriteAnimation* entry = reinterpret_cast<const PackedSpriteAnimation*>(bytes + (data->animations + animation * 12));
    int index = entry->firstFrame + frame;
    return reinterpret_cast<const PackedSpriteAFrame*>(bytes + (data->animationFrames + index * 9))->frame;
}
#else
int ASprite::GetFrameFromAFrame(int animation, int frame) const
{
    const char* bytes = reinterpret_cast<const char*>(data);
    const SpriteAnimation* entry = reinterpret_cast<const SpriteAnimation*>(bytes + (data->animations + animation * 12));
    int index = entry->firstFrame + frame;
    return *reinterpret_cast<const unsigned short*>(bytes + (data->animationFrames + index * 9));
}
#endif

const SpriteBounds& ASprite::GetAnimFrameBoundingRect(int animation, int frame) const
{
    return GetFrameBoundingRect(GetFrameFromAFrame(animation, frame));
}

void ASprite::GetFrameMarkers(int frame, int* output) const
{
    const SpriteFrame* entry = GetFrame(frame);
    if (entry->moduleCount <= 0)
        return;
    int* cursor = output;
    for (int i = 0; i < entry->moduleCount; ++i) {
        const SpriteFrameModule* record = GetFModule(entry->firstModule + i);
        if (!(record->flags & 8) && GetModule(record->module)->kind == 5) {
            *cursor++ = record->x;
            *cursor++ = record->y;
        }
    }
}

int ASprite::GetNumberOfFrameMarkers(int frame) const
{
    const SpriteFrame* entry = GetFrame(frame);
    int count = 0;
    for (int i = 0; i < entry->moduleCount; ++i) {
        const SpriteFrameModule* record = GetFModule(entry->firstModule + i);
        if (!(record->flags & 8) && GetModule(record->module)->kind == 5)
            ++count;
    }
    return count;
}

void ASprite::PaintFrame(int frame, int x, int y, int flags) const
{
    const char* bytes = reinterpret_cast<const char*>(data);
#if defined(__APPLE__)
    // iPad: the module count is read through a packed record (byte loads).
    struct __attribute__((packed)) PackedFrameCount { short moduleCount; };
    const PackedFrameCount* entry = reinterpret_cast<const PackedFrameCount*>(bytes + (data->frames + frame * 28));
    int count = entry->moduleCount;
#else
    const SpriteFrame* entry = reinterpret_cast<const SpriteFrame*>(bytes + (data->frames + frame * 28));
    short count = entry->moduleCount;
#endif
    for (int i = 0; i < count; ++i)
        PaintFModule(frame, i, x, y, flags);
}

#if defined(__APPLE__)
// iPad (0x25550): packed animation records (byte loads).
void ASprite::PaintAFrame(int animation, int frame, int x, int y, int flags) const
{
    const char* bytes = reinterpret_cast<const char*>(data);
    const PackedSpriteAnimation* entry = reinterpret_cast<const PackedSpriteAnimation*>(bytes + (data->animations + animation * 12));
    const int index = entry->firstFrame + frame;
    const char* frames = bytes + data->animationFrames;
    const PackedSpriteAFrame* record = reinterpret_cast<const PackedSpriteAFrame*>(frames + index * 9);
    int frameFlags = reinterpret_cast<const unsigned char*>(record)[8] & 15;
    PaintFrame(record->frame, x, y, flags ^ (frameFlags << 4));
}
#else
void ASprite::PaintAFrame(int animation, int frame, int x, int y, int flags) const
{
    const SpriteData* blob = data;
    unsigned int animations = blob->animations;
    unsigned int frames = blob->animationFrames;
    const char* bytes = reinterpret_cast<const char*>(blob);
    const SpriteAnimation* entry = reinterpret_cast<const SpriteAnimation*>(bytes + (animations + animation * 12));
    const char* record = bytes + frames + (entry->firstFrame + frame) * 9;
    int frameFlags = static_cast<unsigned char>(record[8]) & 15;
    PaintFrame(*reinterpret_cast<const unsigned short*>(record), x, y, flags ^ (frameFlags << 4));
}
#endif

// Recovered translation-unit SDK string startup callbacks.
#include "../core/LocalSdkStartupStorage.h"
#include "../core/LocalStartupText.h"

void operator delete(void*) throw();
extern "C" {
static void __tcf_2() __attribute__((used));
}

extern void* __dso_handle;
extern "C" {
int __aeabi_atexit(void*, void (*)(void*), void*);
void* _ZN3irr4core6stringIcNS0_12irrAllocatorIcEEEaSIcEERS4_PKT_(void*, const char*) __attribute__((weak));
}

extern "C" {
static void __tcf_2()
{
    irr::scene::quake3::LocalStringStorage& value = irr::scene::quake3::irrEmptyStringc;
    if (!value.reference && value.array && value.array != WCH_LOCAL_INLINE_BUFFER(value))
        ::operator delete(value.array);
}
}

#include "../core/IPadSdkStartup.h"
#if defined(__APPLE__)
// The unit's transition lists as typed objects instead of the shared header's raw words:
// a store to a named member keeps retail's place for the matrix flag in the schedule.
struct TransitionListStorage { const unsigned int* transitions; unsigned int count; };
static TransitionListStorage civ_passiveList, npc_scriptedList, civ_agressiveList, gang_memberList, copList,
    swatList, civ_vehicleList, cop_vehicleList, guardList, scripted_vehicleList;
// ASprite::s_global_transform's storage, defined ahead of its use so that
// PaintModule addresses it directly.
struct LocalMatrix4Storage { float elements[16]; bool identity; };
extern "C" { LocalMatrix4Storage _ZN7ASprite18s_global_transformE; }
#endif
static void __static_initialization_and_destruction_0(int initialize, int priority) __attribute__((used));
static void __static_initialization_and_destruction_0(int initialize, int priority)
{
#if defined(__APPLE__)
    if (initialize == 1) if (priority == 65535) {
        irr::scene::quake3::LocalStringStorage& value = irr::scene::quake3::irrEmptyStringc;
        value.array = 0;
        value.allocated = 0;
        value.used = 0;
        value.reference = false;
        _ZN3irr4core6stringIcNS0_12irrAllocatorIcEEEaSIcEERS4_PKT_(&value, localStartupEmptyText);
        __cxa_atexit(reinterpret_cast<void (*)(void*)>(__tcf_2), 0, &__dso_handle);
        new (irr::ps::vHalf) irr::ps::LocalVector3(0.5f, 0.5f, 0.5f);
        civ_passiveList.transitions = gameloft::ai::civPassive_trans;
        civ_passiveList.count = 75;
        npc_scriptedList.transitions = gameloft::ai::scriptedNpc_trans;
        npc_scriptedList.count = 12;
        civ_agressiveList.transitions = gameloft::ai::civAggressive_trans;
        civ_agressiveList.count = 57;
        gang_memberList.transitions = gameloft::ai::gangMember_trans;
        gang_memberList.count = 3;
        copList.transitions = gameloft::ai::cop_trans;
        copList.count = 78;
        swatList.transitions = gameloft::ai::swat_trans;
        swatList.count = 3;
        civ_vehicleList.transitions = gameloft::ai::civ_vehicle_trans;
        civ_vehicleList.count = 36;
        cop_vehicleList.transitions = gameloft::ai::cop_vehicle_trans;
        cop_vehicleList.count = 45;
        guardList.transitions = gameloft::ai::guard_trans;
        guardList.count = 42;
        scripted_vehicleList.transitions = gameloft::ai::scripted_vehicle_trans;
        scripted_vehicleList.count = 21;
        // matrix4's constructor in its two parts
        _ZN7ASprite18s_global_transformE.identity = false;
        reinterpret_cast<irr::core::matrix4&>(_ZN7ASprite18s_global_transformE).makeIdentity();
    }
#else
    if (initialize == 1) if (priority == 65535) {
        irr::scene::quake3::LocalStringStorage& value = irr::scene::quake3::irrEmptyStringc;
        value.array = 0;
        value.allocated = 0;
        value.used = 0;
        value.reference = false;
        _ZN3irr4core6stringIcNS0_12irrAllocatorIcEEEaSIcEERS4_PKT_(&value, localStartupEmptyText);
        __aeabi_atexit(0, reinterpret_cast<void (*)(void*)>(__tcf_2), &__dso_handle);
        new (irr::ps::vHalf) irr::ps::LocalVector3(0.5f, 0.5f, 0.5f);
        new (&ASprite::s_global_transform) irr::core::matrix4;
    }
#endif
}

extern "C" {
static void _GLOBAL__I__ZN7ASprite18s_global_transformE() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN7ASprite18s_global_transformE;
static void _GLOBAL__I__ZN7ASprite18s_global_transformE()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}

int ASprite::GetAFrameTime(int animation, int frame) const
{
    const char* bytes = reinterpret_cast<const char*>(data);
    const SpriteAnimation* entry = reinterpret_cast<const SpriteAnimation*>(bytes + (data->animations + animation * 12));
    int index = entry->firstFrame + frame;
    return reinterpret_cast<const unsigned short*>(bytes + data->animationFrames + index * 9)[1];
}

extern "C" int strcmp(const char*,const char*);
int ASprite::GetFrameIdx(const char* name)
{
    SpriteData* bytes=data;
    int count=bytes->frameCount;
    for (int index=0;index<count;++index) {
        const SpriteFrame* frames=reinterpret_cast<const SpriteFrame*>(reinterpret_cast<const unsigned char*>(bytes)+bytes->frames);
        const char* frameName=reinterpret_cast<const char*>(bytes)+frames[index].nameOffset;
        if (strcmp(name,frameName)==0)
            return index;
    }
    return -1;
}


const ASpriteData::Anim* ASprite::GetAnim(int index) const
{
    const ASpriteData* spriteData = reinterpret_cast<const ASpriteData*>(data);
    const ASpriteData::Anim* animations = reinterpret_cast<const ASpriteData::Anim*>(
        reinterpret_cast<const unsigned char*>(spriteData) + spriteData->animations);
    return animations + index;
}

const SpriteFrame* ASprite::GetFrame(int index) const
{
    const ASpriteData* blob = reinterpret_cast<const ASpriteData*>(data);
    const ASpriteData::Frame* frames = reinterpret_cast<const ASpriteData::Frame*>(
        reinterpret_cast<const char*>(blob) + blob->frames);
    return reinterpret_cast<const SpriteFrame*>(frames + index);
}


const SpriteFrameModule* ASprite::GetFModule(int index) const
{
    const ASpriteData* blob = reinterpret_cast<const ASpriteData*>(data);
    const ASpriteData::FModule* modules = reinterpret_cast<const ASpriteData::FModule*>(
        reinterpret_cast<const unsigned char*>(blob) + blob->frameModules);
    return reinterpret_cast<const SpriteFrameModule*>(modules + index);
}


const SpriteModule* ASprite::GetModule(int index) const
{
    const ASpriteData* spriteData = reinterpret_cast<const ASpriteData*>(data);
    const ASpriteData::Module* modules = reinterpret_cast<const ASpriteData::Module*>(
        reinterpret_cast<const unsigned char*>(spriteData) + spriteData->modules);
    return reinterpret_cast<const SpriteModule*>(modules + index);
}

const SpriteBounds* ASprite::GetFrameRect(int frameIndex, int rectangle) const
{
    const ASpriteData::Frame* frame = reinterpret_cast<const ASpriteData::Frame*>(GetFrame(frameIndex));
    int index = frame->unknown22 + rectangle;
    const ASpriteData* spriteData = reinterpret_cast<const ASpriteData*>(data);
    const ASpriteData::__rect* rectangles = reinterpret_cast<const ASpriteData::__rect*>(
        reinterpret_cast<const unsigned char*>(spriteData) + spriteData->rectangles);
    return reinterpret_cast<const SpriteBounds*>(rectangles + index);
}

#if defined(__APPLE__)
int ASprite::GetAFrame(int animation, int time)
{
    const char* bytes = reinterpret_cast<const char*>(data);
    const char* animations = bytes + data->animations;
    const PackedSpriteAnimation* entry = reinterpret_cast<const PackedSpriteAnimation*>(animations + animation * 12);
    Application::GetInstance();
    int count = entry->count;
    int total = 0;
    for (int i = 0; i < count; ++i) {
        total += reinterpret_cast<const PackedSpriteAFrame*>(
            reinterpret_cast<const char*>(data) + data->animationFrames + (entry->firstFrame + i) * 9)->time;
        if (time < total)
            return i;
    }
    return count - 1;
}
#else
int ASprite::GetAFrame(int animation, int time)
{
    const ASpriteData* blob = reinterpret_cast<const ASpriteData*>(data);
    const ASpriteData::Anim* animations = reinterpret_cast<const ASpriteData::Anim*>(
        reinterpret_cast<const unsigned char*>(blob) + blob->animations);
    const ASpriteData::Anim* entry = animations + animation;
    Application::GetInstance();
    short count = entry->count;
    if (count > 0) {
        const ASpriteData* frameBlob = reinterpret_cast<const ASpriteData*>(data);
        const char* frames = reinterpret_cast<const char*>(frameBlob) + frameBlob->animationFrames;
        int total = 0;
        for (int i = 0; i < count; ++i) {
            total += *reinterpret_cast<const unsigned short*>(frames + (entry->firstFrame + i) * 9 + 2);
            if (__builtin_expect(time < total, 0))
                return i;
        }
    }
    return count - 1;
}
#endif


#if defined(__APPLE__)
// iPad reads the animation fields as unaligned halfwords (byte loads) and
// sums the frame times in float.
struct ASpriteUnalignedShort { short value; } __attribute__((packed));
struct ASpriteUnalignedUShort { unsigned short value; } __attribute__((packed));

float ASprite::GetAnimDuration(int animation)
{
    const ASpriteData* blob = reinterpret_cast<const ASpriteData*>(data);
    const ASpriteData::Anim* animations = reinterpret_cast<const ASpriteData::Anim*>(
        reinterpret_cast<const unsigned char*>(blob) + blob->animations);
    const ASpriteData::Anim* entry = animations + animation;
    Application::GetInstance();
    const int count = reinterpret_cast<const ASpriteUnalignedShort*>(&entry->count)->value;
    float total = 0.0f;
    for (int i = 0; i < count; ++i) {
        const ASpriteData* frameBlob = reinterpret_cast<const ASpriteData*>(data);
        const char* frames = reinterpret_cast<const char*>(frameBlob);
        frames += frameBlob->animationFrames;
        const int frame = i + reinterpret_cast<const ASpriteUnalignedShort*>(&entry->firstFrame)->value;
        total += reinterpret_cast<const ASpriteUnalignedUShort*>(frames + frame * 9 + 2)->value;
    }
    return total;
}
#else
int ASprite::GetAnimDuration(int animation)
{
    const ASpriteData* blob = reinterpret_cast<const ASpriteData*>(data);
    const ASpriteData::Anim* animations = reinterpret_cast<const ASpriteData::Anim*>(
        reinterpret_cast<const unsigned char*>(blob) + blob->animations);
    const ASpriteData::Anim* entry = animations + animation;
    Application::GetInstance();
    int total = 0;
    for (int i = 0; i < entry->count; ++i) {
        const ASpriteData* frameBlob = reinterpret_cast<const ASpriteData*>(data);
        const char* frames = reinterpret_cast<const char*>(frameBlob);
        frames += frameBlob->animationFrames;
        total += *reinterpret_cast<const unsigned short*>(frames + (entry->firstFrame + i) * 9 + 2);
    }
    return total;
}
#endif

int ASprite::GetAnimIdx(const char* name)
{
    ASpriteData* bytes=reinterpret_cast<ASpriteData*>(data);
    int count=bytes->animationCount;
    for (int index=0;index<count;++index) {
        const ASpriteData::Anim* animations=reinterpret_cast<const ASpriteData::Anim*>(reinterpret_cast<const unsigned char*>(bytes)+bytes->animations);
        const char* animationName=reinterpret_cast<const char*>(bytes)+animations[index].nameOffset;
        if (strcmp(name,animationName)==0)
            return index;
    }
    return -1;
}

// Native const-member ABI import: receiver followed by four integer arguments.
extern "C" void _ZNK7ASprite11PaintModuleEiiii(const ASprite*, int, int, int, int);

#include "../core/Geometry.h"
namespace irr { namespace core { extern matrix4 IdentityMatrix; } }
namespace {
// File-local views of the private ASprite and ASpriteData fields read by PaintModule.
struct PaintSpriteView {
    void* vtable;
    const char* data;
    bool ownsData;
    unsigned char unknown9[3];
    irr::video::ITexture* texture;
    SpriteBounds bounds;
    bool unknown32;
    bool unknown33;
    unsigned char unknown34[2];
    int unknown36;
    int unknown40;
    int unknown44;
    int unknown48;
#if defined(__APPLE__)
    float horizontalScale;
    float verticalScale;
#endif
};
#if defined(__APPLE__)
struct __attribute__((packed)) PackedModule {
    unsigned char kind, unknown1;
    short unknown2, unknown4, width, height;
};
struct __attribute__((packed)) PackedFrame {
    unsigned char unknown0[20];
    short firstModule;
    unsigned char unknown22[6];
};
struct __attribute__((packed)) PackedFModule {
    unsigned short module;
    short x, y;
    unsigned char unknown6, flags;
};
#endif
struct PaintBlobView {
    int counts[7];
    unsigned int images;
    unsigned int modules;
};
// Video driver view naming vtable slot 49, the source-rectangle draw2DImage overload.
class PaintDriverView {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9();
    virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14();
    virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23(); virtual void s24();
    virtual void s25(); virtual void s26(); virtual void s27(); virtual void s28(); virtual void s29();
    virtual void s30(); virtual void s31(); virtual void s32(); virtual void s33(); virtual void s34();
    virtual void s35(); virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39();
    virtual void s40(); virtual void s41(); virtual void s42(); virtual void s43(); virtual void s44();
    virtual void s45(); virtual void s46(); virtual void s47(); virtual void s48();
    virtual void draw2DImage(const irr::video::ITexture* texture, const irr::core::rect<int>& destRect,
        const irr::core::rect<int>& sourceRect, const irr::core::rect<int>* clipRect,
        irr::video::SColor* colors, bool useAlphaChannelOfTexture);
};
inline bool spriteHasTexture(const irr::video::ITexture* t) { return t != 0; }
inline int spriteAbsolute(const int& value) { return value < 0 ? -value : value; }
#if defined(__APPLE__)
// iPad: both far corners are summed before either is stored, as in retail.
inline irr::core::rect<int> spriteScaledDestRect(const irr::core::position2d<int>& pos, const irr::core::dimension2d<int>& size)
{
    irr::core::rect<int> result(pos.X, pos.Y, 0, 0);
    const int right = size.Width + pos.X;
    const int bottom = size.Height + pos.Y;
    result.LowerRightCorner.X = right;
    result.LowerRightCorner.Y = bottom;
    return result;
}
#endif
// Irrlicht 1.4.2 rect(position, dimension) constructor body.
inline irr::core::rect<int> spriteDestRect(const irr::core::position2d<int>& pos, const irr::core::dimension2d<int>& size)
{
    return irr::core::rect<int>(pos.X, pos.Y, pos.X + size.Width, pos.Y + size.Height);
}
}

#if defined(__APPLE__)
// Irrlicht 1.4 matrix members that the iPad keeps out of line in this unit
// (0x255e4 to 0x25f38).
// Copyright (C) 2002-2008 Nikolaus Gebhardt, altered; see core/Matrix4.h for
// the notice.
extern "C" {
void _ZNK3irr4core8CMatrix4IfE13getTransposedERS2_(const float* m, float* o) __attribute__((weak, noinline));
void _ZN3irr4core8CMatrix4IfE20setbyproduct_nocheckERKS2_S4_(float* m, const float* a, const float* b) __attribute__((weak, noinline));
irr::core::CMatrix4<float>& _ZN3irr4core8CMatrix4IfEmLERKS2_(irr::core::CMatrix4<float>* self, const irr::core::CMatrix4<float>& other) __attribute__((weak, noinline));

// The identity flag follows the sixteen elements.
static inline bool& matrixIdentityFlag(const void* matrix) { return *reinterpret_cast<bool*>(static_cast<char*>(const_cast<void*>(matrix)) + 64); }

void _ZNK3irr4core8CMatrix4IfE13getTransposedERS2_(const float* m, float* o)
{
    o[0] = m[0];
    o[1] = m[4];
    o[2] = m[8];
    o[3] = m[12];
    o[4] = m[1];
    o[5] = m[5];
    o[6] = m[9];
    o[7] = m[13];
    o[8] = m[2];
    o[9] = m[6];
    o[10] = m[10];
    o[11] = m[14];
    o[12] = m[3];
    o[13] = m[7];
    o[14] = m[11];
    o[15] = m[15];
    matrixIdentityFlag(o) = matrixIdentityFlag(m);
}

void _ZN3irr4core8CMatrix4IfE20setbyproduct_nocheckERKS2_S4_(float* m, const float* a, const float* b)
{
#define WCH_PRODUCT_ELEMENT(row, column) \
    m[(row) * 4 + (column)] = a[(column)] * b[(row) * 4] + a[4 + (column)] * b[(row) * 4 + 1] \
        + a[8 + (column)] * b[(row) * 4 + 2] + a[12 + (column)] * b[(row) * 4 + 3]
#define WCH_PRODUCT_ROW(row) \
    WCH_PRODUCT_ELEMENT(row, 0); WCH_PRODUCT_ELEMENT(row, 1); WCH_PRODUCT_ELEMENT(row, 2); WCH_PRODUCT_ELEMENT(row, 3)
    WCH_PRODUCT_ROW(0);
    WCH_PRODUCT_ROW(1);
    WCH_PRODUCT_ROW(2);
    WCH_PRODUCT_ROW(3);
#undef WCH_PRODUCT_ROW
#undef WCH_PRODUCT_ELEMENT
}
}
namespace irr { namespace core {
float reciprocal(float value) __attribute__((weak));

template<class T> bool CMatrix4<T>::getInverse(CMatrix4<T>& out) const
{
    if (definitelyIdentityMatrix) {
        out = *this;
        return true;
    }
    // Two-row minors, shared by the determinant and the adjugate.
    const T a = M[10] * M[15] - M[11] * M[14];
    const T b = M[15] * M[6] - M[14] * M[7];
    const T c = M[11] * M[6] - M[10] * M[7];
    const T d = M[15] * M[2] - M[14] * M[3];
    const T e = M[11] * M[2] - M[10] * M[3];
    const T f = M[7] * M[2] - M[6] * M[3];
    const T i = M[8] * M[13] - M[9] * M[12];
    const T g = M[13] * M[4] - M[12] * M[5];
    const T h = M[9] * M[4] - M[8] * M[5];
    const T j = M[13] * M[0] - M[12] * M[1];
    const T k = M[9] * M[0] - M[8] * M[1];
    const T l = M[5] * M[0] - M[4] * M[1];
    T determinant = a * l - b * k + c * j + d * h - e * g + f * i;
    if (__builtin_fabsf(determinant) <= 0.000001f)
        return false;
    out.M[0] = a * M[5] - b * M[9] + c * M[13];
    out.M[1] = d * M[9] - a * M[1] - e * M[13];
    out.M[2] = b * M[1] - d * M[5] + f * M[13];
    out.M[3] = e * M[5] - c * M[1] - f * M[9];
    out.M[4] = b * M[8] - a * M[4] - c * M[12];
    out.M[5] = a * M[0] - d * M[8] + e * M[12];
    out.M[6] = d * M[4] - b * M[0] - f * M[12];
    out.M[7] = c * M[0] - e * M[4] + f * M[8];
    out.M[8] = i * M[7] - g * M[11] + h * M[15];
    out.M[9] = j * M[11] - i * M[3] - k * M[15];
    out.M[10] = g * M[3] - j * M[7] + l * M[15];
    out.M[11] = k * M[7] - h * M[3] - l * M[11];
    out.M[12] = g * M[10] - i * M[6] - h * M[14];
    out.M[13] = i * M[2] - j * M[10] + k * M[14];
    out.M[14] = j * M[6] - g * M[2] - l * M[14];
    out.M[15] = h * M[2] - k * M[6] + l * M[10];
    determinant = reciprocal(determinant);
    for (int index = 0; index < 16; ++index)
        out.M[index] *= determinant;
    out.definitelyIdentityMatrix = definitelyIdentityMatrix;
    return true;
}

} }
// CMatrix4(const CMatrix4&, eConstructor), under its complete-object name: a
// constructor declared weak would only forward to its base-object copy.
extern "C" void _ZN3irr4core8CMatrix4IfEC1ERKS2_NS2_12eConstructorE(irr::core::CMatrix4<float>* self, const irr::core::CMatrix4<float>& other, int constructor) __attribute__((weak, noinline));
void _ZN3irr4core8CMatrix4IfEC1ERKS2_NS2_12eConstructorE(irr::core::CMatrix4<float>* self, const irr::core::CMatrix4<float>& other, int constructor)
{
    typedef irr::core::CMatrix4<float> Matrix;
    matrixIdentityFlag(self) = false;
    switch (constructor) {
    case Matrix::EM4CONST_IDENTITY:
        self->makeIdentity();
        break;
    case Matrix::EM4CONST_NOTHING:
        break;
    case Matrix::EM4CONST_COPY:
        *self = other;
        break;
    case Matrix::EM4CONST_TRANSPOSED:
        _ZNK3irr4core8CMatrix4IfE13getTransposedERS2_(reinterpret_cast<const float*>(&other), reinterpret_cast<float*>(self));
        break;
    case Matrix::EM4CONST_INVERSE:
        if (!other.getInverse(*self))
            memset(self, 0, 16 * sizeof(float));
        break;
    case Matrix::EM4CONST_INVERSE_TRANSPOSED:
        if (!other.getInverse(*self))
            memset(self, 0, 16 * sizeof(float));
        else {
            Matrix transposed(Matrix::EM4CONST_NOTHING);
            _ZNK3irr4core8CMatrix4IfE13getTransposedERS2_(reinterpret_cast<const float*>(self), reinterpret_cast<float*>(&transposed));
            *self = transposed;
        }
        break;
    }
}

extern "C" irr::core::CMatrix4<float>& _ZN3irr4core8CMatrix4IfEmLERKS2_(irr::core::CMatrix4<float>* self, const irr::core::CMatrix4<float>& other)
{
    typedef irr::core::CMatrix4<float> Matrix;
    if (!matrixIdentityFlag(&other)) {
        if (matrixIdentityFlag(self))
            return *self = other;
        const Matrix copy(*self, Matrix::EM4CONST_COPY);
        _ZN3irr4core8CMatrix4IfE20setbyproduct_nocheckERKS2_S4_(reinterpret_cast<float*>(self),
            reinterpret_cast<const float*>(&copy), reinterpret_cast<const float*>(&other));
        matrixIdentityFlag(self) = false;
    }
    return *self;
}
#endif

extern "C" void _ZNK7ASprite11PaintModuleEiiii(const ASprite* sprite, int module, int x, int y, int flags)
{
    PaintSpriteView* self = reinterpret_cast<PaintSpriteView*>(const_cast<ASprite*>(sprite));
    if (spriteHasTexture(self->texture)) {
    Application* app = Application::GetInstance();
    const char* bytes = self->data;
    const PaintBlobView* blob = reinterpret_cast<const PaintBlobView*>(bytes);
    const ASpriteData::Module* modules = reinterpret_cast<const ASpriteData::Module*>(bytes + blob->modules);
    const ASpriteData::Module* record = modules + module;
#if defined(__APPLE__)
    // iPad: packed module records (byte loads).
    const PackedModule* entry = reinterpret_cast<const PackedModule*>(record);
    int sourceX = entry->unknown2;
    int sourceY = entry->unknown4;
#else
    const SpriteModule* entry = reinterpret_cast<const SpriteModule*>(record);
    int sourceX = record->unknown2;
    int sourceY = record->unknown4;
#endif
    int width = entry->width;
    int height = entry->height;
    if (self->unknown32) {
        self->bounds.left = irr::core::min_(x, self->bounds.left);
        self->bounds.top = irr::core::min_(y, self->bounds.top);
        self->bounds.right = irr::core::max_(self->bounds.right, x + width);
        self->bounds.bottom = irr::core::max_(self->bounds.bottom, y + height);
    } else if (entry->kind != 5) {
#if !defined(__APPLE__)
    if (self->unknown33) { x += 165; y -= 80; }
#endif
    int clipWidth = self->unknown44;
    if (clipWidth < 0) clipWidth = width;
    int clipHeight = self->unknown48;
    if (clipHeight < 0) clipHeight = height;
#if defined(__APPLE__)
    float horizontal;
    float vertical;
    Application::GetInstance()->unknown1f11c(horizontal, vertical);
#endif
    irr::core::rect<int> clip(x + self->unknown36, y + self->unknown40, x + clipWidth, y + clipHeight);
    irr::core::rect<int> source(sourceX, sourceY, sourceX + width, sourceY + height);
    if (flags & 16) {
        int value = source.LowerRightCorner.X;
        source.LowerRightCorner.X = source.UpperLeftCorner.X;
        source.UpperLeftCorner.X = value;
    }
    if (flags & 32) {
        int value = source.LowerRightCorner.Y;
        source.LowerRightCorner.Y = source.UpperLeftCorner.Y;
        source.UpperLeftCorner.Y = value;
    }
#if defined(__APPLE__)
    // iPad: sprites are scaled to the screen, then moved by the global transform.
    irr::core::matrix4 transform;
    const float tall = vertical * self->verticalScale;
    transform.mutableElement(0) = horizontal * self->horizontalScale;
    transform.mutableElement(5) = tall;
    transform.mutableElement(10) = 1.0f;
    _ZN3irr4core8CMatrix4IfEmLERKS2_(&transform, reinterpret_cast<const irr::core::matrix4&>(_ZN7ASprite18s_global_transformE));
    app->GetDevice()->getVideoDriver()->setTransform(irr::video::ETS_WORLD, transform);
#else
    app->GetDevice()->getVideoDriver()->setTransform(irr::video::ETS_WORLD, ASprite::s_global_transform);
#endif
#if defined(__APPLE__)
    reinterpret_cast<PaintDriverView*>(app->GetDevice()->getVideoDriver())->draw2DImage(self->texture,
        spriteScaledDestRect(irr::core::position2d<int>(x, y), irr::core::dimension2d<int>(spriteAbsolute(source.LowerRightCorner.X - source.UpperLeftCorner.X), spriteAbsolute(source.LowerRightCorner.Y - source.UpperLeftCorner.Y))),
        source, &clip, ASprite::s_global_color, true);
#else
    reinterpret_cast<PaintDriverView*>(app->GetDevice()->getVideoDriver())->draw2DImage(self->texture,
        spriteDestRect(irr::core::position2d<int>(x, y),
            irr::core::dimension2d<int>(spriteAbsolute(source.LowerRightCorner.X - source.UpperLeftCorner.X),
                                        spriteAbsolute(source.LowerRightCorner.Y - source.UpperLeftCorner.Y))),
        source, &clip, ASprite::s_global_color, true);
#endif
    app->GetDevice()->getVideoDriver()->setTransform(irr::video::ETS_VIEW, irr::core::IdentityMatrix);
    }
    }
}

#if defined(__APPLE__)
// iPad: packed records (byte loads).
void ASprite::PaintFModule(int frame, int module, int x, int y, int flags) const
{
    const ASpriteData* blob = reinterpret_cast<const ASpriteData*>(data);
    const unsigned char* bytes = reinterpret_cast<const unsigned char*>(blob);
    const PackedFrame* entry = reinterpret_cast<const PackedFrame*>(
        bytes + (blob->frames + static_cast<unsigned int>(frame) * sizeof(PackedFrame)));
    int index = entry->firstModule + module;
    const PackedFModule* frameModules = reinterpret_cast<const PackedFModule*>(bytes + blob->frameModules);
    const PackedFModule* record = frameModules + index;
    unsigned int moduleFlags = record->flags;
    unsigned int moduleIndex = record->module;
    if (moduleFlags & 8) {
        PaintFrame(moduleIndex, x + record->x, y + record->y, flags ^ ((moduleFlags & 15) << 4));
    } else {
        int flipX = flags & 16;
        int px = flipX ? x - record->x : x + record->x;
        int flipY = flags & 32;
        int py = flipY ? y - record->y : y + record->y;
        if (flipX) {
            const PackedModule* shape = reinterpret_cast<const PackedModule*>(
                bytes + (blob->modules + moduleIndex * sizeof(PackedModule)));
            px -= shape->width;
        }
        if (flipY) {
            const PackedModule* shape = reinterpret_cast<const PackedModule*>(
                bytes + (blob->modules + moduleIndex * sizeof(PackedModule)));
            py -= shape->height;
        }
        _ZNK7ASprite11PaintModuleEiiii(this, moduleIndex, px, py, flags ^ ((moduleFlags & 15) << 4));
    }
}
#else
void ASprite::PaintFModule(int frame, int module, int x, int y, int flags) const
{
    const ASpriteData* blob = reinterpret_cast<const ASpriteData*>(data);
    const unsigned char* bytes = reinterpret_cast<const unsigned char*>(blob);
    const ASpriteData::Frame* entry = reinterpret_cast<const ASpriteData::Frame*>(
        bytes + (blob->frames + static_cast<unsigned int>(frame) * sizeof(ASpriteData::Frame)));
    int index = entry->firstModule + module;
    const ASpriteData::FModule* frameModules = reinterpret_cast<const ASpriteData::FModule*>(bytes + blob->frameModules);
    const ASpriteData::FModule* record = frameModules + index;
    unsigned int moduleFlags = record->flags;
    unsigned int moduleIndex = record->module;
    if (moduleFlags & 8) {
        PaintFrame(moduleIndex, x + record->x, y + record->y, flags ^ ((moduleFlags & 15) << 4));
    } else {
        int flipX = flags & 16;
        int px = flipX ? x - record->x : x + record->x;
        int flipY = flags & 32;
        int py = flipY ? y - record->y : y + record->y;
        if (flipX) {
            const ASpriteData::Module* shape = reinterpret_cast<const ASpriteData::Module*>(
                bytes + (blob->modules + moduleIndex * sizeof(ASpriteData::Module)));
            px -= shape->width;
        }
        if (flipY) {
            const ASpriteData::Module* shape = reinterpret_cast<const ASpriteData::Module*>(
                bytes + (blob->modules + moduleIndex * sizeof(ASpriteData::Module)));
            py -= shape->height;
        }
        _ZNK7ASprite11PaintModuleEiiii(this, moduleIndex, px, py, flags ^ ((moduleFlags & 15) << 4));
    }
}
#endif

namespace {
// File-local view of the private ASpriteData section offsets read by GetPixelInfoInFrame.
struct PixelBlobView {
    int counts[7];
    unsigned int images;
    unsigned int modules;
    unsigned int rectangles;
    unsigned int frames;
    unsigned int frameModules;
};
}

extern "C" bool _ZN7ASprite19GetPixelInfoInFrameEiiiRiS0_(ASprite* sprite, int frame, int x, int y, int& moduleIndex, int& color)
{
    PaintSpriteView* self = reinterpret_cast<PaintSpriteView*>(sprite);
    const PixelBlobView* blob = reinterpret_cast<const PixelBlobView*>(self->data);
    const char* frames = reinterpret_cast<const char*>(blob);
    frames += blob->frames;
    const ASpriteData::Frame* entry = reinterpret_cast<const ASpriteData::Frame*>(frames) + frame;
    for (int i = 0; i < entry->moduleCount; ++i) {
        const PixelBlobView* recordBlob = reinterpret_cast<const PixelBlobView*>(self->data);
        const char* records = reinterpret_cast<const char*>(recordBlob);
        records += recordBlob->frameModules;
        const int index = entry->firstModule + i;
        const ASpriteData::FModule* record = reinterpret_cast<const ASpriteData::FModule*>(records) + index;
        const char* modules = reinterpret_cast<const char*>(recordBlob);
        modules += recordBlob->modules;
        const ASpriteData::Module* module = reinterpret_cast<const ASpriteData::Module*>(modules) + record->module;
        if (module->kind == 0) {
            ASpriteData::__rect rect; rect.left = 0; rect.right = 0; rect.top = 0; rect.bottom = 0;
            rect.left = record->x; rect.right = record->x + module->width;
            rect.top = record->y; rect.bottom = record->y + module->height;
            if (rect.isIntersecting(x, y)) {
                int imageIndex = module->unknown1;
                const PixelBlobView* imageBlob = reinterpret_cast<const PixelBlobView*>(self->data);
                const char* images = reinterpret_cast<const char*>(imageBlob);
                images += imageBlob->images;
                const ASpriteData::Image* image = reinterpret_cast<const ASpriteData::Image*>(images) + imageIndex;
                int row = image->unknown0 * (module->unknown4 - record->y + y);
                int column = module->unknown2 - record->x;
                const unsigned char pixel = (reinterpret_cast<const unsigned char*>(imageBlob) + image->unknown16 + (x + row))[column];
                moduleIndex = index;
                const char* bytes = self->data;
                const char* palette = bytes;
                palette += image->unknown12;
                unsigned int paletteOffset = reinterpret_cast<const unsigned int*>(palette)[1];
                color = reinterpret_cast<const unsigned int*>(bytes + paletteOffset)[pixel] & 0x00ffffffu;
                return true;
            }
        }
    }
    return false;
}

// ASprite::s_global_transform's storage: the startup callback above
// constructs the matrix in place (16 elements and its identity flag), as for
// the other startup-constructed objects in LocalStartupStorage.h.
#if !defined(__APPLE__) // iPad: defined before PaintModule
struct LocalMatrix4Storage { float elements[16]; bool identity; };
extern "C" { LocalMatrix4Storage _ZN7ASprite18s_global_transformE; }
#endif
