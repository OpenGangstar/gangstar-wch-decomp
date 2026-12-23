/*
 * TouchScreenBase
 *
 * Original file: TouchScreenBase.cpp
 * Area:          input
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of TouchScreenBase.cpp here, in the order they appear in the library.
 */

// Recovered translation-unit SDK string startup callbacks.
#include "../core/Sections.h"
#include "../core/LocalStringStartupStorage.h"
#include "../core/LocalStartupText.h"
#include "../core/Rct.h"
#include "../core/Rect.h"
#include "../rendering/GS3DStuff.h"
#include "TouchScreenBase.h"
#include "TouchIDListSupport.h"

void operator delete(void*) throw();
extern "C" {
static void __tcf_0() __attribute__((used));
}

extern void* __dso_handle;
extern "C" {
int __aeabi_atexit(void*, void (*)(void*), void*);
void* _ZN3irr4core6stringIcNS0_12irrAllocatorIcEEEaSIcEERS4_PKT_(void*, const char*) __attribute__((weak));
}

void TouchScreenBase::ConvertCoord(Point2D<short>& point)
{
#if defined(__APPLE__)
    // iPad screen: 1024 x 768.
    switch (GS3DStuff::s_orientation) {
    case 3: {
        const short x = point.x;
        point.x = point.y;
        point.y = 768 - x;
        break;
    }
    case 2:
        point.x = 1024 - point.x;
        point.y = 768 - point.y;
        break;
    case 1: {
        const short x = point.x;
        point.x = 1024 - point.y;
        point.y = x;
        break;
    }
    }
#else
    switch (GS3DStuff::s_orientation) {
    case 1: {
        const short x = point.x;
        point.x = 480 - point.y;
        point.y = x;
        break;
    }
    case 3: {
        const short x = point.x;
        point.x = point.y;
        point.y = 320 - x;
        break;
    }
    case 2:
        point.x = 480 - point.x;
        point.y = 320 - point.y;
        break;
    }
#endif
}

TouchScreenBase::TouchScreenBase()
{
    enabled = true;
    slotCount = 0;
    currentTime = 0.0;
}

TouchScreenBase::~TouchScreenBase()
{
    clear();
}

void TouchScreenBase::clear()
{
    for (int i = 0; i < 8; ++i)
        points[i].active = false;
}

void TouchScreenBase::clearTouchPoint(long id)
{
    points[id].active = false;
}

static const char releaseMessage[] = "Finger removal detected";
static const char cancelMessage[] = "INTERRUPTED";
static const char moveMessage[] = "Finger movement detected";

void TouchScreenBase::touchEnded(const Point2D<short>& point, long id)
{
    _trace(releaseMessage);
    touchCancelled(point, id);
}

void TouchScreenBase::touchCancelled(const Point2D<short>&, long id)
{
    _trace(cancelMessage);
    points[id].active = false;
    points[id].externalId = -1;
    if (slotCount - 1 == id)
        --slotCount;
}

#if defined(__APPLE__)
const double TouchScreenBase::CLEAN_UP_DELAY = 0.3;
#else
const double TouchScreenBase::CLEAN_UP_DELAY = 0.5;
#endif

void TouchScreenBase::update(double elapsed)
{
    currentTime = elapsed;
    for (int i = 0; i < 8; ++i) {
        _TouchPointInfo& slot = points[i];
        if (!slot.hasPoints && slot.lastTouchTime + CLEAN_UP_DELAY < currentTime) {
            if (slot.active) {
                slot.active = false;
                slot.externalId = -1;
                if (slotCount == i)
                    slotCount = i - 1;
            }
        } else if (slot.active) {
            slotCount = i + 1;
        }
    }
}

void TouchScreenBase::touchMoved(const Point2D<short>& point, long id)
{
    _trace(moveMessage);
    _TouchPointInfo& slot = points[id];
    if (!slot.active)
        return;

    slot.previous = slot.current;
    slot.current = point;
    slot.lastTouchTime = currentTime;
    ++slot.numPoints;

    const short firstX = slot.first.x;
    const short currentX = slot.current.x;
    const int firstY = slot.first.y;
    const int currentY = slot.current.y;
    const int dx = firstX - currentX;
    const int dy = firstY - currentY;
#if defined(__APPLE__)
    // iPad 1.0.0 also records the vertical direction.
    if (dx * dx + dy * dy >= 144 && slot.swipeDirection == 0) {
        if (firstX < currentX)
            slot.swipeDirection = 4;
        else
            slot.swipeDirection = 2;
        if (slot.first.y < slot.current.y)
            slot.swipeDirection |= 16;
        else
            slot.swipeDirection |= 8;
    }
#else
    if (dx * dx + dy * dy >= 144 && slot.swipeDirection == 0) {
        if (firstX < currentX)
            slot.swipeDirection = 2;
        else
            slot.swipeDirection = 1;
    }
#endif
}

void TouchScreenBase::_trace(const char*) const
{
}

Point2D<short>* TouchScreenBase::getTouchPoint(long id)
{
    if (points[id].active && points[id].hasPoints)
        return &points[id].current;
    return 0;
}

Point2D<short>* TouchScreenBase::getFirstTouchPoint(long id)
{
    if (points[id].active && points[id].hasPoints)
        return &points[id].first;
    return 0;
}

#if defined(__APPLE__)
Point2D<short>* TouchScreenBase::getPreviousTouchPoint(long id)
{
    if (points[id].active && points[id].hasPoints)
        return &points[id].previous;
    return 0;
}
#endif

int TouchScreenBase::getNumPoints(long id) const
{
    int count = 0;
    if (points[id].active && points[id].hasPoints)
        count = points[id].numPoints;
    return count;
}

int TouchScreenBase::getSwipeDirection(long id) const
{
    if (points[id].active && points[id].hasPoints)
        return points[id].swipeDirection;
    return 0;
}

long TouchScreenBase::getID(long externalId)
{
    long freeSlot = -1;
    long i = 0;
    for (; i < 8; ++i) {
        if (points[i].externalId == externalId)
            return i;
        if (!points[i].active && freeSlot == -1)
            freeSlot = i;
    }

    // A new external ID requires a free touch slot.
#if defined(__APPLE__)
    // The iPad checks that one was found.
    if (static_cast<unsigned long>(freeSlot) < 8)
#endif
    points[freeSlot].externalId = externalId;
    return freeSlot;
}

void TouchScreenBase::enable()
{
    enabled = true;
}

void TouchScreenBase::disable()
{
    enabled = false;
}

bool TouchScreenBase::isEnabled() const
{
    return enabled;
}

void TouchScreenBase::getDimension(Rct<short>& result) const
{
    const short left = getLeftBound();
    const short top = getTopBound();
    const short right = getRightBound();
    const short bottom = getBottomBound();

    result.left = left;
    result.top = top;
    result.right = right;
    result.bottom = bottom;
}

Rct<short> TouchScreenBase::getDimension() const
{
    const short left = getLeftBound();
    const short top = getTopBound();
    const short right = getRightBound();
    const short bottom = getBottomBound();

    return Rct<short>(left, top, right, bottom);
}

extern "C" {
static void __tcf_0()
{
    irr::scene::quake3::LocalStringStorage& value = irr::scene::quake3::irrEmptyStringc;
    if (!value.reference && value.array && value.array != WCH_LOCAL_INLINE_BUFFER(value))
        ::operator delete(value.array);
}
}

template struct Rct<short>;

#if defined(__APPLE__)
// The iPad tests a float copy of the point with an out-of-line
// Irrlicht-style rect::isPointInside (0x285e4).
static bool __attribute__((noinline)) regionContainsPoint(const irr::core::rect<float>& region,
                                                         const irr::core::position2d<float>& pos)
{
    return region.UpperLeftCorner.X <= pos.X && region.UpperLeftCorner.Y <= pos.Y &&
           region.LowerRightCorner.X >= pos.X && region.LowerRightCorner.Y >= pos.Y;
}

static inline bool __attribute__((always_inline)) containsTouchPoint(const irr::core::rect<float>& region,
                                                                    const Point2D<short>& point)
{
    return regionContainsPoint(region, irr::core::position2d<float>(point.x, point.y));
}

#else
static inline bool containsTouchPoint(const irr::core::rect<float>& region,
                                      const Point2D<short>& point)
{
    const float x = point.x;
    const float y = point.y;
    const float left = region.UpperLeftCorner.X;
    if (!(x >= left))
        return false;
    const float top = region.UpperLeftCorner.Y;
    if (!(y >= top))
        return false;
    const float right = region.LowerRightCorner.X;
    if (!(x <= right))
        return false;
    const float bottom = region.LowerRightCorner.Y;
    return y <= bottom;
}
#endif

long TouchScreenBase::getTouchIDInitiatedInRegion(const irr::core::rect<float>& region) const
{
    for (int i = 0; i < slotCount; ++i) {
        const _TouchPointInfo& slot = points[i];
        if (containsTouchPoint(region, slot.first) && slot.hasPoints && slot.active)
            return i;
    }
    return -1;
}

bool TouchScreenBase::isRegionPressed(const irr::core::rect<float>& region) const
{
    for (int i = 0; i < slotCount; ++i) {
        const _TouchPointInfo& slot = points[i];
        if (containsTouchPoint(region, slot.current) && slot.hasPoints && slot.active)
            return true;
    }
    return false;
}

long TouchScreenBase::getTouchIDInRegion(const irr::core::rect<float>& region) const
{
    for (int i = 0; i < slotCount; ++i) {
        const _TouchPointInfo& slot = points[i];
        if (containsTouchPoint(region, slot.current) && slot.hasPoints && slot.active)
            return i;
    }
    return -1;
}

TouchIDList TouchScreenBase::getTouchIDList() const
{
    TouchIDList list;
    for (int i = 0; i < 8; ++i) {
        if (points[i].active)
            list.push_back(i);
    }
    list.sort();
    return list;
}

inline TouchScreenBase::_TouchPointInfo::~_TouchPointInfo()
{
}

#include "../core/IPadSdkStartup.h"
static void __static_initialization_and_destruction_0(int initialize, int priority) __attribute__((used));
static void __static_initialization_and_destruction_0(int initialize, int priority)
{
#if defined(__APPLE__)
    WCH_IPAD_SDK_STARTUP(__tcf_0)
#else
    if (initialize == 1) if (priority == 65535) {
        irr::scene::quake3::LocalStringStorage& value = irr::scene::quake3::irrEmptyStringc;
        value.array = 0;
        value.allocated = 0;
        value.used = 0;
        value.reference = false;
        _ZN3irr4core6stringIcNS0_12irrAllocatorIcEEEaSIcEERS4_PKT_(&value, localStartupEmptyText);
        __aeabi_atexit(0, reinterpret_cast<void (*)(void*)>(__tcf_0), &__dso_handle);
    }
#endif
}

extern "C" {
static void _GLOBAL__I__ZN15TouchScreenBase14CLEAN_UP_DELAYE() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN15TouchScreenBase14CLEAN_UP_DELAYE;
static void _GLOBAL__I__ZN15TouchScreenBase14CLEAN_UP_DELAYE()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}

Point2D<short> TouchScreenBase::getTouchDisplacement(long id) const
{
#if defined(__APPLE__)
    // The iPad shares one empty-result return.
    if (points[id].active && points[id].hasPoints) {
        const Point2D<short>& first = points[id].first;
        const Point2D<short>& current = points[id].current;
        const short currentX = current.x;
        if (first.x == currentX && current.y == first.y)
            return Point2D<short>();

        const Point2D<short>& previous = points[id].previous;
        return Point2D<short>(currentX - previous.x, current.y - previous.y);
    }
    return Point2D<short>();
#else
    if (!points[id].active || !points[id].hasPoints)
        return Point2D<short>();

    const Point2D<short>& first = points[id].first;
    const Point2D<short>& current = points[id].current;
    const short currentX = current.x;
    if (first.x == currentX && current.y == first.y)
        return Point2D<short>();

    const Point2D<short>& previous = points[id].previous;
    return Point2D<short>(currentX - previous.x, current.y - previous.y);
#endif
}

static const char beginMessage[] = "Finger pression detected";

void TouchScreenBase::touchBegan(const Point2D<short>& point, long id)
{
    _trace(beginMessage);
    if (slotCount < id)
        slotCount = id + 1;

    _TouchPointInfo& slot = points[id];
    if (!slot.active) {
        Point2D<short> p(point);
        slot.first = p;
        slot.swipeDirection = 0;
        slot.numPoints = 1;
    }

    slot.previous = slot.current;
    slot.current = point;
#if defined(__APPLE__)
    slot.hasPoints = true;
    slot.active = true;
#else
    slot.active = true;
    slot.hasPoints = true;
#endif
    slot.lastTouchTime = currentTime;
}
