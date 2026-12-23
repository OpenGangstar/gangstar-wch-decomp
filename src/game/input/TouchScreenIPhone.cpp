/*
 * TouchScreenIPhone
 *
 * Original file: TouchScreenIPhone.cpp
 * Area:          input
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of TouchScreenIPhone.cpp here, in the order they appear in the library.
 */

// Recovered translation-unit SDK startup callbacks.
#include "../core/Sections.h"
#include "../core/LocalSdkStartupStorage.h"
#include "../core/LocalStartupText.h"
#include "../rendering/GS3DStuff.h"
#include "TouchScreenIPhone.h"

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
static void _GLOBAL__I__ZN17TouchScreenIPhoneC2Effff() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN17TouchScreenIPhoneC2Effff;
static void _GLOBAL__I__ZN17TouchScreenIPhoneC2Effff()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}

TouchScreenIPhone::~TouchScreenIPhone()
{
}

#if !defined(__APPLE__)
bool TouchScreenIPhone::OnEvent(const irr::SEvent& event)
{
    static bool isDown = false;
    if (event.type != irr::SEvent::MouseInputEvent)
        return false;

    Point2D<short> point(static_cast<short>(event.mouse.x), static_cast<short>(event.mouse.y));
    if (GS3DStuff::s_orientation == 1) {
        point.x = 480 - point.x;
        point.y = 320 - point.y;
    }
    switch (event.mouse.event) {
    case irr::SEvent::LeftPressed:
        isDown = true;
        touchBegan(point, 0);
        return true;
    case irr::SEvent::MouseMoved:
        if (!isDown)
            return false;
        touchMoved(point, 0);
        return true;
    case irr::SEvent::LeftReleased:
        isDown = false;
        touchEnded(point, 0);
        return true;
    }
    return false;
}
#endif

short TouchScreenIPhone::getLeftBound() const
{
    return left;
}

short TouchScreenIPhone::getRightBound() const
{
    return right;
}

short TouchScreenIPhone::getTopBound() const
{
    return top;
}

short TouchScreenIPhone::getBottomBound() const
{
    return bottom;
}

long TouchScreenIPhone::getTouchIDInRegion(const irr::core::rect<float>& region) const
{
    return TouchScreenBase::getTouchIDInRegion(region);
}

bool TouchScreenIPhone::isRegionPressed(const irr::core::rect<float>& region) const
{
    return TouchScreenBase::isRegionPressed(region);
}

TouchScreenIPhone::TouchScreenIPhone(float left, float top, float right, float bottom)
{
    this->left = static_cast<short>(left);
    this->right = static_cast<short>(right);
    this->top = static_cast<short>(top);
    this->bottom = static_cast<short>(bottom);
}

#if defined(__APPLE__)
// Set while the city is being (re)loaded (GS3DStuff.cpp). Retail reaches it
// through a pointer from every known user, so another unit defines it: one
// linked between the Objective-C views and GS3DStuff.cpp, not known which.
extern "C" {
extern bool unknown4ee140;
bool unknown4ee140 = false;
}
// 0x4ee141, the next byte: set by Menus::Infos::GotFocus.
extern bool g_infosGotFocus;
bool g_infosGotFocus = false;

// 0x213a8 (Objective-C): whether the application takes input.
extern "C" bool unknown213a8();

namespace {
// TouchScreenBase::enabled is private: an explicit instantiation may name it.
bool isTouchEnabled(const TouchScreenBase& screen);
template<bool TouchScreenBase::*Member>
struct TouchEnabledAccess {
    friend inline bool isTouchEnabled(const TouchScreenBase& screen) { return screen.*Member; }
};
template struct TouchEnabledAccess<&TouchScreenBase::enabled>;
}

#define WCH_TOUCH_HANDLER(name, handler) \
void TouchScreenIPhone::name(float x, float y, double, int, float, float, long touch) \
{ \
    if (isTouchEnabled(*this) && unknown213a8()) { \
        const long id = getID(touch); \
        if (id >= 0) { \
            Point2D<short> point(static_cast<short>(x), static_cast<short>(y)); \
            ConvertCoord(point); \
            TouchScreenBase::handler(point, id); \
        } \
    } \
}
WCH_TOUCH_HANDLER(unknown28ac4, touchCancelled)
WCH_TOUCH_HANDLER(unknown28b74, touchBegan)
WCH_TOUCH_HANDLER(unknown28c24, touchMoved)
WCH_TOUCH_HANDLER(unknown28cd4, touchEnded)
#endif
