/*
 * AnimObject
 *
 * Original file: AnimObject.cpp
 * Area:          characters
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of AnimObject.cpp here, in the order they appear in the library.
 */

#include "../core/Sections.h"
#include "AnimObject.h"
#include "../core/ASprite.h"

float FSelect(float value, float positive, float negative)
{
    float result;
    if (value >= 0.0f)
        result = positive;
    else
        result = negative;
    return result;
}

float PlayPolicy_Onetime(float, float, float end) { return end; }

void AnimObject::Unload() { sprite = 0; }
void AnimObject::Load() { Unload(); }

AnimObject::AnimObject() : sprite(0)
{
    Reset();
    frameStep = 0.5f;
}

AnimObject::~AnimObject() { Unload(); }

void AnimObject::SetPosition(float px, float py, float pz)
{
    x = px;
    y = py;
    z = pz;
}

void AnimObject::ChangeAnim(int id) { animation = id; }
void AnimObject::Restart() { frame = 0.0f; }

#if defined(__APPLE__)
void AnimObject::SetAnim(int id)
{
    if (animation == id) {
        if (id > -1)
            return;
    }
    ChangeAnim(id);
    Restart();
    frameLimit = 0x00ffffff;
}
#else
void AnimObject::SetAnim(int id)
{
    if (id != animation || id + 1 <= 0) {
        ChangeAnim(id);
        Restart();
        frameLimit = 0x00ffffff;
    }
}
#endif

void AnimObject::SetAnim(int id, int limit)
{
    SetAnim(id);
    frameLimit = limit;
}

static const SpriteBounds emptyAnimBounds
    WCH_SECTION(".rodata.empty_anim_bounds") = {0, 0, 0, 0};

SpriteBounds AnimObject::GetCurrentBoundingRect()
{
    if (sprite) {
        int animationFrame = sprite->GetAFrame(animation, static_cast<int>(frame));
        return sprite->GetAnimFrameBoundingRect(animation, animationFrame);
    }
    return emptyAnimBounds;
}

void AnimObject::Draw()
{
    if (sprite && animation >= 0) {
        int animationFrame = sprite->GetAFrame(animation, static_cast<int>(frame));
        int px = static_cast<int>(x);
        int py = static_cast<int>(y);
        sprite->PaintAFrame(animation, animationFrame, px, py, 0);
    }
}

extern "C" float fmodf(float value, float divisor);
float FSelect(float value, float positive, float negative);

float PlayPolicy_Loop(float start, float end, float next)
{
    float duration = end - start;
    if (next >= 0.0f)
        return fmodf(next, duration);
    float wrapped = fmodf(next + duration, duration);
    return wrapped + FSelect(wrapped, 0.0f, duration);
}

#if defined(__APPLE__)
// iPad: the frame advance scales with the elapsed time (ms / 50)
void AnimObject::UpdateFrame(float elapsed)
{
    if (!sprite || animation < 0)
        return;
    float duration = static_cast<float>(sprite->GetAnimDuration(animation));
    float next = elapsed / 50.0f * speed + frame;
    if (frameLimit)
        frame = PlayPolicy_Loop(0.0f, duration, next);
    else
        frame = PlayPolicy_Onetime(0.0f, duration, next);
    if (duration <= frame)
        frame = duration - 1.0f;
    else if (frame < 0.0f)
        frame = 0.0f;
}

void AnimObject::Update(int elapsed) { UpdateFrame(static_cast<float>(elapsed)); }
#endif

void AnimObject::UpdateFrame()
{
    if (!sprite || animation < 0)
        return;
    float duration = static_cast<float>(sprite->GetAnimDuration(animation));
    float next = frameStep * speed + frame;
    if (frameLimit)
        frame = PlayPolicy_Loop(0.0f, duration, next);
    else
        frame = PlayPolicy_Onetime(0.0f, duration, next);
    if (duration <= frame)
        frame = duration - 1.0f;
    else if (frame < 0.0f)
        frame = 0.0f;
}

#if !defined(__APPLE__)
void AnimObject::Update(int) { UpdateFrame(); }
#endif

static inline bool IsPlayingBackward(float value)
{
    return value < 0.0f;
}

#if defined(__APPLE__)
// iPad: the end test scales with the elapsed time, like UpdateFrame
bool AnimObject::IsAnimOver(float elapsed)
{
    float end = sprite->GetAnimDuration(animation);
    if (end <= 1.0f)
        return false;
    float next = elapsed / 50.0f * speed + frame;
#if defined(__APPLE__)
    // The inverted tests with jumps give the retail quiet vcmp.
    if (!(speed < 0.0f))
        goto forward;
    if (!(next <= 0.0f))
        goto forward;
    return true;
forward:
    if (speed > 0.0f)
        return next >= end;
    return false;
#else
    bool backward = IsPlayingBackward(speed);
    if (backward && next <= 0.0f)
        return true;
    if (speed > 0.0f)
        return next >= end;
    return false;
#endif
}
#endif

bool AnimObject::IsAnimOver()
{
    int duration = sprite->GetAnimDuration(animation);
    if (duration > 1) {
        float end = static_cast<float>(duration);
        float next = speed * frameStep + frame;
        if (IsPlayingBackward(speed) && next <= 0.0f)
            return true;
        if (speed > 0.0f) {
            bool over = next >= end;
            return over;
        }
    }
    return false;
}

// Recovered translation-unit SDK startup callbacks.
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

static void __static_initialization_and_destruction_0(int initialize, int priority) __attribute__((used));
static void __static_initialization_and_destruction_0(int initialize, int priority)
{
    if (initialize == 1) if (priority == 65535) {
        irr::scene::quake3::LocalStringStorage& value = irr::scene::quake3::irrEmptyStringc;
        value.array = 0;
        value.allocated = 0;
        value.used = 0;
        value.reference = false;
        _ZN3irr4core6stringIcNS0_12irrAllocatorIcEEEaSIcEERS4_PKT_(&value, localStartupEmptyText);
        __aeabi_atexit(0, reinterpret_cast<void (*)(void*)>(__tcf_2), &__dso_handle);
        new (irr::ps::vHalf) irr::ps::LocalVector3(0.5f, 0.5f, 0.5f);
    }
}

extern "C" {
static void _GLOBAL__I__Z7FSelectfff() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__Z7FSelectfff;
static void _GLOBAL__I__Z7FSelectfff()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}

void AnimObject::Reset()
{
    x = 0.0f;
    y = 0.0f;
    z = 0.0f;
    animation = -1;
    frame = 0.0f;
    frameLimit = 0;
    speed = 1.0f;
    unknown32 = false;
}
