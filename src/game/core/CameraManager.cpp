/*
 * CameraManager
 *
 * Original file: CameraManager.cpp
 * Area:          core
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of CameraManager.cpp here, in the order they appear in the library.
 */

// Recovered translation-unit SDK and AI startup callbacks.
#if defined(__APPLE__)
// Darwin calls a weak function through a non-lazy pointer, and emits a weak
// definition as a coalesced symbol called the same way. The iPad calls these
// functions directly, so its build has none of the Android build's weak
// attributes: the empty macro leaves __attribute__(()) (no attribute).
#define weak
#endif
#include "../core/Sections.h"
#include "../core/LocalStartupStorage.h"
#include "../core/LocalStartupText.h"
#include "Camera.h"
#include "CameraManager.h"
#include "CameraVariants.h"
#include "Geometry.h"
#include "Rect.h"
#include "SceneCamera.h"
#include "Quaternion.h"
#include "Lock.h"
#include "../app/Application.h"
#include "IrrlichtDevice.h"
#include "../characters/Character.h"
#include "../characters/PlayerTest.h"
#include "../hud/CHudManager.h"
#include "../hud/MenuManager.h"
#include "../input/TouchScreenBase.h"
#include "../scripting/ScriptManager.h"
#include "../vehicles/Vehicle.h"
#include "../audio/SoundManager.h"
#include "../combat/Explosion.h"
#include "../world/LevelObject.h"
#include "../world/GameObjectManager.h"

extern "C" int __android_log_print(int priority, const char* tag, const char* format, ...);

static const char touchReleaseLogText[] = "CameraManager::processTouchRelease()";

#if defined(__APPLE__)
// The iPad defines it zero-initialised: retail keeps it in __data.
CameraManager* CameraManager::s_cm = 0;
#else
CameraManager* CameraManager::s_cm;
#endif

static const float radiansPerDegree = 3.14159265358979323846f / 180.0f;

CameraManager::~CameraManager()
{
}

void CameraManager::setFOV(int degrees)
{
    cameraNode->setFOV(degrees * radiansPerDegree);
}

int CameraManager::getFOV()
{
    const float degreesPerRadian = 57.2957763671875f;
    return static_cast<int>(cameraNode->getFOV() * degreesPerRadian);
}

irr::scene::ICameraSceneNode* CameraManager::getCamera() const
{
    return cameraNode;
}

void CameraManager::debug(irr::video::IVideoDriver*)
{
}

void CameraManager::setSceneCamera(SceneCamera* scene)
{
    sceneCamera = scene;
}

void CameraManager::setTouchScreenInputs(bool enabled)
{
    touchScreenInputs = enabled;
}

bool CameraManager::isUsed() const
{
    return used;
}

template<>
void AnimatableType<irr::core::vector3d<float> >::Update(float elapsed)
{
    switch (interpolationMode) {
    case 1:
        if (duration > 0.0f)
            progress += elapsed / duration;
        if (progress > 1.0f || duration == 0.0f)
            progress = 1.0f;
        break;
    case 2:
        if (duration > 0.0f)
            progress += elapsed / duration;
        if (progress > 1.0f || duration == 0.0f)
            progress = 0.0f;
        break;
    case 3:
        if (interpolate) {
            if (duration > 0.0f)
                progress += elapsed / duration;
            if (progress > 1.0f || duration == 0.0f) {
                interpolate = false;
                progress = 1.0f;
            }
        } else {
            if (duration > 0.0f)
                progress -= elapsed / duration;
            if (progress < 0.0f || duration == 0.0f) {
                interpolate = true;
                progress = 0.0f;
            }
        }
        break;
    default:
        return;
    }
    current = start + (end - start) * progress;
}

void operator delete(void*) throw();
extern "C" {
static void __tcf_3() __attribute__((used));
}

#include "../ai/AITransitionTables.h"

extern void* __dso_handle;
extern "C" {
int __aeabi_atexit(void*, void (*)(void*), void*);
void* _ZN3irr4core6stringIcNS0_12irrAllocatorIcEEEaSIcEERS4_PKT_(void*, const char*) __attribute__((weak));
}

extern "C" {
static void __tcf_3()
{
    irr::scene::quake3::LocalStringStorage& value = irr::scene::quake3::irrEmptyStringc;
    if (!value.reference && value.array && value.array != value.inlineBuffer)
        ::operator delete(value.array);
}
}

const irr::core::vector3d<float>& CameraManager::getPosition() const
{
    return currentCamera->getPosition();
}

const irr::core::vector3d<float>& CameraManager::getLookAt() const
{
    return currentCamera->getLookAt();
}

void CameraManager::clean()
{
    delete followCamera;
    delete lockCamera;
    delete vehicleCamera;
    delete fpsCamera;
    delete this;
    s_cm = 0;
}

void CameraManager::updateUpVector(float angle)
{
    const irr::core::vector3d<float>& lookAt = getLookAt();
    irr::core::vector3d<float> direction = lookAt - getPosition();
    direction.normalize();
    irr::core::quaternion rotation;
    rotation.fromAngleAxis(angle, direction);
    cameraNode->setUpVector(rotation * irr::core::vector3d<float>(0.0f, 0.0f, 1.0f));
}

void CameraManager::goToSide(bool left)
{
#if defined(__APPLE__)
    // Component copies keep both vectors in registers, as on the iPad.
    const irr::core::vector3d<float>& cameraPosition = vehicleCamera->getPosition();
    const irr::core::vector3d<float> position(cameraPosition.X, cameraPosition.Y, cameraPosition.Z);
    const irr::core::vector3d<float>& cameraLookAt = vehicleCamera->getLookAt();
    const irr::core::vector3d<float> lookAt(cameraLookAt.X, cameraLookAt.Y, cameraLookAt.Z);
    vehicleCamera->goToSide(left);
    positionTransition.begin(irr::core::vector3d<float>(position.X, position.Y, position.Z),
        irr::core::vector3d<float>(vehicleCamera->getPosition()), 1, 0.6f);
    targetTransition.begin(irr::core::vector3d<float>(lookAt.X, lookAt.Y, lookAt.Z),
        irr::core::vector3d<float>(vehicleCamera->getLookAt()), 1, 0.6f);
#else
    const irr::core::vector3d<float> position = vehicleCamera->getPosition();
    const irr::core::vector3d<float> lookAt = vehicleCamera->getLookAt();
    vehicleCamera->goToSide(left);
    positionTransition.begin(position, vehicleCamera->getPosition(), 0.3f);
    targetTransition.begin(lookAt, vehicleCamera->getLookAt(), 0.3f);
#endif
}

void CameraManager::goBehind(LevelObject* object)
{
#if defined(__APPLE__)
    // Component copies keep both vectors in registers, as on the iPad.
    const irr::core::vector3d<float>& cameraPosition = followCamera->getPosition();
    const irr::core::vector3d<float> position(cameraPosition.X, cameraPosition.Y, cameraPosition.Z);
    const irr::core::vector3d<float>& cameraLookAt = followCamera->getLookAt();
    const irr::core::vector3d<float> lookAt(cameraLookAt.X, cameraLookAt.Y, cameraLookAt.Z);
    followCamera->goBehind(object);
    positionTransition.begin(irr::core::vector3d<float>(position.X, position.Y, position.Z),
        irr::core::vector3d<float>(followCamera->getPosition()), 1, 0.6f);
    targetTransition.begin(irr::core::vector3d<float>(lookAt.X, lookAt.Y, lookAt.Z),
        irr::core::vector3d<float>(followCamera->getLookAt()), 1, 0.6f);
#else
    const irr::core::vector3d<float> position = followCamera->getPosition();
    const irr::core::vector3d<float> lookAt = followCamera->getLookAt();
    followCamera->goBehind(object);
    positionTransition.begin(position, followCamera->getPosition(), 0.3f);
    targetTransition.begin(lookAt, followCamera->getLookAt(), 0.3f);
#endif
}

#if defined(__APPLE__)
void CameraManager::enterMode(int newMode, LevelObject* newTarget, float transition, int flags)
{
    mode = newMode;
    touch = 0;
    flag154 = false;
    flag155 = false;
    target = newTarget;

    // Component copies keep both vectors in registers, as on the iPad.
    const irr::core::vector3d<float>& cameraPosition = currentCamera->getPosition();
    const irr::core::vector3d<float> position(cameraPosition.X, cameraPosition.Y, cameraPosition.Z);
    const irr::core::vector3d<float>& cameraLookAt = currentCamera->getLookAt();
    const irr::core::vector3d<float> lookAt(cameraLookAt.X, cameraLookAt.Y, cameraLookAt.Z);
    currentCamera->exit();
    switch (mode) {
    case 0: currentCamera = followCamera; break;
    case 1: currentCamera = lockCamera; break;
    case 2: currentCamera = vehicleCamera; break;
    case 3: currentCamera = sceneCamera; break;
    case 4: currentCamera = fpsCamera; break;
    }
    currentCamera->init(target, flags);
    // The iPad passes both ends as fresh copies.
    positionTransition.begin(irr::core::vector3d<float>(position.X, position.Y, position.Z),
        irr::core::vector3d<float>(currentCamera->getPosition()), 1, transition);
    targetTransition.begin(irr::core::vector3d<float>(lookAt.X, lookAt.Y, lookAt.Z),
        irr::core::vector3d<float>(currentCamera->getLookAt()), 1, transition);
}
#else
void CameraManager::enterMode(int newMode, LevelObject* newTarget, float transition, int flags)
{
    flag154 = false;
    flag155 = false;
    mode = newMode;
    target = newTarget;
    touch = 0;

    const irr::core::vector3d<float> position = currentCamera->getPosition();
    const irr::core::vector3d<float> lookAt = currentCamera->getLookAt();
    currentCamera->exit();
    switch (mode) {
    case 0: currentCamera = followCamera; break;
    case 1: currentCamera = lockCamera; break;
    case 2: currentCamera = vehicleCamera; break;
    case 3: currentCamera = sceneCamera; break;
    case 4: currentCamera = fpsCamera; break;
    }
    currentCamera->init(target, flags);
    positionTransition.begin(position, currentCamera->getPosition(), transition);
    targetTransition.begin(lookAt, currentCamera->getLookAt(), transition);
}
#endif

CameraManager::CameraManager(float nearDistance, float farDistance, float fov, LevelObject* target)
    : touch(0), mode(0), lastTapTime(0)
{
    touchScreenInputs = false;
    used = false;
    flag154 = false;
    flag155 = false;
    touchPoint.X = 0;
    touchPoint.Y = 0;
    value164 = 0;
    value168 = 0;
    sceneCamera = 0;

    Application* app = Application::GetInstance();
    cameraNode = app->GetDevice()->getSceneManager()->addCameraSceneNode(
        0, irr::core::vector3d<float>(), irr::core::vector3d<float>(0.0f, 0.0f, 100.0f), -1);
    cameraNode->setNearValue(nearDistance);
    cameraNode->setFarValue(farDistance);
    cameraNode->setFOV(fov);
    cameraNode->setUpVector(irr::core::vector3d<float>(0.0f, 0.0f, 1.0f));
    followCamera = new FollowCamera(static_cast<Character*>(target));
    lockCamera = new LockCamera(target);
    vehicleCamera = new VehicleCamera(target);
    fpsCamera = new FPSCamera;
    currentCamera = followCamera;
    app->GetHudManager()->defaultReceiver = this;
}

void CameraManager::processTouch(long id)
{
    if (!touchScreenInputs || mode == 4 || MenuManager::getInstance()->consumedCursors() ||
        ScriptManager::getInstance()->isInCinematic())
        return;

    TouchScreenBase* screen = Application::GetInstance()->GetTouchScreen();
    const unsigned int now = Application::GetInstance()->GetDevice()->getTimer()->getRealTime();
    if (!touch)
        touch = now;

    if (id != -1) {
#if defined(__APPLE__)
        // Built in raw storage: retail does not run the (empty) destructor here.
        union { long long align; char bytes[sizeof(Point2D<short>)]; } storage;
        const Point2D<short>& displacement =
            *new (static_cast<void*>(storage.bytes)) Point2D<short>(screen->getTouchDisplacement(id));
#else
        const Point2D<short> displacement = screen->getTouchDisplacement(id);
#endif
#if defined(__APPLE__)
        // iPad 1.0.0 scales the horizontal drag by 2 * 5/6 before use.
        short horizontal = displacement.x * 2;
        horizontal -= horizontal / 6;
#else
        const short horizontal = displacement.x;
#endif
        const short vertical = displacement.y;
        if (!flag154) {
            flag154 = true;
            value164 = 0;
            value168 = 0;
        }
        value164 += horizontal < 0 ? -horizontal : horizontal;
        value168 += vertical < 0 ? -vertical : vertical;
        if (currentCamera == followCamera)
#if defined(__APPLE__)
            followCamera->updateAngles(horizontal, vertical);
#else
            followCamera->updateAngles(2 * horizontal, vertical);
#endif
        if (currentCamera == vehicleCamera)
            vehicleCamera->updateAngles(horizontal, vertical);
    }
    if (const Point2D<short>* point = screen->getTouchPoint(id)) {
        touchPoint.X = point->x;
        touchPoint.Y = point->y;
    }
    used = true;
}

namespace {
// LevelObject prefix used by the click test; CameraManager is not a friend.
struct ClickObjectFields {
    void* methods;
    unsigned int flags;
    LevelObject* previous;
    LevelObject* next;
    irr::scene::ISceneNode* sceneNode;
};
inline ClickObjectFields& clickFields(LevelObject* object)
{
    return *reinterpret_cast<ClickObjectFields*>(object);
}
#if !defined(__APPLE__)
// Irrlicht 1.4.2 vector3d scalar division.
inline irr::core::vector3d<float> divideVector(const irr::core::vector3d<float>& value, const float v)
{
    float i = (float)1.0 / v;
    return irr::core::vector3d<float>(value.X * i, value.Y * i, value.Z * i);
}
// Irrlicht 1.4.2 aabbox3d subset: edge constructor and getCenter.
struct ClickBox {
    ClickBox() {}
    ClickBox(const irr::core::vector3d<float>& minimum, const irr::core::vector3d<float>& maximum)
        : MinEdge(minimum), MaxEdge(maximum) {}
    irr::core::vector3d<float> getCenter() const { return divideVector(MinEdge + MaxEdge, 2); }
    irr::core::vector3d<float> MinEdge, MaxEdge;
};
#endif
}
#if !defined(__APPLE__)
extern "C" bool _ZNK3irr4core8aabbox3dIfE18intersectsWithLineERKNS0_6line3dIfEE(
    const ClickBox* box, const irr::core::line3d<float>& ray) __attribute__((weak));

inline bool intersectsWithLine(const ClickBox& box, const irr::core::line3d<float>& ray)
{
    return _ZNK3irr4core8aabbox3dIfE18intersectsWithLineERKNS0_6line3dIfEE(&box, ray);
}

namespace {
// Padded bounding-box test of one candidate's mesh against the ray.
inline bool clickTest(irr::scene::ISceneNode* mesh, bool transformed, float padding,
                      const irr::core::line3d<float>& ray)
{
    using irr::core::aabbox3d;
    using irr::core::vector3d;
    ClickBox box;
    vector3d<float> minEdge;
    float maxX, maxY, maxZ;
    if (!transformed) {
        const aabbox3d<float>& source = mesh->getBoundingBox();
        minEdge.X = source.MinEdge.X;
        minEdge.Y = source.MinEdge.Y;
        minEdge.Z = source.MinEdge.Z;
        maxX = source.MaxEdge.X;
        maxY = source.MaxEdge.Y;
        maxZ = source.MaxEdge.Z;
    } else {
        const aabbox3d<float>& source = mesh->getTransformedBoundingBox();
        minEdge.X = source.MinEdge.X;
        minEdge.Y = source.MinEdge.Y;
        minEdge.Z = source.MinEdge.Z;
        maxX = source.MaxEdge.X;
        maxY = source.MaxEdge.Y;
        maxZ = source.MaxEdge.Z;
    }
    box = ClickBox(vector3d<float>(minEdge.X, minEdge.Y, minEdge.Z),
                              vector3d<float>(maxX, maxY, maxZ));
    const vector3d<float> center = box.getCenter();
    vector3d<float> lower = box.MinEdge - center;
    const vector3d<float> minimum = lower.normalize() * padding + box.MinEdge;
    vector3d<float> upper = box.MaxEdge - center;
    const vector3d<float> maximum = box.MaxEdge + upper.normalize() * padding;
    return intersectsWithLine(ClickBox(minimum, maximum), ray);
}
}
#endif

#if defined(__APPLE__)
// Irrlicht 1.4.2 aabbox3d and line3d members, which the iPad keeps out of line.
extern "C" double fabs(double);
typedef irr::core::vector3d<float> IrrVector;
typedef irr::core::aabbox3d<float> IrrBox;
typedef irr::core::line3d<float> IrrLine;
extern "C" IrrVector __attribute__((noinline)) _ZNK3irr4core8aabbox3dIfE9getCenterEv(const IrrBox* box)
{
    return (box->MinEdge + box->MaxEdge) / 2;
}
extern "C" IrrVector __attribute__((noinline)) _ZNK3irr4core6line3dIfE9getMiddleEv(const IrrLine* line)
{
    return (line->start + line->end) * 0.5f;
}
extern "C" bool __attribute__((noinline)) _ZNK3irr4core8aabbox3dIfE18intersectsWithLineERKNS0_8vector3dIfEES6_f(
    const IrrBox* box, const IrrVector& middle, const IrrVector& direction, float halfLength)
{
    const IrrVector e = (box->MaxEdge - box->MinEdge) * 0.5f;
    const IrrVector t = _ZNK3irr4core8aabbox3dIfE9getCenterEv(box) - middle;
    if ((fabs(t.X) > e.X + halfLength * fabs(direction.X)) ||
        (fabs(t.Y) > e.Y + halfLength * fabs(direction.Y)) ||
        (fabs(t.Z) > e.Z + halfLength * fabs(direction.Z)))
        return false;
    float r = e.Y * (float)fabs(direction.Z) + e.Z * (float)fabs(direction.Y);
    if (fabs(t.Y * direction.Z - t.Z * direction.Y) > r)
        return false;
    r = e.X * (float)fabs(direction.Z) + e.Z * (float)fabs(direction.X);
    if (fabs(t.Z * direction.X - t.X * direction.Z) > r)
        return false;
    r = e.X * (float)fabs(direction.Y) + e.Y * (float)fabs(direction.X);
    if (fabs(t.X * direction.Y - t.Y * direction.X) > r)
        return false;
    return true;
}
extern "C" bool __attribute__((noinline)) _ZNK3irr4core8aabbox3dIfE18intersectsWithLineERKNS0_6line3dIfEE(
    const IrrBox* box, const IrrLine& line)
{
    return _ZNK3irr4core8aabbox3dIfE18intersectsWithLineERKNS0_8vector3dIfEES6_f(box,
        _ZNK3irr4core6line3dIfE9getMiddleEv(&line), (line.end - line.start).normalize(),
        line.start.getDistanceFrom(line.end) * 0.5f);
}

struct ObjectSceneNodeView;
bool unknown2f598(const ObjectSceneNodeView& object); // PlayerTest.cpp: has a visible scene node
struct PaddedBox {
    PaddedBox() {}
    PaddedBox(const IrrVector& lower, const IrrVector& upper) : lower(lower), upper(upper) {}
    IrrVector lower, upper;
};
LevelObject* CameraManager::getClickedTarget(irr::core::line3d<float> ray, bool primary) const
{
    using irr::core::aabbox3d;
    using irr::core::vector3d;
    LevelObject* object = GameObjectManager::s_gom->GetFirst(0);
    while (object) {
        if (primary && LevelObject::s_type[object->getObjectType()] != 5) {
            object = clickFields(object).next;
            continue;
        }
        if (!object->isEnabled() || !unknown2f598(*reinterpret_cast<const ObjectSceneNodeView*>(object)) ||
            !object->isVisibleOnScreen() || !(clickFields(object).flags & 4) || object->isDead()) {
            object = clickFields(object).next;
            continue;
        }

        irr::scene::ISceneNode* mesh = static_cast<irr::scene::ISceneNode*>(object->getSkinMesh());
        if (!mesh) {
            object = clickFields(object).next;
            continue;
        }
        float padding = object->GetPosition().getDistanceFromSQ(ray.start) / 40000.0f;
        if (LevelObject::s_type[object->getObjectType()] == 5 &&
            (PlayerTest::GetPlayer()->flags240 & 0xfe))
            padding += padding;

        IrrBox box;
        if (LevelObject::s_type[object->getObjectType()] == 3)
            box = mesh->getTransformedBoundingBox();
        else
            box = mesh->getBoundingBox();
        const IrrVector lower = (box.MinEdge - _ZNK3irr4core8aabbox3dIfE9getCenterEv(&box)).normalize() * padding + box.MinEdge;
        const IrrVector upper = (box.MaxEdge - _ZNK3irr4core8aabbox3dIfE9getCenterEv(&box)).normalize() * padding + box.MaxEdge;
        const PaddedBox padded(lower, upper);
        if (_ZNK3irr4core8aabbox3dIfE18intersectsWithLineERKNS0_6line3dIfEE(reinterpret_cast<const IrrBox*>(&padded), ray))
            break;
        object = clickFields(object).next;
    }
    return object;
}
#else
LevelObject* CameraManager::getClickedTarget(irr::core::line3d<float> ray, bool primary) const
{
    using irr::core::aabbox3d;
    using irr::core::vector3d;
    LevelObject* object = GameObjectManager::s_gom->GetFirst(0);
    while (object) {
        if (primary && LevelObject::s_type[object->getObjectType()] != 5) {
            object = clickFields(object).next;
            continue;
        }
        if (!object->isEnabled() || !clickFields(object).sceneNode || !clickFields(object).sceneNode->isVisible() ||
            !object->isVisibleOnScreen() || !(clickFields(object).flags & 4) || object->isDead()) {
            object = clickFields(object).next;
            continue;
        }

        irr::scene::ISceneNode* mesh = static_cast<irr::scene::ISceneNode*>(object->getSkinMesh());
        if (!mesh) {
            object = clickFields(object).next;
            continue;
        }
        float padding = object->GetPosition().getDistanceFromSQ(ray.start) / 40000.0f;
        if (LevelObject::s_type[object->getObjectType()] == 5 &&
            (PlayerTest::GetPlayer()->flags240 & 0xfe))
            padding += padding;

        if (clickTest(mesh, LevelObject::s_type[object->getObjectType()] == 3, padding, ray))
            break;
        object = clickFields(object).next;
    }
    return object;
}
#endif

LevelObject* CameraManager::tappedTarget(const irr::core::position2d<int>& point,
                                        const irr::core::vector3d<float>&) const
{
    const irr::core::position2d<int> cursor(point);
    irr::scene::ISceneCollisionManager* collision =
        Application::GetInstance()->GetDevice()->getSceneManager()->getSceneCollisionManager();
    const irr::core::line3d<float> ray =
        collision->getRayFromScreenCoordinates(cursor, CameraManager::getInstance()->getCamera());
    irr::core::vector3d<float> direction = ray.end - ray.start;
    direction.normalize();

    LevelObject* result = getClickedTarget(ray, true);
    if (!result)
        result = getClickedTarget(ray, false);
    if (result && result->isDead())
        result = 0;
    return result;
}

#if defined(__APPLE__)
// iPad 0x644b0: no log call, a 0.6f mode time and the branches the other way
// round.
void CameraManager::processTouchRelease()
{
    if (!touchScreenInputs || MenuManager::getInstance()->consumedCursors() ||
        ScriptManager::getInstance()->isInCinematic())
        return;

    if (touch) {
        // Set first and cleared by the test: keeps the retail block order.
        bool dragged = true;
        if (Application::GetInstance()->GetDevice()->getTimer()->getRealTime() - touch <= 499 &&
            value164 <= 9 && value168 <= 9) dragged = false;
        if (!dragged) {
            flag154 = false;
            const unsigned int now = Application::GetInstance()->GetDevice()->getTimer()->getRealTime();
            if (now - lastTapTime <= 499) {
                if (mode != 2) {
                    PlayerTest::GetPlayer()->_SetTarget(0, true);
                } else {
                    Lock::getInstance()->setTarget(0);
                    if (static_cast<SavePrimaryInterface*>(PlayerTest::GetPlayer())->getVehicle()) {
                        if (!static_cast<SavePrimaryInterface*>(PlayerTest::GetPlayer())->getVehicle()->getVelDirec())
                            CameraManager::getInstance()->enterMode(
                                2, static_cast<SavePrimaryInterface*>(PlayerTest::GetPlayer())->getVehicle(),
                                0.6f, 0);
                    }
                }
            } else {
                LevelObject* hit = tappedTarget(touchPoint, currentCamera->getPosition());
                if (mode != 2) {
                    if (target == reinterpret_cast<LevelObject*>(
                               static_cast<SavePositionInterface*>(PlayerTest::GetPlayer()))) {
                        PlayerTest* player;
                        LevelObject* next;
                        // Both retargets share the second half of one call, as in retail.
                        if (hit) {
                            if (hit != PlayerTest::GetPlayer()->_GetTarget())
                                goto retarget;
                            player = PlayerTest::GetPlayer();
                            next = 0;
                        set:
                            player->_SetTarget(next, true);
                        } else if (PlayerTest::GetPlayer()->_GetTarget()) {
                        retarget:
                            player = PlayerTest::GetPlayer();
                            next = hit;
                            goto set;
                        }
                    }
                } else {
                    Lock::getInstance()->setTarget(hit);
                }
            }
            lastTapTime = now;
        } else {
            flag155 = true;
            flag154 = false;
        }
        touch = 0;
    }
    used = false;
}
#else
void CameraManager::processTouchRelease()
{
    __android_log_print(4, touchReleaseLogText, touchReleaseLogText);
    if (!touchScreenInputs || MenuManager::getInstance()->consumedCursors() ||
        ScriptManager::getInstance()->isInCinematic())
        return;

    if (touch) {
        if (Application::GetInstance()->GetDevice()->getTimer()->getRealTime() - touch > 499 ||
            value164 > 9 || value168 > 9) {
            flag155 = true;
            flag154 = false;
        } else {
            flag154 = false;
            const unsigned int now = Application::GetInstance()->GetDevice()->getTimer()->getRealTime();
            if (now - lastTapTime <= 499) {
                if (mode == 2) {
                    Lock::getInstance()->setTarget(0);
                    if (static_cast<SavePrimaryInterface*>(PlayerTest::GetPlayer())->getVehicle()) {
                        const int direction =
                            static_cast<SavePrimaryInterface*>(PlayerTest::GetPlayer())->getVehicle()->getVelDirec();
                        if (!direction) {
                            CameraManager::getInstance()->enterMode(
                                2, static_cast<SavePrimaryInterface*>(PlayerTest::GetPlayer())->getVehicle(),
                                0.3f, direction);
                        }
                    }
                } else {
                    PlayerTest::GetPlayer()->_SetTarget(0, true);
                }
            } else {
                LevelObject* hit = tappedTarget(touchPoint, currentCamera->getPosition());
                if (mode == 2) {
                    Lock::getInstance()->setTarget(hit);
                } else if (target == reinterpret_cast<LevelObject*>(
                               static_cast<SavePositionInterface*>(PlayerTest::GetPlayer()))) {
                    if (hit) {
                        if (hit == PlayerTest::GetPlayer()->_GetTarget())
                            PlayerTest::GetPlayer()->_SetTarget(0, true);
                        else
                            PlayerTest::GetPlayer()->_SetTarget(hit, true);
                    } else if (PlayerTest::GetPlayer()->_GetTarget()) {
                        PlayerTest::GetPlayer()->_SetTarget(0, true);
                    }
                }
            }
            lastTapTime = now;
        }
        touch = 0;
    }
    used = false;
}
#endif

#if defined(__APPLE__)
template<>
AnimatableType<irr::core::vector3d<float> >::AnimatableType()
    : interpolationMode(0), interpolate(true)
{
}

template<>
void AnimatableType<irr::core::vector3d<float> >::begin(
    const irr::core::vector3d<float>& from, const irr::core::vector3d<float>& to, int mode, float time)
{
    start = from;
    current = from;
    end = to;
    progress = 0.0f;
    interpolationMode = mode;
    duration = time;
    interpolate = true;
}
#endif

CameraManager* CameraManager::getInstance()
{
    if (!s_cm)
        s_cm = new CameraManager(50.0f, 8000.0f, 50.0f * radiansPerDegree, 0);
    return s_cm;
}

bool CameraManager::updateTransition(float elapsed)
{
    if (!(positionTransition.progress >= 1.0f && targetTransition.progress >= 1.0f)) {
        positionTransition.Update(elapsed);
        cameraNode->setPosition(irr::core::vector3d<float>(positionTransition.current));
        cameraNode->updateAbsolutePosition(false);
        targetTransition.Update(elapsed);
        cameraNode->setTarget(irr::core::vector3d<float>(targetTransition.current));
        return true;
    }
    currentCamera->enter();
    return false;
}


extern "C" long lrand48(void);
extern "C" void _ZN12FollowCamera14updatePositionEfRKN3irr4core8vector3dIfEEfRS3_S6_ff(
    FollowCamera*, float, const irr::core::vector3d<float>&, float,
    irr::core::vector3d<float>&, irr::core::vector3d<float>&, float, float);
extern "C" void _ZN13VehicleCamera14updatePositionEfRKN3irr4core8vector3dIfEEfRS3_S6_ff(
    VehicleCamera*, float, const irr::core::vector3d<float>&, float,
    irr::core::vector3d<float>&, irr::core::vector3d<float>&, float, float);
extern "C" irr::core::vector3d<float> _ZNK12FollowCamera9getFacingEv(const FollowCamera*);

void CameraManager::update(float dt)
{
    float elapsed = dt * 0.001f;
    if (!updateTransition(elapsed)) {
        currentCamera->update(elapsed);
        SoundManager::getInstance()->setListenerPos(currentCamera->getPosition(),
            currentCamera->getLookAt(), irr::core::vector3d<float>(0.0f, 0.0f, 1.0f));
        if (mode == 3)
            return;
        if ((flag154 || flag155) && (mode == 0 || mode == 2)) {
            irr::core::vector3d<float> up(0.0f, 0.0f, 1.0f);
            const irr::core::vector3d<float>& lookAt = currentCamera->getLookAt();
            const irr::core::vector3d<float>& position = currentCamera->getPosition();
            irr::core::vector3d<float> side(lookAt.X - position.X, lookAt.Y - position.Y, 0.0f);
            side.normalize();
            side.rotateXYBy(90.0, irr::core::vector3d<float>(0.0f, 0.0f, 0.0f));
            side.normalize();
            if (!flag154 && flag155)
                elapsed = 0.0f;
            Camera* const camera = currentCamera;
            FollowCamera* const follow = followCamera;
            if (camera == follow)
                _ZN12FollowCamera14updatePositionEfRKN3irr4core8vector3dIfEEfRS3_S6_ff(followCamera,
                    elapsed, target->GetPosition(),
                    currentCamera->getPosition().getDistanceFrom(target->GetPosition()),
                    up, side, 80.0f, 45.0f);
            if (currentCamera == vehicleCamera)
                _ZN13VehicleCamera14updatePositionEfRKN3irr4core8vector3dIfEEfRS3_S6_ff(vehicleCamera,
                    elapsed, target->GetPosition(),
                    currentCamera->getPosition().getDistanceFrom(target->GetPosition()),
                    up, side, 80.0f, 45.0f);
        }
#if defined(__APPLE__)
        // iPad (0x63af4): the shake factors are scaled once after the timer test.
        {
        float amount = 0.0f, fz = 0.0f, fy = 0.0f, fx = 0.0f;
        if (Explosion::s_cameraShakeTimer > 0.0f) {
            Explosion::s_cameraShakeTimer -= elapsed * 1000.0f;
            if (Explosion::s_cameraShakeTimer < 0.0f)
                Explosion::s_cameraShakeTimer = 0.0f;
            amount = 100.0f * Explosion::s_cameraShakeTimer / 1000.0f;
            fx = (rand() % 100) / 100.0f;
            fy = (rand() % 100) / 100.0f;
            fz = (rand() % 100) / 100.0f;
        }
        cameraNode->setPosition(currentCamera->getPosition() + irr::core::vector3d<float>(fx, fy, fz) * amount);
        if (flag154 || flag155) {
            // iPad: the up vector is built after getFacing (the out-of-line
            // cross product, up x facing).
            if (currentCamera == followCamera)
                static_cast<Character*>(target)->setCameraOffset(irr::core::crossProductOf(
                    _ZNK12FollowCamera9getFacingEv(followCamera),
                    irr::core::vector3d<float>(0.0f, 0.0f, 1.0f)));
            flag155 = false;
        }
        cameraNode->setTarget(currentCamera->getLookAt() + irr::core::vector3d<float>(fx, fy, fz) * amount);
        }
#else
        {
        float shakeY = 0.0f, shakeZ = 0.0f;
        float shakeX = 0.0f;
        float* const shakeXView = &shakeX;
        float* shakeYPointer = &shakeY;
        float* const* const shakeYView = &shakeYPointer;
        if (Explosion::s_cameraShakeTimer > 0.0f) {
            Explosion::s_cameraShakeTimer -= elapsed * 1000.0f;
            if (Explosion::s_cameraShakeTimer < 0.0f)
                Explosion::s_cameraShakeTimer = 0.0f;
            const float amount = 100.0f * Explosion::s_cameraShakeTimer / 1000.0f;
            const int x = lrand48();
            const int y = lrand48();
            const int z = lrand48();
            const float fx = (x % 100) / 100.0f;
            const float fy = (y % 100) / 100.0f;
            const float fz = (z % 100) / 100.0f;
            *shakeXView = amount * fx;
            **shakeYView = amount * fy;
            shakeZ = amount * fz;
        }
        cameraNode->setPosition(currentCamera->getPosition() + irr::core::vector3d<float>(*shakeXView, **shakeYView, shakeZ));
        if (flag154 || flag155) {
            const irr::core::vector3d<float> axis(0.0f, 0.0f, 1.0f);
            if (currentCamera == followCamera)
                static_cast<Character*>(target)->setCameraOffset(
                    axis.crossProduct(_ZNK12FollowCamera9getFacingEv(followCamera)));
            flag155 = false;
        }
        cameraNode->setTarget(currentCamera->getLookAt() + irr::core::vector3d<float>(*shakeXView, **shakeYView, shakeZ));
        }
#endif
    }
    cameraNode->updateAbsolutePosition(false);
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
        __aeabi_atexit(0, reinterpret_cast<void (*)(void*)>(__tcf_3), &__dso_handle);
        new (irr::ps::vHalf) irr::ps::LocalVector3(0.5f, 0.5f, 0.5f);
        new (gameloft::ai::civ_passive) gameloft::ai::LocalTransitionList(gameloft::ai::civPassive_trans, 75);
        new (gameloft::ai::npc_scripted) gameloft::ai::LocalTransitionList(gameloft::ai::scriptedNpc_trans, 12);
        new (gameloft::ai::civ_agressive) gameloft::ai::LocalTransitionList(gameloft::ai::civAggressive_trans, 57);
        new (gameloft::ai::gang_member) gameloft::ai::LocalTransitionList(gameloft::ai::gangMember_trans, 3);
        new (gameloft::ai::cop) gameloft::ai::LocalTransitionList(gameloft::ai::cop_trans, 78);
        new (gameloft::ai::swat) gameloft::ai::LocalTransitionList(gameloft::ai::swat_trans, 3);
        new (gameloft::ai::civ_vehicle) gameloft::ai::LocalTransitionList(gameloft::ai::civ_vehicle_trans, 36);
        new (gameloft::ai::cop_vehicle) gameloft::ai::LocalTransitionList(gameloft::ai::cop_vehicle_trans, 45);
        new (gameloft::ai::guard) gameloft::ai::LocalTransitionList(gameloft::ai::guard_trans, 42);
        new (gameloft::ai::scripted_vehicle) gameloft::ai::LocalTransitionList(gameloft::ai::scripted_vehicle_trans, 21);
    }
}

extern "C" {
static void _GLOBAL__I__ZN13CameraManager4s_cmE() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN13CameraManager4s_cmE;
static void _GLOBAL__I__ZN13CameraManager4s_cmE()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}
