/*
 * Wheel
 *
 * Original file: Wheel.cpp
 * Area:          vehicles
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of Wheel.cpp here, in the order they appear in the library.
 */

// Recovered translation-unit SDK startup callbacks.
#include "../core/Sections.h"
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
    if (!value.reference && value.array && value.array != value.inlineBuffer)
        ::operator delete(value.array);
}
}

static void __static_initialization_and_destruction_0(int initialize, int priority) __attribute__((used));
static void __static_initialization_and_destruction_0(int initialize, int priority)
{
    if (initialize == 1 && priority == 65535) {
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
static void _GLOBAL__I__ZN5WheelC2EP7ASpritei() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN5WheelC2EP7ASpritei;
static void _GLOBAL__I__ZN5WheelC2EP7ASpritei()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}

#include "../app/Application.h"
#include "../input/TouchScreenBase.h"
#include "../hud/HudElement.h"
#include "../core/SceneNode.h"
#include "../core/IrrlichtDevice.h"
#include "../core/ASprite.h"
#include "../core/EventManager.h"
#include "../core/GameEventMethods.h"
#include "../core/PlacementNew.h"

#include "Wheel.h"

#if defined(__APPLE__)
#define WCH_WHEEL_NO_TOUCH_IPAD (-99999) // no previous touch
#define WCH_WHEEL_MAXIMUM_ANGLE_IPAD 1.0471976f // 60 degrees

extern "C" double atan2(double, double);

// 0x57110: signed angle from (firstX, firstY) to (secondX, secondY). Its retail name is not known.
static float wheelSweptAngle(float firstX, float firstY, float secondX, float secondY) __attribute__((noinline));
static float wheelSweptAngle(float firstX, float firstY, float secondX, float secondY)
{
    return atan2(firstX * secondY - secondX * firstY, firstX * secondX + firstY * secondY);
}

Wheel::Wheel(ASprite* source, int frameIndex)
    : HudElement(source, frameIndex, true),
      positiveDirection(false), displacement(0.0f), centerX(0.0f), centerY(0.0f)
{
    const SpriteFrame* spriteFrame = sprite->GetFrame(frame);
    const SpriteFrameModule* module = sprite->GetFModule(spriteFrame->firstModule);
    const SpriteModule* image = sprite->GetModule(module->module);
    const float left = static_cast<float>(module->x - 30);
    const float top = static_cast<float>(module->y - 30);
    const float right = left + static_cast<float>(image->width + 30);
    const float bottom = top + static_cast<float>(image->height + 30);
    maximumDisplacement = 70;
    angle = 0.0f;
    unknown32 = 0.0f;
    unknown36 = 0.0f;
    ipadUnknown64 = static_cast<float>(module->x + (image->width >> 1));
    ipadUnknown68 = static_cast<float>(module->y + (image->height >> 1));
    previousTouchX = WCH_WHEEL_NO_TOUCH_IPAD;
    previousTouchY = WCH_WHEEL_NO_TOUCH_IPAD;
    touchRegion.coordinates[0] = left;
    touchRegion.coordinates[1] = top;
    touchRegion.coordinates[2] = right;
    touchRegion.coordinates[3] = bottom;
    ipadUnknown40 = touchRegion;
    ipadUnknown56 = unknown32;
    ipadUnknown60 = unknown36;
    ipadUnknown72 = ipadUnknown64;
    ipadUnknown76 = ipadUnknown68;
}
#else
Wheel::Wheel(ASprite* source, int frameIndex)
    : HudElement(source, frameIndex, true),
      positiveDirection(false), displacement(0.0f), centerX(0.0f), centerY(0.0f),
      previousTouchX(0.0f), previousTouchY(0.0f)
{
    const SpriteFrame* spriteFrame = sprite->GetFrame(frame);
    const SpriteFrameModule* module = sprite->GetFModule(spriteFrame->firstModule);
    setAnchor(module->x, module->y);
    const SpriteModule* image = sprite->GetModule(module->module);
    const float left = static_cast<float>(module->x - 30);
    const float top = static_cast<float>(module->y - 30);
    float right = static_cast<float>(image->width + 30);
    const int height = image->height;
    right = left + right;
    touchRegion.coordinates[2] = right;
    touchRegion.coordinates[0] = left;
    touchRegion.coordinates[1] = top;
    const float heightFloat = static_cast<float>(height + 30);
    const float bottom = top + heightFloat;
    touchRegion.coordinates[3] = bottom;

    maximumDisplacement = 70;
    const float y = static_cast<float>(module->y + (image->height >> 1));
    const float x = static_cast<float>(module->x + maximumDisplacement);
    centerX = x;
    centerY = y;
}
#endif

Wheel::~Wheel()
{
}

void Wheel::update(double)
{
    if (flags & 1u) {
        TouchScreenBase* screen = Application::GetInstance()->GetTouchScreen();
        const irr::core::rect<float>& region =
            reinterpret_cast<const irr::core::rect<float>&>(touchRegion);
        const long id = screen->getTouchIDInitiatedInRegion(region);
        if (id != -1)
            processTouch(id);
        else
            processTouchRelease();
    }
}


class EvWheelReleased : public IEvent {
public:
#if defined(__APPLE__)
    EvWheelReleased(bool direction, float movement)
        : IEvent(15), positiveDirection(direction), displacement(movement) {}
#else
    EvWheelReleased(bool direction, float movement)
        : positiveDirection(direction), displacement(movement)
    {
        eventID = 15;
    }
#endif
#if defined(__APPLE__)
    virtual ~EvWheelReleased() {}
#else
    virtual ~EvWheelReleased() __attribute__((used));
#endif
private:
    bool positiveDirection;
    float displacement;
};

#if !defined(__APPLE__)
inline EvWheelReleased::~EvWheelReleased()
{
}
#endif

extern "C" void _ZN15EvWheelReleasedD1Ev(void*) __attribute__((weak));

#if defined(__APPLE__)
void Wheel::processTouchRelease()
{
    if (flags & 1u) {
        if (flags & 2u)
            Application::GetInstance()->GetEventManager()->raise(EvWheelReleased(positiveDirection, displacement));
        flags &= ~2u;
    }
    angle = 0.0f;
    previousTouchX = WCH_WHEEL_NO_TOUCH_IPAD;
    previousTouchY = WCH_WHEEL_NO_TOUCH_IPAD;
    unknown56820();
}
#else
void Wheel::processTouchRelease()
{
    if (flags & 1u) {
        if (flags & 2u) {
            EventManager* events = Application::GetInstance()->GetEventManager();
            unsigned int storage[sizeof(EvWheelReleased) / sizeof(unsigned int)];
            EvWheelReleased* event = new (storage) EvWheelReleased(positiveDirection, displacement);
            events->raise(*event);
            _ZN15EvWheelReleasedD1Ev(event);
        }
        flags &= ~2u;
    }
}
#endif

class EvWheelTurn : public IEvent {
public:
    EvWheelTurn() {}
#if defined(__APPLE__)
    EvWheelTurn(bool direction, float movement)
        : IEvent(14), positiveDirection(direction), displacement(movement) {}
#else
    EvWheelTurn(bool direction, float movement)
        : positiveDirection(direction), displacement(movement)
    {
        eventID = 14;
    }
#endif
#if defined(__APPLE__)
    virtual ~EvWheelTurn() {}
#else
    virtual ~EvWheelTurn() __attribute__((used));
#endif
private:
    bool positiveDirection;
    float displacement;
};

#if !defined(__APPLE__)
inline EvWheelTurn::~EvWheelTurn()
{
}
#endif

#include "../core/NativeStdio.h"
extern "C" void _ZN11EvWheelTurnD1Ev(void*) __attribute__((weak));
static const char wheelInvalidTouchFormat[] = "Wheel::processTouch: received invalid touchID: %i\n";

#if defined(__APPLE__)
void Wheel::processTouch(long id)
{
    if (!(flags & 1u))
        return;
    Application* application = Application::GetInstance();
    TouchScreenBase* screen = application->GetTouchScreen();
    Point2D<short>* touch = screen->getTouchPoint(id);
    if (!touch) {
        printf(wheelInvalidTouchFormat, id);
        return;
    }
    unknown56554(touch->x - ipadUnknown64, touch->y - ipadUnknown68);
    // The iPad never destroys the returned point (built in plain storage).
    unsigned int movementStorage[sizeof(Point2D<short>) / sizeof(unsigned int)];
    const Point2D<short>& movement = *new (movementStorage) Point2D<short>(screen->getTouchDisplacement(id));
    if (!(flags & 2u)) {
        if (__builtin_abs(movement.x) > 1 && __builtin_abs(movement.y) > 1)
            return;
        if (!*reinterpret_cast<const unsigned int*>(&movement.x))
            return;
    }
    if (previousTouchX == WCH_WHEEL_NO_TOUCH_IPAD || previousTouchY == WCH_WHEEL_NO_TOUCH_IPAD) {
        previousTouchX = touch->x;
        previousTouchY = touch->y;
    }
    const int pivotX = static_cast<int>(ipadUnknown64);
    const int pivotY = static_cast<int>(ipadUnknown68);
    const int touchX = touch->x;
    const float swept = wheelSweptAngle(previousTouchX - pivotX, previousTouchY - pivotY, touchX - pivotX, touch->y - pivotY);
    previousTouchX = touchX;
    previousTouchY = touch->y;
    angle += swept;
    if (angle > WCH_WHEEL_MAXIMUM_ANGLE_IPAD) { angle = WCH_WHEEL_MAXIMUM_ANGLE_IPAD; positiveDirection = true; }
    else if (angle < -WCH_WHEEL_MAXIMUM_ANGLE_IPAD) { angle = -WCH_WHEEL_MAXIMUM_ANGLE_IPAD; positiveDirection = false; }
    else positiveDirection = angle > 0.0f;
    displacement = positiveDirection ? angle / WCH_WHEEL_MAXIMUM_ANGLE_IPAD : angle / -WCH_WHEEL_MAXIMUM_ANGLE_IPAD;
    if (displacement > 1.0f)
        displacement = 1.0f;
    application->GetEventManager()->raise(EvWheelTurn(positiveDirection, displacement));
    flags |= 2u;
}
#else
void Wheel::processTouch(long id)
{
    if (!(flags & 1u))
        return;
    Application* application = Application::GetInstance();
    TouchScreenBase* screen = application->GetTouchScreen();
    Point2D<short>* touch = screen->getTouchPoint(id);
    if (!touch) {
        printf(wheelInvalidTouchFormat, id);
        return;
    }
    const Point2D<short> movement = screen->getTouchDisplacement(id);
    if (!(flags & 2u)) {
        if (__builtin_abs(movement.x) > 1 && __builtin_abs(movement.y) > 1)
            return;
        if (!*reinterpret_cast<const unsigned int*>(&movement.x))
            return;
    }

    Point2D<short>* firstTouch = screen->getFirstTouchPoint(id);
    if (!firstTouch)
        return;
    int distance = touch->x - firstTouch->x;
    if (__builtin_expect(!distance, 0))
        return;
    if (distance > 0) {
        positiveDirection = true;
    } else {
        positiveDirection = false;
        distance = -distance;
    }
    displacement = static_cast<float>(distance) / static_cast<float>(maximumDisplacement);
    if (displacement > 1.0f)
        displacement = 1.0f;

    EventManager* events = application->GetEventManager();
    unsigned int storage[sizeof(EvWheelTurn) / sizeof(unsigned int)];
    EvWheelTurn* event = new (storage) EvWheelTurn(positiveDirection, displacement);
    events->raise(*event);
    _ZN11EvWheelTurnD1Ev(event);
    flags |= 2u;
}
#endif


void Wheel::setHand(bool) {}

void Wheel::draw2d() const
{
    if (!(flags & 1))
        return;
    if (flags & 2) {
        Application::GetInstance()->GetDevice()->getVideoDriver();
        float rotation = displacement;
        if (!positiveDirection)
            rotation = -rotation;
        const SpriteFrame* spriteFrame = sprite->GetFrame(frame);
        const SpriteFrameModule* frameModule = sprite->GetFModule(spriteFrame->firstModule);
        const SpriteModule* module = sprite->GetModule(frameModule->module);
        const float x = (module->width >> 1) + frameModule->x;
        const float y = (module->height >> 1) + frameModule->y;
        irr::core::matrix4 matrix;
        matrix.setRotationRadians(irr::core::vector3d<float>(0, 0, rotation));
        irr::core::vector3d<float> translation(-x, -y, 0);
        matrix.rotateVect(translation);
        matrix.setTranslation(irr::core::vector3d<float>(x, y, 0) + translation);
        ASprite::s_global_transform = matrix;
        sprite->PaintFrame(frame, 0, 0, 0);
        ASprite::s_global_transform = irr::core::matrix4();
    } else {
        HudElement::draw2d();
    }
}
