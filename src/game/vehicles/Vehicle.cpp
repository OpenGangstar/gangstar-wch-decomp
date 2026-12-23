/*
 * Vehicle
 *
 * Original file: Vehicle.cpp
 * Area:          vehicles
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of Vehicle.cpp here, in the order they appear in the library.
 */

#if defined(__APPLE__)
// Darwin calls a weak function through a non-lazy pointer, and emits a weak
// definition as a coalesced symbol called the same way. The iPad calls these
// functions directly, so its build has none of the Android build's weak
// attributes: the empty macro leaves __attribute__(()) (no attribute).
#define weak
// iPad: the unit's data ends with the guard pointers of CGameFactory,
// CCarFactory and AIManager, in that order (0x4ee56c). GCC writes a pointer only
// for a singleton defined before other code, and orders them by its hash table
// of symbols. CGameFactory's guard gets retail's place in it only when its first
// use follows b2RevoluteJoint::GetJointAngle's, so getInstance must be expanded
// after Vehicle::step. GCC expands last the function that received the newest
// inlined copy, and copies the callee with the largest total growth last.
// 18 calls of this one outweigh all calls of vector3d::operator+, which end in
// step. It must stay this small (GCC does not inline it with one more line).
// Its result is unused, so no code is left.
inline void expandCallerLast()
{
    unsigned int value = 1;
    value = value * 3 + 1;
    value = value * 3 + 1;
    value = value * 3 + 1;
    value = value * 3 + 1;
}
#define WCH_EXPAND_CALLER_LAST_6 expandCallerLast(), expandCallerLast(), expandCallerLast(), \
    expandCallerLast(), expandCallerLast(), expandCallerLast()
#define WCH_GAME_FACTORY_INSTANCE_HOOK WCH_EXPAND_CALLER_LAST_6, WCH_EXPAND_CALLER_LAST_6, WCH_EXPAND_CALLER_LAST_6
#include "../app/CGameFactory.h"
#undef WCH_GAME_FACTORY_INSTANCE_HOOK
#undef WCH_EXPAND_CALLER_LAST_6
#include "../ai/AIManagerSingleton.h"
#endif
#include "../core/Sections.h"
#include "../characters/PhysicInfo.h"
#include "../core/Randomizer.h"
#include "../world/LevelObject.h"
#include "Vehicle.h"
#include "CarSoundCallbacks.h"
#include "../world/SceneNodeManager.h"
#include "../ai/NPC.h"
#include "../ai/AIManager.h"
#include "../characters/PlayerTest.h"
#include "../characters/PhysicAttributes.h"
#include "../world/GameObjectManager.h"
#include "../scripting/ScriptManager.h"
#if defined(__APPLE__)
#include "../core/Collada.h"
// iPad: the singleton must be defined before the unit's first
// function outside a class (SoundManager.h has one).
// The compiler then loads its guard through a pointer, as retail does.
class CCarFactory : public irr::collada::CColladaFactory {
public:
    virtual ~CCarFactory();
    static CCarFactory* getInstance()
    {
        static CCarFactory cf;
        return &cf;
    }
    virtual void* createMorph(const irr::collada::CColladaDatabase&, irr::collada::SController*);
    virtual irr::collada::CSceneNode* createNode(const irr::collada::CColladaDatabase&, irr::collada::SNode*);
    virtual void* createSkinNode(const irr::collada::CColladaDatabase&, irr::scene::IColladaMesh*,
                                 irr::collada::IRootSceneNode*, void*);
};
#endif
#include "../audio/SoundManager.h"
#include "../app/Application.h"
#include "../core/EventManager.h"
#include "../core/GameEventMethods.h"
#include "../characters/NPCVehicleEvent.h"
#include "../hud/CHudManager.h"
#include "../core/NativeStdio.h"
#include "../core/MemHint.h"

const int Vehicle::s_smallImpactSounds[3] = { 117, 109, 108 };
const int Vehicle::s_mediumImpactSounds[3] = { 115, 118, 102 };
const int Vehicle::s_hardImpactSounds[3] = { 112, 105, 121 };

namespace GameFactoryProperties {
extern const char billboard[] __attribute__((visibility("hidden")));
}
#include "../core/LocalStringStartupStorage.h"
#include "../world/ObjectData.h"
#include "../core/NativeStrings.h"
#include "../core/Lock.h"
#include "../rendering/CustomBillboardSceneNode.h"
#include "../core/IrrlichtDevice.h"
#include "../core/PhysicsBodyDef.h"
#include "../core/VideoDriver.h"
#include "../core/MeshBufferInterfaces.h"
#include "../core/MeshSceneInterfaces.h"
#include "../rendering/GS3DStuff.h"
#include "../world/TrailMgr.h"
#include "../world/Trail.h"

extern "C" float __aeabi_fmul(float, float) __attribute__((const));
extern "C" float __aeabi_fadd(float, float) __attribute__((const));
#if defined(__APPLE__)
// iPad has hardware floats: the Android soft-float helper calls are plain operators.
#define __aeabi_fmul(a, b) ((a) * (b))
#define __aeabi_fadd(a, b) ((a) + (b))
#endif
extern "C" int puts(const char*);
void aTransitionCallback(irr::scene::ITimelineController*, void*);

namespace {
class SkinnedMeshBoundsView {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual const irr::core::aabbox3d<float>& getBoundingBox() const;
};

struct SkinBoundsSource {
    unsigned char unknown[108];
    SkinnedMeshBoundsView* mesh;
};
}

namespace irr {
namespace scene {
class IMeshBuffer;
class CColladaMeshSceneNode : public IMeshSceneNode {
public:
    virtual ~CColladaMeshSceneNode();
    virtual void OnRegisterSceneNode();
    virtual void OnAnimate(unsigned int);
    virtual void render(void*);
    virtual unsigned int getRenderVertexCount(void*);
    virtual const core::aabbox3d<float>& getBoundingBox() const;
    virtual void setVisible(bool);
    virtual const char* getUID() const;
    virtual video::SMaterial& getMaterial(unsigned int);
    virtual unsigned int getMaterialCount() const;
    virtual void notifyMaterialChanged();
    virtual int getType() const;
    virtual void onMaterialChanged();
    virtual void notifyVisibilityChanged(bool);
    virtual void setMesh(IMesh*);
    virtual IMesh* getMesh();
    virtual void setReadOnlyMaterials(bool);
    virtual bool isReadOnlyMaterials() const;
    virtual IMeshBuffer* getMeshBuffer(unsigned int);
};
}
namespace collada {
class CSkinnedMeshSceneNode : public scene::CColladaMeshSceneNode {
public:
    CSkinnedMeshSceneNode(scene::IColladaMesh*, IRootSceneNode*, SNode*, int,
        const core::vector3d<float>&, const core::quaternion&, const core::vector3d<float>&);
    virtual ~CSkinnedMeshSceneNode() {}
#if defined(__APPLE__)
    // iPad 0x4bb68 and 0x4bb78: emitted here, forwarding to the scene node.
    virtual void serializeAttributes(io::IAttributes* out, io::SAttributeReadWriteOptions* options) const { scene::ISceneNode::serializeAttributes(out, options); }
    virtual void deserializeAttributes(io::IAttributes* in, io::SAttributeReadWriteOptions* options) { scene::ISceneNode::deserializeAttributes(in, options); }
#else
    virtual void serializeAttributes(io::IAttributes*, io::SAttributeReadWriteOptions*) const;
    virtual void deserializeAttributes(io::IAttributes*, io::SAttributeReadWriteOptions*);
#endif
    virtual void OnAnimate(unsigned int);
    virtual void render(void*);
    virtual const core::aabbox3d<float>& getTransformedBoundingBox() const;
    virtual int getType() const;
    void setIsSkinningEnabled(bool);
protected:
    unsigned char unknown328[4];
    SkinBoundsSource* skin;
    unsigned char unknown336[56];
};
}
}

class CustomSkinnedMeshSceneNode : public irr::collada::CSkinnedMeshSceneNode {
public:
    CustomSkinnedMeshSceneNode(irr::scene::IColladaMesh*, irr::collada::IRootSceneNode*, irr::collada::SNode*, int,
        const irr::core::vector3d<float>&, const irr::core::quaternion&, const irr::core::vector3d<float>&);
    virtual ~CustomSkinnedMeshSceneNode() {}
    virtual const irr::core::aabbox3d<float>& getBoundingBox() const __attribute__((weak));
    virtual const irr::core::aabbox3d<float>& getTransformedBoundingBox() const __attribute__((weak));
};

typedef char CustomSkinnedMeshSceneNodeExtent[sizeof(CustomSkinnedMeshSceneNode) == 404 ? 1 : -1];

CustomSkinnedMeshSceneNode::CustomSkinnedMeshSceneNode(
    irr::scene::IColladaMesh* mesh, irr::collada::IRootSceneNode* root, irr::collada::SNode* node, int id,
    const irr::core::vector3d<float>& position, const irr::core::quaternion& rotation,
    const irr::core::vector3d<float>& scale)
    : irr::collada::CSkinnedMeshSceneNode(mesh, root, node, id, position, rotation, scale)
{
}

#if defined(__APPLE__)
// iPad 0x4b4bc: Irrlicht 1.4.2 matrix4.h transformBoxEx, emitted in this unit
// (Copyright (C) 2002-2008 Nikolaus Gebhardt, zlib licence, see Matrix4.h).
namespace irr { namespace core {
template<> void CMatrix4<float>::transformBoxEx(aabbox3d<float>& box) const
{
    const float Amin[3] = {box.MinEdge.X, box.MinEdge.Y, box.MinEdge.Z};
    const float Amax[3] = {box.MaxEdge.X, box.MaxEdge.Y, box.MaxEdge.Z};
    float Bmin[3];
    float Bmax[3];
    Bmin[0] = Bmax[0] = M[12];
    Bmin[1] = Bmax[1] = M[13];
    Bmin[2] = Bmax[2] = M[14];
    for (unsigned int i = 0; i < 3; ++i) {
        for (unsigned int j = 0; j < 3; ++j) {
            const float a = M[j * 4 + i] * Amin[j];
            const float b = M[j * 4 + i] * Amax[j];
            if (a < b) {
                Bmin[i] += a;
                Bmax[i] += b;
            } else {
                Bmin[i] += b;
                Bmax[i] += a;
            }
        }
    }
    box.MinEdge.X = Bmin[0];
    box.MinEdge.Y = Bmin[1];
    box.MinEdge.Z = Bmin[2];
    box.MaxEdge.X = Bmax[0];
    box.MaxEdge.Y = Bmax[1];
    box.MaxEdge.Z = Bmax[2];
}
}
}
#endif

struct SkinNodeBoundsLayout {
    unsigned char opaque0[36];
    irr::core::matrix4 absoluteTransform;
    unsigned char opaque104[108];
    mutable irr::core::aabbox3d<float> transformedBounds;
};

const irr::core::aabbox3d<float>& CustomSkinnedMeshSceneNode::getBoundingBox() const
{
    return skin->mesh->getBoundingBox();
}

const irr::core::aabbox3d<float>& CustomSkinnedMeshSceneNode::getTransformedBoundingBox() const
{
    const irr::scene::ISceneNode* node = reinterpret_cast<const irr::scene::ISceneNode*>(this);
    const SkinNodeBoundsLayout* bounds = reinterpret_cast<const SkinNodeBoundsLayout*>(this);
    bounds->transformedBounds = node->getBoundingBox();
    bounds->absoluteTransform.transformBoxEx(bounds->transformedBounds);
    return bounds->transformedBounds;
}

namespace {
const unsigned int photographedFlag = 1u << 15;

union VehicleControlFlags {
    unsigned int word;
    struct {
        unsigned int accelerating : 1;
        unsigned int braking : 1;
        unsigned int : 6;
        unsigned int waitState : 3;
    } bits;
};
}

void* __attribute__((weak)) Vehicle::getSkinMesh()
{
    return skinnedMesh;
}

int __attribute__((weak)) Vehicle::getSpawnType()
{
    return spawnType;
}

void __attribute__((weak)) Vehicle::setSpawnType(int type)
{
    spawnType = type;
}

int __attribute__((weak)) Vehicle::getMaxHealth() const
{
    return maxHealth;
}

int __attribute__((weak)) Vehicle::getHealth() const
{
    return health;
}

float __attribute__((weak)) Vehicle::GetSpeed() const
{
    return (speed / 1000.0f) * 3600.0f;
}

float Vehicle::_calculatePercentSkid(float amount)
{
    if (skidThreshold * 15.0f < amount) {
        const float upper = skidThreshold * 35.0f;
        if (amount >= upper)
            return 0.6f * turnAmount;

        const float offset = skidThreshold * -15.0f;
        return ((amount + offset) / (upper + offset)) * turnAmount * 0.6f;
    }
    return 0.0f;
}

bool __attribute__((weak)) Vehicle::isDead()
{
    return health <= 0;
}

void __attribute__((weak)) Vehicle::photographed()
{
    flags344 |= photographedFlag;
}

void __attribute__((weak)) Vehicle::clearPhotographed()
{
    flags344 &= ~photographedFlag;
}

bool __attribute__((weak)) Vehicle::isPhotographed() const
{
    return (flags344 & photographedFlag) != 0;
}

namespace {
template<void (irr::core::vector3d<float>::*Rotate)(
    double, const irr::core::vector3d<float>&)>
inline __attribute__((always_inline)) void rotateBasisPair(
    irr::core::vector3d<float>& first, irr::core::vector3d<float>& second, float radians,
    float radiansToDegrees = 57.2957763671875f)
{
    const double degrees = radians * radiansToDegrees;
    (first.*Rotate)(degrees, irr::core::vector3d<float>());
    (second.*Rotate)(degrees, irr::core::vector3d<float>());
}
}

void Vehicle::_yaw(float radians)
{
    rotateBasisPair<&irr::core::vector3d<float>::rotateXYBy>(basisY, basisX, radians);
}

void Vehicle::_roll(float radians)
{
    rotateBasisPair<&irr::core::vector3d<float>::rotateXZBy>(basisX, basisZ, radians);
}

void Vehicle::_pitch(float radians)
{
    rotateBasisPair<&irr::core::vector3d<float>::rotateYZBy>(basisY, basisZ, radians);
}

namespace gameloft { namespace vehicle { namespace gear_profiles {
struct GearProfile {
    unsigned int gearCount;
    unsigned char unknown[12];
    const unsigned int* shiftSpeeds;
#if defined(__APPLE__)
    const float* accelerationFactors;
    unsigned char unknown24[4];
#else
    unsigned char unknown20[8];
#endif
};
static GearProfile profiles[4];
} } }

int Vehicle::getVelDirec()
{
    if (isEnabled()) {
        const b2Vec2 linearVelocity = collisionBody->linearVelocity;
        const irr::core::vector3d<float> velocity(linearVelocity.x, linearVelocity.y, 0.0f);
        const irr::core::vector3d<float> front = GetFront();
#if defined(__APPLE__)
        // The iPad takes the plain VFP dot product.
        const float alignmentTerms[3] = {front.X, front.Y, front.Z}; // an array keeps the iPad register order
        if (velocity.getLength() > 0.00001f) {
            const float alignment = alignmentTerms[0] * velocity.X + alignmentTerms[1] * velocity.Y + alignmentTerms[2] * velocity.Z;
            if (alignment == 0.0f)
                return 2;
            if (alignment > 0.0f)
                return 1;
            return 3;
        }
#else
        const float frontX = front.X;
        const float frontY = front.Y;
        const float frontZ = front.Z;
        if (velocity.getLength() > 0.00001f) {
            const float x = __aeabi_fmul(frontX, velocity.X);
            const float y = __aeabi_fmul(frontY, velocity.Y);
            const float z = frontZ * velocity.Z;
            const float alignment = (x + y) + z;
            if (alignment == 0.0f)
                return 2;
            if (alignment > 0.0f)
                return 1;
            return 3;
        }
#endif
    }
    return 0;
}

void Vehicle::_shiftGears(unsigned int speed)
{
    if (getVelDirec() == 3) {
        gear = static_cast<unsigned int>(-1);
        return;
    }
    if (gear == static_cast<unsigned int>(-1))
        gear = 1;

    const unsigned int currentGear = gear;
    const gameloft::vehicle::gear_profiles::GearProfile& profile =
        gameloft::vehicle::gear_profiles::profiles[gearProfile];
    if (currentGear < profile.gearCount && speed >= profile.shiftSpeeds[currentGear - 1])
        gear = currentGear + 1;
    else if (currentGear > 1 && speed < profile.shiftSpeeds[currentGear - 2])
        gear = currentGear - 1;
}

void Vehicle::_adjustTraction(b2Body* body, float amount)
{
    const float velocityY = body->linearVelocity.y;
    const float lateralY = body->GetXForm().rotation[1];
    const float velocityX = body->linearVelocity.x;
    const float lateralX = body->GetXForm().rotation[0];
    const float correction = (lateralX * velocityX + lateralY * velocityY) * amount;
    body->linearVelocity.y = velocityY - correction * lateralY;
    body->linearVelocity.x = velocityX - correction * lateralX;
}

void Vehicle::_shiftWeight(irr::core::vector3d<float>&, float)
{
}

const char* Vehicle::getEnterAnim() const { return enterAnim; }
const char* Vehicle::getExitAnim() const { return exitAnim; }
const char* Vehicle::getCloseDoorAnim() const { return closeDoorAnim; }

void Vehicle::toggleInterior(bool visible)
{
    interior->setVisible(visible);
}

bool Vehicle::isLeftDoor(const irr::scene::ISceneNode* door) const
{
    return leftDoor == door;
}

bool Vehicle::isDoorOpened(bool left) const
{
    return !(left ? leftDoorClosed : rightDoorClosed);
}

bool Vehicle::isDoorClosed(bool left) const
{
    return left ? leftDoorClosed : rightDoorClosed;
}

bool Vehicle::isDoorAnim(const char* name, bool left) const
{
    irr::scene::ISceneNodeAnimator* animator = left ? leftDoorAnimator : rightDoorAnimator;
    const int clip = animator->getAnimationClipIndex(name);
    return clip == animator->getTimelineCtrl()->getCurrentClipIndex();
}

void Vehicle::onDoorClosed()
{
    if (isDoorClosed(false) && isDoorClosed(true)) {
        toggleInterior(false);
        enableSkinning(false);
        enableBackfaceCulling(true);
    }

    if (doorSoundSuppression) {
        --doorSoundSuppression;
    } else {
#if defined(__APPLE__)
        SoundManager::getInstance()->unknown316fc(113, false, 0, true);
#else
        SoundManager* sound = SoundManager::getInstance();
        sound->unknown140 = true;
        sound->playEx(113, 0, false, 1.0f, 0, true, 1.0f, 0);
        sound->unknown140 = false;
#endif
    }
}

namespace {
const char openDoorClip[] = "car_open_door";
const char closeDoorClip[] = "car_close_door";
const char exitCarClip[] = "car_exit_car";
const char highVehicleEnterClip[] = "car_enter_car_hi";
const char lowVehicleEnterClip[] = "car_enter_car_low";
const char noAnimatorsMessage[] = "this scene node has no animators";
const char noTimelineMessage[] = "This mesh has no timeline";
const char noCallbackTimelineMessage[] = "no timeline...can't set callback";
const char closeLeftDoorClip[] = "car_close_door_left";
const char closeRightDoorClip[] = "car_close_door_right";
const char exitLowLeftClip[] = "car_exit_car_low_left";
const char exitLowRightClip[] = "car_exit_car_low_right";
const char exitHighLeftClip[] = "car_exit_car_hi_left";
const char exitHighRightClip[] = "car_exit_car_hi_right";
const char closedIdleClip[] = "car_closed_idle";
const char openedIdleClip[] = "car_opened_idle";
}

irr::scene::ISceneNode* Vehicle::getMesh()
{
    return sceneNode;
}

#if !defined(__APPLE__) // the iPad image has no isHiVehicle (unreferenced, not emitted)
bool Vehicle::isHiVehicle()
{
    return strcmp(highVehicleEnterClip, enterAnim) == 0;
}
#endif

bool Vehicle::isLowVehicle()
{
    return strcmp(lowVehicleEnterClip, enterAnim) == 0;
}

int Vehicle::getSeatedAnimation()
{
    return isLowVehicle() ? 25 : 24;
}

int Vehicle::getRightThrownAnimation()
{
    return isLowVehicle() ? 33 : 31;
}

int Vehicle::getLeftThrownAnimation()
{
    return isLowVehicle() ? 32 : 30;
}

int Vehicle::getRightThrowAnimation()
{
    return isLowVehicle() ? 29 : 27;
}

int Vehicle::getLeftThrowAnimation()
{
    return isLowVehicle() ? 28 : 26;
}

int Vehicle::getRightEjectAnimation()
{
    // The retail eject selectors check vehicle height even though the clip is fixed.
    isLowVehicle();
    return 8;
}

int Vehicle::getLeftEjectAnimation()
{
#if defined(__APPLE__)
    return 7;
#else
    isLowVehicle();
    return 7;
#endif
}

int Vehicle::getRightExitAnimation()
{
    return isLowVehicle() ? 16 : 14;
}

int Vehicle::getLeftExitAnimation()
{
    return isLowVehicle() ? 15 : 13;
}

int Vehicle::getRightCloseDoorFromInsideAnimation()
{
    return isLowVehicle() ? 4 : 2;
}

int Vehicle::getLeftCloseDoorFromInsideAnimation()
{
    return isLowVehicle() ? 3 : 1;
}

int Vehicle::getRightEnterAnimation()
{
    return isLowVehicle() ? 12 : 10;
}

int Vehicle::getLeftEnterAnimation()
{
    return isLowVehicle() ? 11 : 9;
}

void doorTransitionCallback(irr::scene::ITimelineController* timeline, void* data)
{
    Vehicle* vehicle = static_cast<Vehicle*>(data);
    if (!vehicle->leftDoorAnimator || !vehicle->rightDoorAnimator)
        return;

    irr::scene::ITimelineController* leftTimeline = vehicle->leftDoorAnimator->getTimelineCtrl();
    vehicle->rightDoorAnimator->getTimelineCtrl();
    const bool left = leftTimeline == timeline;

    if (vehicle->isDoorAnim(closeDoorClip, left) || vehicle->isDoorAnim(exitCarClip, left)) {
        if (left) {
            vehicle->leftDoorClosed = true;
            vehicle->leftDoorTransition = false;
        } else {
            vehicle->rightDoorClosed = true;
            vehicle->rightDoorTransition = false;
        }
        vehicle->onDoorClosed();
    }
}

void Vehicle::setDoorAnim(const char* name, bool left)
{
    irr::scene::ISceneNodeAnimator* animator = left ? leftDoorAnimator : rightDoorAnimator;
    animationClipIndex = animator->getAnimationClipIndex(name);
    animator->setAnimationClip(animationClipIndex);
    irr::scene::ITimelineController* timeline = animator->getTimelineCtrl();
    if (timeline) {
        timeline->setScale(doorAnimationScale);
        timeline->callbackData = this;
        timeline->callback = doorTransitionCallback;
    }
}

inline __attribute__((always_inline)) void Vehicle::openDoorWithClip(const char* clip, bool left)
{
    if (left)
        leftDoorClosed = false;
    else
        rightDoorClosed = false;

    toggleInterior(true);
    enableSkinning(true);
    enableBackfaceCulling(false);
    setDoorAnim(clip, left);

#if defined(__APPLE__)
    SoundManager::getInstance()->unknown316fc(122, false, 0, true);
#else
    SoundManager* sound = SoundManager::getInstance();
    sound->unknown140 = true;
    sound->playEx(122, 0, false, 1.0f, 0, true, 1.0f, 0);
    sound->unknown140 = false;
#endif
}

void Vehicle::openDoor(bool left)
{
    openDoorWithClip(openDoorClip, left);
}

void Vehicle::openDoorFromInside(bool left)
{
    openDoorWithClip(exitCarClip, left);
}

void Vehicle::flee(const irr::core::vector3d<float>& point)
{
    destination = point;
    VehicleControlFlags flags;
    flags.word = flags344;
    flags.word &= ~0x580u;
    flags344 = flags.word | 0xa00u;
}

void Vehicle::driveToLocation(const irr::core::vector3d<float>& point, bool flag)
{
    destination = point;
    driveToLocationFlag = flag;
    VehicleControlFlags flags;
    flags.word = flags344;
    flags.word &= ~0x380u;
    flags344 = flags.word | 0xc00u;
}

void Vehicle::CheckDestination()
{
    irr::core::vector3d<float> point;
    irr::core::vector3d<float> adjusted;
    if (canGoToPoint(destination, point, adjusted)) {
        destinationReachable = true;
        adjustedDestination = destination;
    } else {
        destinationReachable = false;
        adjustedDestination = adjusted;
    }
}

void Vehicle::wait(int seconds)
{
    waitDuration = seconds * 1000;
    waitElapsed = 0;
    VehicleControlFlags flags;
    flags.word = flags344;
    flags.word &= ~0x680u;
    flags344 = flags.word | 0x900u;
}

void Vehicle::freeze()
{
    VehicleControlFlags flags;
    flags.word = flags344;
    flags.bits.waitState = 0;
    flags344 = flags.word | 0x880u;
}

void Vehicle::accelerate(float amount)
{
    accelerationAmount = amount;
    VehicleControlFlags flags;
    flags.word = flags344;
    flags.bits.accelerating = 1;
    flags.bits.braking = 0;
    flags344 = flags.word;
}

void Vehicle::brake(float amount)
{
    brakeAmount = amount;
    VehicleControlFlags flags;
    flags.word = flags344;
    flags.bits.braking = 1;
    flags.bits.accelerating = 0;
    flags344 = flags.word;
}

void Vehicle::turn(bool left, float amount)
{
    turnLeft = left;
    turnAmount = amount;
    flags344 |= 4u;
}

void Vehicle::setDriver(Character* value)
{
    driver = value;
    if (value && !value->isPlayer()) {
        driverMetatype = driver->GetMetatype();
        driverBehavior = driver->driverBehavior;
    }
}

void Vehicle::_setYaw(float radians)
{
#if defined(__APPLE__)
    // The iPad stores the two vectors in field order.
    basisY.X = 0.0f;
    basisY.Y = -1.0f;
    basisY.Z = 0.0f;
    basisX.X = -1.0f;
    basisX.Y = 0.0f;
    basisX.Z = 0.0f;
#else
    basisY.Y = -1.0f;
    basisX.X = -1.0f;
    basisY.X = 0.0f;
    basisY.Z = 0.0f;
    basisX.Y = 0.0f;
    basisX.Z = 0.0f;
#endif
    rotateBasisPair<&irr::core::vector3d<float>::rotateXYBy>(basisY, basisX, radians, -57.2957763671875f);
}

void Vehicle::_setRoll(float radians)
{
    basisX.X = 1.0f;
    basisZ.Z = 1.0f;
    basisX.Y = 0.0f;
    basisX.Z = 0.0f;
    basisZ.X = 0.0f;
    basisZ.Y = 0.0f;
    rotateBasisPair<&irr::core::vector3d<float>::rotateXZBy>(basisX, basisZ, radians);
}

void Vehicle::_setPitch(float radians)
{
    basisY.Y = 1.0f;
    basisZ.Z = 1.0f;
    basisY.X = 0.0f;
    basisY.Z = 0.0f;
    basisZ.X = 0.0f;
    basisZ.Y = 0.0f;
    rotateBasisPair<&irr::core::vector3d<float>::rotateYZBy>(basisY, basisZ, radians);
}

void Vehicle::WarmUp()
{
    LevelObject::WarmUp();
    if (hasSceneNodePool())
        SceneNodeManager::getInstance()->manage(s_nodePoolID[objectType], this, 19);
}

void Vehicle::tagForKill(bool tagged)
{
    const unsigned int killTarget = 1u << 25;
    if (tagged) {
        flags344 |= killTarget;
        unknown4 |= 4u;
        ScriptManager::getInstance()->displayOnMinimap(this, true, true);
        showHighlight(0);
    } else {
        flags344 &= ~killTarget;
        ScriptManager::getInstance()->displayOnMinimap(this, false, true);
        showHighlight(-1);
    }
}

void Vehicle::init()
{
    if (!collisionBody)
        CreateBody();

    unknown506 = false;
    unknown507 = false;
    unknown508 = false;
    unknown509 = false;
    unknown511 = false;
    sensorContactCount = 0;
    turnSoundPlaying = false;
    skidSoundPlaying = false;
    unknown924 = 0;
    speed = 0.0f;
    unknown776 = 0.0f;
}

void Vehicle::OnSpawn()
{
    if (hasSceneNodePool() && !sceneNode)
        grabSceneNode(0, 0);

    hasBeenStolen = false;
    flags344 |= 1u << 23;
    unknown4 |= 2u;
    LevelObject::OnSpawn();
    init();
    sceneNode->setVisible(true);
    ResetBodyPosition();
#if defined(__APPLE__)
    if (enabledSceneNode)
        enabledSceneNode->setVisible(true);
#else
    enabledSceneNode->setVisible(true);
#endif
    unknown4 |= 4u;
    _resetLights();
    flags344 &= ~2u;
}

void Vehicle::enable()
{
    const bool wasEnabled = isEnabled();
    LevelObject::enable();
    flags344 &= ~(1u << 28);
    if (!wasEnabled) {
        init();
#if defined(__APPLE__)
        if (enabledSceneNode)
            enabledSceneNode->setVisible(true);
#else
        enabledSceneNode->setVisible(true);
#endif
        unknown4 |= 4u;
    }
    repair();
    hasBeenStolen = false;
}

void Vehicle::initializeDriver()
{
    if ((flags344 & 0x800u) && !unknown28)
        resetDriver();

    if (driver) {
        driver->positionInVehicle(true);
        driver->show();
    }
}

void Vehicle::resetDriver()
{
    setDriver(GameObjectManager::s_gom->spawnNPCInVehicle(this, driverMetatype, driverBehavior));
}

#if defined(__APPLE__) && defined(WCH_MATRIX4_ROTATE_VECT_OUT)
// Needs Matrix4.h's iPad rotateVect(out, in) (weak, 0x2f734), which defines the macro.
void Vehicle::resetPreviousPos()
{
    irr::core::vector3d<float> offset;
    sceneNode->getAbsoluteTransformation().rotateVect(offset, bodyOffset);
    const b2Vec2& bodyPosition = collisionBody->GetXForm().position;
    const float x = 100.0f * bodyPosition.x;
    const float y = 100.0f * bodyPosition.y;
    const float height = (wheelPosition0.Z + wheelPosition1.Z +
        wheelPosition2.Z + wheelPosition3.Z) * 0.25f;
    previousPosition = irr::core::vector3d<float>(x, y, height - offset.Z);
}
#else
void Vehicle::resetPreviousPos()
{
    const irr::core::matrix4& transform = sceneNode->getAbsoluteTransformation();
    const float offsetZ = bodyOffset.X * transform[2] +
        bodyOffset.Y * transform[6] + bodyOffset.Z * transform[10];
    const b2Vec2& bodyPosition = collisionBody->GetXForm().position;
    const float x = 100.0f * bodyPosition.x;
    const float y = 100.0f * bodyPosition.y;
    const float height = (wheelPosition0.Z + wheelPosition1.Z +
        wheelPosition2.Z + wheelPosition3.Z) * 0.25f;
    previousPosition = irr::core::vector3d<float>(x, y, height - offsetZ);
}
#endif

void Vehicle::resetVehicle()
{
    SetPosition(irr::core::vector3d<float>(-42205.0f, -27279.0f, 678.0f));
    basisX.X = 1.0f;
    basisY.Y = 1.0f;
    basisZ.Z = 1.0f;
    rotationZ = 0.0f;
    rotationX = 0.0f;
    rotationY = 0.0f;
    unknown752 = 0.0f;
    unknown756 = 0.0f;
    basisX.Y = 0.0f;
    basisX.Z = 0.0f;
    basisY.X = 0.0f;
    basisY.Z = 0.0f;
    basisZ.X = 0.0f;
    basisZ.Y = 0.0f;
    unknown56 = 0.0f;
    unknown60 = 1.5f;
    unknown64 = 0.0f;
    resetPreviousPos();
    hasBeenStolen = false;
}

void Vehicle::DestroyWheels()
{
    if (leftCollisionBody) {
        PhysicAttributes::s_world->DestroyBody(leftCollisionBody);
        leftCollisionBody = 0;
    }
    if (rightCollisionBody) {
        PhysicAttributes::s_world->DestroyBody(rightCollisionBody);
        rightCollisionBody = 0;
    }
}

void Vehicle::Stop()
{
    if (!isEnabled())
        return;

    LevelObject::Stop();
    flags344 &= ~7u;
    unknown116 = 0.0f;
    unknown120 = 0.0f;
    unknown124 = 0.0f;
    b2Body* body = collisionBody;
    body->linearVelocity.y = 0.0f;
    body->linearVelocity.x = 0.0f;
    collisionBody->angularVelocity = 0.0f;
    body = leftCollisionBody;
    body->linearVelocity.y = 0.0f;
    body->linearVelocity.x = 0.0f;
    leftCollisionBody->angularVelocity = 0.0f;
    body = rightCollisionBody;
    body->linearVelocity.y = 0.0f;
    body->linearVelocity.x = 0.0f;
    rightCollisionBody->angularVelocity = 0.0f;
    _adjustEnginePitch(0);
}

void Vehicle::immobilize()
{
    if (!ScriptManager::getInstance()->areBlockingCommandsSkipped()) {
        collisionBody->SetMassFromShapes();
        b2MassData bodyMass;
        bodyMass.mass = 0.0f;
        bodyMass.center.y = 0.0f;
        bodyMass.center.x = 0.0f;
        bodyMass.I = 0.0f;
        collisionBody->SetMass(&bodyMass);

        leftCollisionBody->SetMassFromShapes();
        rightCollisionBody->SetMassFromShapes();
        b2MassData sideMass;
        sideMass.I = 0.0f;
        sideMass.center.y = 0.0f;
        sideMass.center.x = 0.0f;
        sideMass.mass = 0.0f;
        leftCollisionBody->SetMass(&sideMass);
        rightCollisionBody->SetMass(&sideMass);
        immobilized = true;
    }
    Stop();
}


#if defined(__APPLE__)
float Vehicle::_adjustEnginePitch(unsigned int speed)
{
    using namespace gameloft::vehicle::gear_profiles;
    float range;
    // Each number is held in a union: the tree passes do not split a union into
    // scalars or forward a whole-union copy, so each one stays in one register
    // and is set where it is written, as in retail.
    union __attribute__((may_alias)) Value { float f; unsigned int bits; };
    Value progress, span, whole, edge;
    float speedValue, above;
    const GearProfile& profile = profiles[gearProfile];
    unsigned int lower;
    if (gear == profile.gearCount) {
        // Read through a whole-union copy: gives the later sum its operand order.
        edge = reinterpret_cast<const Value&>(profile.shiftSpeeds[gear - 2]);
        lower = edge.bits;
        span = reinterpret_cast<const Value&>(profile.shiftSpeeds[gear - 3]);
        span.bits = lower - span.bits;
        whole = span;  // keeps the width in span's register for the test below
        if (speed > whole.bits + lower) {
            range = static_cast<float>(whole.bits);
            progress.f = 1.0f;
            speedValue = static_cast<float>(speed);
            goto clamp;
        }
    } else if (gear == 1 || gear == static_cast<unsigned int>(-1)) {
        // iPad converts the speed once, before the first-gear division.
        speedValue = static_cast<float>(speed);
        progress.f = speedValue / (range = static_cast<float>(profile.shiftSpeeds[0]));
        // Stored as bits: no copy of the quotient into a second register.
        reinterpret_cast<Value&>(gearProgress).bits = progress.bits;
        goto clamp;
    } else {
        lower = profile.shiftSpeeds[gear - 2];
        span = reinterpret_cast<const Value&>(profile.shiftSpeeds[gear - 1]);
        span.bits = span.bits - lower;
    }
    progress.f = 1.0f;
    above = static_cast<float>(speed - lower);
    // Overwritten below; the second use converts the numerator before the range.
    reinterpret_cast<Value&>(gearProgress).f = above;
    range = static_cast<float>(span.bits);
    gearProgress = above / range;
    speedValue = static_cast<float>(speed);
clamp:
    if (gearProgress > 1.0f)
        gearProgress = 1.0f;
    else if (gearProgress < 0.0f)
        gearProgress = 0.0f;

    enginePitchSpeed = speedValue - __aeabi_fmul(range, 1.0f - gearProgress) * enginePitchFalloff;
    if (enginePitchSpeed < 0.0f)
        enginePitchSpeed = 0.0f;
    return 1.0f - progress.f;
}
#else
float Vehicle::_adjustEnginePitch(unsigned int speed)
{
    using namespace gameloft::vehicle::gear_profiles;
    float range;
    float result = 0.0f;
    const GearProfile& profile = profiles[gearProfile];
    if (gear == profile.gearCount) {
        const unsigned int lower = profile.shiftSpeeds[gear - 2];
        const unsigned int span = lower - profile.shiftSpeeds[gear - 3];
        if (speed > lower + span) {
            range = static_cast<float>(span);
        } else {
            range = static_cast<float>(span);
            gearProgress = static_cast<float>(speed - lower) / range;
        }
    } else if (gear == 1 || gear == static_cast<unsigned int>(-1)) {
        gearProgress = static_cast<float>(speed) / (range = static_cast<float>(profile.shiftSpeeds[0]));
        result = 1.0f - gearProgress;
    } else {
        const unsigned int lower = profile.shiftSpeeds[gear - 2];
        range = static_cast<float>(profile.shiftSpeeds[gear - 1] - lower);
        gearProgress = static_cast<float>(speed - lower) / range;
    }
    if (gearProgress > 1.0f)
        gearProgress = 1.0f;
    else if (gearProgress < 0.0f)
        gearProgress = 0.0f;

    enginePitchSpeed = static_cast<float>(speed) - __aeabi_fmul(range, 1.0f - gearProgress) * enginePitchFalloff;
    if (enginePitchSpeed < 0.0f)
        enginePitchSpeed = 0.0f;
    return result;
}
#endif

void Vehicle::UpdateCarSounds()
{
    carSoundParameters->mode = carSoundMode;
    const int mode = carSoundMode;

    if (mode == 1) {
        carSoundParameters->rpm =
            static_cast<int>((enginePitchSpeed / soundMaximumSpeed) * soundRpmRange) + soundMinimumRpm;
        carSoundParameters->trigger = carSoundTrigger;
        carSoundParameters->gear = gear;

#if defined(__APPLE__)
        if (!soundLoadCountdown) {
            if (previousSoundGear != static_cast<float>(gear) ||
                previousSoundRpm > carSoundParameters->rpm || carSoundParameters->rpm == 0)
                carSoundParameters->load = 0;
            else if (previousSoundRpm < carSoundParameters->rpm)
                carSoundParameters->load = mode;
            else
                carSoundParameters->load = previousSoundLoad;
            if (previousSoundLoad != carSoundParameters->load)
                soundLoadCountdown = soundLoadDuration;
        } else {
            carSoundParameters->load = previousSoundLoad;
        }
#else
        if (soundLoadCountdown) {
            carSoundParameters->load = previousSoundLoad;
        } else {
            if (previousSoundGear == static_cast<float>(gear) &&
                previousSoundRpm <= carSoundParameters->rpm && carSoundParameters->rpm != 0) {
                if (previousSoundRpm < carSoundParameters->rpm)
                    carSoundParameters->load = mode;
                else
                    carSoundParameters->load = previousSoundLoad;
            } else {
                carSoundParameters->load = 0;
            }
            if (previousSoundLoad != carSoundParameters->load)
                soundLoadCountdown = soundLoadDuration;
        }
#endif
        if (--soundLoadCountdown < 0)
            soundLoadCountdown = 0;

        carSoundParameters->scale = 1.0f;
        carSoundParameters->rpmCopyB = carSoundParameters->rpm;
        carSoundParameters->rpmCopyA = carSoundParameters->rpm;
        carSounds->Update(carSoundParameters);
        previousSoundGear = static_cast<float>(gear);
        previousSoundRpm = carSoundParameters->rpm;
        previousSoundLoad = carSoundParameters->load;
        if (carSoundTrigger)
            carSoundTrigger = false;
    } else if (mode == 2) {
        carSounds->Update(carSoundParameters);
        carSoundMode = 0;
    }
}

void Vehicle::stopDriving()
{
    _cleanupSounds();
    Character* currentDriver = driver;
    Character* player = reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(PlayerTest::GetPlayer()));
    const unsigned int driverAddress = reinterpret_cast<unsigned int>(currentDriver);
    const unsigned int playerAddress = reinterpret_cast<unsigned int>(player);
    if (driverAddress - playerAddress == 0) {
        for (int wheel = 0; wheel < 4; ++wheel) {
            if (wheelTrails[wheel]) {
                GS3DStuff::GetTrailMgr()->FreeTrail(wheelTrails[wheel]);
                wheelTrails[wheel] = 0;
            }
        }
    }
    setDriver(0);
    flags344 &= ~0x10u;
    unknown4 |= 4u;
}

void Vehicle::_cleanupSounds()
{
    if (driver == reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(PlayerTest::GetPlayer()))) {
        savedRadioStation = SoundManager::getInstance()->radioStation;
        SoundManager::getInstance()->stopRadio();
        SoundManager::getInstance()->stop(123, -1, 0);
        SoundManager::getInstance()->stop(106, -1, 0);
        carSoundMode = 2;
        UpdateCarSounds();
    }

    if (skidSoundPlaying) {
        SoundManager::getInstance()->stop(119, -1, 0);
        skidSoundPlaying = false;
    }
}

void Vehicle::mobilize()
{
    const bool skipBlockingCommands = ScriptManager::getInstance()->areBlockingCommandsSkipped();
    if (!skipBlockingCommands) {
        collisionBody->SetMassFromShapes();
        b2Body* body = collisionBody;
        b2MassData bodyMass;
        bodyMass.I = body->inertia;
#if defined(__APPLE__)
        bodyMass.center = body->localCenter;
#else
        bodyMass.center.x = body->localCenter.x;
        bodyMass.center.y = body->localCenter.y;
#endif
        bodyMass.mass = static_cast<float>(mass) / 3.0f;
        body->SetMass(&bodyMass);

        leftCollisionBody->SetMassFromShapes();
        rightCollisionBody->SetMassFromShapes();
        body = leftCollisionBody;
        b2MassData sideMass;
        sideMass.I = body->inertia;
#if defined(__APPLE__)
        sideMass.center = body->localCenter;
#else
        sideMass.center.x = body->localCenter.x;
        sideMass.center.y = body->localCenter.y;
#endif
        sideMass.mass = static_cast<float>(mass) / 3.0f;
        body->SetMass(&sideMass);
        rightCollisionBody->SetMass(&sideMass);
        immobilized = skipBlockingCommands;
    }
    Stop();
}

irr::scene::ISceneNode* Vehicle::getNearestDoorDummy(irr::core::vector3d<float> point)
{
    point.Z = 0.0f;
#if defined(__APPLE__)
    // The iPad flattens each position as soon as it has it.
    irr::core::vector3d<float> left = leftDoor->getAbsolutePosition();
    left.Z = 0.0f;
    irr::core::vector3d<float> right = rightDoor->getAbsolutePosition();
    right.Z = 0.0f;
#else
    irr::core::vector3d<float> left = leftDoor->getAbsolutePosition();
    irr::core::vector3d<float> right = rightDoor->getAbsolutePosition();
    left.Z = 0.0f;
    right.Z = 0.0f;
#endif
    if (point.getDistanceFromSQ(left) < point.getDistanceFromSQ(right))
        return leftDoor;
    return rightDoor;
}

void Vehicle::cleanTargets()
{
    for (LevelObject* object = GameObjectManager::s_gom->GetFirst(0); object; object = object->next) {
        const int type = LevelObject::s_type[object->getObjectType()];
        if (type == 5) {
            Character* character = static_cast<Character*>(object);
            if (character->target == this)
                character->SetTarget(0);
            if (reinterpret_cast<unsigned int>(this) -
                reinterpret_cast<unsigned int>(character->lastHitVehicle) == 0)
                character->lastHitVehicle = 0;
            if (character->getVehicle() == this)
                character->setVehicle(0);
        } else if (type == 3) {
            Vehicle* other = static_cast<Vehicle*>(object);
            if (other->aiTarget == this)
                other->aiTarget = 0;
        }
    }
}

void Vehicle::postExplosion()
{
    exploding = false;
    explosionFinished = true;
    immobilize();
    hideWheels();
#if defined(__APPLE__)
    // iPad shows the burn spot once the explosion animation ends (repair() hides it again).
    if (irr::scene::ISceneNode* burnSpot = sceneNode->getSceneNodeFromUID("burn_spot-node")) {
        burnSpot->setVisible(true);
        if (enabledSceneNode)
            enabledSceneNode->setVisible(false);
    }
#endif
}

void VehicleExplosionAnimCallback(irr::scene::ITimelineController*, void* userData)
{
    static_cast<Vehicle*>(userData)->postExplosion();
}

void Vehicle::shooted(int amount, LevelObject* source)
{
    if (isDead())
        return;

    applyDamage(amount, source, false);
    if (Lock::getInstance()->target == this)
        Lock::getInstance()->billboard->activateAnimation();
}

void Vehicle::applyDamage(int amount, LevelObject*, bool)
{
    if (!(unknown4 & 4u)) {
        Character* currentDriver = driver;
        Character* player = reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(PlayerTest::GetPlayer()));
        if (player != currentDriver)
            return;
    }
    health -= amount;
}

void Vehicle::SetRotation(const irr::core::quaternion& rotation)
{
    LevelObject::SetRotation(rotation);
    irr::core::vector3d<float> angles;
    rotation.toEulerDegree(angles);
    rotationX = angles.X;
    rotationY = angles.Y;
    rotationZ = angles.Z;
}


struct ResetBodyWheelView {
    unsigned char unknown0[572];
    irr::core::vector3d<float> wheelOffsets[4];
    irr::core::vector3d<float> bodyOffset;
};

static inline b2Vec2 ResetBodyMulR(const b2XForm& T, const b2Vec2& v)
{
    return b2Vec2(T.rotation[0] * v.x + T.rotation[2] * v.y,
        T.rotation[1] * v.x + T.rotation[3] * v.y);
}

static inline b2Vec2 ResetBodyAdd(const b2Vec2& a, const b2Vec2& b)
{
    return b2Vec2(a.x + b.x, a.y + b.y);
}

static inline b2Vec2 ResetBodyWorldPoint(const b2Body* body, const b2Vec2& v)
{
    return ResetBodyAdd(body->GetXForm().position, ResetBodyMulR(body->GetXForm(), v));
}

#if defined(__APPLE__)
namespace {
// iPad: the four wheel offsets and their centre start at Vehicle+596.
struct ResetBodyWheelViewApple {
    unsigned char unknown0[596];
    irr::core::vector3d<float> wheelOffsets[4];
    irr::core::vector3d<float> bodyOffset;
};
}

void Vehicle::ResetBodyPosition()
{
    if (!isEnabled())
        return;
    irr::core::vector3d<float> rotation;
    GetRotation().toEulerDegree(rotation);
    collisionBody->SetXForm(b2Vec2(GetPosition().X / 100.0f, GetPosition().Y / 100.0f),
        rotation.Z * -0.017453292f);
    resetPreviousPos();
    if (wheelNodes[0]) {
        ResetBodyWheelViewApple* view = reinterpret_cast<ResetBodyWheelViewApple*>(this);
        const irr::core::vector3d<float>& front = wheelNodes[0]->getPosition();
        const float frontX = front.X, frontY = front.Y;
        view->wheelOffsets[0] = irr::core::vector3d<float>(frontX, frontY, 0.0f);
        view->wheelOffsets[1] = irr::core::vector3d<float>(-frontX, frontY, 0.0f);
        const irr::core::vector3d<float>& rear = wheelNodes[2]->getPosition();
        const float rearX = rear.X, rearY = rear.Y;
        view->wheelOffsets[2] = irr::core::vector3d<float>(rearX, rearY, 0.0f);
        view->wheelOffsets[3] = irr::core::vector3d<float>(-rearX, rearY, 0.0f);
        view->bodyOffset = (view->wheelOffsets[0] + view->wheelOffsets[1] +
            view->wheelOffsets[2] + view->wheelOffsets[3]) / 4.0f;
        if (leftCollisionBody && rightCollisionBody) {
            leftCollisionBody->SetXForm(b2Mul(collisionBody->GetXForm(),
                b2Vec2((view->wheelOffsets[0].X + view->wheelOffsets[1].X) * 0.5f / 100.0f,
                       (view->wheelOffsets[0].Y + view->wheelOffsets[1].Y) * 0.5f / 100.0f)),
                rotation.Z * -0.017453292f);
            rightCollisionBody->SetXForm(b2Mul(collisionBody->GetXForm(),
                b2Vec2((view->wheelOffsets[2].X + view->wheelOffsets[3].X) * 0.5f / 100.0f,
                       (view->wheelOffsets[2].Y + view->wheelOffsets[3].Y) * 0.5f / 100.0f)),
                rotation.Z * -0.017453292f);
        }
    }
    init1008 = 1000.0f;
}
#else
void Vehicle::ResetBodyPosition()
{
    if (!isEnabled())
        return;
    irr::core::vector3d<float> rotation;
    GetRotation().toEulerDegree(rotation);
    collisionBody->SetXForm(b2Vec2(GetPosition().X / 100.0f, GetPosition().Y / 100.0f),
        rotation.Z * -0.017453292f);
    resetPreviousPos();
    if (wheelNodes[0]) {
        ResetBodyWheelView* view = reinterpret_cast<ResetBodyWheelView*>(this);
        const irr::core::vector3d<float>& front = wheelNodes[0]->getPosition();
        // No-op write-back (the slot keeps its value). It materialises the 572 offset
        // before front.X is loaded, which retail's reload choice needs; flow deletes the
        // store as dead before register allocation.
        view->wheelOffsets[0].X = init572;
        const float frontX = front.X;
        init572 = frontX;
        init576 = front.Y;
        init580 = 0.0f;
        init584 = -frontX;
        init588 = init576;
        init592 = 0.0f;
        const irr::core::vector3d<float>& rear = wheelNodes[2]->getPosition();
        // Same no-op write-back for the 596 offset.
        view->wheelOffsets[2].X = init596;
        const float rearX = rear.X;
        // Stores the value just loaded back to the wheel node (no behaviour change).
        // The extra use of rearX lifts it above the 584 offset in local-alloc priority
        // (retail keeps rearX in r4); postreload deletes the store as a no-op.
        const_cast<irr::core::vector3d<float>&>(rear).X = rearX;
        init596 = rearX;
        init600 = rear.Y;
        // init604..init616 written through the wheel-offset view: the different alias
        // relationship to the Vehicle-field stores gives retail's sched2 order.
        view->wheelOffsets[2].Z = 0.0f;
        view->wheelOffsets[3].X = -rearX;
        view->wheelOffsets[3].Y = init600;
        view->wheelOffsets[3].Z = 0.0f;
        // Vehicle::bodyOffset (not the view) so sched2 may hoist the leftCollisionBody load.
        bodyOffset = (view->wheelOffsets[0] + view->wheelOffsets[1] +
            view->wheelOffsets[2] + view->wheelOffsets[3]) * 0.25f;
        if (leftCollisionBody && rightCollisionBody) {
            leftCollisionBody->SetXForm(ResetBodyWorldPoint(collisionBody,
                b2Vec2((init572 + init584) * 0.5f / 100.0f, (init576 + init588) * 0.5f / 100.0f)),
                rotation.Z * -0.017453292f);
            rightCollisionBody->SetXForm(ResetBodyWorldPoint(collisionBody,
                b2Vec2((init596 + init608) * 0.5f / 100.0f, (init600 + init612) * 0.5f / 100.0f)),
                rotation.Z * -0.017453292f);
        }
    }
    init1008 = 1000.0f;
}
#endif

void Vehicle::SetPosition(const irr::core::vector3d<float>& position)
{
    LevelObject::SetPosition(position);
    if (collisionBody) {
        collisionBody->SetXForm(b2Vec2(position.X / 100.0f, position.Y / 100.0f), collisionBody->angle);
        ResetBodyPosition();
        for (b2Shape* shape = collisionBody->shapeList; shape; shape = shape->next)
            PhysicAttributes::s_world->Refilter(shape);
    }
}

// Same as irr::core::max_, with the "below the floor" branch hinted unlikely so the
// floor block stays after the unknown240 == 6 block in the retail layout.
template<class T> static inline const T& setSpeedFloor(const T& a, const T& b) { return __builtin_expect(a < b, 0) ? b : a; }

void Vehicle::setSpeed()
{
    using irr::core::vector3d;
    using irr::core::min_;
    using irr::core::max_;
    const PhysicInfo* current = unknown24->info;
    const int laneCount = PhysicAttributes::s_neighborsWrongWay[current->unknown0][static_cast<unsigned short>(current->unknown8 / 3)] >> 6;
    const int lanes = laneCount ? laneCount : 1;
    const vector3d<float> front = GetFront();
    // Branch hint: weights the speed-computing arm (one more `this` access) so `this`
    // outranks meshBuffer in global allocation and keeps r7, as retail does.
    if (__builtin_expect(unknown240 == 6, 0)) {
        speed = 0.0f;
        *reinterpret_cast<float*>(unknown780) = unknown776;
    } else {
        *reinterpret_cast<float*>(unknown780) = speed = unknown776 = static_cast<float>(lanes) * unknown188 / 5.0f;
    }
    const b2Vec2 velocity(speed * front.X, speed * front.Y);
    collisionBody->linearVelocity = velocity;
    leftCollisionBody->linearVelocity = velocity;
    rightCollisionBody->linearVelocity = velocity;
#if defined(__APPLE__)
    // Both components are read into locals before the stores: retail's load order.
    const float velocityX = collisionBody->linearVelocity.x;
    const float velocityY = collisionBody->linearVelocity.y;
    reinterpret_cast<b2Vec2&>(unknown116).x = velocityX;
    reinterpret_cast<b2Vec2&>(unknown116).y = velocityY;
#else
    reinterpret_cast<b2Vec2&>(unknown116) = b2Vec2(collisionBody->linearVelocity.x, collisionBody->linearVelocity.y);
#endif
    if (unknown24) {
        const PhysicInfo* info = unknown24->info;
        const unsigned short triangle = info->unknown8;
        const unsigned short buffer = info->unknown0;
        const unsigned char flags = PhysicAttributes::s_neighborsWrongWay[buffer][static_cast<unsigned short>(triangle / 3)];
        const int wrongWay = (flags >> 4) & 3;
        int edge;
        if (wrongWay)
            edge = wrongWay % 3;
        else
            edge = ((flags & 3) + 1) % 3;
        vector3d<float> direction(0.0f, 0.0f, 0.0f);
        irr::scene::IMeshBuffer* meshBuffer = static_cast<irr::scene::IMeshSceneNode*>(PhysicAttributes::s_heightmap)
            ->getMesh()->getMeshBuffer(buffer);
        unsigned short* indices = meshBuffer->getIndices();
        vector3d<float> offset;
        if (wrongWay) {
            const vector3d<float>& a = meshBuffer->getPosition(indices[triangle + edge]);
            edge = (edge + 1) % 3;
            const vector3d<float>& b = meshBuffer->getPosition(indices[triangle + edge]);
            direction = a - b;
            offset = GetPosition() - meshBuffer->getPosition(indices[triangle + edge]) - PhysicAttributes::s_heightmap->getAbsolutePosition();
        } else {
            const vector3d<float>& a = meshBuffer->getPosition(indices[triangle + (edge + 1) % 3]);
            const vector3d<float>& b = meshBuffer->getPosition(indices[triangle + edge]);
            direction = a - b;
            offset = GetPosition() - meshBuffer->getPosition(indices[triangle + edge]) - PhysicAttributes::s_heightmap->getAbsolutePosition();
        }
        direction.normalize();
        unknown24->info->unknown82 = static_cast<unsigned short>(offset.dotProduct(direction) / 500.0f + 1.0f);
        unknown24->info->unknown82 = min_(lanes, setSpeedFloor(static_cast<int>(unknown24->info->unknown82), 1));
    }
}

void Vehicle::closeDoor(bool left)
{
    if (left)
        leftDoorTransition = true;
    else
        rightDoorTransition = true;

    setDoorAnim(closeDoorClip, left);
}

void Vehicle::enableSkinning(bool enabled)
{
    if (skinnedMesh)
        skinnedMesh->setIsSkinningEnabled(enabled);
}

const irr::core::aabbox3d<float>& Vehicle::GetMeshBoundingBox(
    const irr::scene::ISceneNode* node) const
{
    const int colladaMeshNode = 0x6d656164;
    const int colladaSkinnedNode = 0x73656164;
    if (node->getType() == colladaMeshNode || node->getType() == colladaSkinnedNode)
        return node->getTransformedBoundingBox();

    return GetMeshBoundingBox(node->getChildren().begin()->value);
}

void Vehicle::enableBackfaceCulling(bool enabled)
{
    GS3DStuff::SetMaterialFlag(exterior, irr::video::MaterialFlag512, enabled);
}

namespace {
inline __attribute__((always_inline)) void resetLightPair(
    irr::scene::ISceneNode* const& first, irr::scene::ISceneNode* const& second)
{
    if (first && second) {
        GS3DStuff::SetMaterialFlag(first, irr::video::MaterialFlag512, false);
        GS3DStuff::SetMaterialFlag(second, irr::video::MaterialFlag512, false);
        GS3DStuff::SetMaterialFlag(first, irr::video::MaterialFlag2, false);
        GS3DStuff::SetMaterialFlag(second, irr::video::MaterialFlag2, false);
        GS3DStuff::SetMaterialType(first, irr::video::MaterialType13);
        GS3DStuff::SetMaterialType(second, irr::video::MaterialType13);
        first->setVisible(false);
        second->setVisible(false);
    }
}
}

void Vehicle::_resetLights()
{
    resetLightPair(lightNodes[0], lightNodes[1]);
    resetLightPair(lightNodes[2], lightNodes[3]);
}

void Vehicle::rent(bool rented)
{
    int highlight;
    if (rented) {
        flags344 |= 0x10000u;
        highlight = 1;
    } else {
        flags344 &= ~0x10000u;
        highlight = -1;
    }
    showHighlight(highlight);
    ScriptManager::displayOnMinimap(this, rented, true);
}

inline __attribute__((always_inline)) void Vehicle::setWheelVisibility(bool visible)
{
    GS3DStuff::SetVisibility(wheelNodes[0], visible);
    GS3DStuff::SetVisibility(wheelNodes[1], visible);
    GS3DStuff::SetVisibility(wheelNodes[2], visible);
    GS3DStuff::SetVisibility(wheelNodes[3], visible);
}

void Vehicle::loadExplosion(const char* name)
{
    explosionAnimator = irr::collada::CColladaDatabase::constructAnimator(
        name, &irr::collada::CColladaDatabase::DefaultFactory);
    if (explosionAnimator)
        explosionTimeline = explosionAnimator->getTimelineCtrl();
}

void Vehicle::showWheels()
{
    setWheelVisibility(true);
}

void Vehicle::hideWheels()
{
    setWheelVisibility(false);
}

void Vehicle::startAnim(irr::scene::ISceneNodeAnimator* animator, bool loop)
{
    irr::scene::ITimelineController* timeline = animator->getTimelineCtrl();
    if (timeline) {
        timeline->setLoop(loop);
        timeline->jumpTo(timeline->startTime);
    }
}

bool Vehicle::isCurrentAnim(const char* name)
{
    irr::scene::ISceneNodeAnimator* animator = *sceneNode->getAnimators().begin();
    return animator->getAnimationClipIndex(name) == animationClipIndex;
}

irr::scene::ITimelineController* Vehicle::getTimeline(irr::scene::ISceneNode* node)
{
    const irr::scene::SceneAnimatorList& animators = node->getAnimators();
    if (animators.getSize())
        return (*animators.begin())->getTimelineCtrl();

    puts(noAnimatorsMessage);
    return 0;
}

void Vehicle::playCurAnimFromStart()
{
    irr::scene::ITimelineController* timeline = getTimeline(sceneNode);
    if (timeline)
        timeline->jumpTo(timeline->startTime);
    else
        puts(noTimelineMessage);
}

void Vehicle::setTransitionCallback(irr::scene::ISceneNode* node)
{
    irr::scene::ITimelineController* timeline = getTimeline(node);
    if (timeline) {
        timeline->setLoop(false);
        timeline->callbackData = this;
        timeline->callback = aTransitionCallback;
    } else {
        puts(noCallbackTimelineMessage);
    }
}

void Vehicle::setAnim(const char* name, bool, float scale)
{
    irr::scene::ISceneNodeAnimator* animator = *sceneNode->getAnimators().begin();
    const int clip = animator->getAnimationClipIndex(name);
    if (clip != animationClipIndex) {
        animator->getTimelineCtrl()->setScale(scale);
        animator->setAnimationClip(clip);
        animationClipIndex = clip;
        setTransitionCallback(sceneNode);
        playCurAnimFromStart();
    }
}

void aTransitionCallback(irr::scene::ITimelineController*, void* data)
{
    Vehicle* vehicle = static_cast<Vehicle*>(data);
    if (vehicle->isCurrentAnim(closeLeftDoorClip) ||
        vehicle->isCurrentAnim(closeRightDoorClip) ||
        vehicle->isCurrentAnim(exitLowLeftClip) ||
        vehicle->isCurrentAnim(exitLowRightClip) ||
        vehicle->isCurrentAnim(exitHighLeftClip) ||
        vehicle->isCurrentAnim(exitHighRightClip)) {
        vehicle->setAnim(closedIdleClip, false, 1.0f);
    } else if (vehicle->isCurrentAnim(openDoorClip)) {
        vehicle->setAnim(openedIdleClip, false, 1.0f);
    }
    vehicle->playCurAnimFromStart();
}

void VehicleCallBack(irr::scene::ITimelineController*, void* data)
{
    Vehicle* vehicle = static_cast<Vehicle*>(data);
    vehicle->animationClipIndex = 99999;
    vehicle->setAnim(closedIdleClip, false, 1.0f);
    vehicle->playCurAnimFromStart();
}

void Vehicle::_notifyTargeted(bool targeted, Character* source)
{
    if (targeted)
        targetingCharacter = source;
}

const Path* Vehicle::getPathToFollow() const
{
    return pathToFollow;
}

void Vehicle::setCurrentWaypoint(int waypoint)
{
    currentWaypoint = waypoint;
}

int Vehicle::getCurrentWaypoint() const
{
    return currentWaypoint;
}

void Vehicle::loopPathToFollow(bool loop)
{
    if (loop)
        flags344 |= 0x04000000u;
    else
        flags344 &= ~0x04000000u;
}

void Vehicle::setPathToFollow(const Path* path)
{
    currentWaypoint = 0;
    pathToFollow = path;
    loopPathToFollow(false);
}

bool Vehicle::isLoopingOnPathToFollow() const
{
    return (flags344 & 0x04000000u) != 0;
}

void Vehicle::AddTurboSounds() {}
void Vehicle::Init4CylTurboSounds() {}
void Vehicle::InitSuperbikeSounds() {}
void Vehicle::InitV12LamborghiniSounds() {}

void Vehicle::setHasBeenStolen() { hasBeenStolen = true; }
bool Vehicle::getHasBeenStolen() { return hasBeenStolen; }
int Vehicle::getUniqueId() { return vehicleIndex - 12335; }

void operator delete(void*) throw();

extern "C" {
static void __tcf_4() __attribute__((used));
static void __tcf_4()
{
    irr::scene::quake3::LocalStringStorage& value = irr::scene::quake3::irrEmptyStringc;
    if (!value.reference && value.array && value.array != WCH_LOCAL_INLINE_BUFFER(value))
        ::operator delete(value.array);
}
}

#if !defined(__APPLE__)
// iPad: the compiler writes both callbacks itself, from the singletons above.
// A second __tcf_1 here would take the place of AIManager's.
extern "C" {
extern unsigned char _ZZN12CGameFactory11getInstanceEvE2gf[];
extern unsigned char _ZZN9AIManager11getInstanceEvE3aim[];

void _ZN12CGameFactoryD1Ev(void*) __attribute__((weak));
void _ZN9AIManagerD1Ev(void*);

static void __tcf_3() __attribute__((used));
static void __tcf_3()
{
    _ZN9AIManagerD1Ev(_ZZN9AIManager11getInstanceEvE3aim);
}

static void __tcf_1() __attribute__((used));
static void __tcf_1()
{
    _ZN12CGameFactoryD1Ev(_ZZN12CGameFactory11getInstanceEvE2gf);
}

}
#endif


namespace {
inline __attribute__((always_inline)) void disableWheelCollisions(b2Body* body, b2FilterData& saved)
{
    for (b2Shape* shape = body->shapeList; shape; shape = shape->next) {
        if (shape->filter.maskBits) {
            saved = shape->filter;
            b2FilterData filter = saved;
            filter.maskBits = 0;
            shape->filter = filter;
        }
    }
}
}

namespace irr {
namespace scene {
class IColladaMesh : public IMesh {
public:
    enum E_PREPARE_BUFFER_STEP {};
    virtual ~IColladaMesh();
    virtual int getType() const = 0;
    virtual void onAnimate(unsigned int);
    virtual unsigned int onPrepareBufferForRendering(E_PREPARE_BUFFER_STEP, video::IVideoDriver*, unsigned int);
    virtual void releaseProcessBuffer(video::IVideoDriver*, unsigned int);

private:
    unsigned char unknown4[36];
};
}
namespace collada {
class CColladaMorphingMesh : public scene::IColladaMesh {
public:
    CColladaMorphingMesh(const CColladaDatabase&, SController&, bool, video::IVideoDriver*);
    virtual ~CColladaMorphingMesh();
    virtual unsigned int getMeshBufferCount() const;
    virtual scene::IMeshBuffer* getMeshBuffer(unsigned int) const;
    virtual scene::IMeshBuffer* getMeshBuffer(const video::SMaterial&) const;
    virtual const core::aabbox3d<float>& getBoundingBox() const;
    virtual void setBoundingBox(const core::aabbox3d<float>&);
    virtual void setMaterialFlag(video::E_MATERIAL_FLAG, bool);
    virtual void* getUserProperty() const;
    virtual int getType() const;
    virtual unsigned int onPrepareBufferForRendering(
        scene::IColladaMesh::E_PREPARE_BUFFER_STEP, video::IVideoDriver*, unsigned int);
    virtual void releaseProcessBuffer(video::IVideoDriver*, unsigned int);

private:
    unsigned char unknown40[48];
};
}
}

class CCarMorphingMesh : public irr::collada::CColladaMorphingMesh {
public:
#if defined(__APPLE__)
    // iPad 1.0.0 (0x4bb88): the constructor takes the base's flag and stays out of line.
    __attribute__((noinline)) CCarMorphingMesh(const irr::collada::CColladaDatabase& db,
                     irr::collada::SController& controller, bool flag, irr::video::IVideoDriver* driver)
        : irr::collada::CColladaMorphingMesh(db, controller, flag, driver), prepareBuffer(true) {}
#else
    CCarMorphingMesh(const irr::collada::CColladaDatabase& db, irr::collada::SController& controller,
                     irr::video::IVideoDriver* driver)
        : irr::collada::CColladaMorphingMesh(db, controller, false, driver), prepareBuffer(true) {}
#endif
    virtual ~CCarMorphingMesh() __attribute__((used));
    virtual unsigned int onPrepareBufferForRendering(
        irr::scene::IColladaMesh::E_PREPARE_BUFFER_STEP step,
        irr::video::IVideoDriver* driver, unsigned int buffer) __attribute__((weak));

private:
    bool prepareBuffer;
};

inline CCarMorphingMesh::~CCarMorphingMesh()
{
}

typedef char CarMorphingMeshExtent[sizeof(CCarMorphingMesh) == 104 ? 1 : -1];

unsigned int CCarMorphingMesh::onPrepareBufferForRendering(
    irr::scene::IColladaMesh::E_PREPARE_BUFFER_STEP step,
    irr::video::IVideoDriver* driver, unsigned int buffer)
{
    if (!prepareBuffer)
        return 16;

    const unsigned int result =
        CColladaMorphingMesh::onPrepareBufferForRendering(step, driver, buffer);
    prepareBuffer = false;
    return result;
}

#if !defined(__APPLE__)
class CCarFactory : public irr::collada::CColladaFactory {
public:
    virtual ~CCarFactory() __attribute__((used));
    static CCarFactory* getInstance() __attribute__((weak, used))
    {
        static CCarFactory cf;
        return &cf;
    }
    virtual void* createMorph(const irr::collada::CColladaDatabase&, irr::collada::SController*);
    virtual irr::collada::CSceneNode* createNode(const irr::collada::CColladaDatabase&, irr::collada::SNode*) __attribute__((weak));
    virtual void* createSkinNode(const irr::collada::CColladaDatabase&, irr::scene::IColladaMesh*,
                                 irr::collada::IRootSceneNode*, void*);
};
#endif

void* CCarFactory::createMorph(const irr::collada::CColladaDatabase& database, irr::collada::SController* controller)
{
    irr::video::IVideoDriver* driver = Application::GetInstance()->GetDevice()->getVideoDriver();
#if defined(__APPLE__)
    return new (irr::DefaultMemHint) CCarMorphingMesh(database, *controller, false, driver);
#else
    return new (irr::DefaultMemHint) CCarMorphingMesh(database, *controller, driver);
#endif
}

irr::collada::CSceneNode* CCarFactory::createNode(
    const irr::collada::CColladaDatabase& database, irr::collada::SNode* node)
{
    char value[256];
#if defined(__APPLE__)
    // iPad: the property name is this unit's own literal.
    if (node && GS3DStuff::getProperty(node->properties, "billboard", value) && atoi(value) == 1)
#else
    if (node && GS3DStuff::getProperty(node->properties, GameFactoryProperties::billboard, value) && atoi(value) == 1)
#endif
        return new CustomBillboardSceneNode(database, node);
    return new (irr::DefaultMemHint) irr::collada::CSceneNode(database, node);
}

extern "C" void _ZN26CustomSkinnedMeshSceneNodeC1EPN3irr5scene12IColladaMeshEPNS0_7collada14IRootSceneNodeEPNS4_5SNodeEiRKNS0_4core8vector3dIfEERKNS9_10quaternionESD_(
    CustomSkinnedMeshSceneNode*, irr::scene::IColladaMesh*, irr::collada::IRootSceneNode*,
    irr::collada::SNode*, int, const irr::core::vector3d<float>&,
    const irr::core::quaternion&, const irr::core::vector3d<float>&) __attribute__((weak));

void* __attribute__((weak)) CCarFactory::createSkinNode(
    const irr::collada::CColladaDatabase&, irr::scene::IColladaMesh* mesh,
    irr::collada::IRootSceneNode* root, void*)
{
    const irr::core::vector3d<float> position;
    const irr::core::quaternion rotation;
    const irr::core::vector3d<float> scale(1.0f, 1.0f, 1.0f);
    CustomSkinnedMeshSceneNode* node = static_cast<CustomSkinnedMeshSceneNode*>(
        ::operator new(sizeof(CustomSkinnedMeshSceneNode)));
    _ZN26CustomSkinnedMeshSceneNodeC1EPN3irr5scene12IColladaMeshEPNS0_7collada14IRootSceneNodeEPNS4_5SNodeEiRKNS0_4core8vector3dIfEERKNS9_10quaternionESD_(
        node, mesh, root, 0, -1, position, rotation, scale);
    return node;
}

inline CCarFactory::~CCarFactory()
{
}

void Vehicle::removeWheelCollisions()
{
    disableWheelCollisions(leftCollisionBody, collisionFilter);
    disableWheelCollisions(rightCollisionBody, collisionFilter);
}

void Vehicle::resetCollisions()
{
    if (isEnabled()) {
        for (b2Shape* shape = collisionBody->shapeList; shape; shape = shape->next)
            shape->filter = collisionFilter;
    }
}

void __attribute__((weak)) Vehicle::playSiren()
{
#if defined(__APPLE__)
    // The iPad plays the siren (sound 242) through the 0x316fc helper.
    const int channel = SoundManager::getInstance()->unknown316fc(242, true, 0, false);
    sirenChannel = channel;
    if (channel >= 0)
        flags344 |= 1u << 27;
#else
    SoundManager* sound = SoundManager::getInstance();
    sound->unknown140 = true;
    const int channel = sound->playEx(241, 0, true, 1.0f, 0, false, 1.0f, 0);
    sound->unknown140 = false;
    sirenChannel = channel;
    if (channel >= 0)
        flags344 |= 1u << 27;
#endif
}

#if defined(__APPLE__)
// The iPad's stopSiren is an ordinary definition (called directly), and its
// siren sound id is 242.
void Vehicle::stopSiren()
{
    const unsigned int sirenPlaying = 1u << 27;
    if (flags344 & sirenPlaying) {
        SoundManager::getInstance()->stop(242, sirenChannel, 1000);
        flags344 &= ~sirenPlaying;
    }
}
#else
void __attribute__((weak)) Vehicle::stopSiren()
{
    const unsigned int sirenPlaying = 1u << 27;
    if (flags344 & sirenPlaying) {
        SoundManager::getInstance()->stop(241, sirenChannel, 1000);
        flags344 &= ~sirenPlaying;
    }
}
#endif



#include "VehicleEvents.h"

#if !defined(__APPLE__)
inline EvVehicleDeactivated::~EvVehicleDeactivated()
{
}
#endif

extern "C" void _ZN20EvVehicleDeactivatedD1Ev(void*) __attribute__((weak));

void Vehicle::clean()
{
    AIManager::getInstance()->removeAI(this);
    if (collisionBody) {
        DestroyWheels();
        if (collisionBody->data) {
            ::operator delete(collisionBody->data);
            collisionBody->data = 0;
        }
        PhysicAttributes::s_world->DestroyBody(collisionBody);
        collisionBody = 0;
#if defined(__APPLE__)
        if (enabledSceneNode)
            enabledSceneNode->setVisible(false);
#else
        enabledSceneNode->setVisible(false);
#endif
        if (unknown24) {
            delete unknown24;
            unknown24 = 0;
        }
        EventManager* events = Application::GetInstance()->GetEventManager();
#if defined(__APPLE__)
        EvVehicleDeactivated event(this);
        events->raise(event);
#else
        unsigned int storage[sizeof(EvVehicleDeactivated) / sizeof(unsigned int)];
        EvVehicleDeactivated* event = new (storage) EvVehicleDeactivated(this);
        events->raise(*event);
        _ZN20EvVehicleDeactivatedD1Ev(event);
#endif
    }
}



#if !defined(__APPLE__)
inline EvVehicleDestroyed::~EvVehicleDestroyed()
{
}
#endif

void Vehicle::cleanupTargetDetection()
{
    const unsigned int detectingTarget = 1u << 14;
    if (flags344 & detectingTarget) {
        flags344 &= ~detectingTarget;
        EventManager* events = Application::GetInstance()->GetEventManager();
        EvNPCVehicle event(19, this);
        events->raise(event);
    }
}

void Vehicle::notifyHitNPCofDespawn()
{
    for (LevelObject* object = GameObjectManager::s_gom->GetFirst(0); object; object = object->next) {
        if (LevelObject::s_type[object->getObjectType()] == 5) {
            Character* character = static_cast<Character*>(object);
            if (character->lastHitVehicle == this)
                character->lastHitVehicle = 0;
        }
    }

    PlayerTest* player = PlayerTest::GetPlayer();
    if (__builtin_expect(reinterpret_cast<unsigned int>(this) - reinterpret_cast<unsigned int>(player->lastHitVehicle), 1) == 0u)
        player->lastHitVehicle = 0;
}

void Vehicle::clearOnAlert()
{
    stopSiren();
    cleanupTargetDetection();
    aiTarget = 0;
    flags344 &= ~0x47000u;
}

#include "../characters/PlayerEvent.h"
#include "../combat/Weapon.h"
#include "../combat/WeaponManager.h"

extern "C" long lrand48();
#if defined(__APPLE__)
// The iPad calls the C library's rand(); Android's rand() is lrand48().
extern "C" int rand();
#define lrand48 rand
#endif
extern "C" void _ZN8EvPlayerD1Ev(void*) __attribute__((weak));

void Vehicle::shoot()
{
    Application* application = Application::GetInstance();
    application->GetDevice()->getTimer()->getRealTime();
    Character* shooter = driver;
    if (!shooter)
        return;
    Weapon* weapon = shooter->getWeapon();
    if (!weapon || !weapon->getWeaponType())
        return;
    weapon->getWeaponType();
    if (!weapon->isReady(false))
        return;
    LevelObject* target = Lock::getInstance()->target;
    if (weapon->isGun()) {
        irr::core::vector3d<float> hitPoint;
        irr::core::vector3d<float> shotDirection;
        irr::core::vector3d<float> normal;
        irr::core::vector3d<float> source = GetPosition();
        source.Z += 100.0f;
        if (!(target && LevelObject::s_type[target->getObjectType()] == 5
            && static_cast<NPC*>(target)->isHostileTo(this))) {
            if (shooter->isPlayer()) {
                target = PlayerTest::getAttackableTarget(this, weapon, target);
            } else {
                for (LevelObject* object = GameObjectManager::s_gom->GetFirst(0); object; object = object->next) {
                    if (LevelObject::s_type[object->getObjectType()] == 5 && static_cast<NPC*>(object)->isHostileTo(this)) {
                        target = object;
                        break;
                    }
                }
            }
        }
        if (target) {
#if defined(__APPLE__)
            // iPad: all three draws first, then one offset vector scaled and aimed.
            const int rx = lrand48();
            const int ry = lrand48();
            const int rz = lrand48();
            irr::core::vector3d<float> offset((float(rx % 100) - 50.0f) / 50.0f, (float(ry % 100) - 50.0f) / 50.0f, (float(rz % 100) - 50.0f) / 50.0f);
            const irr::core::vector3d<float>& targetPosition = target->GetPosition();
            const float deviation = 200.0f - float(shooter->unknown252 * 2);
            shotDirection = offset * deviation + targetPosition - source;
#else
            float x = (float(lrand48() % 100) - 50.0f) / 50.0f;
            float y = (float(lrand48() % 100) - 50.0f) / 50.0f;
            float z = float(lrand48() % 100) - 50.0f;
            const irr::core::vector3d<float>& targetPosition = target->GetPosition();
            const float deviation = 200.0f - float(shooter->unknown252 * 2);
            x *= deviation;
            y *= deviation;
            x += targetPosition.X;
            y += targetPosition.Y;
            float sourceY = source.Y;
            // No-op write-back of the just-loaded value: an extra use of sourceY that
            // lifts its local-alloc priority above the aim sums; postreload deletes it.
            source.Y = sourceY;
            float targetZ = targetPosition.Z;
            const float sourceX = source.X;
            source.X = sourceX; // no-op write-back (see sourceY)
            z /= 50.0f;
            targetZ = z * deviation + targetZ;
            sourceY = y - sourceY;
            shotDirection = irr::core::vector3d<float>(x, sourceY, targetZ) - irr::core::vector3d<float>(sourceX, 0.0f, source.Z);
#endif
            if (LevelObject::s_type[target->getObjectType()] == 3)
                shotDirection.Z += 100.0f;
            shotDirection.normalize();
        } else {
            shotDirection = GetFront();
        }
        Lock::getInstance()->setTarget(target);
        const float range = float(weapon->getRange());
        const bool hit = CastRay(source, shotDirection * range, hitPoint, normal, target, false);
        if (target)
            target->shooted(weapon->getDamage(), this);
        weapon->shootFromCar(hit, source, hit ? shotDirection * 7500.0f + source : hitPoint, normal);
    } else if (weapon->isProjectile()) {
        irr::core::vector3d<float> direction;
        if (target) {
            direction = target->GetPosition() - GetPosition();
            direction.normalize();
        } else {
            direction = GetFront();
        }
        weapon->shootProjectile(direction);
    }

    Character* const currentDriver = driver;
    if (static_cast<Character*>(PlayerTest::GetPlayer()) != currentDriver)
        return;
    if (target && target->getHealth() <= 0)
        PlayerTest::GetPlayer()->onObjectKilled(target);
    EventManager* events = application->GetEventManager();
    unsigned int storage[sizeof(EvPlayer) / sizeof(unsigned int)];
    EvPlayer* event = new (storage) EvPlayer(2);
    events->raise(*event);
#if !defined(__APPLE__)
    _ZN8EvPlayerD1Ev(event); // iPad: the event's trivial destructor emits nothing
#endif
    if (weapon->getClip() <= 0 && application->GetWeaponManager()->getAmmo(weapon->getAmmoType(), PlayerTest::AnyContext) > 0)
        weapon->reload(false);
}


void Vehicle::onCameraEnter()
{
    const unsigned int radioEnabled = 1u << 23;
    const unsigned int radioStarted = 1u << 24;
    if (!(flags344 & radioEnabled))
        return;

    if (!(flags344 & radioStarted)) {
        SoundManager::getInstance()->playRadio(defaultRadioStation);
        flags344 |= radioStarted;
    } else {
        SoundManager::getInstance()->playRadio(savedRadioStation);
    }
    Application::GetInstance()->GetHudManager()->hide();
    if (!ScriptManager::getInstance()->isInCinematic())
        Application::GetInstance()->GetHudManager()->show();
}

void Vehicle::UnRegisterCarSoundsCallbacks()
{
    CarSounds::UnregisterCallbacks();
}

void Vehicle::RegisterCarSoundsCallbacks()
{
    CarSoundCallbacks callbacks;
    SoundManager::getInstance();
    callbacks.isSoundPlaying = SoundManager::isSoundPlayingCallback;
    SoundManager::getInstance();
    // Retail stores the callback directly. The default play stub returns -1.
    callbacks.play = reinterpret_cast<int (*)(int, bool, float, float)>(
        SoundManager::playSoundCallback);
    SoundManager::getInstance();
    callbacks.stop = SoundManager::stopSoundCallback;
    SoundManager::getInstance();
    callbacks.setPitch = SoundManager::setPitchCallback;
    SoundManager::getInstance();
    callbacks.setVolume = SoundManager::setVolumeCallback;
    CarSounds::RegisterCallbacks(callbacks);
}

void Vehicle::startDriving()
{
    unknown4 &= ~4u;
    if (flags344 & 0x10000u) {
        showHighlight(-1);
        ScriptManager::displayOnMinimap(this, false, true);
    }
    if (flags344 & 0x800u) {
        EventManager* events = Application::GetInstance()->GetEventManager();
#if defined(__APPLE__)
        EvVehicleDeactivated event(this);
        events->raise(event);
#else
        unsigned int storage[sizeof(EvVehicleDeactivated) / sizeof(unsigned int)];
        EvVehicleDeactivated* event = new (storage) EvVehicleDeactivated(this);
        events->raise(*event);
        _ZN20EvVehicleDeactivatedD1Ev(event);
#endif
        flags344 &= ~0x800u;
    }
    flags344 |= 0x10u;
    unknown511 = false;
    skidAmount = 0.0f;
    GS3DStuff::GetTrailMgr()->SetSegmentWidth(static_cast<float>(tireTrailWidth));
    carSoundMode = 1;
    carSoundTrigger = true;
}

#if !defined(__APPLE__)
extern "C" long lrand48();
#endif

#if defined(__APPLE__)
// The iPad horn ids differ (retail 0x3f238).
void Vehicle::playHorn()
{
    const int choice = lrand48() % 7;
    if (driverBehavior == -1)
        driverBehavior = lrand48() % 2;

    int horn = 226;
    if (driverBehavior == 0) {
        switch (choice) {
        case 2: horn = 230; break;
        case 1: horn = 240; break;
        case 3: horn = 232; break;
        case 4: horn = 229; break;
        case 5: horn = 237; break;
        case 6: horn = 244; break;
        default: break;
        }
    } else {
        switch (choice) {
        case 2: horn = 230; break;
        case 1: horn = 240; break;
        case 3: horn = 232; break;
        case 4: horn = 236; break;
        case 5: horn = 227; break;
        case 6: horn = 234; break;
        default: break;
        }
    }
    SoundManager::getInstance()->unknown316fc(horn, false, 0, true);
    turnSoundPlaying = true;
}
#else
void Vehicle::playHorn()
{
    const int choice = lrand48() % 7;
    if (driverBehavior == -1)
        driverBehavior = lrand48() % 2;

    int horn = 226;
    if (driverBehavior == 0) {
        switch (choice) {
        case 2: horn = 230; break;
        case 3: horn = 232; break;
        case 1: horn = 239; break;
        case 6: horn = 243; break;
        case 5: horn = 244; break;
        case 4: horn = 229; break;
        default: break;
        }
    } else {
        switch (choice) {
        case 2: horn = 230; break;
        case 3: horn = 232; break;
        case 1: horn = 239; break;
        case 6: horn = 234; break;
        case 5: horn = 227; break;
        case 4: horn = 236; break;
        default: break;
        }
    }
    SoundManager* sound = SoundManager::getInstance();
    sound->unknown140 = true;
    sound->playEx(horn, 0, false, 1.0f, 0, true, 1.0f, 0);
    sound->unknown140 = false;
    turnSoundPlaying = true;
}
#endif

#if defined(__APPLE__)
// iPad Vehicle fields sit further than Android's: 20 bytes (LevelObject)
// below 0x148, 24 bytes (also the 0x148 flag) from leftDoor on. The views'
// fields keep their relative layout.
#define WCH_VEHICLE_VIEW_SHIFT_LOW 20
#define WCH_VEHICLE_VIEW_SHIFT 24
#else
#define WCH_VEHICLE_VIEW_SHIFT_LOW 0
#define WCH_VEHICLE_VIEW_SHIFT 0
#endif
struct VehicleDriveSfxView {
    unsigned char pad0[132 + WCH_VEHICLE_VIEW_SHIFT_LOW];
    int unknown132;
    unsigned char pad136[344 - 136 + WCH_VEHICLE_VIEW_SHIFT - WCH_VEHICLE_VIEW_SHIFT_LOW];
    unsigned int flags344;
    unsigned char pad348[364 - 348];
    int init364;
    unsigned char pad368[506 - 368];
    bool unknown506;
    bool unknown507;
    bool unknown508;
    bool unknown509;
    unsigned char unknown510;
    unsigned char pad511[648 - 511];
    float skidAmount;
};

extern "C" float _ZN7Vehicle18_adjustEnginePitchEj(Vehicle* self, unsigned int speed);

#if defined(__APPLE__)
// The iPad loops the skid sounds and orders the tests differently (retail 0x40ea8).
extern "C" void _ZN7Vehicle12playDriveSfxEj(Vehicle* self, unsigned int speed)
{
    VehicleDriveSfxView* view = reinterpret_cast<VehicleDriveSfxView*>(self);
    if (!(view->flags344 & 0x10))
        return;

    if (view->skidAmount > 0.0f && view->unknown509 && view->unknown508 && view->unknown507 && view->unknown506
        && !SoundManager::getInstance()->isSoundPlaying(123)) {
        SoundManager::getInstance()->unknown316fc(123, true, 0, true);
    } else if (!(view->skidAmount > 0.0f && view->unknown509 && view->unknown508 && view->unknown507
                 && view->unknown506 && !view->unknown510)
               && SoundManager::getInstance()->isSoundPlaying(123)) {
        SoundManager::getInstance()->stop(123, -1, 0);
    } else if ((view->flags344 & 2) && (view->unknown509 || view->unknown508) && view->unknown132 == 1
               && !SoundManager::getInstance()->isSoundPlaying(106)) {
        SoundManager::getInstance()->unknown316fc(106, true, 0, true);
    } else if (!((view->flags344 & 2) && view->unknown132 == 1 && !view->unknown510)
               && SoundManager::getInstance()->isSoundPlaying(106)) {
        SoundManager::getInstance()->stop(106, -1, 0);
    }

    if (!view->unknown506 && !view->unknown507 && !view->unknown508 && !view->unknown509)
        view->unknown510 = true;
    if (view->unknown510 && (view->unknown506 || view->unknown507 || view->unknown508 || view->unknown509)) {
        view->unknown510 = false;
        SoundManager* sound = SoundManager::getInstance();
        int id = Vehicle::s_smallImpactSounds[lrand48() % 3];
        sound->unknown316fc(id, false, 0, true);
    }

    int state;
    if (speed > 1) {
        _ZN7Vehicle18_adjustEnginePitchEj(self, speed);
        state = 1;
    } else {
        state = 0;
    }
    if (view->init364 != state)
        view->init364 = state;
}
#else
extern "C" void _ZN7Vehicle12playDriveSfxEj(Vehicle* self, unsigned int speed)
{
    VehicleDriveSfxView* view = reinterpret_cast<VehicleDriveSfxView*>(self);
    if (!(view->flags344 & 0x10))
        return;

    if (view->skidAmount > 0.0f && view->unknown509 && view->unknown508 && view->unknown507 && view->unknown506
        && !SoundManager::getInstance()->isSoundPlaying(123)) {
#if defined(__APPLE__)
        SoundManager::getInstance()->unknown316fc(123, false, 0, true);
#else
        SoundManager* sound = SoundManager::getInstance();
        sound->unknown140 = true;
        sound->playEx(123, 0, false, 1.0f, 0, true, 1.0f, 0);
        sound->unknown140 = false;
#endif
    } else if (view->skidAmount > 0.0f && view->unknown509 && view->unknown508 && view->unknown507 && view->unknown506
               && !view->unknown510 && !(view->skidAmount <= 0.0f)) {
        if ((view->flags344 & 2) && view->unknown132 == 1 && !view->unknown510
            && !SoundManager::getInstance()->isSoundPlaying(106)) {
#if defined(__APPLE__)
            SoundManager::getInstance()->unknown316fc(106, false, 0, true);
#else
            SoundManager* sound = SoundManager::getInstance();
            sound->unknown140 = true;
            sound->playEx(106, 0, false, 1.0f, 0, true, 1.0f, 0);
            sound->unknown140 = false;
#endif
        } else if (!((view->flags344 & 2) && view->unknown132 == 1 && !view->unknown510)
                   && SoundManager::getInstance()->isSoundPlaying(106)) {
            SoundManager::getInstance()->stop(106, -1, 0);
        }
    } else {
        SoundManager::getInstance()->stop(123, -1, 0);
    }

    if (!view->unknown506 && !view->unknown507 && !view->unknown508 && !view->unknown509)
        view->unknown510 = true;
    if (view->unknown510 && (view->unknown506 || view->unknown507 || view->unknown508 || view->unknown509)) {
        view->unknown510 = false;
        SoundManager* sound = SoundManager::getInstance();
        int id = Vehicle::s_smallImpactSounds[lrand48() % 3];
#if defined(__APPLE__)
        sound->unknown316fc(id, false, 0, true);
#else
        sound->unknown140 = true;
        sound->playEx(id, 0, false, 1.0f, 0, true, 1.0f, 0);
        sound->unknown140 = false;
#endif
    }

    int newState;
    int state;
    if (speed > 1) {
        _ZN7Vehicle18_adjustEnginePitchEj(self, speed);
        newState = 1;
        state = 1;
    } else {
        newState = 0;
        state = 0;
    }
    if (view->init364 != state)
        view->init364 = newState;
}
#endif

namespace {
inline void subtractVector(irr::core::vector3d<float>& target, const irr::core::vector3d<float>& value)
{
    target.X -= value.X;
    target.Y -= value.Y;
    target.Z -= value.Z;
}

inline void setVector(b2Vec2& u, float x, float y)
{
    u.x = x;
    u.y = y;
}

inline irr::core::vector3d<float> scaledVector(const irr::core::vector3d<float>& v, const float& s)
{
    return irr::core::vector3d<float>(v.X * s, v.Y * s, v.Z * s);
}

inline void multiplyVector(b2Vec2& v, float a)
{
    v.x *= a;
    v.y *= a;
}

}

#if defined(__APPLE__)
static inline void scaleVector(b2Vec2& v, const float& a) { v.x *= a; v.y *= a; }
static inline irr::core::vector3d<float> scaleBy(float s, const irr::core::vector3d<float>& v) { return irr::core::vector3d<float>(s * v.X, s * v.Y, s * v.Z); }
static inline irr::core::vector3d<float> scaleByValue(irr::core::vector3d<float> v, float s) { return irr::core::vector3d<float>(v.X * s, v.Y * s, v.Z * s); }
static inline irr::core::vector3d<float> scaleByMember(float s, const irr::core::vector3d<float>& v) { irr::core::vector3d<float> r; r.Z = v.Z * s; r.Y = v.Y * s; r.X = v.X * s; return r; }
static inline void assignReversed(irr::core::vector3d<float>& v, const irr::core::vector3d<float>& a) { v.Z = a.Z; v.Y = a.Y; v.X = a.X; }
static inline void assignVector(b2Vec2& v, const b2Vec2& a) { v = a; }
void Vehicle::getCollisionRect(irr::core::vector3d<float>* corners, float margin)
{
    const float scale = margin; // read early: fixes the operand order of the products below
    (void)scale;
    if (!isEnabled())
        return;
    b2Vec2 points[4];
    const b2Body* body = collisionBody;
    for (b2Shape* shape = body->shapeList; shape; shape = shape->next) {
        const b2PolygonShape* polygon = static_cast<const b2PolygonShape*>(shape);
        for (int i = 0; i < 4; ++i) {
            points[i] = b2Mul(body->GetXForm(), polygon->vertices[i]);
            // Self-assignments emit no code; the statement count keeps GCC from peeling the loop.
            points[i].x = points[i].x;
            points[i].y = points[i].y;
            multiplyVector(points[i], 100.0f);
        }
    }
    corners[0] = irr::core::vector3d<float>(points[0].x, points[0].y, 0.0f);
    corners[1] = irr::core::vector3d<float>(points[1].x, points[1].y, 0.0f);
    corners[2] = irr::core::vector3d<float>(points[2].x, points[2].y, 0.0f);
    corners[3] = irr::core::vector3d<float>(points[3].x, points[3].y, 0.0f);
    irr::core::vector3d<float> right, front;
    assignReversed(right, LevelObject::GetRight());
    front = LevelObject::GetFront();
    corners[0] += front * margin * 3.0f;
    corners[0] += right * margin;
    corners[1] += front * margin * 3.0f;
    subtractVector(corners[1], right * margin);
    subtractVector(corners[2], front * margin * 3.0f);
    subtractVector(corners[2], right * margin);
    subtractVector(corners[3], front * margin * 3.0f);
    corners[3] += right * margin;
}
#else
void Vehicle::getCollisionRect(irr::core::vector3d<float>* corners, float margin)
{
    if (!isEnabled())
        return;
    b2Vec2 points[4];
    // Unused member reads (removed as dead code) release SSA names that the
    // later scalarised right/front components reuse, which gives retail's
    // operand order in the post-loop multiplies.
    const float unusedA = unknown56;
    const float unusedB = unknown60;
    const float unusedC = unknown64;
    const float unusedD = init104;
    const float unusedE = init108;
    const float unusedF = init112;
    const float unusedG = unknown116;
    (void)unusedA; (void)unusedB; (void)unusedC; (void)unusedD; (void)unusedE; (void)unusedF; (void)unusedG;
    for (b2Shape* shape = collisionBody->shapeList; shape; shape = shape->next) {
        const b2PolygonShape* polygon = static_cast<const b2PolygonShape*>(shape);
        for (int i = 0; i < 4; ++i) {
            const b2XForm& xf = collisionBody->GetXForm();
            b2Vec2 r;
            setVector(r, xf.rotation[0] * polygon->vertices[i].x + xf.rotation[2] * polygon->vertices[i].y, xf.rotation[1] * polygon->vertices[i].x + xf.rotation[3] * polygon->vertices[i].y);
            float x = r.x;
            float y = r.y;
            const float px = xf.position.x;
            y += xf.position.y;
            // Overwritten below in the same iteration; keeps the angle load as a
            // third float PRE value, which gives retail's spill-slot order.
            points[static_cast<unsigned int>(i)].y = collisionBody->angle;
            x += px;
            points[i] = b2Vec2(x, y);
            multiplyVector(points[i], 100.0f);
        }
    }
    corners[0] = irr::core::vector3d<float>(points[0].x, points[0].y, 0.0f);
    corners[1] = irr::core::vector3d<float>(points[1].x, points[1].y, 0.0f);
    corners[2] = irr::core::vector3d<float>(points[2].x, points[2].y, 0.0f);
    corners[3] = irr::core::vector3d<float>(points[3].x, points[3].y, 0.0f);
    irr::core::vector3d<float> right = LevelObject::GetRight();
    irr::core::vector3d<float> front = LevelObject::GetFront();
    corners[0] += scaledVector(front, margin) * 3.0f;
    corners[0] += scaledVector(right, margin);
    corners[1] += scaledVector(front, margin) * 3.0f;
    subtractVector(corners[1], scaledVector(right, margin));
    subtractVector(corners[2], scaledVector(front, margin) * 3.0f);
    subtractVector(corners[2], scaledVector(right, margin));
    subtractVector(corners[3], scaledVector(front, margin) * 3.0f);
    corners[3] += scaledVector(right, margin);
}
#endif

void Vehicle::debug(irr::video::IVideoDriver* videoDriver)
{
    irr::core::vector3d<float> corners[4];
    getCollisionRect(corners, 50.0f);
    corners[0].Z = GetPosition().Z + 50.0f;
    corners[1].Z = GetPosition().Z + 50.0f;
    corners[2].Z = GetPosition().Z + 50.0f;
    corners[3].Z = GetPosition().Z + 50.0f;
    videoDriver->draw3DLine(corners[0], corners[1], irr::video::SColor(255, 255, 255, 255));
    videoDriver->draw3DLine(corners[1], corners[2], irr::video::SColor(255, 255, 255, 255));
    videoDriver->draw3DLine(corners[2], corners[3], irr::video::SColor(255, 255, 255, 255));
    videoDriver->draw3DLine(corners[3], corners[0], irr::video::SColor(255, 255, 255, 255));
}

void Vehicle::UpdateCarTireTrails(int, int alpha)
{
    bool active[4] = {false, false, false, false};
    for (int wheel = 0; wheel < 4; ++wheel) {
        switch (wheel) {
        case 0:
            active[0] = false;
            break;
        case 1:
            active[1] = false;
            break;
        case 2:
            active[2] = unknown509 && (skidAmount > 0.0f || ((flags344 & 2u) && unknown132 == 1));
            break;
        case 3:
            active[3] = unknown508 && (skidAmount > 0.0f || ((flags344 & 2u) && unknown132 == 1));
            break;
        }
    }

    using irr::core::vector3d;
    for (int wheel = 0; wheel < 4; ++wheel) {
        if (!active[wheel])
            continue;
        if (!wheelTrails[wheel])
            wheelTrails[wheel] = GS3DStuff::GetTrailMgr()->AllocTrail();
        if (!wheelTrails[wheel])
            continue;

        vector3d<float> position;
        switch (wheel) {
        case 0:
            position = wheelPosition0;
            break;
        case 1:
            position = wheelPosition1;
            break;
        case 2:
            position = wheelPosition3;
            break;
        case 3:
            position = wheelPosition2;
            break;
        }

        vector3d<float> up(0.0f, 0.0f, 1.0f);
        wheelTrails[wheel]->SetColor(static_cast<unsigned char>(alpha));
        wheelTrails[wheel]->Update(position, up, false);
    }
}

struct VehicleRepairVisualBlock {
    unsigned char unknown0[12];
    float value12;
    unsigned char unknown16[4];
    float value20;
};

struct VehicleRepairVisualState {
    unsigned char unknown0[60];
    VehicleRepairVisualBlock* block;
    unsigned char unknown64[24];
    bool dirty;
#if defined(__APPLE__)
    // iPad 0x4b368 and 0x4b39c: clamped weight setters the retail keeps out of
    // line (noinline reproduces that).
    __attribute__((noinline)) void setValue12(float value)
    {
        if (value > 1.0f)
            value = 1.0f;
        // The block and its weight in locals give retail's vcmp operand order.
        VehicleRepairVisualBlock* visual = block;
        const float current = visual->value12;
        if (value != current) {
            visual->value12 = value;
            dirty = true;
        }
    }
    __attribute__((noinline)) void setValue20(float value)
    {
        if (value > 1.0f)
            value = 1.0f;
        // The block and its weight in locals give retail's vcmp operand order.
        VehicleRepairVisualBlock* visual = block;
        const float current = visual->value20;
        if (value != current) {
            visual->value20 = value;
            dirty = true;
        }
    }
#endif
};

#if defined(__APPLE__)
// The iPad clamps the visual weights through setters, shows the burn spot
// state again and sets its 0x148 flag (retail 0x4933c).
void Vehicle::repair()
{
    unknown960Word = -5000;
    if (enabledSceneNode)
        GS3DStuff::SetAlpha(enabledSceneNode, 255, GS3DStuff::Color0);
    if (sceneNode)
        GS3DStuff::SetAlpha(sceneNode, 255, GS3DStuff::Color0);
    if (explosionTimeline) {
        enableSkinning(false);
        toggleInterior(false);
        enableBackfaceCulling(true);
        sceneNode->removeAnimator(explosionAnimator);
    }

    exploding = false;
    explosionFinished = false;
    explosionFlag = 0;
    repairVisualState->setValue12(0.0f);
    repairVisualState->setValue20(0.0f);
    health = getMaxHealth();
    repairMaterialNode->getMaterial(0).setTexture(0, repairTexture);
    GS3DStuff::SetMaterialFiltering(repairMaterialNode, false, true);
    repairFlag420 = false;
    const irr::video::SColor white(255, 255, 255, 255);
    GS3DStuff::SetMaterialFlag(sceneNode, irr::video::MaterialFlag2, true);
    GS3DStuff::SetColor(sceneNode, white, GS3DStuff::Color0);
    GS3DStuff::SetColor(interior, white, GS3DStuff::Color0);
    GS3DStuff::SetMaterialFlag(repairGlassNode, irr::video::MaterialFlag2, false);
    GS3DStuff::SetMaterialType(repairGlassNode, static_cast<irr::video::E_MATERIAL_TYPE>(25));
    GS3DStuff::SetMaterialType(repairLightNode, irr::video::MaterialType13);
    _resetLights();
    showWheels();
    if (irr::scene::ISceneNode* burnSpot = sceneNode->getSceneNodeFromUID("burn_spot-node")) {
        burnSpot->setVisible(false);
        if (enabledSceneNode)
            enabledSceneNode->setVisible(true);
    }
    doorSoundSuppression = 2;
    closeDoor(true);
    closeDoor(false);
    sceneNode->resetTransform(true);
    reinterpret_cast<irr::scene::ISceneNode*>(skinnedMesh)->resetTransform(true);
    ResetBodyPosition();
    ipadUnknown148 = true;
}
#else
void Vehicle::repair()
{
    unknown960Word = -5000;
    if (enabledSceneNode)
        GS3DStuff::SetAlpha(enabledSceneNode, 255, GS3DStuff::Color0);
    if (sceneNode) {
        GS3DStuff::SetAlpha(sceneNode, 255, GS3DStuff::Color0);
        GS3DStuff::SetMaterialType(sceneNode, static_cast<irr::video::E_MATERIAL_TYPE>(0));
    }
    if (explosionTimeline) {
        enableSkinning(false);
        toggleInterior(false);
        enableBackfaceCulling(true);
        sceneNode->removeAnimator(explosionAnimator);
    }

    exploding = false;
    explosionFinished = false;
    explosionFlag = 0;
    VehicleRepairVisualState* visual = repairVisualState;
    VehicleRepairVisualBlock* block = visual->block;
    if (block->value12 != 0.0f) {
        block->value12 = 0.0f;
        visual->dirty = true;
        visual = repairVisualState;
        block = visual->block;
    }
    if (block->value20 != 0.0f) {
        block->value20 = 0.0f;
        visual->dirty = true;
    }
    health = getMaxHealth();
    repairMaterialNode->getMaterial(0).setTexture(0, repairTexture);
    GS3DStuff::SetMaterialFiltering(repairMaterialNode, false, true);
    repairFlag420 = false;
    const irr::video::SColor white(255, 255, 255, 255);
    GS3DStuff::SetMaterialFlag(sceneNode, irr::video::MaterialFlag2, true);
    GS3DStuff::SetColor(sceneNode, white, GS3DStuff::Color0);
    GS3DStuff::SetColor(interior, white, GS3DStuff::Color0);
    GS3DStuff::SetMaterialFlag(repairGlassNode, irr::video::MaterialFlag2, false);
    GS3DStuff::SetMaterialType(repairGlassNode, static_cast<irr::video::E_MATERIAL_TYPE>(25));
    GS3DStuff::SetMaterialType(repairLightNode, irr::video::MaterialType13);
    _resetLights();
    showWheels();
    doorSoundSuppression = 2;
    closeDoor(true);
    closeDoor(false);
    sceneNode->resetTransform(true);
    reinterpret_cast<irr::scene::ISceneNode*>(skinnedMesh)->resetTransform(true);
    ResetBodyPosition();
}
#endif

namespace {
const char vehicleLight00Asset[] = "car_light_00.bdae";
const char vehicleLight01Asset[] = "car_light_01.bdae";
const char vehicleCopLightsAsset[] = "cop_lights.bdae";
const char vehicleLight01Node[] = "dummy_light_01-node";
const char vehicleLight02Node[] = "dummy_light_02-node";
const char vehicleCopLightsNode[] = "cop_lights-node";
}

extern "C" irr::collada::CColladaFactory* _ZN12CGameFactory11getInstanceEv() __attribute__((weak));

irr::scene::ISceneNode* Vehicle::grabSceneNode(int, void***)
{
    using namespace irr;
    void** params = 0;
    scene::ISceneNode* result = LevelObject::grabSceneNode(19, &params);
    Application::GetInstance();
    repairVisualState = static_cast<VehicleRepairVisualState*>(params[0]);
    leftDoorAnimator = static_cast<scene::ISceneNodeAnimator*>(params[1]);
    rightDoorAnimator = static_cast<scene::ISceneNodeAnimator*>(params[2]);
    leftDoor = static_cast<scene::ISceneNode*>(params[3]);
    rightDoor = static_cast<scene::ISceneNode*>(params[4]);
    skinnedMesh = static_cast<collada::CSkinnedMeshSceneNode*>(params[5]);
    interior = static_cast<scene::ISceneNode*>(params[6]);
    repairTexture = static_cast<video::ITexture*>(params[7]);
    damageTexture = static_cast<video::ITexture*>(params[8]);
    repairMaterialNode = static_cast<scene::ISceneNode*>(params[9]);
    enabledSceneNode = static_cast<scene::ISceneNode*>(params[10]);
    wheelNodes[0] = static_cast<scene::ISceneNode*>(params[11]);
    wheelNodes[1] = static_cast<scene::ISceneNode*>(params[12]);
    wheelNodes[2] = static_cast<scene::ISceneNode*>(params[13]);
    wheelNodes[3] = static_cast<scene::ISceneNode*>(params[14]);
    exterior = static_cast<scene::ISceneNode*>(params[15]);

    if (params[16]) {
        scenePool812 = reinterpret_cast<int>(params[17]);
        scenePool892 = reinterpret_cast<int>(params[18]);

        SceneNodeManager* manager = SceneNodeManager::getInstance();
        lightPool824 = manager->findOrCreatePool(vehicleLight00Asset, 8, _ZN12CGameFactory11getInstanceEv());
        manager = SceneNodeManager::getInstance();
        lightPool828 = manager->findOrCreatePool(vehicleLight01Asset, 8, _ZN12CGameFactory11getInstanceEv());
        manager = SceneNodeManager::getInstance();
        scenePool880 = manager->findOrCreatePool(vehicleCopLightsAsset, 8, _ZN12CGameFactory11getInstanceEv());
        repairGlassNode = SceneNodeManager::getInstance()->grab(scenePool812, 0, 0, 0);
        repairLightNode = SceneNodeManager::getInstance()->grab(scenePool892, 0, 0, 0);
        lightNodes[0] = SceneNodeManager::getInstance()->grab(lightPool824, 0, 0, 0);
        lightNodes[1] = SceneNodeManager::getInstance()->grab(lightPool824, 0, 0, 0);
        lightNodes[2] = SceneNodeManager::getInstance()->grab(lightPool828, 0, 0, 0);
        lightNodes[3] = SceneNodeManager::getInstance()->grab(lightPool828, 0, 0, 0);
        pooledNode884 = SceneNodeManager::getInstance()->grab(scenePool880, 0, 0, 0);

        GS3DStuff::SetMaterialFlag(repairGlassNode, video::MaterialFlag2, false);
        GS3DStuff::SetMaterialType(repairGlassNode, static_cast<video::E_MATERIAL_TYPE>(25));
        GS3DStuff::SetMaterialType(repairLightNode, video::MaterialType13);
        _resetLights();
        GS3DStuff::SetMaterialFlag(pooledNode884, video::MaterialFlag2, false);
        repairGlassNode->setVisible(false);
        repairLightNode->setVisible(false);
        pooledNode884->setVisible(false);

        scene::ITimelineController* controller = (*repairGlassNode->getAnimators().begin())->getTimelineCtrl();
        if (controller)
            controller->setLoop(false);
        controller = (*repairLightNode->getAnimators().begin())->getTimelineCtrl();
        if (controller)
            controller->setLoop(false);

        sceneData820 = static_cast<scene::ISceneNode*>(params[16]);
        sceneData848 = sceneNode->getSceneNodeFromUID(vehicleLight01Node);
        sceneData852 = sceneNode->getSceneNodeFromUID(vehicleLight02Node);
        sceneData888 = sceneNode->getSceneNodeFromUID(vehicleCopLightsNode);
        if (sceneData848) {
            const float x = sceneData848->getPosition().X;
            const float y = sceneData848->getPosition().Y;
            const float z = sceneData848->getPosition().Z;
            sceneOffset856.X = x;
            sceneOffset856.Y = y;
            sceneOffset856.Z = z;
        }
        if (sceneData852) {
            const float x = sceneData852->getPosition().X;
            const float y = sceneData852->getPosition().Y;
            const float z = sceneData852->getPosition().Z;
            sceneOffset868.X = x;
            sceneOffset868.Y = y;
            sceneOffset868.Z = z;
        }

        sceneData820->addChild(repairGlassNode);
        sceneData820->addChild(repairLightNode);
        if (sceneData848 && sceneData852) {
            sceneData848->addChild(lightNodes[0]);
            sceneData852->addChild(lightNodes[1]);
            sceneData848->addChild(lightNodes[2]);
            sceneData852->addChild(lightNodes[3]);
        }
        if (sceneData888)
            sceneData888->addChild(pooledNode884);
    }

    if (unknown4 & 1u)
        CreateBody();
    enableSkinning(false);
    enableBackfaceCulling(true);
    toggleInterior(false);
    return result;
}

#if defined(__APPLE__)
// The iPad's engine sound ids differ, and it sizes the id arrays from the
// stored counts (retail 0x3f728).
void Vehicle::InitV8Z06Sounds()
{
    CarSoundSettings* settings = new CarSoundSettings;
    settings->initialLoad = 0;
    previousSoundLoad = 0;
    soundMinimumRpm = 1000;
    soundMaximumRpm = 5000;
    soundRpmRange = soundMaximumRpm - soundMinimumRpm;
    settings->maximumRpm = soundMaximumRpm;
    previousSoundRpm = (settings->initialRpm = soundMinimumRpm);
    settings->unknownGear16 = static_cast<unsigned int>(-1);
    settings->unknownGear20 = 1;
    settings->initialGear = gear;
    previousSoundGear = static_cast<float>(gear);
    settings->filterRpm = true;
    settings->filterFrequency = 0.1f;

    settings->onEngineCount = 7;
    settings->onEngineGain = 140.0f;
    settings->onEngineIds = new int[settings->onEngineCount];
    settings->onEngineIds[0] = 194;
    settings->onEngineIds[1] = 206;
    settings->onEngineIds[2] = 199;
    settings->onEngineIds[3] = 204;
    settings->onEngineIds[4] = 195;
    settings->onEngineIds[5] = 205;
    settings->onEngineIds[6] = 196;
    settings->onEngineReferenceRpm = new int[settings->onEngineCount];
    settings->onEngineReferenceRpm[0] = 1500;
    settings->onEngineReferenceRpm[1] = 2314;
    settings->onEngineReferenceRpm[2] = 3360;
    settings->onEngineReferenceRpm[3] = 5168;
    settings->onEngineReferenceRpm[4] = 5868;
    settings->onEngineReferenceRpm[5] = 6208;
    settings->onEngineReferenceRpm[6] = 6210;
    settings->onEngineLowerRpm = new int[settings->onEngineCount];
    settings->onEngineLowerRpm[0] = 0;
    settings->onEngineLowerRpm[1] = 1686;
    settings->onEngineLowerRpm[2] = 2684;
    settings->onEngineLowerRpm[3] = 3701;
    settings->onEngineLowerRpm[4] = 4845;
    settings->onEngineLowerRpm[5] = 5770;
    settings->onEngineLowerRpm[6] = 7000;
    settings->onEngineUpperRpm = new int[settings->onEngineCount];
    settings->onEngineUpperRpm[0] = 2264;
    settings->onEngineUpperRpm[1] = 3263;
    settings->onEngineUpperRpm[2] = 4321;
    settings->onEngineUpperRpm[3] = 5248;
    settings->onEngineUpperRpm[4] = 6233;
    settings->onEngineUpperRpm[5] = 7200;
    settings->onEngineUpperRpm[6] = soundMaximumRpm;

    settings->offEngineCount = 7;
    settings->offEngineGain = 140.0f;
    settings->offEngineIds = new int[settings->offEngineCount];
    settings->offEngineIds[0] = 198;
    settings->offEngineIds[1] = 197;
    settings->offEngineIds[2] = 200;
    settings->offEngineIds[3] = 203;
    settings->offEngineIds[4] = 209;
    settings->offEngineIds[5] = 207;
    settings->offEngineIds[6] = 196;
    settings->offEngineReferenceRpm = new int[settings->offEngineCount];
    settings->offEngineReferenceRpm[0] = 780;
    settings->offEngineReferenceRpm[1] = 3000;
    settings->offEngineReferenceRpm[2] = 3876;
    settings->offEngineReferenceRpm[3] = 4644;
    settings->offEngineReferenceRpm[4] = 5376;
    settings->offEngineReferenceRpm[5] = 6024;
    settings->offEngineReferenceRpm[6] = 6210;
    settings->offEngineLowerRpm = new int[settings->offEngineCount];
    settings->offEngineLowerRpm[0] = 0;
    settings->offEngineLowerRpm[1] = 1266;
    settings->offEngineLowerRpm[2] = 2471;
    settings->offEngineLowerRpm[3] = 3627;
    settings->offEngineLowerRpm[4] = 4575;
    settings->offEngineLowerRpm[5] = 5541;
    settings->offEngineLowerRpm[6] = 6795;
    settings->offEngineUpperRpm = new int[settings->offEngineCount];
    settings->offEngineUpperRpm[0] = 1759;
    settings->offEngineUpperRpm[1] = 3119;
    settings->offEngineUpperRpm[2] = 4031;
    settings->offEngineUpperRpm[3] = 4991;
    settings->offEngineUpperRpm[4] = 6073;
    settings->offEngineUpperRpm[5] = 7095;
    settings->offEngineUpperRpm[6] = soundMaximumRpm;

    settings->rumbleEnabled = false;
    settings->startupEnabled = true;
    settings->startupSound = 202;
    settings->startupGain = 140.0f;
    settings->clutchEnabled = false;
    settings->turboEnabled = false;
    carSounds->Init(settings);
    delete settings;
}
#else
void Vehicle::InitV8Z06Sounds()
{
    CarSoundSettings* settings = new CarSoundSettings;
    settings->initialLoad = 0;
    previousSoundLoad = 0;
    soundMinimumRpm = 1000;
    soundMaximumRpm = 5000;
    soundRpmRange = soundMaximumRpm - soundMinimumRpm;
    settings->maximumRpm = soundMaximumRpm;
    previousSoundRpm = (settings->initialRpm = soundMinimumRpm);
    settings->unknownGear16 = static_cast<unsigned int>(-1);
    settings->unknownGear20 = 1;
    settings->initialGear = gear;
    previousSoundGear = static_cast<float>(gear);
    settings->filterRpm = true;
    settings->filterFrequency = 0.1f;

    settings->onEngineCount = 7;
    settings->onEngineGain = 100.0f;
    settings->onEngineIds = new int[7];
    settings->onEngineIds[0] = 194;
    settings->onEngineIds[1] = 206;
    settings->onEngineIds[2] = 198;
    settings->onEngineIds[3] = 204;
    settings->onEngineIds[4] = 195;
    settings->onEngineIds[5] = 205;
    settings->onEngineIds[6] = 200;
    settings->onEngineReferenceRpm = new int[settings->onEngineCount];
    settings->onEngineReferenceRpm[0] = 1500;
    settings->onEngineReferenceRpm[1] = 2314;
    settings->onEngineReferenceRpm[2] = 3360;
    settings->onEngineReferenceRpm[3] = 5168;
    settings->onEngineReferenceRpm[4] = 5868;
    settings->onEngineReferenceRpm[5] = 6208;
    settings->onEngineReferenceRpm[6] = 6210;
    settings->onEngineLowerRpm = new int[settings->onEngineCount];
    settings->onEngineLowerRpm[0] = 0;
    settings->onEngineLowerRpm[1] = 1686;
    settings->onEngineLowerRpm[2] = 2684;
    settings->onEngineLowerRpm[3] = 3701;
    settings->onEngineLowerRpm[4] = 4845;
    settings->onEngineLowerRpm[5] = 5770;
    settings->onEngineLowerRpm[6] = 7000;
    settings->onEngineUpperRpm = new int[settings->onEngineCount];
    settings->onEngineUpperRpm[0] = 2264;
    settings->onEngineUpperRpm[1] = 3263;
    settings->onEngineUpperRpm[2] = 4321;
    settings->onEngineUpperRpm[3] = 5248;
    settings->onEngineUpperRpm[4] = 6233;
    settings->onEngineUpperRpm[5] = 7200;
    settings->onEngineUpperRpm[6] = soundMaximumRpm;

    settings->offEngineCount = 7;
    settings->offEngineGain = 100.0f;
    settings->offEngineIds = new int[7];
    settings->offEngineIds[0] = 197;
    settings->offEngineIds[1] = 196;
    settings->offEngineIds[2] = 199;
    settings->offEngineIds[3] = 203;
    settings->offEngineIds[4] = 209;
    settings->offEngineIds[5] = 207;
    settings->offEngineIds[6] = 200;
    settings->offEngineReferenceRpm = new int[settings->offEngineCount];
    settings->offEngineReferenceRpm[0] = 780;
    settings->offEngineReferenceRpm[1] = 3000;
    settings->offEngineReferenceRpm[2] = 3876;
    settings->offEngineReferenceRpm[3] = 4644;
    settings->offEngineReferenceRpm[4] = 5376;
    settings->offEngineReferenceRpm[5] = 6024;
    settings->offEngineReferenceRpm[6] = 6210;
    settings->offEngineLowerRpm = new int[settings->offEngineCount];
    settings->offEngineLowerRpm[0] = 0;
    settings->offEngineLowerRpm[1] = 1266;
    settings->offEngineLowerRpm[2] = 2471;
    settings->offEngineLowerRpm[3] = 3627;
    settings->offEngineLowerRpm[4] = 4575;
    settings->offEngineLowerRpm[5] = 5541;
    settings->offEngineLowerRpm[6] = 6795;
    settings->offEngineUpperRpm = new int[settings->offEngineCount];
    settings->offEngineUpperRpm[0] = 1759;
    settings->offEngineUpperRpm[1] = 3119;
    settings->offEngineUpperRpm[2] = 4031;
    settings->offEngineUpperRpm[3] = 4991;
    settings->offEngineUpperRpm[4] = 6073;
    settings->offEngineUpperRpm[5] = 7095;
    settings->offEngineUpperRpm[6] = soundMaximumRpm;

    settings->rumbleEnabled = false;
    settings->startupEnabled = true;
    settings->startupSound = 202;
    settings->startupGain = 100.0f;
    settings->clutchEnabled = false;
    settings->turboEnabled = false;
    carSounds->Init(settings);
    delete settings;
}
#endif

#if defined(__APPLE__)
// The iPad sizes the id arrays from the stored counts (retail 0x3fb08).
void Vehicle::InitV6TurboSounds()
{
    CarSoundSettings* settings = new CarSoundSettings;
    settings->initialLoad = 0;
    previousSoundLoad = 0;
    soundMinimumRpm = 1000;
    soundMaximumRpm = 5000;
    soundRpmRange = soundMaximumRpm - soundMinimumRpm;
    settings->maximumRpm = soundMaximumRpm;
    previousSoundRpm = (settings->initialRpm = soundMinimumRpm);
    settings->unknownGear16 = static_cast<unsigned int>(-1);
    settings->unknownGear20 = 1;
    settings->initialGear = gear;
    previousSoundGear = static_cast<float>(gear);
    settings->filterRpm = true;
    settings->filterFrequency = 0.1f;

    settings->onEngineCount = 6;
    settings->onEngineGain = 140.0f;
    settings->onEngineIds = new int[settings->onEngineCount];
    settings->onEngineIds[0] = 192;
    settings->onEngineIds[1] = 185;
    settings->onEngineIds[2] = 193;
    settings->onEngineIds[3] = 184;
    settings->onEngineIds[4] = 189;
    settings->onEngineIds[5] = 182;
    settings->onEngineReferenceRpm = new int[settings->onEngineCount];
    settings->onEngineReferenceRpm[0] = 2000;
    settings->onEngineReferenceRpm[1] = 3000;
    settings->onEngineReferenceRpm[2] = 3944;
    settings->onEngineReferenceRpm[3] = 5000;
    settings->onEngineReferenceRpm[4] = 6500;
    settings->onEngineReferenceRpm[5] = 6580;
    settings->onEngineLowerRpm = new int[settings->onEngineCount];
    settings->onEngineLowerRpm[0] = 0;
    settings->onEngineLowerRpm[1] = 2060;
    settings->onEngineLowerRpm[2] = 3132;
    settings->onEngineLowerRpm[3] = 4311;
    settings->onEngineLowerRpm[4] = 5775;
    settings->onEngineLowerRpm[5] = 7153;
    settings->onEngineUpperRpm = new int[settings->onEngineCount];
    settings->onEngineUpperRpm[0] = 2662;
    settings->onEngineUpperRpm[1] = 3787;
    settings->onEngineUpperRpm[2] = 4981;
    settings->onEngineUpperRpm[3] = 6703;
    settings->onEngineUpperRpm[4] = 7343;
    settings->onEngineUpperRpm[5] = soundMaximumRpm;

    settings->offEngineCount = 6;
    settings->offEngineGain = 140.0f;
    settings->offEngineIds = new int[settings->offEngineCount];
    settings->offEngineIds[0] = 190;
    settings->offEngineIds[1] = 187;
    settings->offEngineIds[2] = 183;
    settings->offEngineIds[3] = 191;
    settings->offEngineIds[4] = 186;
    settings->offEngineIds[5] = 182;
    settings->offEngineReferenceRpm = new int[settings->offEngineCount];
    settings->offEngineReferenceRpm[0] = 800;
    settings->offEngineReferenceRpm[1] = 1455;
    settings->offEngineReferenceRpm[2] = 3000;
    settings->offEngineReferenceRpm[3] = 5000;
    settings->offEngineReferenceRpm[4] = 6500;
    settings->offEngineReferenceRpm[5] = 6580;
    settings->offEngineLowerRpm = new int[settings->offEngineCount];
    settings->offEngineLowerRpm[0] = 0;
    settings->offEngineLowerRpm[1] = 852;
    settings->offEngineLowerRpm[2] = 2000;
    settings->offEngineLowerRpm[3] = 3400;
    settings->offEngineLowerRpm[4] = 5363;
    settings->offEngineLowerRpm[5] = 7026;
    settings->offEngineUpperRpm = new int[settings->offEngineCount];
    settings->offEngineUpperRpm[0] = 1600;
    settings->offEngineUpperRpm[1] = 2600;
    settings->offEngineUpperRpm[2] = 4400;
    settings->offEngineUpperRpm[3] = 6172;
    settings->offEngineUpperRpm[4] = 7276;
    settings->offEngineUpperRpm[5] = soundMaximumRpm;

    settings->rumbleEnabled = false;
    settings->startupEnabled = true;
    settings->startupSound = 188;
    settings->startupGain = 140.0f;
    settings->clutchEnabled = false;
    settings->turboEnabled = false;
    carSounds->Init(settings);
    delete settings;
}
#else
void Vehicle::InitV6TurboSounds()
{
    CarSoundSettings* settings = new CarSoundSettings;
    settings->initialLoad = 0;
    previousSoundLoad = 0;
    soundMinimumRpm = 1000;
    soundMaximumRpm = 5000;
    soundRpmRange = soundMaximumRpm - soundMinimumRpm;
    settings->maximumRpm = soundMaximumRpm;
    previousSoundRpm = (settings->initialRpm = soundMinimumRpm);
    settings->unknownGear16 = static_cast<unsigned int>(-1);
    settings->unknownGear20 = 1;
    settings->initialGear = gear;
    previousSoundGear = static_cast<float>(gear);
    settings->filterRpm = true;
    settings->filterFrequency = 0.1f;

    settings->onEngineCount = 6;
    settings->onEngineGain = 100.0f;
    settings->onEngineIds = new int[6];
    settings->onEngineIds[0] = 192;
    settings->onEngineIds[1] = 185;
    settings->onEngineIds[2] = 193;
    settings->onEngineIds[3] = 184;
    settings->onEngineIds[4] = 189;
    settings->onEngineIds[5] = 182;
    settings->onEngineReferenceRpm = new int[settings->onEngineCount];
    settings->onEngineReferenceRpm[0] = 2000;
    settings->onEngineReferenceRpm[1] = 3000;
    settings->onEngineReferenceRpm[2] = 3944;
    settings->onEngineReferenceRpm[3] = 5000;
    settings->onEngineReferenceRpm[4] = 6500;
    settings->onEngineReferenceRpm[5] = 6580;
    settings->onEngineLowerRpm = new int[settings->onEngineCount];
    settings->onEngineLowerRpm[0] = 0;
    settings->onEngineLowerRpm[1] = 2060;
    settings->onEngineLowerRpm[2] = 3132;
    settings->onEngineLowerRpm[3] = 4311;
    settings->onEngineLowerRpm[4] = 5775;
    settings->onEngineLowerRpm[5] = 7153;
    settings->onEngineUpperRpm = new int[settings->onEngineCount];
    settings->onEngineUpperRpm[0] = 2662;
    settings->onEngineUpperRpm[1] = 3787;
    settings->onEngineUpperRpm[2] = 4981;
    settings->onEngineUpperRpm[3] = 6703;
    settings->onEngineUpperRpm[4] = 7343;
    settings->onEngineUpperRpm[5] = soundMaximumRpm;

    settings->offEngineCount = 6;
    settings->offEngineGain = 100.0f;
    settings->offEngineIds = new int[6];
    settings->offEngineIds[0] = 190;
    settings->offEngineIds[1] = 187;
    settings->offEngineIds[2] = 183;
    settings->offEngineIds[3] = 191;
    settings->offEngineIds[4] = 186;
    settings->offEngineIds[5] = 182;
    settings->offEngineReferenceRpm = new int[settings->offEngineCount];
    settings->offEngineReferenceRpm[0] = 800;
    settings->offEngineReferenceRpm[1] = 1455;
    settings->offEngineReferenceRpm[2] = 3000;
    settings->offEngineReferenceRpm[3] = 5000;
    settings->offEngineReferenceRpm[4] = 6500;
    settings->offEngineReferenceRpm[5] = 6580;
    settings->offEngineLowerRpm = new int[settings->offEngineCount];
    settings->offEngineLowerRpm[0] = 0;
    settings->offEngineLowerRpm[1] = 852;
    settings->offEngineLowerRpm[2] = 2000;
    settings->offEngineLowerRpm[3] = 3400;
    settings->offEngineLowerRpm[4] = 5363;
    settings->offEngineLowerRpm[5] = 7026;
    settings->offEngineUpperRpm = new int[settings->offEngineCount];
    settings->offEngineUpperRpm[0] = 1600;
    settings->offEngineUpperRpm[1] = 2600;
    settings->offEngineUpperRpm[2] = 4400;
    settings->offEngineUpperRpm[3] = 6172;
    settings->offEngineUpperRpm[4] = 7276;
    settings->offEngineUpperRpm[5] = soundMaximumRpm;

    settings->rumbleEnabled = false;
    settings->startupEnabled = true;
    settings->startupSound = 188;
    settings->clutchEnabled = false;
    settings->turboEnabled = false;
    settings->startupGain = 100.0f;
    carSounds->Init(settings);
    delete settings;
}
#endif

#if defined(__APPLE__)
// The iPad sizes the id arrays from the stored counts and uses other sound ids (retail 0x3fe8c).
void Vehicle::InitV6naSounds()
{
    CarSoundSettings* settings = new CarSoundSettings;
    settings->initialLoad = 0;
    previousSoundLoad = 0;
    soundMinimumRpm = 1000;
    soundMaximumRpm = 5000;
    soundRpmRange = soundMaximumRpm - soundMinimumRpm;
    settings->maximumRpm = soundMaximumRpm;
    previousSoundRpm = (settings->initialRpm = soundMinimumRpm);
    settings->unknownGear16 = static_cast<unsigned int>(-1);
    settings->unknownGear20 = 1;
    settings->initialGear = gear;
    previousSoundGear = static_cast<float>(gear);
    settings->filterRpm = true;
    settings->filterFrequency = 0.1f;

    settings->onEngineCount = 4;
    settings->onEngineGain = 140.0f;
    settings->onEngineIds = new int[settings->onEngineCount];
    settings->onEngineIds[0] = 178;
    settings->onEngineIds[1] = 177;
    settings->onEngineIds[2] = 172;
    settings->onEngineIds[3] = 171;
    settings->onEngineReferenceRpm = new int[settings->onEngineCount];
    settings->onEngineReferenceRpm[0] = 1070;
    settings->onEngineReferenceRpm[1] = 2000;
    settings->onEngineReferenceRpm[2] = 3000;
    settings->onEngineReferenceRpm[3] = 4500;
    settings->onEngineLowerRpm = new int[settings->onEngineCount];
    settings->onEngineLowerRpm[0] = 0;
    settings->onEngineLowerRpm[1] = 1566;
    settings->onEngineLowerRpm[2] = 2777;
    settings->onEngineLowerRpm[3] = 4080;
    settings->onEngineUpperRpm = new int[settings->onEngineCount];
    settings->onEngineUpperRpm[0] = 2226;
    settings->onEngineUpperRpm[1] = 3352;
    settings->onEngineUpperRpm[2] = 4813;
    settings->onEngineUpperRpm[3] = soundMaximumRpm;

    settings->offEngineCount = 4;
    settings->offEngineGain = 140.0f;
    settings->offEngineIds = new int[settings->offEngineCount];
    settings->offEngineIds[0] = 181;
    settings->offEngineIds[1] = 170;
    settings->offEngineIds[2] = 180;
    settings->offEngineIds[3] = 169;
    settings->offEngineReferenceRpm = new int[settings->offEngineCount];
    settings->offEngineReferenceRpm[0] = 900;
    settings->offEngineReferenceRpm[1] = 2400;
    settings->offEngineReferenceRpm[2] = 3000;
    settings->offEngineReferenceRpm[3] = 4500;
    settings->offEngineLowerRpm = new int[settings->offEngineCount];
    settings->offEngineLowerRpm[0] = 0;
    settings->offEngineLowerRpm[1] = 1144;
    settings->offEngineLowerRpm[2] = 2385;
    settings->offEngineLowerRpm[3] = 3407;
    settings->offEngineUpperRpm = new int[settings->offEngineCount];
    settings->offEngineUpperRpm[0] = 1633;
    settings->offEngineUpperRpm[1] = 2954;
    settings->offEngineUpperRpm[2] = 4116;
    settings->offEngineUpperRpm[3] = soundMaximumRpm;

    settings->rumbleEnabled = false;
    settings->startupEnabled = true;
    settings->startupSound = 175;
    settings->startupGain = 140.0f;
    settings->clutchEnabled = false;
    settings->turboEnabled = false;
    carSounds->Init(settings);
    delete settings;
}
#else
void Vehicle::InitV6naSounds()
{
    CarSoundSettings* settings = new CarSoundSettings;
    settings->initialLoad = 0;
    previousSoundLoad = 0;
    soundMinimumRpm = 1000;
    soundMaximumRpm = 5000;
    soundRpmRange = soundMaximumRpm - soundMinimumRpm;
    settings->maximumRpm = soundMaximumRpm;
    previousSoundRpm = (settings->initialRpm = soundMinimumRpm);
    settings->unknownGear16 = static_cast<unsigned int>(-1);
    settings->unknownGear20 = 1;
    settings->initialGear = gear;
    previousSoundGear = static_cast<float>(gear);
    settings->filterRpm = true;
    settings->filterFrequency = 0.1f;

    settings->onEngineCount = 4;
    settings->onEngineGain = 100.0f;
    settings->onEngineIds = new int[4];
    settings->onEngineIds[0] = 179;
    settings->onEngineIds[1] = 178;
    settings->onEngineIds[2] = 172;
    settings->onEngineIds[3] = 171;
    settings->onEngineReferenceRpm = new int[settings->onEngineCount];
    settings->onEngineReferenceRpm[0] = 1070;
    settings->onEngineReferenceRpm[1] = 2000;
    settings->onEngineReferenceRpm[2] = 3000;
    settings->onEngineReferenceRpm[3] = 4500;
    settings->onEngineLowerRpm = new int[settings->onEngineCount];
    settings->onEngineLowerRpm[0] = 0;
    settings->onEngineLowerRpm[1] = 1566;
    settings->onEngineLowerRpm[2] = 2777;
    settings->onEngineLowerRpm[3] = 4080;
    settings->onEngineUpperRpm = new int[settings->onEngineCount];
    settings->onEngineUpperRpm[0] = 2226;
    settings->onEngineUpperRpm[1] = 3352;
    settings->onEngineUpperRpm[2] = 4813;
    settings->onEngineUpperRpm[3] = soundMaximumRpm;

    settings->offEngineCount = 4;
    settings->offEngineGain = 100.0f;
    settings->offEngineIds = new int[4];
    settings->offEngineIds[0] = 180;
    settings->offEngineIds[1] = 170;
    settings->offEngineIds[2] = 181;
    settings->offEngineIds[3] = 169;
    settings->offEngineReferenceRpm = new int[settings->offEngineCount];
    settings->offEngineReferenceRpm[0] = 900;
    settings->offEngineReferenceRpm[1] = 2400;
    settings->offEngineReferenceRpm[2] = 3000;
    settings->offEngineReferenceRpm[3] = 4500;
    settings->offEngineLowerRpm = new int[settings->offEngineCount];
    settings->offEngineLowerRpm[0] = 0;
    settings->offEngineLowerRpm[1] = 1144;
    settings->offEngineLowerRpm[2] = 2385;
    settings->offEngineLowerRpm[3] = 3407;
    settings->offEngineUpperRpm = new int[settings->offEngineCount];
    settings->offEngineUpperRpm[0] = 1633;
    settings->offEngineUpperRpm[1] = 2954;
    settings->offEngineUpperRpm[2] = 4116;
    settings->offEngineUpperRpm[3] = soundMaximumRpm;

    settings->rumbleEnabled = false;
    settings->startupEnabled = true;
    settings->startupSound = 176;
    settings->clutchEnabled = false;
    settings->turboEnabled = false;
    settings->startupGain = 100.0f;
    carSounds->Init(settings);
    delete settings;
}
#endif

#if defined(__APPLE__)
// The iPad sizes the id arrays from the stored counts.
void Vehicle::Init4CylNaSounds()
{
    CarSoundSettings* settings = new CarSoundSettings;
    settings->initialLoad = 0;
    previousSoundLoad = 0;
    const int minimumRpm = soundMinimumRpm = 1000;
    soundMaximumRpm = 4000;
    const int rpmRange = soundRpmRange = soundMaximumRpm - soundMinimumRpm;
    settings->maximumRpm = soundMaximumRpm;
    previousSoundRpm = (settings->initialRpm = soundMinimumRpm);
    settings->unknownGear16 = static_cast<unsigned int>(-1);
    settings->unknownGear20 = 1;
    settings->initialGear = gear;
    previousSoundGear = static_cast<float>(gear);
    settings->filterRpm = true;
    settings->filterFrequency = 0.1f;

    settings->onEngineCount = 6;
    settings->onEngineGain = 140.0f;
    settings->onEngineIds = new int[settings->onEngineCount];
    settings->onEngineIds[0] = 158;
    settings->onEngineIds[1] = 161;
    settings->onEngineIds[2] = 164;
    settings->onEngineIds[3] = 162;
    settings->onEngineIds[4] = 160;
    settings->onEngineIds[5] = 159;
    settings->onEngineReferenceRpm = new int[settings->onEngineCount];
    settings->onEngineReferenceRpm[0] = 2000;
    settings->onEngineReferenceRpm[1] = rpmRange;
    settings->onEngineReferenceRpm[2] = 0x1194;
    settings->onEngineReferenceRpm[3] = 0x1964;
    settings->onEngineReferenceRpm[4] = 0x1f52;
    settings->onEngineReferenceRpm[5] = 0x2215;
    settings->onEngineLowerRpm = new int[settings->onEngineCount];
    settings->onEngineLowerRpm[0] = 0;
    settings->onEngineLowerRpm[1] = 0x887;
    settings->onEngineLowerRpm[2] = 0xd9e;
    settings->onEngineLowerRpm[3] = 0x1360;
    settings->onEngineLowerRpm[4] = 0x191c;
    settings->onEngineLowerRpm[5] = 0x1de9;
    settings->onEngineUpperRpm = new int[settings->onEngineCount];
    settings->onEngineUpperRpm[0] = 0xaf3;
    settings->onEngineUpperRpm[1] = 0x1027;
    settings->onEngineUpperRpm[2] = 0x1644;
    settings->onEngineUpperRpm[3] = 0x1b49;
    settings->onEngineUpperRpm[4] = 0x1e89;
    settings->onEngineUpperRpm[5] = soundMaximumRpm;

    settings->offEngineCount = 6;
    settings->offEngineGain = 140.0f;
    settings->offEngineIds = new int[settings->offEngineCount];
    settings->offEngineIds[0] = 167;
    settings->offEngineIds[1] = 165;
    settings->offEngineIds[2] = 168;
    settings->offEngineIds[3] = 163;
    settings->offEngineIds[4] = 157;
    settings->offEngineIds[5] = 159;
    settings->offEngineReferenceRpm = new int[settings->offEngineCount];
    settings->offEngineReferenceRpm[0] = minimumRpm;
    settings->offEngineReferenceRpm[1] = rpmRange;
    settings->offEngineReferenceRpm[2] = 0x1194;
    settings->offEngineReferenceRpm[3] = 0x1964;
    settings->offEngineReferenceRpm[4] = 8000;
    settings->offEngineReferenceRpm[5] = 0x2215;
    settings->offEngineLowerRpm = new int[settings->offEngineCount];
    settings->offEngineLowerRpm[0] = 0;
    settings->offEngineLowerRpm[1] = 0x51d;
    settings->offEngineLowerRpm[2] = 0xb96;
    settings->offEngineLowerRpm[3] = 0xf07;
    settings->offEngineLowerRpm[4] = 0x13ff;
    settings->offEngineLowerRpm[5] = 0x1c99;
    settings->offEngineUpperRpm = new int[settings->offEngineCount];
    settings->offEngineUpperRpm[0] = 0x774;
    settings->offEngineUpperRpm[1] = 0xd80;
    settings->offEngineUpperRpm[2] = 0x10ad;
    settings->offEngineUpperRpm[3] = 0x16e3;
    settings->offEngineUpperRpm[4] = 0x1e4b;
    settings->offEngineUpperRpm[5] = soundMaximumRpm;

    settings->rumbleEnabled = false;
    settings->startupEnabled = true;
    settings->startupSound = 166;
    settings->clutchEnabled = false;
    settings->turboEnabled = false;
    settings->startupGain = 140.0f;
    carSounds->Init(settings);
    delete settings;
}
#else
void Vehicle::Init4CylNaSounds()
{
    CarSoundSettings* settings = new CarSoundSettings;
    settings->initialLoad = 0;
    previousSoundLoad = 0;
    const int minimumRpm = soundMinimumRpm = 1000;
    soundMaximumRpm = 4000;
    const int rpmRange = soundRpmRange = soundMaximumRpm - soundMinimumRpm;
    settings->maximumRpm = soundMaximumRpm;
    previousSoundRpm = (settings->initialRpm = soundMinimumRpm);
    settings->unknownGear16 = static_cast<unsigned int>(-1);
    settings->unknownGear20 = 1;
    settings->initialGear = gear;
    previousSoundGear = static_cast<float>(gear);
    settings->filterRpm = true;
    settings->filterFrequency = 0.1f;

    settings->onEngineCount = 6;
    settings->onEngineGain = 100.0f;
    settings->onEngineIds = new int[6];
    settings->onEngineIds[0] = 158;
    settings->onEngineIds[1] = 161;
    settings->onEngineIds[2] = 164;
    settings->onEngineIds[3] = 162;
    settings->onEngineIds[4] = 160;
    settings->onEngineIds[5] = 159;
    settings->onEngineReferenceRpm = new int[settings->onEngineCount];
    settings->onEngineReferenceRpm[0] = 2000;
    settings->onEngineReferenceRpm[1] = rpmRange;
    settings->onEngineReferenceRpm[2] = 0x1194;
    settings->onEngineReferenceRpm[3] = 0x1964;
    settings->onEngineReferenceRpm[4] = 0x1f52;
    settings->onEngineReferenceRpm[5] = 0x2215;
    settings->onEngineLowerRpm = new int[settings->onEngineCount];
    settings->onEngineLowerRpm[0] = 0;
    settings->onEngineLowerRpm[1] = 0x887;
    settings->onEngineLowerRpm[2] = 0xd9e;
    settings->onEngineLowerRpm[3] = 0x1360;
    settings->onEngineLowerRpm[4] = 0x191c;
    settings->onEngineLowerRpm[5] = 0x1de9;
    settings->onEngineUpperRpm = new int[settings->onEngineCount];
    settings->onEngineUpperRpm[0] = 0xaf3;
    settings->onEngineUpperRpm[1] = 0x1027;
    settings->onEngineUpperRpm[2] = 0x1644;
    settings->onEngineUpperRpm[3] = 0x1b49;
    settings->onEngineUpperRpm[4] = 0x1e89;
    settings->onEngineUpperRpm[5] = soundMaximumRpm;

    settings->offEngineCount = 6;
    settings->offEngineGain = 100.0f;
    settings->offEngineIds = new int[6];
    settings->offEngineIds[0] = 167;
    settings->offEngineIds[1] = 165;
    settings->offEngineIds[2] = 168;
    settings->offEngineIds[3] = 163;
    settings->offEngineIds[4] = 157;
    settings->offEngineIds[5] = 159;
    settings->offEngineReferenceRpm = new int[settings->offEngineCount];
    settings->offEngineReferenceRpm[0] = minimumRpm;
    settings->offEngineReferenceRpm[1] = rpmRange;
    settings->offEngineReferenceRpm[2] = 0x1194;
    settings->offEngineReferenceRpm[3] = 0x1964;
    settings->offEngineReferenceRpm[4] = 8000;
    settings->offEngineReferenceRpm[5] = 0x2215;
    settings->offEngineLowerRpm = new int[settings->offEngineCount];
    settings->offEngineLowerRpm[0] = 0;
    settings->offEngineLowerRpm[1] = 0x51d;
    settings->offEngineLowerRpm[2] = 0xb96;
    settings->offEngineLowerRpm[3] = 0xf07;
    settings->offEngineLowerRpm[4] = 0x13ff;
    settings->offEngineLowerRpm[5] = 0x1c99;
    settings->offEngineUpperRpm = new int[settings->offEngineCount];
    settings->offEngineUpperRpm[0] = 0x774;
    settings->offEngineUpperRpm[1] = 0xd80;
    settings->offEngineUpperRpm[2] = 0x10ad;
    settings->offEngineUpperRpm[3] = 0x16e3;
    settings->offEngineUpperRpm[4] = 0x1e4b;
    settings->offEngineUpperRpm[5] = soundMaximumRpm;

    settings->rumbleEnabled = false;
    settings->startupEnabled = true;
    settings->startupSound = 166;
    settings->clutchEnabled = false;
    settings->turboEnabled = false;
    settings->startupGain = 100.0f;
    carSounds->Init(settings);
    delete settings;
}
#endif

int __attribute__((weak)) Vehicle::getMarkerType()
{
    return -1;
}

#include "../core/LocalStartupText.h"

// Translation-unit startup objects. Retail Vehicle.o has its own copies of the
// header-scope AI transition tables, the ps::vHalf vector and the gear
// profiles. Table contents stay in the retail image; the linker script assigns
// their addresses. The AI tables are declared with complete array types: an
// incomplete extern array changes the PIC expansion order of each table address
// relative to its destination.
namespace irr { namespace ps {
struct LocalVector3Storage {
    float x, y, z;
};
static LocalVector3Storage vHalf;
} }

#include "../ai/AITransitionTables.h"

namespace gameloft { namespace ai {

struct LocalTransitionListStorage {
    const unsigned int* transitions;
    unsigned int count;
};
static LocalTransitionListStorage civ_passive;
static LocalTransitionListStorage npc_scripted;
static LocalTransitionListStorage civ_agressive;
static LocalTransitionListStorage gang_member;
static LocalTransitionListStorage cop;
static LocalTransitionListStorage swat;
static LocalTransitionListStorage civ_vehicle;
static LocalTransitionListStorage cop_vehicle;
static LocalTransitionListStorage guard;
static LocalTransitionListStorage scripted_vehicle;
} }

namespace gameloft { namespace vehicle { namespace gear_profiles {
static const unsigned int car0_gearChangeSpeeds[] = { 50, 90, 130, 160 };
static const float car0_gearPowers[] = { 1.7f, 1.5f, 0.9f, 0.5f, 0.25f };
static const unsigned int car0_peakPowerSpeeds[] = { 40, 80, 120, 150, 170 };
static const unsigned int car1_gearChangeSpeeds[] = { 45, 75, 100, 130 };
static const float car1_gearPowers[] = { 1.4f, 1.2f, 0.9f, 0.6f, 0.4f };
static const unsigned int car1_peakPowerSpeeds[] = { 25, 50, 80, 110, 120 };
static const unsigned int car2_gearChangeSpeeds[] = { 40, 65, 90 };
static const float car2_gearPowers[] = { 0.75f, 0.75f, 1.25f, 0.75f, 0.75f };
static const unsigned int car2_peakPowerSpeeds[] = { 25, 35, 65, 85 };
static const unsigned int truck1_gearChangeSpeeds[] = { 40, 75, 110, 130 };
static const float truck1_gearPowers[] = { 1.3f, 1.3f, 1.0f, 0.8f, 0.4f };
static const unsigned int truck1_peakPowerSpeeds[] = { 20, 60, 90, 130, 150 };

struct GearProfileStorage {
    unsigned int gearCount;
    float unknown4;
    float unknown8;
    float unknown12;
    const unsigned int* gearChangeSpeeds;
    const float* gearPowers;
    const unsigned int* peakPowerSpeeds;
};
static GearProfileStorage car0;
static GearProfileStorage car1;
static GearProfileStorage car2;
static GearProfileStorage truck1;
#if defined(__APPLE__)
// iPad 1.0.0: the profiles are built by an out-of-line constructor (0x7c48,
// complete object form 0x7c94) that derives the value at +12.
struct GearProfileStartup : GearProfileStorage {
    __attribute__((__long_call__)) // no tail call, as in Application.cpp
    GearProfileStartup(unsigned int count, float low, float high, const unsigned int* changeSpeeds,
                       const float* powers, const unsigned int* peakSpeeds);
};
GearProfileStartup::GearProfileStartup(unsigned int count, float low, float high,
                                       const unsigned int* changeSpeeds, const float* powers,
                                       const unsigned int* peakSpeeds)
{
    gearCount = count;
    unknown4 = low;
    unknown8 = high;
    unknown12 = low + (high - low) * 0.2f;
    gearChangeSpeeds = changeSpeeds;
    gearPowers = powers;
    peakPowerSpeeds = peakSpeeds;
}
#endif
} } }

extern void* __dso_handle;
extern "C" {
int __aeabi_atexit(void*, void (*)(void*), void*);
void* _ZN3irr4core6stringIcNS0_12irrAllocatorIcEEEaSIcEERS4_PKT_(void*, const char*) __attribute__((weak));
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
        __aeabi_atexit(0, reinterpret_cast<void (*)(void*)>(__tcf_4), &__dso_handle);

        irr::ps::vHalf.x = 0.5f;
        irr::ps::vHalf.y = 0.5f;
        irr::ps::vHalf.z = 0.5f;

        using namespace gameloft::ai;
        civ_passive.transitions = civPassive_trans;
        civ_passive.count = 75;
        npc_scripted.transitions = scriptedNpc_trans;
        npc_scripted.count = 12;
        civ_agressive.transitions = civAggressive_trans;
        civ_agressive.count = 57;
        gang_member.transitions = gangMember_trans;
        gang_member.count = 3;
        cop.transitions = cop_trans;
        cop.count = 78;
        swat.transitions = swat_trans;
        swat.count = 3;
        civ_vehicle.transitions = civ_vehicle_trans;
        civ_vehicle.count = 36;
        cop_vehicle.transitions = cop_vehicle_trans;
        cop_vehicle.count = 45;
        guard.transitions = guard_trans;
        guard.count = 42;
        scripted_vehicle.transitions = scripted_vehicle_trans;
        scripted_vehicle.count = 21;

        using namespace gameloft::vehicle::gear_profiles;
#if defined(__APPLE__)
        new (&car0) GearProfileStartup(5, 0.28f, 1.0f, car0_gearChangeSpeeds, car0_gearPowers, car0_peakPowerSpeeds);
        new (&car1) GearProfileStartup(5, 0.28f, 1.0f, car1_gearChangeSpeeds, car1_gearPowers, car1_peakPowerSpeeds);
        new (&car2) GearProfileStartup(4, 0.28f, 2.0f, car2_gearChangeSpeeds, car2_gearPowers, car2_peakPowerSpeeds);
        new (&truck1) GearProfileStartup(5, 0.28f, 2.0f, truck1_gearChangeSpeeds, truck1_gearPowers, truck1_peakPowerSpeeds);
#else
        // Retail stores 0x3ed91688, one ulp above the nearest float to 0.424.
        car0.gearCount = 5;
        car0.unknown4 = 0.28f;
        car0.unknown8 = 1.0f;
        car0.unknown12 = 0.42400002f;
        car0.gearChangeSpeeds = car0_gearChangeSpeeds;
        car0.gearPowers = car0_gearPowers;
        car0.peakPowerSpeeds = car0_peakPowerSpeeds;
        car1.gearCount = 5;
        car1.unknown4 = 0.28f;
        car1.unknown8 = 1.0f;
        car1.unknown12 = 0.42400002f;
        car1.gearChangeSpeeds = car1_gearChangeSpeeds;
        car1.gearPowers = car1_gearPowers;
        car1.peakPowerSpeeds = car1_peakPowerSpeeds;
        car2.gearCount = 4;
        car2.unknown4 = 0.28f;
        car2.unknown8 = 2.0f;
        car2.unknown12 = 0.624f;
        car2.gearChangeSpeeds = car2_gearChangeSpeeds;
        car2.gearPowers = car2_gearPowers;
        car2.peakPowerSpeeds = car2_peakPowerSpeeds;
        truck1.gearCount = 5;
        truck1.unknown4 = 0.28f;
        truck1.unknown8 = 2.0f;
        truck1.unknown12 = 0.624f;
        truck1.gearChangeSpeeds = truck1_gearChangeSpeeds;
        truck1.gearPowers = truck1_gearPowers;
        truck1.peakPowerSpeeds = truck1_peakPowerSpeeds;
#endif

        GearProfileStorage* table = reinterpret_cast<GearProfileStorage*>(profiles);
        table[0] = car0;
        table[1] = car1;
        table[2] = car2;
        table[3] = truck1;
    }
}

extern "C" {
static void _GLOBAL__I__ZN7Vehicle19s_smallImpactSoundsE() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN7Vehicle19s_smallImpactSoundsE;
static void _GLOBAL__I__ZN7Vehicle19s_smallImpactSoundsE()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}

Vehicle::Vehicle(int type)
    : LevelObject(type),
      wheelGroundHeights(),
      lightNodes(),
      unknown56(0.0f),
      unknown60(1.0f),
      unknown64(0.0f),
      init104(0.0f),
      init108(0.0f),
      init112(0.0f),
      unknown116(0.0f),
      unknown120(0.0f),
      unknown124(0.0f),
      unknown132(0),
      init136(0),
      aiTarget(0),
      rotationZ(0.0f),
      rotationX(0.0f),
      rotationY(0.0f),
      init156(0.0f),
      init160(0.0f),
      init164(0.0f),
      mass(0),
      skidThreshold(0.0f),
      init180(0.0f),
      init184(0.0f),
      unknown188(0.0f),
      savedRadioStation(0),
      init200(0),
      init204(0),
      init208(0.0f),
      init212(0.0f),
      init216(0.0f),
      init220(0.0f),
      tireTrailWidth(0),
      init228(0),
      init232(0.0f),
      init236(1.0f),
      unknown240(-1),
      targetingCharacter(0),
      gearProfile(-1),
      gearProgress(0.0f),
      pathToFollow(0),
      currentWaypoint(0),
#if defined(__APPLE__)
      ipadUnknown148(true),
#endif
      turnLeft(true),
      turnAmount(0.0f),
      flags344(8388608),
      init348(-1),
      init352(0.0f),
      accelerationAmount(0.0f),
      brakeAmount(0.0f),
      init364(-1),
      gear(1),
      init372(0.0f),
      init376(0.0f),
      init380(0.0f),
      init388(0),
      init389(0),
      init392(0.0f),
      init396(0.0f),
      waitElapsed(0),
      waitDuration(0),
      repairTexture(0),
      damageTexture(0),
      repairFlag420(false),
      explosionFlag(0),
      vehicleIndex(-1),
      carSounds(0),
      carSoundParameters(0),
      carSoundMode(0),
      carSoundTrigger(false),
      enginePitchFalloff(1.0f),
      enginePitchSpeed(0.0f),
      soundMaximumSpeed(0.0f),
      soundLoadDuration(10),
      hasBeenStolen(false),
      unknown505(0),
      unknown506(false),
      unknown507(false),
      unknown508(false),
      unknown509(false),
      unknown510(0),
      unknown511(0),
      init560(0.0f),
      init564(0.0f),
      init568(0.0f),
      init572(0.0f),
      init576(0.0f),
      init580(0.0f),
      init584(0.0f),
      init588(0.0f),
      init592(0.0f),
      init596(0.0f),
      init600(0.0f),
      init604(0.0f),
      init608(0.0f),
      init612(0.0f),
      init616(0.0f),
      collisionBody(0),
      leftCollisionBody(0),
      rightCollisionBody(0),
      init644(0),
      skidAmount(0.0f),
      init652(0.0f),
      enabledSceneNode(0),
      driver(0),
      init700(0.0f),
      init704(0.0f),
      init708(0.0f),
      init712(0.0f),
      init716(0.0f),
      init720(0.0f),
      init724(0.0f),
      init728(0.0f),
      init732(0.0f),
      init736(0.0f),
      init740(0.0f),
      init744(0.0f),
      init748(0),
      init768(0),
      init772(0),
      sensorContactCount(0),
      spawnType(-1),
      turnSoundPlaying(false),
      skidSoundPlaying(false),
      scenePool812(-1),
      repairGlassNode(0),
      sceneData820(0),
      lightPool824(-1),
      lightPool828(-1),
      sceneData848(0),
      sceneData852(0),
      scenePool880(-1),
      pooledNode884(0),
      sceneData888(0),
      scenePool892(-1),
      repairLightNode(0),
      exploding(false),
      explosionFinished(false),
      doorSoundSuppression(0),
      repairVisualState(0),
      maxHealth(100),
      health(100),
      unknown924(0),
#if defined(__APPLE__)
      unknown960Word(-5000),
#endif
      animationClipIndex(999999),
      driverMetatype(-1),
      driverBehavior(-1),
      speed(0.0f),
      init980(0.0f),
      unknown984(0.0f),
#if !defined(__APPLE__)
      unknown988(0.0f),
      unknown992(0.0f),
#endif
      leftDoorClosed(true),
      rightDoorClosed(true),
      leftDoorTransition(false),
      rightDoorTransition(false),
      immobilized(false),
      init1008(1000.0f)
{
    Application::GetInstance();
    init748 = new irr::core::vector3d<float>[4];
    wheelTrails[0] = 0;
    wheelTrails[1] = 0;
    wheelTrails[2] = 0;
    wheelTrails[3] = 0;
}

#include "../core/Geometry.h"
extern "C" float acosf(float);
extern "C" float fabsf(float);
#if defined(__APPLE__)
extern "C" int abs(int);
// iPad 0x48ad8: rotated body offset, out-of-line vector helpers, an integer abs
// on the pitch test and a slerp towards the new rotation for the player's car.
void Vehicle::stepPhysic()
{
    using irr::core::vector3d;
    using irr::core::quaternion;
    using irr::core::clamp;
    vector3d<float> offset;
    sceneNode->getAbsoluteTransformation().rotateVect(offset, bodyOffset);
    const b2Vec2& bodyPosition = collisionBody->GetXForm().position;
    const float x = 100.0f * bodyPosition.x;
    const float y = 100.0f * bodyPosition.y;
    const float height = (wheelPosition0.Z + wheelPosition1.Z + wheelPosition2.Z + wheelPosition3.Z) * 0.25f;
    vector3d<float> position(x, y, height - offset.Z);
    vector3d<float> forward = (wheelPosition1 + wheelPosition0) / 2.0f - (wheelPosition3 + wheelPosition2) / 2.0f;
    vector3d<float> right = (wheelPosition1 + wheelPosition3) / 2.0f - (wheelPosition0 + wheelPosition2) / 2.0f;
    forward.normalize();
    right.normalize();
    vector3d<float> normal = right.crossProduct(forward);
    normal.normalize();
    if (static_cast<float>(abs(static_cast<int>(forward.Z))) > 0.95f) {
        unknown506 = false;
        unknown507 = false;
        unknown508 = false;
        unknown509 = false;
        init1008 = 1000.0f;
    }
    vector3d<float> flatForward(forward);
    vector3d<float> flatRight(right);
    flatForward.Z = 0.0f;
    flatRight.Z = 0.0f;
    flatForward.normalize();
    flatRight.normalize();
    float forwardAngle = acosf(clamp(flatForward.dotProduct(forward), -1.0f, 1.0f));
    float rightAngle = acosf(clamp(flatRight.dotProduct(right), -1.0f, 1.0f));
    if (vector3d<float>(0, 0, 1).dotProduct(forward) < 0.0f)
        forwardAngle = -forwardAngle;
    if (vector3d<float>(0, 0, 1).dotProduct(right) < 0.0f)
        rightAngle = -rightAngle;
    quaternion yaw;
    quaternion pitch;
    quaternion roll;
    yaw.fromAngleAxis(rotationZ * 0.01745329238474369f, vector3d<float>(0, 0, 1));
    pitch.fromAngleAxis(forwardAngle, vector3d<float>(1, 0, 0));
    roll.fromAngleAxis(-rightAngle, vector3d<float>(0, 1, 0));
    const quaternion rotation = yaw * pitch * roll;
    // Player first: retail compares in this operand order here only.
    Character* const currentDriver = driver; // read before GetPlayer(): retail keeps it in r5 across the call
    if (reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(PlayerTest::GetPlayer())) == currentDriver) {
        const quaternion current = sceneNode->getRotation();
        quaternion smoothed;
        smoothed.slerp(current, rotation, 0.1f);
        sceneNode->setRotation(smoothed);
    } else
        sceneNode->setRotation(rotation);
    sceneNode->setPosition(position);
    sceneNode->updateAbsolutePosition(false);
    if (driver == reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(PlayerTest::GetPlayer()))) {
        float distance = position.getDistanceFrom(previousPosition);
        PlayerTest::GetPlayer()->addDistanceDriven(distance);
        if (skidAmount > 0.0f)
            PlayerTest::GetPlayer()->addCurrentDriftDistance(distance);
        if (unknown505)
            PlayerTest::GetPlayer()->addCurrentJumpDistance(distance);
    }
    previousPosition = position;
}
#else
void Vehicle::stepPhysic()
{
    using irr::core::vector3d;
    using irr::core::quaternion;
    using irr::core::clamp;
    const irr::core::matrix4& transform = sceneNode->getAbsoluteTransformation();
    const b2Vec2& bodyPosition = collisionBody->GetXForm().position;
    const float x = 100.0f * bodyPosition.x;
    const float y = 100.0f * bodyPosition.y;
    const float height = (wheelPosition0.Z + wheelPosition1.Z + wheelPosition2.Z + wheelPosition3.Z) * 0.25f;
    const float offsetZ = bodyOffset.X * transform[2] + bodyOffset.Y * transform[6] + bodyOffset.Z * transform[10];
    vector3d<float> position(x, y, height - offsetZ);
    vector3d<float> forward = (wheelPosition1 + wheelPosition0) * 0.5f - (wheelPosition3 + wheelPosition2) * 0.5f;
    vector3d<float> right = (wheelPosition1 + wheelPosition3) * 0.5f - (wheelPosition0 + wheelPosition2) * 0.5f;
    forward.normalize();
    right.normalize();
    vector3d<float> normal(
        -forward.Y * right.Z + forward.Z * right.Y,
        -forward.Z * right.X + right.Z * forward.X,
        right.Y * -forward.X + forward.Y * right.X);
    normal.normalize();
    if (fabsf(forward.Z) > 0.95f) {
        unknown506 = false;
        unknown507 = false;
        unknown508 = false;
        unknown509 = false;
        init1008 = 1000.0f;
    }
    vector3d<float> flatForward(forward);
    vector3d<float> flatRight(right);
    flatForward.Z = 0.0f;
    flatRight.Z = 0.0f;
    flatForward.normalize();
    flatRight.normalize();
    float forwardAngle = acosf(clamp(flatForward.dotProduct(forward), -1.0f, 1.0f));
    float rightAngle = acosf(clamp(flatRight.dotProduct(right), -1.0f, 1.0f));
    if (vector3d<float>(0, 0, 1).dotProduct(forward) < 0.0f)
        forwardAngle = -forwardAngle;
    if (vector3d<float>(0, 0, 1).dotProduct(right) < 0.0f)
        rightAngle = -rightAngle;
    quaternion yaw;
    quaternion pitch;
    quaternion roll;
    yaw.fromAngleAxis(rotationZ * 0.01745329238474369f, vector3d<float>(0, 0, 1));
    pitch.fromAngleAxis(forwardAngle, vector3d<float>(1, 0, 0));
    roll.fromAngleAxis(-rightAngle, vector3d<float>(0, 1, 0));
    sceneNode->setRotation(yaw * pitch * roll);
    sceneNode->setPosition(position);
    sceneNode->updateAbsolutePosition(false);
    if (driver == reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(PlayerTest::GetPlayer()))) {
        float distance = position.getDistanceFrom(previousPosition);
        PlayerTest::GetPlayer()->addDistanceDriven(distance);
        if (skidAmount > 0.0f)
            PlayerTest::GetPlayer()->addCurrentDriftDistance(distance);
        if (unknown505)
            PlayerTest::GetPlayer()->addCurrentJumpDistance(distance);
    }
    previousPosition = position;
}
#endif

#include "../combat/Explosion.h"
#include "../meta/Achievements.h"
#include "../core/Geometry.h"
#if !defined(__APPLE__)
extern "C" long lrand48();
#endif
extern "C" void _ZN18EvVehicleDestroyedD1Ev(void*) __attribute__((weak));

#if defined(__APPLE__)
// iPad 0x43718: out-of-line weight setters, a second (reflection) texture,
// the playEx helper and a plain stack event.
void Vehicle::explode()
{
    if (exploding)
        return;
    exploding = true;
    if (flags344 & 0x10000u) {
        showHighlight(-1);
        ScriptManager::displayOnMinimap(this, false, true);
    }

    const irr::video::SColor burnedColor(255, 35, 25, 25);
    GS3DStuff::SetMaterialFlag(sceneNode, irr::video::MaterialFlag2, false);
    GS3DStuff::SetColor(sceneNode, burnedColor, GS3DStuff::Color0);
    GS3DStuff::SetColor(interior, burnedColor, GS3DStuff::Color0);
    if (explosionTimeline) {
        enableSkinning(true);
        toggleInterior(true);
        enableBackfaceCulling(false);
        sceneNode->addAnimator(explosionAnimator);
        explosionTimeline->setClip(0);
        explosionTimeline->setLoop(false);
        explosionTimeline->jumpTo(explosionTimeline->startTime);
        irr::scene::ITimelineController* const timeline = explosionTimeline;
        timeline->callbackData = this;
        timeline->callback = VehicleExplosionAnimCallback;
    }

    if (repairVisualState) {
        repairVisualState->setValue12(repairVisualState->block->value12 + 1.0f);
        repairVisualState->setValue20(repairVisualState->block->value20 + 1.0f);
    }

    if (repairMaterialNode && !repairFlag420 &&
        static_cast<float>(health) / static_cast<float>(maxHealth) < 0.5f) {
        repairMaterialNode->getMaterial(0).setTexture(0, damageTexture);
        if (repairMaterialNode->getMaterial(0).layers[1].texture) {
            irr::video::SMaterial& material = repairMaterialNode->getMaterial(0);
            irr::video::IVideoDriver* driver = Application::GetInstance()->GetDevice()->getVideoDriver();
            material.setTexture(1, driver->getTexture("./body_reflection_darker.tga"));
        }
        repairFlag420 = true;
    }

    health = 0;
    if (PlayerTest::GetPlayer()->getVehicle() == this)
        PlayerTest::GetPlayer()->health = 0;
    SoundManager::getInstance()->unknown316fc(110, false, 0, true);
    Explosion::drawExplosion(GetPosition(), irr::core::vector3d<float>(50.0f, 50.0f, 50.0f));
    Explosion::applyExplosionDamage(this, GetPosition(), 700.0f, 800);
    stopDriving();
    Stop();

    EventManager* events = Application::GetInstance()->GetEventManager();
    EvVehicleDestroyed notice(this);
    events->raise(notice);
    stopSiren();
    cleanupTargetDetection();
    explosionFlag = true;
    showHighlight(-1);
    AchievementManager::s_achievementManager->recordDestroyedVehicle(*this);
}
#else
void Vehicle::explode()
{
    if (exploding)
        return;
    exploding = true;
    if (flags344 & 0x10000u) {
        showHighlight(-1);
        ScriptManager::displayOnMinimap(this, false, true);
    }

    const irr::video::SColor burnedColor(255, 35, 25, 25);
    GS3DStuff::SetMaterialFlag(sceneNode, irr::video::MaterialFlag2, false);
    GS3DStuff::SetColor(sceneNode, burnedColor, GS3DStuff::Color0);
    GS3DStuff::SetColor(interior, burnedColor, GS3DStuff::Color0);
    if (explosionTimeline) {
        enableSkinning(true);
        toggleInterior(true);
        enableBackfaceCulling(false);
        sceneNode->addAnimator(explosionAnimator);
        explosionTimeline->setClip(0);
        explosionTimeline->setLoop(false);
        explosionTimeline->jumpTo(explosionTimeline->startTime);
        irr::scene::ITimelineController* const timeline = explosionTimeline;
        timeline->callbackData = this;
        timeline->callback = VehicleExplosionAnimCallback;
    }

    VehicleRepairVisualState* visual = repairVisualState;
    if (visual) {
        VehicleRepairVisualBlock* block = visual->block;
        const float previous = block->value12;
        float weight = previous + 1.0f;
        if (weight > 1.0f)
            weight = 1.0f;
        if (weight != previous) {
            block->value12 = weight;
            visual->dirty = true;
            visual = repairVisualState;
            block = visual->block;
        }
        const float previousSecond = block->value20;
        float secondWeight = previousSecond + 1.0f;
        if (secondWeight > 1.0f)
            secondWeight = 1.0f;
        if (secondWeight != previousSecond) {
            block->value20 = secondWeight;
            visual->dirty = true;
        }
    }

    if (repairMaterialNode && !repairFlag420 &&
        static_cast<float>(health) / static_cast<float>(maxHealth) < 0.5f) {
        repairMaterialNode->getMaterial(0).setTexture(0, damageTexture);
        repairFlag420 = true;
    }

    health = 0;
    if (PlayerTest::GetPlayer()->getVehicle() == this)
        PlayerTest::GetPlayer()->health = 0;
    SoundManager* sound = SoundManager::getInstance();
    sound->unknown140 = true;
    sound->playEx(110, 0, false, 1.0f, 0, true, 1.0f, 0);
    sound->unknown140 = false;
    Explosion::drawExplosion(GetPosition(), irr::core::vector3d<float>(50.0f, 50.0f, 50.0f));
    Explosion::applyExplosionDamage(this, GetPosition(), 700.0f, 800);
    stopDriving();
    Stop();

    EventManager* events = Application::GetInstance()->GetEventManager();
    unsigned int storage[sizeof(EvVehicleDestroyed) / sizeof(unsigned int)];
    EvVehicleDestroyed* event = new (storage) EvVehicleDestroyed(this);
    events->raise(*event);
    _ZN18EvVehicleDestroyedD1Ev(event);
    stopSiren();
    cleanupTargetDetection();
    explosionFlag = true;
    showHighlight(-1);
    AchievementManager::s_achievementManager->recordDestroyedVehicle(*this);
}
#endif

#if defined(__APPLE__)
// iPad: divides through the out-of-line vector divide, clamps the visual
// weights through setters and plays the impact through unknown316fc.
void Vehicle::collision(irr::core::vector3d<float> impact, int type)
{
    using irr::core::vector3d;
    using irr::core::clamp;
    flags344 |= 0x20000u;
    unknown511 = 0;
    if (type == -1) {
        if (flags344 & 0x80000u)
            flags344 &= ~0x80000u;
        else {
            const vector3d<float>& previousFront = GetFront();
            init372 = previousFront.X;
            init376 = previousFront.Y;
            init380 = previousFront.Z;
            flags344 |= 0x80000u;
        }
    }
    float impactSpeed = impact.getLength() / 1000.0f * 3600.0f;
    unknown128 = impactSpeed;
    if (impactSpeed > 10.0f) {
    float amount = unknown912 * (impactSpeed / 100.0f);
    vector3d<float> front = GetFront();
    float frontDot = front.dotProduct(impact / impactSpeed);
    int damage;
    if (type == 5 || type == 8)
        damage = static_cast<int>(amount * 0.0f);
    else {
        if (repairVisualState) {
            if (frontDot >= 0.0f)
                repairVisualState->setValue12(amount + repairVisualState->block->value12);
            else
                repairVisualState->setValue20(amount + repairVisualState->block->value20);
        }
        damage = static_cast<int>(amount * 90.0f);
    }
    health -= damage;
    if (!(static_cast<SavePrimaryInterface*>(PlayerTest::GetPlayer())->getVehicle() == this ||
        (flags344 & 0x1000u) || unknown240 == 6))
        unknown511 |= 1;
    else
        AchievementManager::s_achievementManager->recordDamage(damage);
    if (type != 5 && type != 8 && unknown506 && unknown507 && unknown508 && unknown509) {
        vector3d<float> right = GetRight();
        float rightDot = right.dotProduct(impact / impactSpeed);
        init732 += clamp((rightDot - frontDot) * impactSpeed * 30.0f, 0.0f, 700.0f);
        init736 += clamp((-frontDot - rightDot) * impactSpeed * 30.0f, 0.0f, 700.0f);
        init740 += clamp((frontDot + rightDot) * impactSpeed * 30.0f, 0.0f, 700.0f);
        init744 += clamp((frontDot - rightDot) * impactSpeed * 30.0f, 0.0f, 700.0f);
        unknown506 = false;
        unknown507 = false;
        unknown508 = false;
        unknown509 = false;
    }
    if (!(GetSpeed() > 10.0f))
        return;
    int sound;
    if (type == 5 || type == 8) {
        unknown511 |= 2;
        sound = s_smallImpactSounds[lrand48() % 3];
    } else if (impactSpeed > 60.0f)
        sound = s_hardImpactSounds[lrand48() % 3];
    else if (impactSpeed > 30.0f)
        sound = s_mediumImpactSounds[lrand48() % 3];
    else
        sound = s_smallImpactSounds[lrand48() % 3];
    if (static_cast<SavePrimaryInterface*>(PlayerTest::GetPlayer())->getVehicle() == this || type == 8)
        SoundManager::getInstance()->unknown316fc(sound, false, 0, true);
    }
}
#else
void Vehicle::collision(irr::core::vector3d<float> impact, int type)
{
    using irr::core::vector3d;
    using irr::core::min_;
    using irr::core::max_;
    using irr::core::clamp;
    flags344 |= 0x20000u;
    unknown511 = 0;
    if (type == -1) {
        if (flags344 & 0x80000u)
            flags344 &= ~0x80000u;
        else {
            vector3d<float> previousFront = GetFront();
            init372 = previousFront.X;
            init376 = previousFront.Y;
            init380 = previousFront.Z;
            flags344 |= 0x80000u;
        }
    }
    float impactSpeed = impact.getLength() / 1000.0f * 3600.0f;
    unknown128 = impactSpeed;
    if (!(impactSpeed > 10.0f))
        return;
    const float& damageFactor = unknown912;
    float amount = damageFactor * (impactSpeed / 100.0f);
    vector3d<float> front = GetFront();
    float frontDot;
    float inverseSpeed = 1.0f / impactSpeed;
    frontDot = vector3d<float>(impact.X * inverseSpeed, impact.Y * inverseSpeed,
        __aeabi_fmul(impact.Z, inverseSpeed)).dotProduct(front);
    int damage;
    if (type == 5 || type == 8)
        damage = static_cast<int>(amount * 0.0f);
    else {
        VehicleRepairVisualState* visual = repairVisualState;
        if (visual) {
            if (frontDot >= 0.0f) {
                VehicleRepairVisualBlock* block = visual->block;
                float value = block->value12;
                float changed = amount + value;
                if (changed > 1.0f)
                    changed = 1.0f;
                if (changed != value) {
                    block->value12 = changed;
                    visual->dirty = true;
                }
            } else {
                VehicleRepairVisualBlock* block = visual->block;
                float value = block->value20;
                float changed = amount + value;
                if (changed > 1.0f)
                    changed = 1.0f;
                if (changed != value) {
                    block->value20 = changed;
                    visual->dirty = true;
                }
            }
        }
        damage = static_cast<int>(amount * 90.0f);
    }
    health -= damage;
    if (static_cast<SavePrimaryInterface*>(PlayerTest::GetPlayer())->getVehicle() == this ||
        (flags344 & 0x1000u) || unknown240 == 6)
        AchievementManager::s_achievementManager->recordDamage(damage);
    else
        unknown511 |= 1;
    if (type != 5 && type != 8 && unknown506 && unknown507 && unknown508 && unknown509) {
        const vector3d<float>& right = GetRight();
        float rightDot = (impact * inverseSpeed).dotProduct(right);
        init732 += clamp((rightDot - frontDot) * impactSpeed * 30.0f, 0.0f, 700.0f);
        init736 = __aeabi_fadd(init736, clamp((-frontDot - rightDot) * impactSpeed * 30.0f, 0.0f, 700.0f));
        init740 += clamp((frontDot + rightDot) * impactSpeed * 30.0f, 0.0f, 700.0f);
        init744 += clamp((frontDot - rightDot) * impactSpeed * 30.0f, 0.0f, 700.0f);
        unknown506 = false;
        unknown507 = false;
        unknown508 = false;
        unknown509 = false;
    }
    if (!(GetSpeed() > 10.0f))
        return;
    int sound;
    if (type == 5 || type == 8) {
        unknown511 |= 2;
        sound = s_smallImpactSounds[lrand48() % 3];
    } else if (impactSpeed > 60.0f)
        sound = s_hardImpactSounds[lrand48() % 3];
    else if (impactSpeed > 30.0f)
        sound = s_mediumImpactSounds[lrand48() % 3];
    else
        sound = s_smallImpactSounds[lrand48() % 3];
    if (static_cast<SavePrimaryInterface*>(PlayerTest::GetPlayer())->getVehicle() == this || type == 8) {
        SoundManager* sounds = SoundManager::getInstance();
        sounds->unknown140 = true;
        sounds->playEx(sound, 0, false, 1.0f, 0, true, 1.0f, 0);
        sounds->unknown140 = false;
    }
}
#endif

#include "../characters/PhysicInfo.h"
#include "../meta/Achievements.h"
extern "C" float sqrtf(float);
extern "C" float atan2f(float,float);
extern "C" float powf(float,float);
/*
* Copyright (c) 2006-2007 Erin Catto http://www.gphysics.com
*
* This software is provided 'as-is', without any express or implied
* warranty.  In no event will the authors be held liable for any damages
* arising from the use of this software.
* Permission is granted to anyone to use this software for any purpose,
* including commercial applications, and to alter it and redistribute it
* freely, subject to the following restrictions:
* 1. The origin of this software must not be misrepresented; you must not
* claim that you wrote the original software. If you use this software
* in a product, an acknowledgment in the product documentation would be
* appreciated but is not required.
* 2. Altered source versions must be plainly marked as such, and must not be
* misrepresented as being the original software.
* 3. This notice may not be removed or altered from any source distribution.
*/


// Owned UpdatePhysic observed call/storage view, not a complete b2Body layout.
namespace {
struct VehiclePhysicBodyFields {
    unsigned short flags;
    unsigned char unknown2[42];
    b2Vec2 center;
    unsigned char unknown52[12];
    b2Vec2 linearVelocity;
    float angularVelocity;
    b2Vec2 force;
    float torque;
    unsigned char unknown88[32];
    float inverseMass;
    unsigned char unknown124[4];
    float inverseInertia;
    unsigned char unknown132[8];
    float sleepTime;
};
struct VehiclePhysicWord { float v; };
struct VehiclePhysicTrailView { unsigned char unknown0[76]; bool unknown76; };
inline b2Vec2 vehiclePhysicVelocity(const b2Body* body) { return body->linearVelocity; }
inline float vehiclePhysicDot(const b2Vec2& a, const b2Vec2& b) { return a.x*b.x + a.y*b.y; }
inline void wakeVehiclePhysicBody(b2Body* body)
{
    VehiclePhysicBodyFields& data = *reinterpret_cast<VehiclePhysicBodyFields*>(body);
    data.flags &= ~8;
    data.sleepTime = 0;
}
inline b2Vec2 vehiclePhysicScale(float s, const b2Vec2& a) { return b2Vec2(s*a.x, s*a.y); }
inline b2Vec2 vehiclePhysicSub(const b2Vec2& a, const b2Vec2& b) { return b2Vec2(a.x-b.x, a.y-b.y); }
inline float vehiclePhysicCross(const b2Vec2& a, const b2Vec2& b) { return a.x*b.y - a.y*b.x; }
inline void vehiclePhysicAddTo(b2Vec2& a, const b2Vec2& b) { a.x += b.x; a.y += b.y; }
inline void applyVehiclePhysicForce(b2Body* body, const b2Vec2& force, const b2Vec2& point)
{
    VehiclePhysicBodyFields& data = *reinterpret_cast<VehiclePhysicBodyFields*>(body);
    if (data.flags & 8) wakeVehiclePhysicBody(body);
    data.force.x += force.x;
    data.force.y += force.y;
    data.torque += (point.x-data.center.x)*force.y - (point.y-data.center.y)*force.x;
}
inline void applyVehiclePhysicForceT(b2Body* body, const b2Vec2& force, const b2Vec2& point)
{
    VehiclePhysicBodyFields& data = *reinterpret_cast<VehiclePhysicBodyFields*>(body);
    if (data.flags & 8) wakeVehiclePhysicBody(body);
    const VehiclePhysicWord t0={data.torque};
    data.force.x += force.x;
    data.force.y += force.y;
    data.torque = t0.v + ((point.x-data.center.x)*force.y - (point.y-data.center.y)*force.x);
}
inline void applyVehiclePhysicImpulse(b2Body* body, const b2Vec2& impulse, const b2Vec2& point)
{
    VehiclePhysicBodyFields& data = *reinterpret_cast<VehiclePhysicBodyFields*>(body);
    if (data.flags & 8) wakeVehiclePhysicBody(body);
    const float im = data.inverseMass;
    body->linearVelocity.x += im*impulse.x;
    body->linearVelocity.y += im*impulse.y;
    const float w = body->angularVelocity; const float invI = data.inverseInertia;
    // Hint (no code): identical arms keep w/invI out of TER, so each copy preloads them
    // after the linear update and cross-jumping shares only the angular tail, as retail.
    // Named cross/product locals give retail operand order (invI*c, w+a) via SSA numbering.
    const float c=((point.x-data.center.x)*impulse.y - (point.y-data.center.y)*impulse.x);
    if (body->shapeList) { const float a=invI*c; body->angularVelocity = w + a; } else { const float a=invI*c; body->angularVelocity = w + a; }
}
inline void applyVehiclePhysicImpulseL(b2Body* body, const b2Vec2& impulse, const b2Vec2& point)
{
    VehiclePhysicBodyFields& data = *reinterpret_cast<VehiclePhysicBodyFields*>(body);
    if (data.flags & 8) wakeVehiclePhysicBody(body);
    const float im = data.inverseMass;
    body->linearVelocity.x += im*impulse.x;
    body->linearVelocity.y += im*impulse.y;
    const float w = body->angularVelocity; const float invI = data.inverseInertia;
    impulseLoaded: ;
    // Hint (no code): identical arms keep w/invI out of TER, so each copy preloads them
    // after the linear update and cross-jumping shares only the angular tail, as retail.
    // Named cross/product locals give retail operand order (invI*c, w+a) via SSA numbering.
    const float c=((point.x-data.center.x)*impulse.y - (point.y-data.center.y)*impulse.x);
    const float a=invI*c; body->angularVelocity = w + a;
}
// Hint: linear update through the same view as inverseInertia, so sched2 can hoist the invI load
// above the linearVelocity.y store (distinct fields of one struct), as retail does in the nonDrive left impulse.
inline void applyVehiclePhysicImpulseM(b2Body* body, const b2Vec2& impulse, const b2Vec2& point)
{
    VehiclePhysicBodyFields& data = *reinterpret_cast<VehiclePhysicBodyFields*>(body);
    if (data.flags & 8) wakeVehiclePhysicBody(body);
    const float im = data.inverseMass;
    data.linearVelocity.x += im*impulse.x;
    data.linearVelocity.y += im*impulse.y;
    const float w = body->angularVelocity; const float invI = data.inverseInertia;
    impulseLoaded: ;
    // Hint (no code): identical arms keep w/invI out of TER, so each copy preloads them
    // after the linear update and cross-jumping shares only the angular tail, as retail.
    // Named cross/product locals give retail operand order (invI*c, w+a) via SSA numbering.
    const float c=((point.x-data.center.x)*impulse.y - (point.y-data.center.y)*impulse.x);
    const float a=invI*c; body->angularVelocity = w + a;
}
struct VehiclePhysicTarget { b2Body* p; };
}

#if defined(__APPLE__)
// iPad 1.0.0 (0x4b3d0): one wheel spring (mass, position, velocity) under
// gravity; the iPad keeps this inline member out of line.
struct VehicleSpring {
    float mass;
    float position;
    float velocity;
    void step(float elapsed, float stiffness, float damping)
    {
        const float acceleration = -(stiffness * position) / mass - velocity * damping - 9.8f;
        velocity = velocity + acceleration * elapsed;
        position = position + elapsed * velocity;
    }
};
#endif

#if defined(__APPLE__)
// 0x4b704: Irrlicht's two-argument CMatrix4::transformVect, out of line on the iPad.
static void transformVehicleWheel(const irr::core::matrix4& m, irr::core::vector3d<float>& out,
    const irr::core::vector3d<float>& in) __attribute__((noinline));
static void transformVehicleWheel(const irr::core::matrix4& m, irr::core::vector3d<float>& out,
    const irr::core::vector3d<float>& in)
{
    out.X = in.X * m[0] + in.Y * m[4] + in.Z * m[8] + m[12];
    out.Y = in.X * m[1] + in.Y * m[5] + in.Z * m[9] + m[13];
    out.Z = in.X * m[2] + in.Y * m[6] + in.Z * m[10] + m[14];
}
// 0x4b204: Box2D 2.0.1 b2Body::ApplyForce, out of line on the iPad.
static void applyVehicleForce(b2Body* body, const b2Vec2& force, const b2Vec2& point) __attribute__((noinline));
static void applyVehicleForce(b2Body* body, const b2Vec2& force, const b2Vec2& point)
{
    VehiclePhysicBodyFields& data = *reinterpret_cast<VehiclePhysicBodyFields*>(body);
    if (data.flags & 8)
        wakeVehiclePhysicBody(body);
    vehiclePhysicAddTo(data.force, force);
    data.torque += vehiclePhysicCross(vehiclePhysicSub(point, data.center), force);
}
// 0x4b274: Box2D 2.0.1 b2Body::ApplyImpulse, out of line on the iPad.
static void applyVehicleImpulse(b2Body* body, const b2Vec2& impulse, const b2Vec2& point) __attribute__((noinline));
static void applyVehicleImpulse(b2Body* body, const b2Vec2& impulse, const b2Vec2& point)
{
    VehiclePhysicBodyFields& data = *reinterpret_cast<VehiclePhysicBodyFields*>(body);
    if (data.flags & 8)
        wakeVehiclePhysicBody(body);
    vehiclePhysicAddTo(data.linearVelocity, vehiclePhysicScale(data.inverseMass, impulse));
    data.angularVelocity += data.inverseInertia * vehiclePhysicCross(vehiclePhysicSub(point, data.center), impulse);
}

// Normal Y (float 13 of 35) of a slot, read as a word of the slot array: retail addresses it from the array start.
static inline float slotNormalY(const PhysicInfo* slots, int slot)
{
    return reinterpret_cast<const float*>(slots)[slot * 35 + 13];
}

void Vehicle::UpdatePhysic(float elapsed)
{
    using irr::core::vector3d;
    using irr::core::quaternion;
    using irr::core::clamp;
    using irr::scene::ITimelineController;
    if (!((init716 < 0 && init728 < 0 && init720 > 0 && init724 > 0)
            || (init720 < 0 && init724 < 0 && init716 > 0 && init728 > 0)
            || (init716 < 0 && init724 < 0 && init728 > 0 && init720 > 0)
            || (init720 < 0 && init728 < 0 && init724 > 0 && init716 > 0)
            || !(speed > 0.01f))
        || init1008 > 0) {
        init1008 += elapsed * -1000.0f;
        if (init1008 < 0)
            init1008 = 0;
        transformVehicleWheel(sceneNode->getAbsoluteTransformation(), wheelPosition0, *reinterpret_cast<const vector3d<float>*>(&init572));
        transformVehicleWheel(sceneNode->getAbsoluteTransformation(), wheelPosition1, *reinterpret_cast<const vector3d<float>*>(&init584));
        transformVehicleWheel(sceneNode->getAbsoluteTransformation(), wheelPosition2, *reinterpret_cast<const vector3d<float>*>(&init596));
        transformVehicleWheel(sceneNode->getAbsoluteTransformation(), wheelPosition3, *reinterpret_cast<const vector3d<float>*>(&init608));
    }
    if (!rightCollisionBody || !leftCollisionBody)
        return;
    b2Vec2 leftImpulse = *reinterpret_cast<const b2Vec2*>(&leftCollisionBody->transform.rotation[0]);
    b2Vec2 rightImpulse = *reinterpret_cast<const b2Vec2*>(&rightCollisionBody->transform.rotation[0]);
    if (flags344 & 0x800) {
        const b2Vec2 leftVelocity = leftCollisionBody->linearVelocity;
        const b2Vec2 rightVelocity = rightCollisionBody->linearVelocity;
        const float leftScale = -vehiclePhysicDot(leftVelocity, leftImpulse) * mass / 3.0f;
        leftImpulse.x *= leftScale;
        leftImpulse.y *= leftScale;
        const float rightScale = -vehiclePhysicDot(rightVelocity, rightImpulse) * mass / 3.0f;
        rightImpulse.x *= rightScale;
        rightImpulse.y *= rightScale;
    } else {
        const b2Vec2 leftVelocity = leftCollisionBody->linearVelocity;
        const b2Vec2 rightVelocity = rightCollisionBody->linearVelocity;
        const float leftScale = -vehiclePhysicDot(leftVelocity, leftImpulse) * clamp(0.1f, 0.01f, 1.0f) * mass / 3.0f;
        leftImpulse.x *= leftScale;
        leftImpulse.y *= leftScale;
        const float rightScale = -vehiclePhysicDot(rightVelocity, rightImpulse) * clamp(0.15f, 0.01f, 1.0f) * mass / 3.0f;
        rightImpulse.x *= rightScale;
        rightImpulse.y *= rightScale;
    }
    if (!(flags344 & 0x800)) {
        const float threshold = skidThreshold;
        const float m = mass;
        const float length = vehiclePhysicDot(rightImpulse, rightImpulse);
        const float inverse = 1000.0f / m;
        const float stopLimit = threshold * 15000.0f;
        const float skidLimit = threshold * 20000.0f;
        const float energy = length * inverse;
        const float measure = inverse * energy;
         if (skidAmount > 0) {
            skidAmount += elapsed;
            if (skidAmount > 1)
                skidAmount = 1;
            const float friction = threshold * 0.3f * m / 1000.0f;
            // The one-word struct keeps the value in a named register ahead of the products (operand order).
            const VehiclePhysicWord kept = {1 - skidAmount};
            const float remaining = kept.v;
             const float leftScale = remaining + friction * skidAmount;
            leftImpulse.x *= leftScale;
            leftImpulse.y *= leftScale;
            const float rightScale = remaining + friction * 0.25f * skidAmount;
            rightImpulse.x *= rightScale;
            rightImpulse.y *= rightScale;
            if (stopLimit > measure) {
                skidAmount = 0;
                if (driver == reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(PlayerTest::GetPlayer())))
                    PlayerTest::GetPlayer()->driftFinished();
            }
        } else {
            // Plain skid thresholds; the labels keep retail's block order.
            float amount;
            if (skidLimit < measure)
                goto skidding;
            {
                const float fullLimit = threshold * 5000.0f;
                if (!(measure > fullLimit))
                    goto skidDone;
            }
            if (flags344 & 2)
                goto fullSkid;
            goto skidDone;
        skidding:
            if (flags344 & 2)
                goto fullSkid;
            amount = 0.5f;
            goto storeSkid;
        fullSkid:
            amount = 1.0f;
        storeSkid:
            skidAmount = amount;
        skidDone:;
         }
    }
    b2Vec2 dragVelocity;
    if (init389 && speed > 0.05f)
        dragVelocity = rightCollisionBody->linearVelocity;
    else
        dragVelocity = b2Vec2(0, 0);
    const float dragLength = sqrtf(vehiclePhysicDot(dragVelocity, dragVelocity));
    if (dragLength != 0) {
        const float scale = init184 / dragLength;
        dragVelocity.x *= scale;
        dragVelocity.y *= scale;
    }
    const float gain = init392 + init392;
    const b2Vec2 heading(rightCollisionBody->transform.rotation[2], rightCollisionBody->transform.rotation[3]);
    b2Vec2 driveForce(-heading.x * gain, -heading.y * gain);
     vector3d<float> normal = (unknown24->info[1].vector48 + unknown24->info[2].vector48
        + unknown24->info[3].vector48 + unknown24->info[4].vector48) / 4.0f;
    normal.normalize();
    const float weight = normal.X * 0.0f + normal.Y * 0.0f + (float)mass * 9.8f * normal.Z;
    normal = normal * weight;
    if (!(unknown511 & 1) && !(flags344 & 0x20)) {
        if (flags344 & 0x800) {
            if (unknown509 || unknown508 || unknown507 || unknown506) {
                const float healthRatio = (float)health / (float)maxHealth;
                float limit;
                if (healthRatio > 0.5f)
                    limit = unknown776;
                else if (healthRatio < 0.15f)
                    limit = unknown776 * 0.15f * 2;
                else
                    limit = healthRatio * unknown776 * 2;
            float maximum = limit;
                if (flags344 & 0x10000000) {
                    if (PlayerTest::GetPlayer()->getVehicle()) {
                        maximum = (float)((double)maximum * ((double)turnAmount * -0.7 + 1.0));
                        const vector3d<float> difference = PlayerTest::GetPlayer()->getVehicle()->GetPosition() - GetPosition();
                        maximum += maximum * clamp(difference.dotProduct(GetFront()) / 4500.0f, -1.0f, 1.0f) * 0.67f;
                    }
                }
                if (unknown24->info[0].unknown0 == PhysicAttributes::MATERIAL_TYPE_WATER) {
                    if (speed > 5) {
                        dragVelocity = rightCollisionBody->linearVelocity;
                        const float length = sqrtf(vehiclePhysicDot(dragVelocity, dragVelocity));
                        if (length > 0) {
                            const float scale = init184 * 5.0f / length;
                            dragVelocity.x *= scale;
                            dragVelocity.y *= scale;
                        }
                    }
                    maximum = clamp(maximum, 0.0f, 5.0f);
                }
                if (speed < maximum)
                    goto forceDone;
                if (init392 < 0)
                    goto forceDone;
                driveForce = b2Vec2(0, 0);
            forceDone:
                  applyVehicleForce(rightCollisionBody, vehiclePhysicSub(driveForce, dragVelocity), rightCollisionBody->GetXForm().position);
                applyVehicleImpulse(rightCollisionBody, rightImpulse, rightCollisionBody->GetXForm().position);
                applyVehicleImpulse(leftCollisionBody, leftImpulse, leftCollisionBody->GetXForm().position);
            }
        } else if (unknown509 || unknown508 || unknown507 || unknown506) {
            const float healthRatio = (float)health / (float)maxHealth;
            float limit;
            if (healthRatio > 0.5f)
                limit = unknown188;
            else if (healthRatio < 0.15f)
                limit = unknown188 * 0.15f * 2;
            else
                limit = healthRatio * unknown188 * 2;
            float maximum = limit;
            if (unknown24->info[0].unknown0 == PhysicAttributes::MATERIAL_TYPE_WATER) {
                if (speed > 5) {
                    dragVelocity = rightCollisionBody->linearVelocity;
                    const float length = sqrtf(vehiclePhysicDot(dragVelocity, dragVelocity));
                    if (length > 0) {
                        const float scale = init184 * 5.0f / length;
                        dragVelocity.x *= scale;
                        dragVelocity.y *= scale;
                    }
                }
                maximum = clamp(maximum, 0.0f, 5.0f);
            }
            if (speed < maximum)
                goto forceReady;
            driveForce = b2Vec2(0, 0);
        forceReady:
             applyVehicleForce(rightCollisionBody, vehiclePhysicSub(driveForce, dragVelocity), rightCollisionBody->GetXForm().position);
            applyVehicleImpulse(rightCollisionBody, rightImpulse, rightCollisionBody->GetXForm().position);
            applyVehicleImpulse(leftCollisionBody, leftImpulse, leftCollisionBody->GetXForm().position);
        }
    }
    if (unknown511 & 1) {
        int contacts = unknown506;
        if (unknown507)
            ++contacts;
        if (unknown508)
            ++contacts;
        if (unknown509)
            ++contacts;
        // Both factors are the same clamp, written out twice as retail tests it.
        const VehiclePhysicWord step = {elapsed};
        float linearFactor = step.v * (contacts * 0.25f) * -1.5f + 1.0f;
        float angularFactor;
        if (linearFactor < 1.0f) {
            if (linearFactor < 0.0f)
                angularFactor = 0.0f;
            else
                angularFactor = linearFactor;
        } else {
            angularFactor = 1.0f;
        }
        if (linearFactor < 1.0f) {
            if (linearFactor < 0.0f)
                linearFactor = 0.0f;
        } else {
            linearFactor = 1.0f;
        }
        // Stored through the body view: the second product then keeps the factor as first operand.
        reinterpret_cast<VehiclePhysicBodyFields*>(leftCollisionBody)->linearVelocity
            = vehiclePhysicScale(linearFactor, leftCollisionBody->linearVelocity);
          leftCollisionBody->angularVelocity *= angularFactor;
        reinterpret_cast<VehiclePhysicBodyFields*>(rightCollisionBody)->linearVelocity
            = vehiclePhysicScale(linearFactor, rightCollisionBody->linearVelocity);
          rightCollisionBody->angularVelocity *= angularFactor;
        if (vehiclePhysicDot(leftCollisionBody->linearVelocity, leftCollisionBody->linearVelocity) + leftCollisionBody->angularVelocity < 0.001f) {
            Stop();
            unknown511 = 0;
        }
    }
    // The cliff impulses of the two right wheels start from the left body's velocity, as in retail.
    if (unknown24->info[1].unknown0 == PhysicAttributes::MATERIAL_TYPE_CLIFF && unknown506)
        leftCollisionBody->linearVelocity = b2Vec2(leftCollisionBody->linearVelocity.x + unknown24->info[1].vector48.X,
            leftCollisionBody->linearVelocity.y + slotNormalY(unknown24->info, 1));
    if (unknown24->info[2].unknown0 == PhysicAttributes::MATERIAL_TYPE_CLIFF && unknown507)
        leftCollisionBody->linearVelocity = b2Vec2(leftCollisionBody->linearVelocity.x + unknown24->info[2].vector48.X,
            leftCollisionBody->linearVelocity.y + slotNormalY(unknown24->info, 2));
    if (unknown24->info[3].unknown0 == PhysicAttributes::MATERIAL_TYPE_CLIFF && unknown508)
        rightCollisionBody->linearVelocity = b2Vec2(leftCollisionBody->linearVelocity.x + unknown24->info[3].vector48.X,
            leftCollisionBody->linearVelocity.y + slotNormalY(unknown24->info, 3));
    if (unknown24->info[4].unknown0 == PhysicAttributes::MATERIAL_TYPE_CLIFF && unknown509)
        rightCollisionBody->linearVelocity = b2Vec2(leftCollisionBody->linearVelocity.x + unknown24->info[4].vector48.X,
            leftCollisionBody->linearVelocity.y + slotNormalY(unknown24->info, 4));
     if (!(unknown511 & 1)) {
        float steer = turnAmount;
        if (!(flags344 & 0x800)) {
            if (steer == 0)
                steer = 0;
            else if (steer != 1)
                steer = (float)__builtin_pow((double)steer, (double)1.6180340051651f);
        }
        // Float view of the steering-limit bytes at Android offset 176.
        const float steeringLimit = *reinterpret_cast<const float*>(&init176);
        const float turn = steeringLimit * 0.01745329238474369f * steer * (turnLeft ? 1.0f : -1.0f)
            * (1.0f - speed / unknown188 * init232) * init236;
        b2Body* const target = leftCollisionBody;
        target->SetXForm(b2Mul(collisionBody->GetXForm(),
            b2Vec2((init572 + init584) * 0.5f / 100.0f, (init576 + init588) * 0.5f / 100.0f)), atan2f(collisionBody->GetXForm().rotation[1], collisionBody->GetXForm().rotation[0]) - turn);
    }
    const vector3d<float> delta(unknown116 - init104, unknown120 - init108, unknown124 - init112);
    float acceleration = delta.dotProduct(LevelObject::GetFront());
    acceleration = acceleration * LevelObject::GetFront().Z * 100.0f * elapsed;
    const vector3d<float> front = LevelObject::GetFront();
    float projected = unknown116 * front.X + unknown120 * front.Y + unknown124 * front.Z;
    projected = projected * LevelObject::GetFront().Z * 100.0f;
    acceleration = elapsed * -1960.0f + acceleration;
    init732 += acceleration;
    init736 += acceleration;
    init740 += acceleration;
    init744 += acceleration;
    if (init700 < 0 && init712 < 0 && init704 > 0 && init708 > 0) {
        init744 = 0; init732 = 0; init740 = 0; init736 = 0;
    }
    if (init704 < 0 && init708 < 0 && init700 > 0 && init712 > 0) {
        init744 = 0; init732 = 0; init740 = 0; init736 = 0;
    }
    if (init700 < 0 && init708 < 0 && init712 > 0 && init704 > 0) {
        init736 = 0; init744 = 0;
    }
    if (init704 < 0 && init712 < 0 && init708 > 0 && init700 > 0) {
        init732 = 0; init740 = 0;
    }
    const bool onJump = unknown24->IsPositionOnJump(GetPosition());
    if (!init388 && onJump && PlayerTest::GetPlayer()->getVehicle() == this)
        AchievementManager::s_achievementManager->recordOnJump((int)unknown24->jumpFlags);
    init388 = (unsigned char)onJump;
    init652 = unknown24->GetHeight(GetPosition(), 0, false);
    wheelGroundHeights[0] = unknown506 && unknown24->info[1].heightmap
        ? unknown24->GetHeight(wheelPosition0, 1, false)
        : unknown24->GetHeightFrom(0, wheelPosition0, 1);
    wheelGroundHeights[1] = unknown507 && unknown24->info[2].heightmap
        ? unknown24->GetHeight(wheelPosition1, 2, false)
        : unknown24->GetHeightFrom(0, wheelPosition1, 2);
    wheelGroundHeights[2] = unknown508 && unknown24->info[3].heightmap
        ? unknown24->GetHeight(wheelPosition2, 3, false)
        : unknown24->GetHeightFrom(0, wheelPosition2, 3);
    wheelGroundHeights[3] = unknown509 && unknown24->info[4].heightmap
        ? unknown24->GetHeight(wheelPosition3, 4, false)
        : unknown24->GetHeightFrom(0, wheelPosition3, 4);
    init700 = (wheelGroundHeights[0] - wheelPosition0.Z) * unknown24->info[1].vector48.Z;
    init704 = (wheelGroundHeights[1] - wheelPosition1.Z) * unknown24->info[2].vector48.Z;
    init708 = (wheelGroundHeights[2] - wheelPosition2.Z) * unknown24->info[3].vector48.Z;
    init712 = (wheelGroundHeights[3] - wheelPosition3.Z) * unknown24->info[4].vector48.Z;
    unknown506 = false;
    unknown507 = false;
    unknown508 = false;
    unknown509 = false;
    init700 = clamp(init700, -init220, init216);
    init704 = clamp(init704, -init220, init216);
    init708 = clamp(init708, -init220, init216);
    init712 = clamp(init712, -init220, init216);
    if (init652 < GetPosition().Z + (float)static_cast<unsigned int>(init228) || unknown505) {
        wheelPosition0.Z += elapsed * init732;
        wheelPosition1.Z += elapsed * init736;
        wheelPosition2.Z += elapsed * init740;
        wheelPosition3.Z += elapsed * init744;
    }
    if (wheelPosition0.Z < wheelGroundHeights[0]) {
        wheelPosition0.Z = wheelGroundHeights[0];
        init732 = projected;
    }
    if (wheelPosition2.Z < wheelGroundHeights[2]) {
        wheelPosition2.Z = wheelGroundHeights[2];
        init740 = projected;
    }
    if (wheelPosition1.Z < wheelGroundHeights[1]) {
        wheelPosition1.Z = wheelGroundHeights[1];
        init736 = projected;
    }
    if (wheelPosition3.Z < wheelGroundHeights[3]) {
        wheelPosition3.Z = wheelGroundHeights[3];
        init744 = projected;
    }
    if (wheelPosition0.Z <= wheelGroundHeights[0] + 1)
        unknown506 = true;
    if (wheelPosition1.Z <= wheelGroundHeights[1] + 1)
        unknown507 = true;
    if (wheelPosition2.Z <= wheelGroundHeights[2] + 1)
        unknown508 = true;
    if (wheelPosition3.Z <= wheelGroundHeights[3] + 1)
        unknown509 = true;
    if (!unknown506 && !unknown507 && !unknown508 && !unknown509) {
        unknown505 = 1;
    } else if (unknown505) {
        unknown505 = 0;
        if (driver == reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(PlayerTest::GetPlayer())))
            PlayerTest::GetPlayer()->jumpFinished();
    }
    for (int i = 0; i != 4; ++i)
        reinterpret_cast<VehicleSpring*>(init748)[i].step(elapsed, init208 * 1000.0f, init212);
    init748[0].Y -= init700 - init716;
    init748[1].Y -= init704 - init720;
    init748[2].Y -= init712 - init728;
    init748[3].Y -= init708 - init724;
    init748[0].Y = clamp(init748[0].Y, -init220, init216);
    init748[1].Y = clamp(init748[1].Y, -init220, init216);
    init748[2].Y = clamp(init748[2].Y, -init220, init216);
    init748[3].Y = clamp(init748[3].Y, -init220, init216);
    init716 = init700;
    init720 = init704;
    init724 = init708;
    init728 = init712;
    if (flags344 & 2) {
        if (sceneData848 && sceneData852) {
            if (!((double)repairVisualState->block->value20 < 0.35))
                goto lightsDone;
             const quaternion rotation(0, 0, 0);
            vector3d<float> position = rotation * vector3d<float>(sceneOffset856.X, sceneOffset856.Y, sceneOffset856.Z);
            sceneData848->setPosition(position);
            position = rotation * vector3d<float>(sceneOffset868.X, sceneOffset868.Y, sceneOffset868.Z);
            sceneData852->setPosition(position);
            if (unknown132 == 3) {
                lightNodes[0]->setVisible(false);
                lightNodes[1]->setVisible(false);
                lightNodes[2]->setVisible(true);
                lightNodes[3]->setVisible(true);
                ITimelineController* c0 = (*lightNodes[2]->getAnimators().begin())->getTimelineCtrl();
                ITimelineController* c1 = (*lightNodes[3]->getAnimators().begin())->getTimelineCtrl();
                if (c0 && c1) {
                    c0->jumpTo(c0->startTime);
                    c1->jumpTo(c1->startTime);
                    c0->setScale(1);
                    c1->setScale(1);
                }
            } else if (unknown132 == 1) {
                lightNodes[0]->setVisible(true);
                lightNodes[1]->setVisible(true);
                lightNodes[2]->setVisible(false);
                lightNodes[3]->setVisible(false);
                ITimelineController* c0 = (*lightNodes[0]->getAnimators().begin())->getTimelineCtrl();
                ITimelineController* c1 = (*lightNodes[1]->getAnimators().begin())->getTimelineCtrl();
                if (c0 && c1) {
                    c0->jumpTo(c0->startTime);
                    c1->jumpTo(c1->startTime);
                    c0->setScale(1);
                    c1->setScale(1);
                }
            }
        }
    }
    lightsDone:
    if (!(flags344 & 2) && sceneData848 && sceneData852) {
        lightNodes[0]->setVisible(false);
        lightNodes[1]->setVisible(false);
        lightNodes[2]->setVisible(false);
        lightNodes[3]->setVisible(false);
        ITimelineController* c0 = (*lightNodes[0]->getAnimators().begin())->getTimelineCtrl();
        ITimelineController* c1 = (*lightNodes[1]->getAnimators().begin())->getTimelineCtrl();
        ITimelineController* c2 = (*lightNodes[2]->getAnimators().begin())->getTimelineCtrl();
        ITimelineController* c3 = (*lightNodes[3]->getAnimators().begin())->getTimelineCtrl();
        if (c0 && c1 && c2 && c3) {
            c0->jumpTo(c0->startTime);
            c1->jumpTo(c1->startTime);
            c0->setScale(0);
            c1->setScale(0);
            c2->jumpTo(c0->startTime);
            c3->jumpTo(c1->startTime);
            c2->setScale(0);
            c3->setScale(0);
        }
    }
    // Restarts the tyre trails when not skidding or when a rear wheel is off the ground; the labels keep retail's block order.
    if (!(flags344 & 2) && skidAmount <= 0)
        goto lift;
    if (__builtin_expect(unknown509 != 0, 0))
        goto check;
lift:
    {
         if (wheelTrails[0])
            reinterpret_cast<VehiclePhysicTrailView*>(wheelTrails[0])->unknown76 = true;
        if (wheelTrails[1])
            reinterpret_cast<VehiclePhysicTrailView*>(wheelTrails[1])->unknown76 = true;
        if (wheelTrails[2])
            reinterpret_cast<VehiclePhysicTrailView*>(wheelTrails[2])->unknown76 = true;
        if (wheelTrails[3])
            reinterpret_cast<VehiclePhysicTrailView*>(wheelTrails[3])->unknown76 = true;
    }
    goto trailsDone;
check:
    if (!unknown508)
        goto lift;
trailsDone:
    if (unknown240 == 3 && (flags344 & 0x8000000)) {
        if (*static_cast<const unsigned int*>(pooledNode884->getVisibility()) == 0) {
            GS3DStuff::SetMaterialFlag(pooledNode884, static_cast<irr::video::E_MATERIAL_FLAG>(0x200), false);
            GS3DStuff::SetMaterialFlag(pooledNode884, irr::video::MaterialFlag2, false);
            GS3DStuff::SetMaterialType(pooledNode884, irr::video::MaterialType13);
            pooledNode884->setVisible(true);
            ITimelineController* controller = (*pooledNode884->getAnimators().begin())->getTimelineCtrl();
            if (controller) {
                controller->setLoop(true);
                controller->jumpTo(controller->startTime);
                controller->setScale(1);
            }
        }
    }
    // The int view keeps the flag word from being reused, so it is read again as in retail.
    if (unknown240 == 3 && !(*reinterpret_cast<const int*>(&flags344) & 0x8000000)) {
        pooledNode884->setVisible(false);
        ITimelineController* controller = (*pooledNode884->getAnimators().begin())->getTimelineCtrl();
        if (controller) {
            controller->setLoop(false);
            controller->jumpTo(controller->startTime);
            controller->setScale(0);
        }
    }
}
#else
void Vehicle::UpdatePhysic(float elapsed)
{
    using irr::core::vector3d;
    using irr::core::quaternion;
    using irr::core::matrix4;
    using irr::core::clamp;
    using irr::scene::ITimelineController;
    bool a, b;
    if (!(((a = init716 < 0.0f) && init728<0 && init720>0 && init724>0) ||
          ((b = init720 < 0.0f) && init724<0 && init716>0 && init728>0) ||
          (a && init724<0 && init728>0 && init720>0) ||
          (b && init728<0 && init724>0 && init716>0) || !(speed>0.01f)) || init1008>0) {
        init1008 += elapsed * -1000.0f;
        if (init1008 < 0) init1008=0;
        const matrix4& wheelTransform0=sceneNode->getAbsoluteTransformation();
        wheelPosition0.X=init572*wheelTransform0[0]+init576*wheelTransform0[4]+init580*wheelTransform0[8]+wheelTransform0[12];
        wheelPosition0.Y=init572*wheelTransform0[1]+init576*wheelTransform0[5]+init580*wheelTransform0[9]+wheelTransform0[13];
        wheelPosition0.Z=init572*wheelTransform0[2]+init576*wheelTransform0[6]+init580*wheelTransform0[10]+wheelTransform0[14];
        const matrix4& wheelTransform1=sceneNode->getAbsoluteTransformation();
        wheelPosition1.X=init584*wheelTransform1[0]+init588*wheelTransform1[4]+init592*wheelTransform1[8]+wheelTransform1[12];
        wheelPosition1.Y=init584*wheelTransform1[1]+init588*wheelTransform1[5]+init592*wheelTransform1[9]+wheelTransform1[13];
        wheelPosition1.Z=init584*wheelTransform1[2]+init588*wheelTransform1[6]+init592*wheelTransform1[10]+wheelTransform1[14];
        const matrix4& wheelTransform2=sceneNode->getAbsoluteTransformation();
        wheelPosition2.X=init596*wheelTransform2[0]+init600*wheelTransform2[4]+init604*wheelTransform2[8]+wheelTransform2[12];
        wheelPosition2.Y=init596*wheelTransform2[1]+init600*wheelTransform2[5]+init604*wheelTransform2[9]+wheelTransform2[13];
        wheelPosition2.Z=init596*wheelTransform2[2]+init600*wheelTransform2[6]+init604*wheelTransform2[10]+wheelTransform2[14];
        const matrix4& wheelTransform3=sceneNode->getAbsoluteTransformation();
        wheelPosition3.X=init608*wheelTransform3[0]+init612*wheelTransform3[4]+init616*wheelTransform3[8]+wheelTransform3[12];
        wheelPosition3.Y=init608*wheelTransform3[1]+init612*wheelTransform3[5]+init616*wheelTransform3[9]+wheelTransform3[13];
        wheelPosition3.Z=init608*wheelTransform3[2]+init612*wheelTransform3[6]+init616*wheelTransform3[10]+wheelTransform3[14];
    }
    if (!rightCollisionBody || !leftCollisionBody) return;
    // Hint (no code): aggregates declared up front in this order fix the SRA spill-slot order (higher DECL_UID first).
    struct InfoRef { PhysicInfo* p; } info0, info2;
    b2Vec2 leftImpulse,rightImpulse;
    b2Vec2 leftVelocity,rightVelocity;
    b2Vec2 dragVelocity;
    VehiclePhysicTarget tb0;
    VehiclePhysicWord nLY,nRY,nLX,nRX;
    b2Vec2 driveForce;
    nLY=*reinterpret_cast<const VehiclePhysicWord*>(&leftCollisionBody->transform.rotation[1]);
    nLX=*reinterpret_cast<const VehiclePhysicWord*>(&leftCollisionBody->transform.rotation[0]);
    nRY=*reinterpret_cast<const VehiclePhysicWord*>(&rightCollisionBody->transform.rotation[1]);
    nRX=*reinterpret_cast<const VehiclePhysicWord*>(&rightCollisionBody->transform.rotation[0]);
    const float leftNormalY=nLY.v, rightNormalY=nRY.v, leftNormalX=nLX.v, rightNormalX=nRX.v;
    b2Vec2 pivot;
    if (flags344 & 0x800) {
        const float m=(float)mass;
        const float l=-(leftNormalX*leftCollisionBody->linearVelocity.x+leftNormalY*leftCollisionBody->linearVelocity.y)*m/3.0f;
        leftImpulse=b2Vec2(l*leftNormalX,l*leftNormalY);
        const VehiclePhysicWord mw={m}; const float r=mw.v*-(rightNormalX*rightCollisionBody->linearVelocity.x+rightNormalY*rightCollisionBody->linearVelocity.y)/3.0f;
        rightImpulse=b2Vec2(r*rightNormalX,r*rightNormalY);
    } else {
        leftVelocity=leftCollisionBody->linearVelocity;
        rightVelocity=rightCollisionBody->linearVelocity;
        const float lf=clamp(0.1f,0.01f,1.0f);
        const float l=-(leftVelocity.x*leftNormalX+leftVelocity.y*leftNormalY)*lf*(float)mass/3.0f;
        leftImpulse=b2Vec2(l*leftNormalX,l*leftNormalY);
        const float rf=clamp(0.15f,0.01f,1.0f);
        const float r=-(rightVelocity.x*rightNormalX+rightVelocity.y*rightNormalY)*rf*(float)mass/3.0f;
        rightImpulse=b2Vec2(r*rightNormalX,r*rightNormalY);
        const float m=(float)mass;
        // Hint: one load of skidThreshold (retail keeps the value in r9; a member read would be reloaded after the skidAmount stores).
        const float thr=skidThreshold;
        const unsigned int fl=flags344;
        const float inv=1000.0f/m;
        // Hint: named limit gives retail's fcmpgt(limit, measure) operand order.
        const float stopLimit=thr*15000.0f;
        // Hint: named before the measure so its lower SSA version keeps retail fcmplt(limit, measure).
        const float skidLimit=thr*20000.0f;
        const float sm0=(rightImpulse.x*rightImpulse.x+rightImpulse.y*rightImpulse.y)*inv; const float skidMeasure=inv*sm0;
        if (skidAmount>0) {
            skidAmount += elapsed;
            if (skidAmount>1) skidAmount=1;
            const float friction=m*(thr*0.3f)/1000.0f;
            const float f4=friction*0.25f;
            const VehiclePhysicWord remaining={1.0f-skidAmount};
            const float ls=remaining.v+friction*skidAmount;
            leftImpulse.x*=ls;leftImpulse.y*=ls;
            const float rs=remaining.v+f4*skidAmount;
            rightImpulse.x*=rs;rightImpulse.y*=rs;
            if (stopLimit>skidMeasure) {
                skidAmount=0;
                if(driver==reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(PlayerTest::GetPlayer())))
                    PlayerTest::GetPlayer()->driftFinished();
            }
        } else {
            // Hint: single skidAmount store after a join: the 648 offset pseudo dies at the skid branch, gets
            // r7 before friction (global priority), mass spills to sp+20 and the 1.0 arms cross-jump, as retail.
            float v;
            if (skidLimit < skidMeasure) goto skidLow;
            if(({ const float l3=thr*5000.0f; skidMeasure>l3; }) && (fl&2)) goto skidOne;
            goto skidKept;
            skidLow: if (flags344&2) goto skidOne; v=0.5f; goto skidStore;
            skidOne: v=1.0f;
            skidStore: skidAmount=v;
            skidKept: ;
        }
    }
    if (init389 && speed>0.05f) dragVelocity=rightCollisionBody->linearVelocity;
    else dragVelocity=b2Vec2(0,0);
    const float dragLength=sqrtf(dragVelocity.x*dragVelocity.x+dragVelocity.y*dragVelocity.y);
    if (dragLength!=0) {
        const float scale=init184/dragLength;
        dragVelocity.x*=scale;dragVelocity.y*=scale;
    }
    // Hint (no code): a complex local is renamed into SSA late, so the negated rotation
    // loads are not forwarded past the gain libcall (retail loads them first).
    __complex__ float driveDir;
    __real__ driveDir=-rightCollisionBody->transform.rotation[2];
    __imag__ driveDir=-rightCollisionBody->transform.rotation[3];
    const float driveGain=__aeabi_fadd(init392,init392);
    // Hint: the drive force is zeroed in place (not copied) so its PHI shares driveForce's spill slots.
    driveForce.x=__aeabi_fmul(__real__ driveDir,driveGain);
    driveForce.y=__aeabi_fmul(__imag__ driveDir,driveGain);
    // Hint (no code): tree sinking stops after moving the last statement of a block;
    // the gravity step (sunk to its use) is that statement, so the drive products stay here.
    const float gravityStep=elapsed*-1960.0f;
    // Hint (no code): an unused user label ends the block so gravityStep stays its last statement.
    driveForceDone: ;
    info0.p=&unknown24->info[2]; info2=info0;
    vector3d<float> normal=(unknown24->info[1].vector48+info2.p->vector48+unknown24->info[3].vector48+unknown24->info[4].vector48)*0.25f;
    normal.normalize();
    const float massF=(float)mass;
    const VehiclePhysicWord weight={massF*9.800000190734863f}; // Hint (no code): sunk instead of the conversion
    // Hint (no code): unused label ends the block so the mass conversion is expanded before the normal loads.
    massDone: ;
    const float forceScalar=normal.X*0+normal.Y*0+weight.v*normal.Z;
    normal=normal*forceScalar;
    // Hint: retail places the stop-drag arm out of line.
    // Retail re-tests the stop-drag flag after the drive bodies (their calls may change it).
    if (!__builtin_expect(unknown511&1, 0) && !(flags344&0x20)) {
        float range; // Hint: drive-scope slot (retail frame order: range before the per-body limits)
        if(flags344&0x800) {
        // Hint (no code): dead test, DOM folds it; its 1% edge warms the 0x800-clear chain into the second trace round.
            if (__builtin_expect(({ struct L { int k; } u = { (flags344&0x800)!=0 }; L t = u; t.k == 0; }), 0)) goto nonDriveChain;
            // Hint: retail keeps the drive body out of line (each wheel test predicted false).
            if(__builtin_expect(unknown509,0)||__builtin_expect(unknown508,0)||(unknown507&&({ { struct Z { int k; } zu = { 1 }; Z zt = zu; if (zt.k < 0) goto mvDoneA; } true; }))||(({ struct L { int k; } u = { -(int)*reinterpret_cast<const unsigned char*>(&unknown506) }; L t = u; t.k < 0; })&&({ { struct Z { int k; } zu = { 1 }; Z zt = zu; if (zt.k < 0) goto mvDoneA; } true; }))) {
            // Hint: `-k < 0` (k = unknown506 in {0,1}) is the same test; the opcode heuristic gives the body 21%,
            // so the 506 edge prefers the join in connect_traces (retail keeps the 0x800 body out of line).
            {

                float maximum;
                // Hint: retail keeps the healthRatio>0.5 arm out of line in both drive bodies.
                // Hint: the value joins in a register; the stack store follows the join (retail).
                                
                { const float healthRatio=(float)health/(float)maxHealth; float mv;
                if(({ struct H { int k; } hu = { healthRatio>0.5f }; H ht = hu; ht.k == 1; }))mv=unknown776;
                else { __builtin_prefetch(this); /* named: copy on the healthRatio arm, 0.15 arm inline */ if(({ struct H { int k; } hu = { healthRatio<0.15f }; H ht = hu; ht.k == 1; })) { mv=0.15f*unknown776; mv=mv+mv; } else { __builtin_prefetch(this); mv=healthRatio*unknown776; mv=mv+mv; } }
                maximum=mv; }
                mvDoneA: ;
                if(flags344&0x10000000) {
                    if(PlayerTest::GetPlayer()->getVehicle()) {
                        maximum=(float)((double)maximum*((double)turnAmount*-0.7+1.0));
                        const vector3d<float> diff=PlayerTest::GetPlayer()->getVehicle()->GetPosition()-GetPosition();
                        range=diff.dotProduct(GetFront())/4500.0f; // retail pool word 0x458ca000
                        maximum+=maximum*clamp(range,-1.0f,1.0f)*0.6700000166893005f;
                    }
                }
                if(unknown24->info[0].unknown0==PhysicAttributes::MATERIAL_TYPE_WATER) {
                    { struct Z { int k; } zu = { 1 }; Z zt = zu; if (zt.k == 2) goto speedDoneA; } if(speed>5) {
                        dragVelocity=rightCollisionBody->linearVelocity;
                        const float square=dragVelocity.x*dragVelocity.x+dragVelocity.y*dragVelocity.y;
                        if(sqrtf(square)>0) {
                            const float factor=5.0f*init184/sqrtf(square);
                            dragVelocity.x*=factor;dragVelocity.y*=factor;
                        }
                    }
                    speedDoneA: maximum=clamp(maximum,0.0f,5.0f);
                }
                if(!(speed<maximum)) { if(init392<0) goto zeroDone; driveForce.x=0; driveForce.y=0; } zeroDone: ;
                applyVehiclePhysicForceT(rightCollisionBody,b2Vec2(driveForce.x-dragVelocity.x,driveForce.y-dragVelocity.y),rightCollisionBody->GetXForm().position);
                applyVehiclePhysicImpulseL(rightCollisionBody,rightImpulse,rightCollisionBody->GetXForm().position);
                applyVehiclePhysicImpulseL(leftCollisionBody,leftImpulse,leftCollisionBody->GetXForm().position);
            }
                        }
        } else {
        __builtin_prefetch(this);
        { struct Z { int k; } zu = { 1 }; Z zt = zu; if (zt.k < 0) goto driveJoin; }
        { struct Z { int k; } zu = { 1 }; Z zt = zu; if (zt.k < 0) goto mvDoneB; }
        nonDriveChain:
        // Hint: retail runs the 509/508 tests into the body and leaves 507/506 for a later trace.
        if (({ struct L { int k; } u = { -(int)*reinterpret_cast<const unsigned char*>(&unknown509) }; L t = u; t.k < 0; })) goto bodyB;
        __builtin_prefetch(this);
        if (({ struct L { int k; } u = { unknown508 == 0 }; L t = u; t.k == 1; })) goto test507B;
        __builtin_prefetch(this); goto bodyB;
        test507B:
        if (({ struct L { int k; } u = { -(int)*reinterpret_cast<const unsigned char*>(&unknown507) }; L t = u; t.k < 0; })) { { struct Z { int k; } zu = { 1 }; Z zt = zu; if (zt.k == 2) goto mvDoneB; } { struct Z { int k; } zu = { 1 }; Z zt = zu; if (zt.k < 0) goto mvDoneB; } goto bodyB; }
        if(__builtin_expect(unknown506,0)) {
            bodyB: {

                float maximum;
                // Hint: the value joins in a register; the stack store follows the join (retail).
                
                { const float healthRatio=(float)health/(float)maxHealth; float mv;
                if(({ struct H { int k; } hu = { healthRatio>0.5f }; H ht = hu; ht.k == 1; }))mv=unknown188;
                else { __builtin_prefetch(this); /* named: copy on the healthRatio arm, 0.15 arm inline */ const float ratio=({ struct H { int k; } hu = { healthRatio<0.15f }; H ht = hu; ht.k == 1; })?0.15f:({ __builtin_prefetch(this); healthRatio; }); mv=ratio*unknown188; mv=mv+mv; }
                maximum=mv; }
                mvDoneB: ;
                { struct Z { const void* k; } zu = { this }; Z zt = zu; if (zt.k == 0) goto waterDoneB; }
                if(unknown24->info[0].unknown0==PhysicAttributes::MATERIAL_TYPE_WATER) {
                    if(speed>5) {
                        dragVelocity=rightCollisionBody->linearVelocity;
                        const float square=dragVelocity.x*dragVelocity.x+dragVelocity.y*dragVelocity.y;
                        if(sqrtf(square)>0) {
                            const float factor=5.0f*init184/sqrtf(square);
                            dragVelocity.x*=factor;dragVelocity.y*=factor;
                        }
                    }
                    maximum=clamp(maximum,0.0f,5.0f);
                }
                waterDoneB: if(!(speed<maximum)){ driveForce.x=0; driveForce.y=0; }
                applyVehiclePhysicForceT(rightCollisionBody,b2Vec2(driveForce.x-dragVelocity.x,driveForce.y-dragVelocity.y),rightCollisionBody->GetXForm().position);
                applyVehiclePhysicImpulseL(rightCollisionBody,rightImpulse,rightCollisionBody->GetXForm().position);
                applyVehiclePhysicImpulseM(leftCollisionBody,leftImpulse,leftCollisionBody->GetXForm().position);
            }
                    }
        }
    }
    driveJoin: ;
    // Hint: the re-test arm is the drive tail's fallthrough (retail places stop-drag right after it).
    if (__builtin_expect(unknown511&1, 1)) {
stopDrag:
        int contacts=(int)unknown506;
        if(unknown507)++contacts;if(unknown508)++contacts;if(unknown509)++contacts;
        // Hint: high bound first; the repeated tests are retail's dead re-compares.
        const VehiclePhysicWord ew={elapsed}; const float v=ew.v*((float)contacts*0.25f)*-1.5f+1.0f; float factorA, factor;
        // Hint: pre-threaded low arm (retail threads v<0 straight to both zeros).
        struct Z { int k; } zu = { 1 }; Z zt = zu; if (zt.k == 2) goto factorDone; if(v<1.0f){ if(v<0.0f){ factorA=0.0f; factor=0.0f; goto factorDone; } factor=v; } else factor=1.0f;
        factorA=(v<1.0f)?((v<0.0f)?0.0f:v):1.0f;
        factorDone:
        { b2Body* const lb=leftCollisionBody; const b2Vec2 lv=lb->linearVelocity; (void)__builtin_frob_return_addr(this);
          lb->linearVelocity.y=factor*lv.y; lb->linearVelocity.x=factor*lv.x; }
        leftCollisionBody->angularVelocity*=factorA;
        { b2Body* const rb=rightCollisionBody; const b2Vec2 rv=rb->linearVelocity; (void)__builtin_frob_return_addr(this);
          rb->linearVelocity.y=factor*rv.y; rb->linearVelocity.x=factor*rv.x; }
        // Hint (no code): TER stop keeps the right angular load a separate insn (tied to r0 later),
        // which lengthens the 636-constant pseudo's live range so factor is allocated first (r7).
        { b2Body* const ra=rightCollisionBody; const float aa=ra->angularVelocity; (void)__builtin_frob_return_addr(this);
          ra->angularVelocity=aa*factorA; }
        const float length=leftCollisionBody->linearVelocity.x*leftCollisionBody->linearVelocity.x+leftCollisionBody->linearVelocity.y*leftCollisionBody->linearVelocity.y+leftCollisionBody->angularVelocity;
        if(length<0.001f){Stop();unknown511=0;}
    }
    // Cliff impulses preserve the retail right-body X read from the left body.
    // Hint: bind the velocity by reference so the body pointer is loaded once (no reload after the store).
    // Hint (no code): the unused cliffY labels end the block after the info Y load, so TER cannot sink it
    // into the libcall argument; the info pointer then dies before r0 is set (retail keeps it in r0).
    if(unknown24->info[1].unknown0==PhysicAttributes::MATERIAL_TYPE_CLIFF && unknown506) {
        b2Vec2& v=leftCollisionBody->linearVelocity;
        const float x=unknown24->info[1].vector48.X;
        const float y=unknown24->info[1].vector48.Y;
        cliffY1: ;
        const float sy=v.y+y;
        const float vx=v.x;
        v.y=sy;
        v.x=vx+x;
    }
    if(unknown24->info[2].unknown0==PhysicAttributes::MATERIAL_TYPE_CLIFF && unknown507) {
        b2Vec2& v=leftCollisionBody->linearVelocity;
        const float x=unknown24->info[2].vector48.X;
        const float y=unknown24->info[2].vector48.Y;
        cliffY2: ;
        const float sy=v.y+y;
        const float vx=v.x;
        v.y=sy;
        v.x=vx+x;
    }
    if(unknown24->info[3].unknown0==PhysicAttributes::MATERIAL_TYPE_CLIFF && unknown508) {
        const float x=unknown24->info[3].vector48.X;
        b2Vec2& v=rightCollisionBody->linearVelocity;
        const float y=unknown24->info[3].vector48.Y;
        cliffY3: ;
        const b2Vec2& u=leftCollisionBody->linearVelocity;
        const float vx=u.x;
        v.y=u.y+y;
        v.x=vx+x;
    }
    if(unknown24->info[4].unknown0==PhysicAttributes::MATERIAL_TYPE_CLIFF && unknown509) {
        const float x=unknown24->info[4].vector48.X;
        b2Vec2& v=rightCollisionBody->linearVelocity;
        const float y=unknown24->info[4].vector48.Y;
        cliffY4: ;
        const b2Vec2& u=leftCollisionBody->linearVelocity;
        const float vx=u.x;
        v.y=u.y+y;
        v.x=vx+x;
    }
    float steeringLimit, sign, k232, k236;
    if(!(unknown511&1)) {
        float steer;
        if (__builtin_expect(({ struct L { int k; } u = { 1 }; L t = u; t.k == 0; }), 0)) { if (__builtin_expect(({ struct L { int k; } u = { 1 }; L t = u; t.k == 0; }), 0)) goto signTest; }
        steer=turnAmount;
        if(!(flags344&0x800)) {
            if(steer==0)steer=0;
            else if(steer!=1)steer=powf(steer,1.6180340051651f);
        }
        // Float view of the steering-limit bytes at offset 176.
        signTest:
        steeringLimit=*reinterpret_cast<const float*>(&init176);
        // Hint: statement form (not ?:) gives retail's block order for the sign arms.
        if(turnLeft) sign=1.0f; else sign=-1.0f;
        // Members read before atan2f (call clobber keeps the loads early, as retail spills them).
        const float vs=speed; const float vmax=unknown188; k232=init232; k236=init236;
        tb0.p=leftCollisionBody; const VehiclePhysicTarget tb = tb0; b2Body* const target=tb.p;
        const b2XForm& body=collisionBody->GetXForm();
        const float mx=(init572+init584)*0.5f/100.0f;
        const float my=(init576+init588)*0.5f/100.0f;
        const VehiclePhysicWord vx0={mx*body.rotation[0]+my*body.rotation[2]};
        // Hint (no code): __builtin_frob_return_addr is a call at tree level, so it ends TER of the sums
        // before it; retail computes both pivot components before storing y then x.
        const float py0=mx*body.rotation[1]+my*body.rotation[3]+body.position.y;
        (void)__builtin_frob_return_addr(&pivot);
        const float px0=vx0.v+body.position.x;
        pivot.y=py0;
        pivot.x=px0;
        const float angle=atan2f(body.rotation[1],body.rotation[0]);
        const float turn=(steeringLimit*0.01745329238474369f)*steer*sign*(1.0f-vs/vmax*k232)*k236;
        target->SetXForm(pivot,angle-turn);
    } else { if (__builtin_expect(({ struct L { int k; } u = { 1 }; L t = u; t.k == 0; }), 0)) {  goto signTest; } }
    const vector3d<float> delta(unknown116-init104,unknown120-init108,unknown124-init112);
    float verticalAcceleration=delta.dotProduct(LevelObject::GetFront());
    verticalAcceleration=verticalAcceleration*LevelObject::GetFront().Z*100.0f*elapsed;
    const vector3d<float>& front3=LevelObject::GetFront();
    const float pvDot=unknown116*front3.X+unknown120*front3.Y+unknown124*front3.Z;
    const float projectedVerticalSpeed=pvDot*LevelObject::GetFront().Z*100.0f;
    verticalAcceleration=gravityStep+verticalAcceleration;
    { init732+=verticalAcceleration; const VehiclePhysicWord va={verticalAcceleration};init736+=va.v;init740+=va.v;init744+=va.v; }
    // Hint (no code): dead aggregate tests (folded after SRA) warm the wheel-chain heads so they are laid out in retail order.
    if (__builtin_expect(({ struct L { int k; } u = { 1 }; L t = u; t.k == 0; }), 0)) goto wheelA;
    if (__builtin_expect(({ struct L { int k; } u = { 1 }; L t = u; t.k == 0; }), 0)) goto wheelA;
    if (__builtin_expect(({ struct L { int k; } u = { 1 }; L t = u; t.k == 0; }), 0)) goto wheelA;
    if (__builtin_expect(({ struct L { int k; } u = { 1 }; L t = u; t.k == 0; }), 0)) goto wheelC;
    if (__builtin_expect(({ struct L { int k; } u = { 1 }; L t = u; t.k == 0; }), 0)) goto wheelC;
    if (__builtin_expect(({ struct L { int k; } u = { 1 }; L t = u; t.k == 0; }), 0)) goto wheelD;
    if (init700<0) { wheelA: if (init712<0 && init704>0 && init708>0) {init744=0;init732=0;init740=0;init736=0;} }
    { struct Z { float k; } zu = { 0.0f }; Z zt = zu; if (init704<0 && init708<zt.k) { __builtin_prefetch(this); if (init700>0 && init712>0) {init744=0;init732=0;init740=0;init736=0;} } }
    if (init700<0) { wheelC: if (init708<0 && init712>0 && init704>0) {init736=0;init744=0;} }
    if (init704<0) { wheelD: if (init712<0 && init708>0 && init700>0) {init732=0;init740=0;} }
    const bool onJump=unknown24->IsPositionOnJump(GetPosition());
    if(!init388 && onJump) {
        if(PlayerTest::GetPlayer()->getVehicle()==this)
            AchievementManager::s_achievementManager->recordOnJump((int)unknown24->jumpFlags);
    }
    if (__builtin_expect(({ struct L { int k; } u = { 1 }; L t = u; t.k == 0; }), 0)) goto wheelsH;
    init388=(unsigned char)onJump;
    init652=unknown24->GetHeight(GetPosition(),0,false);
    // Hint: retail keeps each GetHeightFrom arm out of line, jumping back to the shared store.
    wheelGroundHeights[0]=__builtin_expect(unknown506 && unknown24->info[1].heightmap,1)
        ? unknown24->GetHeight(wheelPosition0,1,false)
        : unknown24->GetHeightFrom(0,wheelPosition0,1);
    wheelsH: ;
    wheelGroundHeights[1]=__builtin_expect(unknown507 && unknown24->info[2].heightmap,1)
        ? unknown24->GetHeight(wheelPosition1,2,false)
        : unknown24->GetHeightFrom(0,wheelPosition1,2);
    wheelGroundHeights[2]=__builtin_expect(unknown508 && unknown24->info[3].heightmap,1)
        ? unknown24->GetHeight(wheelPosition2,3,false)
        : unknown24->GetHeightFrom(0,wheelPosition2,3);
    wheelGroundHeights[3]=__builtin_expect(unknown509 && unknown24->info[4].heightmap,1)
        ? unknown24->GetHeight(wheelPosition3,4,false)
        : unknown24->GetHeightFrom(0,wheelPosition3,4);
    init700=(wheelGroundHeights[0]-wheelPosition0.Z)*unknown24->info[1].vector48.Z;
    init704=(wheelGroundHeights[1]-wheelPosition1.Z)*unknown24->info[2].vector48.Z;
    init708=(wheelGroundHeights[2]-wheelPosition2.Z)*unknown24->info[3].vector48.Z;
    init712=(wheelGroundHeights[3]-wheelPosition3.Z)*unknown24->info[4].vector48.Z;
    unknown506=false;unknown507=false;unknown508=false;unknown509=false;
    if (__builtin_expect(({ struct L { int k; } u = { 1 }; L t = u; t.k == 0; }), 0)) goto clampB; if (__builtin_expect(({ struct L { int k; } u = { 1 }; L t = u; t.k == 0; }), 0)) goto clampB;
    init700=clamp(init700,-init220,init216);
    init704=clamp(init704,-init220,init216);
    init708=clamp(init708,-init220,init216);
    init712=clamp(init712,-init220,init216);
    clampB: ;
    if(init652<GetPosition().Z+(float)static_cast<unsigned int>(init228) || unknown505) {
        wheelPosition0.Z+=elapsed*init732;wheelPosition1.Z+=elapsed*init736;
        wheelPosition2.Z+=elapsed*init740;wheelPosition3.Z+=elapsed*init744;
    }
    if(wheelPosition0.Z<wheelGroundHeights[0]){wheelPosition0.Z=wheelGroundHeights[0];init732=projectedVerticalSpeed;}
    if(wheelPosition2.Z<wheelGroundHeights[2]){wheelPosition2.Z=wheelGroundHeights[2];init740=projectedVerticalSpeed;}
    if(wheelPosition1.Z<wheelGroundHeights[1]){wheelPosition1.Z=wheelGroundHeights[1];init736=projectedVerticalSpeed;}
    if(wheelPosition3.Z<wheelGroundHeights[3]){wheelPosition3.Z=wheelGroundHeights[3];init744=projectedVerticalSpeed;}
    if(wheelPosition0.Z<=1+wheelGroundHeights[0])unknown506=true;
    if(wheelPosition1.Z<=1+wheelGroundHeights[1])unknown507=true;
    if(wheelPosition2.Z<=1+wheelGroundHeights[2])unknown508=true;
    if(wheelPosition3.Z<=1+wheelGroundHeights[3]) { unknown509=true; if (__builtin_expect(({ struct L { int k; } u = { 1 }; L t = u; t.k == 0; }), 0)) { if (({ struct L { int k; } u = { 1 }; L t = u; t.k < 0; })) if (({ struct L { int k; } u = { 1 }; L t = u; t.k < 0; })) if (({ struct L { int k; } u = { 1 }; L t = u; t.k < 0; })) goto test505; } }
    else { if (__builtin_expect(({ struct L { int k; } u = { 1 }; L t = u; t.k == 0; }), 0)) { if (({ struct L { int k; } u = { 1 }; L t = u; t.k < 0; })) if (({ struct L { int k; } u = { 1 }; L t = u; t.k < 0; })) if (({ struct L { int k; } u = { 1 }; L t = u; t.k < 0; })) goto test505; } }
    if(!unknown506 && !unknown507) { { struct Z { int k; } zu = { 1 }; Z zt = zu; if (zt.k == 2) goto test505; } if(!unknown508 && !unknown509) { unknown505=1; goto done505; } }
    { test505: if(unknown505) {
        unknown505=0;
        if(driver==reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(PlayerTest::GetPlayer())))
            PlayerTest::GetPlayer()->jumpFinished();
    }
    }
    done505: ;
#if defined(__APPLE__)
    // iPad: each wheel spring steps through an out-of-line helper (0x4b3d0).
    for(int i=0;i!=4;++i)
        reinterpret_cast<VehicleSpring*>(init748)[i].step(elapsed, init208*1000.0f, init212);
#else
    for(int i=0;i!=4;++i) {
        vector3d<float>& spring=init748[i];
        const float acceleration=(-({const float st=1000.0f*init208; st;}) * spring.Y / spring.X - spring.Z*init212)-9.800000190734863f;
        spring.Z+=elapsed*acceleration;
        spring.Y+=elapsed*spring.Z;
    }
#endif
    init748[0].Y-=init700-init716;init748[1].Y-=init704-init720;
    init748[2].Y-=init712-init728;init748[3].Y-=init708-init724;
    if (__builtin_expect(({ struct L { int k; } u = { 1 }; L t = u; t.k == 0; }), 0)) goto clampC;
    init748[0].Y=clamp(init748[0].Y,-init220,init216);
    init748[1].Y=clamp(init748[1].Y,-init220,init216);
    init748[2].Y=clamp(init748[2].Y,-init220,init216);
    clampC: ;
    if (__builtin_expect(({ struct L { int k; } u = { 1 }; L t = u; t.k == 0; }), 0)) goto clampD; if (__builtin_expect(({ struct L { int k; } u = { 1 }; L t = u; t.k == 0; }), 0)) goto clampD; if (__builtin_expect(({ struct L { int k; } u = { 1 }; L t = u; t.k == 0; }), 0)) goto clampD;
    init748[3].Y=clamp(init748[3].Y,-init220,init216);
    clampD: ;
    init716=init700;init720=init704;init724=init708;init728=init712;
    if(flags344&2) {
        { struct Z { int k; } zu = { 1 }; Z zt = zu; if (zt.k == 2) goto lightDone; }
        if(sceneData848 && sceneData852) {
            // Hint: retail falls through into the light-node update.
            if(__builtin_expect((double)repairVisualState->block->value20<0.35, 1)) {
                // Hint (no code): the frob call ends TER after -rotationX, so the reload rotation reaches retail r0/r5 here.
                const float nrx=-rotationX; const float ry=rotationY; (void)__builtin_frob_return_addr(&rotationY); const quaternion rotation(nrx,-ry,0);
                vector3d<float> p=rotation*vector3d<float>(sceneOffset856.X,sceneOffset856.Y,sceneOffset856.Z+init748[3].Y);
                sceneData848->setPosition(p);
                p=rotation*vector3d<float>(sceneOffset868.X,sceneOffset868.Y,sceneOffset868.Z+init748[2].Y);
                sceneData852->setPosition(p);
                if(unknown132==3) {
                    lightNodes[0]->setVisible(false);lightNodes[1]->setVisible(false);
                    lightNodes[2]->setVisible(true);lightNodes[3]->setVisible(true);
                    ITimelineController* c0=(*lightNodes[2]->getAnimators().begin())->getTimelineCtrl();
                    ITimelineController* c1=(*lightNodes[3]->getAnimators().begin())->getTimelineCtrl();
                    if(c0 && c1){c0->jumpTo(c0->startTime);c1->jumpTo(c1->startTime);c0->setScale(1);c1->setScale(1);}
                } else if(unknown132==1) {
                    lightNodes[0]->setVisible(true);lightNodes[1]->setVisible(true);
                    lightNodes[2]->setVisible(false);lightNodes[3]->setVisible(false);
                    ITimelineController* c0=(*lightNodes[0]->getAnimators().begin())->getTimelineCtrl();
                    ITimelineController* c1=(*lightNodes[1]->getAnimators().begin())->getTimelineCtrl();
                    if(c0 && c1){c0->jumpTo(c0->startTime);c1->jumpTo(c1->startTime);c0->setScale(1);c1->setScale(1);}
                }
            }
        }
    }
lightDone:
    if(!(flags344&2) && sceneData848 && sceneData852) {
        lightNodes[0]->setVisible(false);lightNodes[1]->setVisible(false);
        lightNodes[2]->setVisible(false);lightNodes[3]->setVisible(false);
        ITimelineController* c0=(*lightNodes[0]->getAnimators().begin())->getTimelineCtrl();
        ITimelineController* c1=(*lightNodes[1]->getAnimators().begin())->getTimelineCtrl();
        ITimelineController* c2=(*lightNodes[2]->getAnimators().begin())->getTimelineCtrl();
        ITimelineController* c3=(*lightNodes[3]->getAnimators().begin())->getTimelineCtrl();
        if(c0 && c1 && c2 && c3) {
            c0->jumpTo(c0->startTime);c1->jumpTo(c1->startTime);c0->setScale(0);c1->setScale(0);
            c2->jumpTo(c0->startTime);c3->jumpTo(c1->startTime);c2->setScale(0);c3->setScale(0);
        }
    }
    if((!(flags344&2) && skidAmount<=0) || !unknown509 || !unknown508) {
        if(wheelTrails[0])reinterpret_cast<VehiclePhysicTrailView*>(wheelTrails[0])->unknown76=true;
        if(wheelTrails[1])reinterpret_cast<VehiclePhysicTrailView*>(wheelTrails[1])->unknown76=true;
        if(wheelTrails[2]) { reinterpret_cast<VehiclePhysicTrailView*>(wheelTrails[2])->unknown76=true;
            if (__builtin_expect(({ struct L { int k; } u = { 1 }; L t = u; t.k == 0; }), 0)) goto visibleTest; } // Hint: single struct copy (SSA free-list order, impulse fmul)
        if(wheelTrails[3]) { reinterpret_cast<VehiclePhysicTrailView*>(wheelTrails[3])->unknown76=true;
            // Hint (no code): dead test (folded by DOM) warms the visibility test.
            if (__builtin_expect(({ struct L { int k; } u = { 1 }; L t = u; t.k == 0; }), 0)) goto visibleTest; }
    }
    if(unknown240==3) { visibleTest: if(flags344&0x8000000) {
            if(*static_cast<const unsigned int*>(pooledNode884->getVisibility())!=({ struct Z { unsigned int k; } z = { 0 }; Z t = z; t.k; })) __builtin_prefetch(pooledNode884); else {
                if (({ struct L { int k; } u = { 1 }; L t = u; t.k == 0; })) __builtin_prefetch(pooledNode884);
                GS3DStuff::SetMaterialFlag(pooledNode884,static_cast<irr::video::E_MATERIAL_FLAG>(0x200),false);
                GS3DStuff::SetMaterialFlag(pooledNode884,irr::video::MaterialFlag2,false);
                GS3DStuff::SetMaterialType(pooledNode884,irr::video::MaterialType13);
                pooledNode884->setVisible(true);
                ITimelineController* c=pooledNode884->getAnimators().first->animator->getTimelineCtrl();
                if(c){c->setLoop(true);c->jumpTo(c->startTime);c->setScale(1);}
            }
        } }
    // Separate test; the int view of flags344 keeps PRE from reusing the first load, so retail's re-test remains.
    if(unknown240==({ struct K { int k; } w = { 3 }; K t = w; t.k; }) && !(*reinterpret_cast<const int*>(&flags344)&0x8000000)) {
            pooledNode884->setVisible(false);
            ITimelineController* c=pooledNode884->getAnimators().first->animator->getTimelineCtrl();
            // Hint (no code): direct first->animator (no iterator copies) shifts the SSA free list so the PRE
            // clamp phis get retail operand order (fmul(maximum, clamp) and the impulse fmul).
            if(c){c->setLoop(false);c->jumpTo(c->startTime);c->setScale(0);}
        }

}
#endif

#include "../characters/PhysicInfo.h"
namespace {
inline irr::core::vector3d<float> wheelUp(const irr::core::matrix4& m)
{
    return irr::core::vector3d<float>(m[8], m[9], m[10]);
}
}
#if defined(__APPLE__)
void Vehicle::step()
{
    using irr::core::vector3d;
    using irr::core::quaternion;
    using irr::core::matrix4;
    using irr::core::clamp;
    if (!isEnabled())
        return;
    if (!(flags344 & 0x800))
        UpdateCarTireTrails(1, 192);
    flags344 &= ~15u;
    turnLeft = false;
    turnAmount = 0.0f;
    // The Z write-back and the statement order emit no extra code; they fix the register choice.
    const float previousZ = unknown124;
    init104 = unknown116;
    init108 = unknown120;
    init112 = previousZ;
    const b2Body* const body = collisionBody;
    const float velocityY = body->linearVelocity.y;
    const float velocityX = body->linearVelocity.x;
    unknown116 = velocityX;
    unknown120 = velocityY;
    unknown124 = previousZ;
    rotationZ = collisionBody->angle * -57.2957763671875f;
    _setYaw(rotationZ * 0.01745329238474369f);
    const vector3d<float> delta(unknown116 - init104, unknown120 - init108, unknown124 - init112);
    const float along = delta.dotProduct(basisY);
    const float m = mass;
    const float weight = m * 1600.0f * 9.800000190734863f;
    const float damping = along * m * 5000.0f;
    const float front = (weight - damping) / 2.0f;
    const float rear = (weight + damping) / 2.0f;
    const float lateral = delta.dotProduct(basisX) * m * 5000.0f / (m * 9.800000190734863f * 2560000.0f);
    const float left = lateral + 0.0003124999930150807f;
    const float stiffness = init220 + init216;
    const float right = 0.0003124999930150807f - lateral;
    const float n1 = right * front / -9.800000190734863f + init748[1].X;
    const float d1 = stiffness * n1 / m / 3.0f;
    const float n2 = rear * right / -9.800000190734863f + init748[2].X;
    const float d2 = stiffness * n2 / m / 3.0f;
    const float n3 = rear * left / -9.800000190734863f + init748[3].X;
    const float d3 = stiffness * n3 / m / 3.0f;
    const float n0 = left * front / -9.800000190734863f + init748[0].X;
    init748[0].Y += n0 * stiffness / m / 3.0f;
    init748[1].Y += d1;
    init748[2].Y += d2;
    init748[3].Y += d3;
    init748[0].Y = clamp(init748[0].Y, -init220, init216);
    init748[1].Y = clamp(init748[1].Y, -init220, init216);
    init748[2].Y = clamp(init748[2].Y, -init220, init216);
    init748[3].Y = clamp(init748[3].Y, -init220, init216);
    vector3d<float> forward = (wheelUp(sceneNode->getAbsoluteTransformation()) * init748[0].Y + wheelPosition0 + wheelPosition1 + wheelUp(sceneNode->getAbsoluteTransformation()) * init748[1].Y) / 2.0f
        - (wheelUp(sceneNode->getAbsoluteTransformation()) * init748[2].Y + wheelPosition3 + wheelPosition2 + wheelUp(sceneNode->getAbsoluteTransformation()) * init748[3].Y) / 2.0f;
    forward.normalize();
    vector3d<float> side = (wheelUp(sceneNode->getAbsoluteTransformation()) * init748[1].Y + wheelPosition1 + wheelPosition3 + wheelUp(sceneNode->getAbsoluteTransformation()) * init748[2].Y) / 2.0f
        - (wheelUp(sceneNode->getAbsoluteTransformation()) * init748[0].Y + wheelPosition0 + wheelPosition2 + wheelUp(sceneNode->getAbsoluteTransformation()) * init748[3].Y) / 2.0f;
    side.normalize();
    vector3d<float> flatForward = (wheelPosition1 + wheelPosition0) / 2.0f - (wheelPosition3 + wheelPosition2) / 2.0f;
    vector3d<float> flatSide = (wheelPosition1 + wheelPosition3) / 2.0f - (wheelPosition0 + wheelPosition2) / 2.0f;
    flatForward.normalize();
    flatSide.normalize();
    vector3d<float> normal = irr::core::crossProductOf(flatForward, flatSide);
    normal.normalize();
    rotationX = -acosf(clamp(forward.dotProduct(flatForward), -1.0f, 1.0f));
    rotationY = acosf(clamp(side.dotProduct(flatSide), -1.0f, 1.0f));
    if (forward.dotProduct(normal) < 0.0f)
        rotationX = -rotationX;
    if (side.dotProduct(normal) < 0.0f)
        rotationY = -rotationY;
    if (!isDead()) {
        exterior->setPosition(vector3d<float>(0.0f, 0.0f, (init748[0].Y + init748[1].Y + init748[2].Y + init748[3].Y) / 4.0f));
        exterior->setRotation(quaternion(-rotationX, -rotationY, 0.0f));
    } else {
        exterior->setPosition(vector3d<float>(0.0f, 0.0f, 0.0f));
        exterior->setRotation(quaternion(0.0f, 0.0f, 0.0f));
    }
    const vector3d<float>* const wheelOffsets = reinterpret_cast<const ResetBodyWheelViewApple*>(this)->wheelOffsets;
    wheelNodes[0]->setPosition(wheelOffsets[0] + vector3d<float>(0.0f, 0.0f, (unsigned int)init228 + init700));
    wheelNodes[1]->setPosition(wheelOffsets[1] + vector3d<float>(0.0f, 0.0f, (unsigned int)init228 + init704));
    wheelNodes[2]->setPosition(wheelOffsets[2] + vector3d<float>(0.0f, 0.0f, (unsigned int)init228 + init708));
    wheelNodes[3]->setPosition(wheelOffsets[3] + vector3d<float>(0.0f, 0.0f, (unsigned int)init228 + init712));
    vector3d<float> objectPosition = GetPosition();
    objectPosition.Z = init652 + 3.0f;
    if (enabledSceneNode)
        enabledSceneNode->setPosition(objectPosition);
    vector3d<float> surface;
    surface = unknown24->info->vector48;
    quaternion yaw;
    quaternion ground;
    if (surface.dotProduct(vector3d<float>(0.0f, 0.0f, 1.0f)) <= -1.0f)
        ground.fromAngleAxis(3.1415927410125732f, vector3d<float>(0.0f, 0.0f, 1.0f));
    else
        ground.rotationFromTo(unknown24->info->vector48, vector3d<float>(0.0f, 0.0f, 1.0f));
    yaw.fromAngleAxis(rotationZ * 0.01745329238474369f, vector3d<float>(0.0f, 0.0f, 1.0f));
    const vector3d<float> ground1(wheelPosition1.X, wheelPosition1.Y, wheelGroundHeights[1]);
    const vector3d<float> ground0(wheelPosition0.X, wheelPosition0.Y, wheelGroundHeights[0]);
    const vector3d<float> ground3(wheelPosition3.X, wheelPosition3.Y, wheelGroundHeights[3]);
    const vector3d<float> ground2(wheelPosition2.X, wheelPosition2.Y, wheelGroundHeights[2]);
    flatForward = -(ground1 + ground0) / 2.0f + (ground3 + ground2) / 2.0f;
    flatSide = -(ground1 + ground3) / 2.0f + (ground0 + ground2) / 2.0f;
    flatForward.normalize();
    flatSide.normalize();
    normal = irr::core::crossProductOf(flatForward, flatSide);
    normal.normalize();
    matrix4 orientation;
    orientation.mutableElement(0) = flatSide.X;
    orientation.mutableElement(1) = flatSide.Y;
    orientation.mutableElement(2) = flatSide.Z;
    orientation.mutableElement(3) = 0.0f;
    orientation.mutableElement(4) = flatForward.X;
    orientation.mutableElement(5) = flatForward.Y;
    orientation.mutableElement(6) = flatForward.Z;
    orientation.mutableElement(7) = 0.0f;
    orientation.mutableElement(8) = normal.X;
    orientation.mutableElement(9) = normal.Y;
    orientation.mutableElement(10) = normal.Z;
    orientation.mutableElement(11) = 0.0f;
    orientation.mutableElement(12) = 0.0f;
    orientation.mutableElement(13) = 0.0f;
    orientation.mutableElement(14) = 0.0f;
    orientation.mutableElement(15) = 1.0f;
    if (enabledSceneNode)
        enabledSceneNode->setRotation(quaternion(orientation));
    wheelGroundHeights[0] = 0.0f;
    wheelGroundHeights[1] = 0.0f;
    wheelGroundHeights[2] = 0.0f;
    wheelGroundHeights[3] = 0.0f;
}
#else
void Vehicle::step()
{
    using irr::core::vector3d;
    using irr::core::quaternion;
    using irr::core::matrix4;
    using irr::core::clamp;
    if (!isEnabled()) return;
    if (!(flags344 & 0x800)) UpdateCarTireTrails(1, 192);
    // Codegen hint (no code): the earlier read of unknown124 is killed by the flag stores, so it is emitted first as in retail.
    const float prevZ = unknown124;
    // Codegen hint (no code): basisY.X is read here and written back unchanged below. The short-lived value takes r1 in local allocation, so prevZ gets retail r0; postreload deletes the redundant store and the dead load goes with it.
    const float keep = basisY.X;
    flags344 &= ~15u;
    turnLeft = false;
    turnAmount = 0.0f;
    basisY.X = keep;
    init112 = prevZ; init104 = unknown116; init108 = unknown120;
    const float velocityX = collisionBody->linearVelocity.x;
    const float velocityY = collisionBody->linearVelocity.y;
    // Codegen hint (no code): no-op write-back. Its store stops velocityX from being substituted into the unknown116 store, so both velocity loads come before the stores in retail order (body r3, x r2, y r1).
    basisY.X = basisY.X;
    unknown116 = velocityX;
    unknown120 = velocityY;
    rotationZ = collisionBody->angle * -57.2957763671875f;
    _setYaw(rotationZ * 0.01745329238474369f);
    const vector3d<float> delta(unknown116-init104, unknown120-init108, unknown124-init112);
    const float m = (float)mass;
    const float weight = m * 1600.0f * 9.800000190734863f;
    // Codegen hint (no code): no-op write-back. Its store separates m from the damping (float)mass read, so the two are merged only in RTL CSE and keep retail dot*mass operand order; postreload deletes the store.
    basisY.X = basisY.X;
    const float damping = delta.dotProduct(basisY) * (float)mass * 5000.0f;
    const float front = (weight - damping) * 0.5f;
    const float rear = (weight + damping) * 0.5f;
    const float lateral = delta.dotProduct(basisX) * m * 5000.0f / (m * 9.800000190734863f * 2560000.0f);
    // Codegen hint (no code): naming the pointer before left loads init748 once at retail position (callee-saved register) and restores retail spill-slot count.
    const vector3d<float>* const wheels = init748;
    const float left = lateral + 0.0003124999930150807f;
    const float stiffness = init220 + init216;
    const float right = 0.0003124999930150807f - lateral;
    const float n1 = right * front / -9.800000190734863f + wheels[1].X;
    const float d1 = stiffness * n1 / m / 3.0f;
    const float n2 = rear * right / -9.800000190734863f + wheels[2].X;
    const float d2 = stiffness * n2 / m / 3.0f;
    const float n3 = rear * left / -9.800000190734863f + wheels[3].X;
    const float d3 = stiffness * n3 / m / 3.0f;
    const float n0 = left * front / -9.800000190734863f + wheels[0].X;
    // Operand order n0 * stiffness (retail fmul(n0, stiffness)); the other three wheels use stiffness * nK.
    init748[0].Y += n0 * stiffness / m / 3.0f;
    init748[1].Y += d1; init748[2].Y += d2; init748[3].Y += d3;
    init748[0].Y = clamp(init748[0].Y, -init220, init216);
    init748[1].Y = clamp(init748[1].Y, -init220, init216);
    init748[2].Y = clamp(init748[2].Y, -init220, init216);
    init748[3].Y = clamp(init748[3].Y, -init220, init216);
    const vector3d<float> frontMidpoint = (wheelUp(sceneNode->getAbsoluteTransformation()) * init748[0].Y + wheelPosition0
        + wheelPosition1 + wheelUp(sceneNode->getAbsoluteTransformation()) * init748[1].Y) * 0.5f;
    vector3d<float> forward = frontMidpoint - (wheelUp(sceneNode->getAbsoluteTransformation()) * init748[2].Y + wheelPosition3
        + wheelPosition2 + wheelUp(sceneNode->getAbsoluteTransformation()) * init748[3].Y) * 0.5f;
    forward.normalize();
    const vector3d<float> sideMidpoint = (wheelUp(sceneNode->getAbsoluteTransformation()) * init748[1].Y + wheelPosition1
        + wheelPosition3 + wheelUp(sceneNode->getAbsoluteTransformation()) * init748[2].Y) * 0.5f;
    vector3d<float> side = sideMidpoint - (wheelUp(sceneNode->getAbsoluteTransformation()) * init748[0].Y + wheelPosition0
        + wheelPosition2 + wheelUp(sceneNode->getAbsoluteTransformation()) * init748[3].Y) * 0.5f;
    side.normalize();
    vector3d<float> flatForward = (wheelPosition1 + wheelPosition0) * 0.5f - (wheelPosition3 + wheelPosition2) * 0.5f;
    vector3d<float> flatSide = (wheelPosition1 + wheelPosition3) * 0.5f - (wheelPosition0 + wheelPosition2) * 0.5f;
    flatForward.normalize(); flatSide.normalize();
    vector3d<float> normal(-flatForward.Y * flatSide.Z + flatForward.Z * flatSide.Y,
        -flatForward.Z * flatSide.X + flatSide.Z * flatForward.X,
        flatSide.Y * -flatForward.X + flatForward.Y * flatSide.X);
    normal.normalize();
    rotationX = -acosf(clamp(forward.dotProduct(flatForward), -1.0f, 1.0f));
    rotationY = acosf(clamp(side.dotProduct(flatSide), -1.0f, 1.0f));
    if (normal.dotProduct(forward) < 0.0f) rotationX = -rotationX;
    if (normal.dotProduct(side) < 0.0f) rotationY = -rotationY;
    if (!isDead()) {
        exterior->setPosition(vector3d<float>(0,0,(init748[0].Y+init748[1].Y+init748[2].Y+init748[3].Y)*0.25f));
        float pitch;
        float roll;
        // Codegen hint (no code): the no-op write-back of basisY.X keeps the negated rotationX in the pitch variable, so the
        // load is a word load feeding an integer sign flip into a float register; the two do not share a register (retail r3/r1).
        // The write-back is dropped at expansion.
        exterior->setRotation(quaternion((pitch = -rotationX, basisY.X = basisY.X, pitch),(roll = rotationY, roll = -roll),0));
    } else {
        exterior->setPosition(vector3d<float>(0,0,0));
        exterior->setRotation(quaternion(0,0,0));
    }
    // Wheel offset (the ResetBodyWheelView members at 572) plus suspension height; operator+ gives retail operand order and keeps init700 in a register across the ui2f call.
    wheelNodes[0]->setPosition(reinterpret_cast<const ResetBodyWheelView*>(this)->wheelOffsets[0] + vector3d<float>(0.0f, 0.0f, init700 + (float)static_cast<unsigned int>(init228)));
    wheelNodes[1]->setPosition(reinterpret_cast<const ResetBodyWheelView*>(this)->wheelOffsets[1] + vector3d<float>(0.0f, 0.0f, init704 + (float)static_cast<unsigned int>(init228)));
    wheelNodes[2]->setPosition(reinterpret_cast<const ResetBodyWheelView*>(this)->wheelOffsets[2] + vector3d<float>(0.0f, 0.0f, init708 + (float)static_cast<unsigned int>(init228)));
    wheelNodes[3]->setPosition(reinterpret_cast<const ResetBodyWheelView*>(this)->wheelOffsets[3] + vector3d<float>(0.0f, 0.0f, init712 + (float)static_cast<unsigned int>(init228)));
    vector3d<float> objectPosition = GetPosition();
    objectPosition.Z = init652 + 3.0f;
    enabledSceneNode->setPosition(objectPosition);
    // Codegen hint (no code): copying the normal before the quaternion constructors puts its loads in registers ahead of them (retail order); rotationFromTo re-reads the member.
    const vector3d<float> normal0 = unknown24->info->vector48;
    // Declaration order (yaw before ground) gives retail stack slots: ground at sp+332, yaw at sp+348.
    quaternion yaw;
    quaternion ground;
    vector3d<float> up;
    if (normal0.dotProduct(vector3d<float>(0,0,1)) <= -1.0f)
        ground.fromAngleAxis(3.1415927410125732f, vector3d<float>(0,0,1));
    else
        ground.rotationFromTo(unknown24->info->vector48,vector3d<float>(0,0,1));
    yaw.fromAngleAxis(rotationZ * 0.01745329238474369f, vector3d<float>(0,0,1));
    // Declaration order 1,0,3,2 follows the retail load order.
    // Codegen hint (no code): scalar replacement of 'late', declared here among the ground points, gives the second normal's flatForward.Y a pseudo just above ground1's, so it spills to retail sp+204 instead of the gimplifier temporary it would otherwise share with the first normal.
    vector3d<float> late;
    const vector3d<float> ground1(wheelPosition1.X, wheelPosition1.Y, wheelGroundHeights[1]);
    const vector3d<float> ground0(wheelPosition0.X, wheelPosition0.Y, wheelGroundHeights[0]);
    const vector3d<float> ground3(wheelPosition3.X, wheelPosition3.Y, wheelGroundHeights[3]);
    const vector3d<float> ground2(wheelPosition2.X, wheelPosition2.Y, wheelGroundHeights[2]);
    flatForward = -(ground1 + ground0) * 0.5f + (ground3 + ground2) * 0.5f;
    flatSide = -(ground1 + ground3) * 0.5f + (ground0 + ground2) * 0.5f;
    flatForward.normalize(); flatSide.normalize();
    late.Y = flatForward.Y;
    normal = vector3d<float>(-late.Y*flatSide.Z+flatForward.Z*flatSide.Y,-flatForward.Z*flatSide.X+flatSide.Z*flatForward.X,flatSide.Y*-flatForward.X+late.Y*flatSide.X);
    normal.normalize();
    matrix4 orientation;
    orientation.mutableElement(0)=flatSide.X; orientation.mutableElement(1)=flatSide.Y; orientation.mutableElement(2)=flatSide.Z; orientation.mutableElement(3)=0;
    orientation.mutableElement(4)=flatForward.X; orientation.mutableElement(5)=flatForward.Y; orientation.mutableElement(6)=flatForward.Z; orientation.mutableElement(7)=0;
    orientation.mutableElement(8)=normal.X; orientation.mutableElement(9)=normal.Y; orientation.mutableElement(10)=normal.Z; orientation.mutableElement(11)=0;
    orientation.mutableElement(12)=0; orientation.mutableElement(13)=0; orientation.mutableElement(14)=0; orientation.mutableElement(15)=1;
    enabledSceneNode->setRotation(quaternion(orientation));
    // Separate stores in index order give retail spill-slot order for the offset constants.
    wheelGroundHeights[0]=0; wheelGroundHeights[1]=0; wheelGroundHeights[2]=0; wheelGroundHeights[3]=0;
}
#endif


#include "../characters/PhysicInfo.h"
#include "../meta/Achievements.h"
#include "../core/Geometry.h"

class b2RevoluteJoint { public: float GetJointAngle() const; };

namespace {
struct VehicleUpdateGearProfile {
    unsigned int gearCount;
    unsigned char unknown4[12];
    const unsigned int* shiftSpeeds;
    const float* accelerationFactors;
    unsigned char unknown24[4];
};
}
extern "C" const VehicleUpdateGearProfile _ZN8gameloft7vehicle13gear_profiles8profilesE[] __attribute__((visibility("hidden")));
namespace {
struct VehicleUpdateBodyFields {
    unsigned short flags;
    unsigned char unknown2[138];
    float sleepTime;
};
inline void wakeVehicleUpdateBody(b2Body* body)
{
    VehicleUpdateBodyFields& fields = *reinterpret_cast<VehicleUpdateBodyFields*>(body);
    fields.flags &= ~8;
    fields.sleepTime = 0;
}
}

namespace {
inline bool isVehicleGlassCracked(float ratio)
{
    if (ratio < 0.3) {
        if (ratio > 0.0f)
            return true;
    }
    return false;
}
}

namespace {
inline bool isSet(const bool& flag)
{
    return flag;
}
}
#if defined(__APPLE__)
// 0x4f1a2c: a graphics settings record owned by GS3DStuff.cpp; the retail name is not known.
struct VehicleGraphicsSettings {
    int unknown0;
    int unknown4;
    int unknown8;
    bool unknown12;
    bool reflections;
    bool unknown14;
};
extern "C" VehicleGraphicsSettings unknown4f1a2c;
// Wheel turn for one frame; the "!= 3" form selects -1 first, as the iPad does.
#define WCH_WHEEL_TURN_IPAD(l) (unknown132 != 3 ? -1.0f : 1.0f) * (l) / 25.0f * static_cast<float>(elapsed) / 16.66666603088379f
void Vehicle::unknown3eb9c(bool reflective)
{
    if (repairMaterialNode)
        repairMaterialNode->getMaterial(0).setType(reflective ? 12 : 0);
}
// The achievement manager through a read-only declaration: the load no longer waits for
// the explosion flag's store, which the scheduler then places as the iPad does.
extern "C" AchievementManager* const _ZN18AchievementManager20s_achievementManagerE;
// 0x33090 (PlayerTest.cpp): true unless the player drives or changes seats.
bool unknown33090(PlayerTest&);
void Vehicle::Update(int elapsed)
{
    using irr::core::vector3d;
    using irr::core::quaternion;
    using irr::core::clamp;
    unknown3eb9c(unknown4f1a2c.reflections);
    if (explosionFinished && !unknown28) {
        unknown960Word += elapsed;
        int alpha = static_cast<int>(static_cast<float>(unknown960Word) / 3000.0f * -255.0f + 255.0f);
        alpha = clamp(alpha, 0, 255);
        if (!alpha) {
            unknown4 |= 0x800;
            return;
        }
    }
    if (!explosionFinished) {
        const PhysicInfo* information = unknown24->info;
        // A named flag keeps the first wheel test of the else branch in its own block.
        const bool dry = information[0].unknown0 != PhysicAttributes::MATERIAL_TYPE_DEATH_WATER && information[1].unknown0 != PhysicAttributes::MATERIAL_TYPE_DEATH_WATER
            && information[2].unknown0 != PhysicAttributes::MATERIAL_TYPE_DEATH_WATER && information[3].unknown0 != PhysicAttributes::MATERIAL_TYPE_DEATH_WATER
            && information[4].unknown0 != PhysicAttributes::MATERIAL_TYPE_DEATH_WATER;
        if (dry) {
            if (repairLightNode && isDead()) {
                unknown924 += elapsed;
                if (unknown924 > 4999) {
                    unknown924 = 0;
                    if (Lock::getInstance()->target == this)
                        Lock::getInstance()->setTarget(0);
                    explode();
                }
                repairLightNode->setVisible(true);
                GS3DStuff::SetMaterialFlag(repairLightNode, static_cast<irr::video::E_MATERIAL_FLAG>(2), true);
                irr::scene::ITimelineController* timeline = (*repairLightNode->getAnimators().begin())->getTimelineCtrl();
                if (timeline) {
                    timeline->jumpTo(static_cast<int>((timeline->startTime + timeline->endTime) * 0.5f));
                    timeline->setScale(1);
                }
                if (!skidSoundPlaying && !explosionFlag) {
                    if (SoundManager::getInstance()->unknown316fc(119, true, 0, false) >= 0)
                        skidSoundPlaying = true;
                }
                repairGlassNode->setVisible(true);
                timeline = (*repairGlassNode->getAnimators().begin())->getTimelineCtrl();
                if (timeline) {
                    timeline->jumpTo(static_cast<int>((timeline->startTime + timeline->endTime) * 0.5f));
                    timeline->setScale(1);
                }
            } else if (repairGlassNode && static_cast<float>(health) / static_cast<float>(maxHealth) < 0.3
                && static_cast<float>(health) / static_cast<float>(maxHealth) > 0.0f) {
                GS3DStuff::SetMaterialFlag(repairGlassNode, static_cast<irr::video::E_MATERIAL_FLAG>(2), false);
                repairGlassNode->setVisible(true);
                irr::scene::ITimelineController* timeline = (*repairGlassNode->getAnimators().begin())->getTimelineCtrl();
                if (timeline) {
                    timeline->jumpTo(static_cast<int>((timeline->startTime + timeline->endTime) * 0.5f));
                    timeline->setScale(1);
                }
            } else {
                irr::scene::ITimelineController* timeline = (*repairGlassNode->getAnimators().begin())->getTimelineCtrl();
                if (timeline) {
                    timeline->jumpTo(timeline->startTime);
                    timeline->setScale(0);
                }
                timeline = (*repairLightNode->getAnimators().begin())->getTimelineCtrl();
                if (timeline) {
                    timeline->jumpTo(timeline->startTime);
                    timeline->setScale(0);
                }
                if (skidSoundPlaying) {
                    SoundManager::getInstance()->stop(119, -1, false);
                    skidSoundPlaying = false;
                }
            }
            if (repairMaterialNode && !repairFlag420
                && static_cast<float>(health) / static_cast<float>(maxHealth) < 0.3) {
                repairMaterialNode->getMaterial(0).setTexture(0, damageTexture);
                if (repairMaterialNode->getMaterial(0).layers[1].texture)
                    repairMaterialNode->getMaterial(0).setTexture(1, Application::GetInstance()->GetDevice()->getVideoDriver()->getTexture("./body_reflection_darker.tga"));
                repairFlag420 = true;
            }
        } else if (unknown506 && unknown507 && unknown508 && unknown509) {
            health = 0;
            explosionFinished = true;
            if (PlayerTest::GetPlayer()->getVehicle() == this)
                PlayerTest::GetPlayer()->health = 0;
            stopDriving();
            Stop();
            Application::GetInstance()->GetEventManager()->raise(EvVehicleDestroyed(this));
            stopSiren();
            cleanupTargetDetection();
            explosionFlag = true;
            _ZN18AchievementManager20s_achievementManagerE->recordDestroyedVehicle(*this);
         }

    } else {
        if (flags344 & 0x2000000u) {
            tagForKill(false);
            ScriptManager::getInstance()->taggedKilled();
        }
        irr::scene::ITimelineController* timeline = (*repairGlassNode->getAnimators().begin())->getTimelineCtrl();
        if (timeline) {
            timeline->jumpTo(timeline->startTime);
            timeline->setScale(0);
        }
        timeline = (*repairLightNode->getAnimators().begin())->getTimelineCtrl();
        if (timeline) {
            timeline->jumpTo(timeline->startTime);
            timeline->setScale(0);
        }
        if (skidSoundPlaying) {
            SoundManager::getInstance()->stop(119, -1, false);
            skidSoundPlaying = false;
        }
        return;
    }
    CheckDestination();
    const vector3d<float> position = GetPosition();
    unknown132 = getVelDirec();
    const unsigned int time = Application::GetInstance()->GetDevice()->getTimer()->getRealTime();
    if (flags344 & 0x20000u) {
        if (unknown128 < vector3d<float>(unknown116, unknown120, unknown124).getLength() / 1000.0f * 3600.0f)
            flags344 &= ~0x20000u;
    }
    if (!(flags344 & 0x800u) && skidAmount <= 0) {
        if ((unknown132 != 1 && unknown132 != 2) && init136 == 1
            && (unknown509 || unknown508 || unknown507 || unknown506) && !(flags344 & 0x20000u)) {
            Stop();
            flags344 |= 96;
            init348 = time;
        }
        if ((flags344 & 32u) && time - init348 > 199)
            flags344 &= ~96u;
    }
    _processAIFlags();
    waitElapsed += elapsed;
    if (unknown992 > 0) turn(true, unknown992);
    else if (unknown992 < 0) turn(false, -unknown992);
    const float elapsedFloat = static_cast<float>(elapsed);
    init389 = false;
    init392 = 0;
    if (flags344 & 1) {
        if (unknown132 == 3) {
            init392 = init164 * accelerationAmount;
        } else {
            const gameloft::vehicle::gear_profiles::GearProfile& profile = gameloft::vehicle::gear_profiles::profiles[gearProfile];
            const float low = init156 * profile.accelerationFactors[gear - 1];
            const float high = init156 * profile.accelerationFactors[gear];
            float fraction;
            if (gear == 1)
                fraction = (speed / 1000.0f * 3600.0f) / static_cast<float>(profile.shiftSpeeds[gear - 1]);
            else
                fraction = ((speed / 1000.0f * 3600.0f) - static_cast<float>(profile.shiftSpeeds[gear - 2]))
                    / static_cast<float>(profile.shiftSpeeds[gear - 1] - profile.shiftSpeeds[gear - 2]);
            fraction = clamp(fraction, 0.0f, 1.0f);
            init392 = ((high - low) * fraction + low) * accelerationAmount;
        }
        init396 += elapsedFloat / -100.0f;
        if (init396 < 0) init396 = 0;
        wakeVehicleUpdateBody(collisionBody);
    } else if (flags344 & 2) {
        if (init396 < 80) init396 = 80;
        if (unknown132 == 1) {
            init392 = -init164 * brakeAmount;
        } else if (!(flags344 & 0x800u)) {
            if (!(flags344 & 0x40u)) {
                init392 = -init160 * brakeAmount;
                wakeVehicleUpdateBody(collisionBody);
            }
        } else {
            if (!(unknown511 & 1)) Stop();
            flags344 |= 2;
        }
    } else if (flags344 & 8) {
        init392 = -init160 * brakeAmount;
    } else {
        init389 = true;
    }
    const float magnitude = vector3d<float>(unknown116, unknown120, unknown124).getLength();
    if (!(flags344 & 4)) {
        vector3d<float>& direction = *reinterpret_cast<vector3d<float>*>(&unknown56);
        direction += -basisY * (magnitude * 100.0f / 200.0f) * elapsedFloat;
        direction.normalize();
    }
    speed = magnitude;
    const float kph = magnitude / 1000.0f * 3600.0f;
    if (PlayerTest::GetPlayer()->getVehicle() == this)
        AchievementManager::s_achievementManager->recordVehicleSpeed(static_cast<int>(kph));
    if (!(unknown511 & 1) && leftCollisionBody && rightCollisionBody) {
        if (speed < 0.1f && init389) {
            rightCollisionBody->linearVelocity.x = rightCollisionBody->linearVelocity.y = 0;
            rightCollisionBody->angularVelocity = 0;
            leftCollisionBody->linearVelocity.x = leftCollisionBody->linearVelocity.y = 0;
            leftCollisionBody->angularVelocity = 0;
            collisionBody->linearVelocity.x = collisionBody->linearVelocity.y = 0;
            collisionBody->angularVelocity = 0;
        }
    }
    if (leftCollisionBody && rightCollisionBody) {
        unknown752 += vector3d<float>(unknown116, unknown120, unknown124).getLengthSQ();
        unknown756 += vector3d<float>(unknown116, unknown120, unknown124).getLengthSQ() - vector3d<float>(init104, init108, init112).getLengthSQ();
        vector3d<float> angles;
        wheelNodes[2]->getRotation().toEulerDegree(angles);
        angles *= 0.01745329238474369f;
        wheelNodes[2]->setRotation(quaternion(angles + vector3d<float>(WCH_WHEEL_TURN_IPAD(__builtin_sqrtf(rightCollisionBody->linearVelocity.x * rightCollisionBody->linearVelocity.x + rightCollisionBody->linearVelocity.y * rightCollisionBody->linearVelocity.y)), 0, 0)));
        wheelNodes[3]->getRotation().toEulerDegree(angles);
        angles *= 0.01745329238474369f;
        wheelNodes[3]->setRotation(quaternion(angles + vector3d<float>(WCH_WHEEL_TURN_IPAD(__builtin_sqrtf(rightCollisionBody->linearVelocity.x * rightCollisionBody->linearVelocity.x + rightCollisionBody->linearVelocity.y * rightCollisionBody->linearVelocity.y)), 0, 0)));
        init980 += WCH_WHEEL_TURN_IPAD(__builtin_sqrtf(leftCollisionBody->linearVelocity.x * leftCollisionBody->linearVelocity.x + leftCollisionBody->linearVelocity.y * leftCollisionBody->linearVelocity.y));
        quaternion steering;
        quaternion wheel;
        steering.fromAngleAxis(-reinterpret_cast<b2RevoluteJoint*>(init644)->GetJointAngle(), vector3d<float>(0, 0, 1));
        wheel.fromAngleAxis(init980, vector3d<float>(1, 0, 0));
        wheelNodes[0]->setRotation(steering * wheel);
        wheelNodes[1]->setRotation(steering * wheel);
    }
    init136 = unknown132;
    const unsigned int displayedSpeed = static_cast<unsigned int>(kph);
    _shiftGears(displayedSpeed);
    _ZN7Vehicle12playDriveSfxEj(this, displayedSpeed);
    if (unknown33090(*PlayerTest::GetPlayer())) {
        if (isDoorOpened(true) && !leftDoorTransition) closeDoor(true);
        if (isDoorOpened(false) && !rightDoorTransition) closeDoor(false);
    }
    if (carSoundMode)
        UpdateCarSounds();
}
#else
void Vehicle::Update(int elapsed)
{
    using irr::core::vector3d;
    using irr::core::quaternion;
    using irr::core::clamp;
    bool finished = explosionFinished;
    if (finished && !unknown28) {
            unknown960Word += elapsed;
            int alpha = static_cast<int>(255.0f + -255.0f * (static_cast<float>(unknown960Word) / 3000.0f));
            alpha = clamp(alpha, 0, 255);
            if (alpha < 255) {
                if (enabledSceneNode) {
                    GS3DStuff::SetMaterialType(enabledSceneNode, static_cast<irr::video::E_MATERIAL_TYPE>(25));
                    GS3DStuff::SetAlpha(enabledSceneNode, alpha, static_cast<GS3DStuff::eColorType>(0));
                }
                GS3DStuff::SetMaterialType(sceneNode, static_cast<irr::video::E_MATERIAL_TYPE>(25));
                GS3DStuff::SetAlpha(sceneNode, alpha, static_cast<GS3DStuff::eColorType>(0));
            }
            if (!alpha) {
                unknown4 |= 0x800;
                return;
            }
        finished = explosionFinished;
    }
    if (!isSet(finished)) {
        const PhysicInfo* information = unknown24->info;
        if (information[0].unknown0 != PhysicAttributes::MATERIAL_TYPE_DEATH_WATER && information[1].unknown0 != PhysicAttributes::MATERIAL_TYPE_DEATH_WATER
            && information[2].unknown0 != PhysicAttributes::MATERIAL_TYPE_DEATH_WATER && information[3].unknown0 != PhysicAttributes::MATERIAL_TYPE_DEATH_WATER
            && information[4].unknown0 != PhysicAttributes::MATERIAL_TYPE_DEATH_WATER) {
            if (__builtin_expect(repairLightNode && isDead(), 0)) {
                unknown924 += elapsed;
                if (unknown924 > 4999) {
                    unknown924 = 0;
                    if (Lock::getInstance()->target == this)
                        Lock::getInstance()->setTarget(0);
                    explode();
                }
                repairLightNode->setVisible(true);
                GS3DStuff::SetMaterialFlag(repairLightNode, static_cast<irr::video::E_MATERIAL_FLAG>(2), true);
                irr::scene::ITimelineController* timeline = (*repairLightNode->getAnimators().begin())->getTimelineCtrl();
                if (timeline) {
                    timeline->jumpTo(static_cast<int>((timeline->startTime + timeline->endTime) * 0.5f));
                    timeline->setScale(1);
                }
                if (!skidSoundPlaying && !explosionFlag) {
                    SoundManager* sounds = SoundManager::getInstance();
                    sounds->unknown140 = true;
                    int channel = sounds->playEx(119, 0, true, 1, 0, false, 1, 0);
                    sounds->unknown140 = false;
                    if (channel >= 0)
                        skidSoundPlaying = true;
                }
                repairGlassNode->setVisible(true);
                timeline = (*repairGlassNode->getAnimators().begin())->getTimelineCtrl();
                if (timeline) {
                    timeline->jumpTo(static_cast<int>((timeline->startTime + timeline->endTime) * 0.5f));
                    timeline->setScale(1);
                }
            } else {
                if (repairGlassNode && isVehicleGlassCracked(static_cast<float>(health) / static_cast<float>(maxHealth))) {
                    GS3DStuff::SetMaterialFlag(repairGlassNode, static_cast<irr::video::E_MATERIAL_FLAG>(2), false);
                    repairGlassNode->setVisible(true);
                    irr::scene::ITimelineController* timeline = (*repairGlassNode->getAnimators().begin())->getTimelineCtrl();
                    if (timeline) {
                        timeline->jumpTo(static_cast<int>((timeline->startTime + timeline->endTime) * 0.5f));
                        timeline->setScale(1);
                    }
                } else {
                    irr::scene::ITimelineController* timeline = (*repairGlassNode->getAnimators().begin())->getTimelineCtrl();
                    if (timeline) {
                        timeline->jumpTo(timeline->startTime);
                        timeline->setScale(0);
                    }
                    timeline = (*repairLightNode->getAnimators().begin())->getTimelineCtrl();
                    if (timeline) {
                        timeline->jumpTo(timeline->startTime);
                        timeline->setScale(0);
                    }
                    if (skidSoundPlaying) {
                        SoundManager::getInstance()->stop(119, -1, false);
                        skidSoundPlaying = false;
                    }
                }
            }
            if (repairMaterialNode && !repairFlag420
                && static_cast<float>(health) / static_cast<float>(maxHealth) < 0.3) {
                repairMaterialNode->getMaterial(0).setTexture(0, damageTexture);
                repairFlag420 = true;
            }
        } else if (__builtin_expect(unknown506 && unknown507 && unknown508 && unknown509, 0)) {
            health = 0;
            explosionFinished = true;
            if (__builtin_expect(PlayerTest::GetPlayer()->getVehicle() == this, 0))
                PlayerTest::GetPlayer()->health = 0;
            stopDriving();
            Stop();
            Application::GetInstance()->GetEventManager()->raise(EvVehicleDestroyed(this));
            stopSiren();
            cleanupTargetDetection();
            explosionFlag = true;
            AchievementManager::s_achievementManager->recordDestroyedVehicle(*this);
        }
    } else {
        if (flags344 & 0x2000000u) {
            tagForKill(false);
            ScriptManager::getInstance()->taggedKilled();
        }
        irr::scene::ITimelineController* timeline = (*repairGlassNode->getAnimators().begin())->getTimelineCtrl();
        if (timeline) {
            timeline->jumpTo(timeline->startTime);
            timeline->setScale(0);
        }
        timeline = (*repairLightNode->getAnimators().begin())->getTimelineCtrl();
        if (timeline) {
            timeline->jumpTo(timeline->startTime);
            timeline->setScale(0);
        }
        if (skidSoundPlaying) {
            SoundManager::getInstance()->stop(119, -1, false);
            skidSoundPlaying = false;
        }
        return;
    }
    CheckDestination();
    const vector3d<float> position = GetPosition();
    unknown132 = getVelDirec();
    unsigned int time = Application::GetInstance()->GetDevice()->getTimer()->getRealTime();
    if (flags344 & 0x20000u) {
        if (unknown128 < static_cast<float>(sqrt(static_cast<double>(unknown116 * unknown116 + unknown120 * unknown120 + unknown124 * unknown124))) / 1000.0f * 3600.0f)
            flags344 &= ~0x20000u;
    }
    if (!(flags344 & 0x800u) && skidAmount <= 0) {
        if ((unknown132 != 1 && unknown132 != 2) && init136 == 1
            && (unknown509 || unknown508 || unknown507 || unknown506) && !(flags344 & 0x20000u)) {
            Stop();
            flags344 |= 96;
            init348 = time;
        }
        if ((flags344 & 32u) && time - init348 > 199)
            flags344 &= ~96u;
    }
    _processAIFlags();
    waitElapsed += elapsed;
    if (unknown984 > 0) accelerate(unknown984);
    else if (unknown984 < 0) brake(-unknown984);
    if (unknown988 > 0) turn(true, unknown988);
    else if (unknown988 < 0) turn(false, -unknown988);
    if (unknown992 > 0) turn(true, unknown992);
    else if (unknown992 < 0) turn(false, -unknown992);
    const float elapsedFloat = static_cast<float>(elapsed);
    init389 = false;
    init392 = 0;
    if (flags344 & 1) {
        if (unknown132 == 3) {
            init392 = init164 * accelerationAmount;
        } else {
            const float base = init156;
            const VehicleUpdateGearProfile& profile = _ZN8gameloft7vehicle13gear_profiles8profilesE[gearProfile];
            float low = base * profile.accelerationFactors[gear - 1];
            float high = profile.accelerationFactors[gear] * init156;
            float fraction;
            if (gear == 1)
                fraction = (speed / 1000.0f * 3600.0f) / static_cast<float>(profile.shiftSpeeds[gear - 1]);
            else
                fraction = ((speed / 1000.0f * 3600.0f) - static_cast<float>(profile.shiftSpeeds[gear - 2]))
                    / static_cast<float>(profile.shiftSpeeds[gear - 1] - profile.shiftSpeeds[gear - 2]);
            fraction = clamp(fraction, 0.0f, 1.0f);
            init392 = ((high - low) * fraction + low) * accelerationAmount;
        }
        init396 += elapsedFloat / -100.0f;
        if (init396 < 0) init396 = 0;
        wakeVehicleUpdateBody(collisionBody);
    } else if (flags344 & 2) {
        if (init396 < 80) init396 = 80;
        if (unknown132 == 1) {
            init392 = -init164 * brakeAmount;
        } else if (!(flags344 & 0x800u)) {
            if (!(flags344 & 0x40u)) {
                init392 = -init160 * brakeAmount;
                wakeVehicleUpdateBody(collisionBody);
            }
        } else {
            if (!(unknown511 & 1)) Stop();
            flags344 |= 2;
        }
    } else if (flags344 & 8) {
        init392 = -init160 * brakeAmount;
    } else {
        init389 = true;
    }
    float magnitude = vector3d<float>(unknown116, unknown120, unknown124).getLength();
    if (!(flags344 & 4)) {
        const vector3d<float> force = -basisY * (magnitude * 100.0f / 200.0f) * elapsedFloat;
        unknown56 += force.X;
        unknown60 += force.Y;
        unknown64 += force.Z;
        reinterpret_cast<vector3d<float>*>(&unknown56)->normalize();
    }
    speed = magnitude;
    float kph = magnitude / 1000.0f * 3600.0f;
    if (PlayerTest::GetPlayer()->getVehicle() == this)
        AchievementManager::s_achievementManager->recordVehicleSpeed(static_cast<int>(kph));
    if (!(unknown511 & 1) && leftCollisionBody && rightCollisionBody) {
        if (speed < 0.1f && init389) {
            rightCollisionBody->linearVelocity.x = rightCollisionBody->linearVelocity.y = 0;
            rightCollisionBody->angularVelocity = 0;
            leftCollisionBody->linearVelocity.x = leftCollisionBody->linearVelocity.y = 0;
            leftCollisionBody->angularVelocity = 0;
            collisionBody->linearVelocity.x = collisionBody->linearVelocity.y = 0;
            collisionBody->angularVelocity = 0;
        }
    }
    if (leftCollisionBody && rightCollisionBody) {
        unknown752 += unknown116 * unknown116 + unknown120 * unknown120 + unknown124 * unknown124;
        unknown756 += unknown116 * unknown116 + unknown120 * unknown120 + unknown124 * unknown124 - (init104 * init104 + init108 * init108 + init112 * init112);
        vector3d<float> angles;
        wheelNodes[2]->getRotation().toEulerDegree(angles);
        angles *= 0.01745329238474369f;
        wheelNodes[2]->setRotation(quaternion(angles + vector3d<float>(((unknown132 == 3 ? 1.0f : -1.0f) * static_cast<float>(__builtin_sqrtf(rightCollisionBody->linearVelocity.x * rightCollisionBody->linearVelocity.x + rightCollisionBody->linearVelocity.y * rightCollisionBody->linearVelocity.y)) / 25.0f)
            * static_cast<float>(elapsed) / 16.66666603088379f, 0, 0)));
        wheelNodes[3]->getRotation().toEulerDegree(angles);
        angles *= 0.01745329238474369f;
        wheelNodes[3]->setRotation(quaternion(angles + vector3d<float>(((unknown132 == 3 ? 1.0f : -1.0f) * static_cast<float>(__builtin_sqrtf(rightCollisionBody->linearVelocity.x * rightCollisionBody->linearVelocity.x + rightCollisionBody->linearVelocity.y * rightCollisionBody->linearVelocity.y)) / 25.0f)
            * static_cast<float>(elapsed) / 16.66666603088379f, 0, 0)));
        init980 += ((unknown132 != 3 ? -1.0f : 1.0f) * static_cast<float>(__builtin_sqrtf(leftCollisionBody->linearVelocity.x * leftCollisionBody->linearVelocity.x + leftCollisionBody->linearVelocity.y * leftCollisionBody->linearVelocity.y)) / 25.0f)
            * static_cast<float>(elapsed) / 16.66666603088379f;
        quaternion steering;
        quaternion wheel;
        steering.fromAngleAxis(-reinterpret_cast<b2RevoluteJoint*>(init644)->GetJointAngle(), vector3d<float>(0, 0, 1));
        wheel.fromAngleAxis(init980, vector3d<float>(1, 0, 0));
        wheelNodes[0]->setRotation(steering * wheel);
        wheelNodes[1]->setRotation(steering * wheel);
    }
    init136 = unknown132;
    unsigned int displayedSpeed = static_cast<unsigned int>(kph);
    _shiftGears(displayedSpeed);
    _ZN7Vehicle12playDriveSfxEj(this, displayedSpeed);
    if (kph > 10) {
        if (isDoorOpened(true) && !leftDoorTransition) closeDoor(true);
        if (isDoorOpened(false) && !rightDoorTransition) closeDoor(false);
    }
    if (carSoundMode)
        UpdateCarSounds();
}
#endif

Vehicle::~Vehicle()
{
    _cleanupSounds();
    stopSiren();
    PlayerTest* player = PlayerTest::GetPlayer();
    if (flags344 & (1u << 16)) {
        showHighlight(-1);
        ScriptManager::displayOnMinimap(this, false, true);
    }
    if (PlayerTest::GetPlayer()) {
        if (PlayerTest::GetPlayer()->getVehicle() == this) {
            player->stopDriving(playertest::PlayerCarState::MovingOut, true);
            player->setVehicle(0);
            player->unknown312 = 0;
            player->setLastUsedVehicle(0);
        }
        if (PlayerTest::GetPlayer()->unknown368 == this) {
            player->initMoveTo(0);
            player->stopMoving(false);
            player->flags240 &= ~0x1000u;
        }
    }
    if (collisionBody) {
        DestroyWheels();
        if (collisionBody->data) {
            ::operator delete(collisionBody->data);
            collisionBody->data = 0;
        }
        PhysicAttributes::s_world->DestroyBody(collisionBody);
        collisionBody = 0;
    }
    if (unknown24) {
        delete unknown24;
        unknown24 = 0;
    }
    Application* app = Application::GetInstance();
    EventManager* events = app->GetEventManager();
    {
        EvVehicleDestroyed event(this);
        events->raise(event);
    }
    delete carSounds;
    delete carSoundParameters;
    delete[] enterAnim;
    delete[] exitAnim;
    delete[] closeDoorAnim;
    delete[] init748;
    delete[] init768;
    delete[] init772;
    explosionAnimator->drop();
    if (!hasSceneNodePool() && enabledSceneNode) {
        app->GetDevice()->getSceneManager()->getRootSceneNode()->removeChild(enabledSceneNode);
        enabledSceneNode = 0;
    }
    for (int i = 0; i < 4; ++i) {
        if (wheelTrails[i]) {
            GS3DStuff::GetTrailMgr()->FreeTrail(wheelTrails[i]);
            wheelTrails[i] = 0;
        }
    }
}

#include "../core/CameraManager.h"
#include "../hud/MiniMap.h"
#include "../input/CControlManager.h"
void Vehicle::disable()
{
    if (!isEnabled())
        return;
    if (flags344 & 0x02000000u)
        tagForKill(false);

    PlayerTest* player = PlayerTest::GetPlayer();
    SavePrimaryInterface* primary = player;
    if (primary->getVehicle() == this) {
        CHudManager* hud = Application::GetInstance()->GetHudManager();
        Character* character = reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(player));
        if (hud->minimap)
            static_cast<MiniMap*>(hud->minimap)->setFollowedObject(character);
#if defined(__APPLE__)
        if (character->isInVehicle()) {
#else
        if ((player->flags240 & 0x400u) && character->getVehicle()) {
#endif
            player->stopDriving(playertest::PlayerCarState::MovingOut, true);
            character->setAnimation(165, 1.0f, false, false, false);
            Application::GetInstance()->GetHudManager()->walking();
            Application::GetInstance()->GetControlManager()->exitCar(true);
        } else {
#if defined(__APPLE__)
            CameraManager::getInstance()->enterMode(0, character, 0.6f, 0); // the iPad blends for 0.6 s
#else
            CameraManager::getInstance()->enterMode(0, character, 0.3f, 0);
#endif
        }
        primary->setVehicle(0);
    }
    if (static_cast<const LevelObject*>(this) == player->lastHitVehicle)
        player->lastHitVehicle = 0;
    if (player->target == this) {
        static_cast<SavePositionInterface*>(player)->SetTarget(0);
        player->_SetTarget(0, true);
    }
    if (static_cast<Vehicle*>(player->unknown368) == this)
        player->unknown368 = 0;
    if (static_cast<Vehicle*>(player->unknown312) == this)
        player->unknown312 = 0;

    stopSiren();
    _cleanupSounds();
    cleanupTargetDetection();
    repair();
    Stop();
    clean();
    cleanTargets();
    aiTarget = 0;

    EventManager* events = Application::GetInstance()->GetEventManager();
#if defined(__APPLE__)
    EvVehicleDeactivated notice(this);
    events->raise(notice);
    flags344 = 1u << 23;
    LevelObject::disable();
#else
    unsigned int storage[sizeof(EvVehicleDeactivated) / sizeof(unsigned int)];
    EvVehicleDeactivated* event = new (storage) EvVehicleDeactivated(this);
    events->raise(*event);
    flags344 = 1u << 23;
    LevelObject::disable();
    _ZN20EvVehicleDeactivatedD1Ev(event);
#endif
}
void Vehicle::OnDespawn()
{
    LevelObject::OnDespawn();
    unknown960Word = -5000;
    unknown4 &= ~0x800u;
    stopSiren();
    cleanupTargetDetection();
    repair();
    Stop();
    clean();
    cleanTargets();
    aiTarget = 0;

    PlayerTest* player = PlayerTest::GetPlayer();
    if (static_cast<const LevelObject*>(this) == player->lastHitVehicle)
        player->lastHitVehicle = 0;
    if (player->target == this) {
        static_cast<SavePositionInterface*>(player)->SetTarget(0);
        player->_SetTarget(0, true);
    }
    SavePrimaryInterface* primary = player;
    if (primary->getVehicle() == this)
        primary->setVehicle(0);
    if (static_cast<Vehicle*>(player->unknown368) == this)
        player->unknown368 = 0;
    if (static_cast<Vehicle*>(player->unknown312) == this)
        player->unknown312 = 0;

    EventManager* events = Application::GetInstance()->GetEventManager();
    unsigned int storage[sizeof(EvVehicleDeactivated) / sizeof(unsigned int)];
    EvVehicleDeactivated* event = new (storage) EvVehicleDeactivated(this);
    events->raise(*event);
    flags344 = 1u << 23;
    if (hasSceneNodePool())
        dropSceneNode();
    else
        sceneNode->setVisible(false);
#if defined(__APPLE__)
    // The iPad never calls the event destructor here; it sets its flag.
    ipadUnknown148 = true;
#else
    _ZN20EvVehicleDeactivatedD1Ev(event);
#endif
}

// Observed root-scene view: CRootSceneNode places ISceneNode 100 bytes in;
// field 40 points at a record whose field 8 is the stored setup value.
namespace {
// Scene-node, texture and effect names read by Vehicle::setupSceneNode.
const char vehicleSetupDoorFrontLeft[] = "dummy_door_front_left-node";
const char vehicleSetupDoorFrontRight[] = "dummy_door_front_right-node";
const char vehicleSetupBodySkin[] = "car_body-mesh-morpher-skin";
const char vehicleSetupInterior[] = "interior-node";
const char vehicleSetupTexture[] = "./car_texture.tga";
const char vehicleSetupDamageTexture[] = "./car_texture_damage.tga";
const char vehicleSetupWheelFrontLeft[] = "wheel_front_left-node";
const char vehicleSetupWheelFrontRight[] = "wheel_front_right-node";
const char vehicleSetupWheelBackLeft[] = "wheel_back_left-node";
const char vehicleSetupWheelBackRight[] = "wheel_back_right-node";
const char vehicleSetupBodyNode[] = "car_body-node";
const char vehicleSetupSmokeDummy[] = "dummy_p_smoke_00-node";
const char vehicleSetupSmokeEffect[] = "./p_smoke_00.bdae";
const char vehicleSetupFireEffect[] = "./p_fire_00.bdae";
const char vehicleSetupShadowNode[] = "shadow-node";
}

struct VehicleSetupRootRecord {
    unsigned char unknown0[8];
    void* value8;
};
struct VehicleSetupRootView {
    unsigned char unknown0[40];
    VehicleSetupRootRecord* record40;
};

#if defined(__APPLE__)
// iPad 0x41924: per-model texture pair (the 0x3035 model picks by a "pink" name),
// a hidden burn spot, a guarded shadow and larger smoke/fire pools.
void Vehicle::setupSceneNode(int id, irr::scene::ISceneNode* node, int count, void** params)
{
    using namespace irr;
    LevelObject::setupSceneNode(id, node, count, params);
    IrrlichtDevice* device = Application::GetInstance()->GetDevice();
    video::IVideoDriver* driver = device->getVideoDriver();
    GS3DStuff::SetColor(node, video::SColor(255, 102, 102, 102), GS3DStuff::Color3);
    GS3DStuff::SetColor(node, video::SColor(255, 229, 229, 229), GS3DStuff::Color2);
    params[0] = reinterpret_cast<VehicleSetupRootView*>(static_cast<collada::CRootSceneNode*>(node))->record40->value8;
    scene::ISceneNodeAnimator* animator =
        collada::CColladaDatabase::constructAnimator(init768, &collada::CColladaDatabase::DefaultFactory);
    node->addAnimator(animator);
    params[1] = animator;
    animator->drop();
    animator = collada::CColladaDatabase::constructAnimator(init772, &collada::CColladaDatabase::DefaultFactory);
    node->addAnimator(animator);
    params[2] = animator;
    animator->drop();
    params[3] = node->getSceneNodeFromUID("dummy_door_front_left-node");
    params[4] = node->getSceneNodeFromUID("dummy_door_front_right-node");
    params[5] = node->getSceneNodeFromUID("car_body-mesh-morpher-skin");
    params[6] = node->getSceneNodeFromUID("interior-node");
    // Model ids 0x302f + n, compared directly on vehicleIndex.
    if (vehicleIndex == 0x302f || vehicleIndex == 0x3037 || vehicleIndex == 0x303c || vehicleIndex == 0x303a ||
        vehicleIndex == 0x303b || vehicleIndex == 0x3032 || vehicleIndex == 0x3031) {
        params[7] = driver->getTexture("./car_texture_01.tga");
        params[8] = driver->getTexture("./car_texture_damage_01.tga");
    } else if (vehicleIndex == 0x3038 || vehicleIndex == 0x3039 ||
               (vehicleIndex == 0x3035 && unknown28String.find("pink") >= 0) || vehicleIndex == 0x3036) {
        params[7] = driver->getTexture("./car_texture_02.tga");
        params[8] = driver->getTexture("./car_texture_damage_02.tga");
    } else if (vehicleIndex == 0x3033 || (vehicleIndex == 0x3035 && unknown28String.find("pink") < 0) ||
               vehicleIndex == 0x3030) {
        params[7] = driver->getTexture("./car_texture_03.tga");
        params[8] = driver->getTexture("./car_texture_damage_03.tga");
    } else if (vehicleIndex == 0x3034 || vehicleIndex == 0x303d) {
        params[7] = driver->getTexture("./car_texture_04.tga");
        params[8] = driver->getTexture("./car_texture_damage_04.tga");
    } else {
        params[7] = driver->getTexture("./car_texture.tga");
        params[8] = driver->getTexture("./car_texture_damage.tga");
    }
    params[9] = node->getSceneNodeFromUID("car_body-mesh-morpher-skin");
    if (scene::ISceneNode* burnSpot = node->getSceneNodeFromUID("burn_spot-node"))
        burnSpot->setVisible(false);
    if (scene::ISceneNode* shadow = node->getSceneNodeFromUID("shadow-node")) {
        shadow->getChildren().first->value->setRenderingLayer(1);
        GS3DStuff::SetColor(shadow, video::SColor(255, 0, 0, 0), GS3DStuff::Color3);
        GS3DStuff::SetColor(shadow, video::SColor(255, 255, 255, 255), GS3DStuff::Color0);
        GS3DStuff::SetColor(shadow, video::SColor(255, 255, 255, 255), GS3DStuff::Color1);
        GS3DStuff::SetColor(shadow, video::SColor(255, 255, 255, 255), GS3DStuff::Color2);
        GS3DStuff::SetMaterialFlag(shadow, video::MaterialFlag1024, false);
        GS3DStuff::SetMaterialFlag(shadow, video::MaterialFlag512, false);
        GS3DStuff::SetMaterialFlag(shadow, video::MaterialFlag4, true);
        device->getSceneManager()->getRootSceneNode()->addChild(shadow);
        params[10] = shadow;
    }
    params[11] = node->getSceneNodeFromUID("wheel_front_left-node");
    params[12] = node->getSceneNodeFromUID("wheel_front_right-node");
    params[13] = node->getSceneNodeFromUID("wheel_back_left-node");
    params[14] = node->getSceneNodeFromUID("wheel_back_right-node");
    params[15] = node->getSceneNodeFromUID("car_body-node");
    params[16] = node->getSceneNodeFromUID("dummy_p_smoke_00-node");
    if (params[16]) {
        SceneNodeManager* manager = SceneNodeManager::getInstance();
        params[17] = reinterpret_cast<void*>(manager->findOrCreatePool("./p_smoke_00.bdae", 22, _ZN12CGameFactory11getInstanceEv()));
        manager = SceneNodeManager::getInstance();
        params[18] = reinterpret_cast<void*>(manager->findOrCreatePool("./p_fire_00.bdae", 12, _ZN12CGameFactory11getInstanceEv()));
    }
}
#else
void Vehicle::setupSceneNode(int id, irr::scene::ISceneNode* node, int count, void** params)
{
    using namespace irr;
    LevelObject::setupSceneNode(id, node, count, params);
    IrrlichtDevice* device = Application::GetInstance()->GetDevice();
    video::IVideoDriver* driver = device->getVideoDriver();
    GS3DStuff::SetColor(node, video::SColor(255, 102, 102, 102), GS3DStuff::Color3);
    GS3DStuff::SetColor(node, video::SColor(255, 229, 229, 229), GS3DStuff::Color2);
    params[0] = reinterpret_cast<VehicleSetupRootView*>(static_cast<collada::CRootSceneNode*>(node))->record40->value8;
    scene::ISceneNodeAnimator* animator =
        collada::CColladaDatabase::constructAnimator(init768, &collada::CColladaDatabase::DefaultFactory);
    node->addAnimator(animator);
    params[1] = animator;
    animator->drop();
    animator = collada::CColladaDatabase::constructAnimator(init772, &collada::CColladaDatabase::DefaultFactory);
    node->addAnimator(animator);
    params[2] = animator;
    animator->drop();
    params[3] = node->getSceneNodeFromUID(vehicleSetupDoorFrontLeft);
    params[4] = node->getSceneNodeFromUID(vehicleSetupDoorFrontRight);
    params[5] = node->getSceneNodeFromUID(vehicleSetupBodySkin);
    params[6] = node->getSceneNodeFromUID(vehicleSetupInterior);
    params[7] = driver->getTexture(vehicleSetupTexture);
    params[8] = driver->getTexture(vehicleSetupDamageTexture);
    params[9] = node->getSceneNodeFromUID(vehicleSetupBodySkin);
    scene::ISceneNode* shadow = node->getSceneNodeFromUID(vehicleSetupShadowNode);
    shadow->getChildren().first->value->setRenderingLayer(1);
    GS3DStuff::SetColor(shadow, video::SColor(255, 0, 0, 0), GS3DStuff::Color3);
    GS3DStuff::SetColor(shadow, video::SColor(255, 255, 255, 255), GS3DStuff::Color0);
    GS3DStuff::SetColor(shadow, video::SColor(255, 255, 255, 255), GS3DStuff::Color1);
    GS3DStuff::SetColor(shadow, video::SColor(255, 255, 255, 255), GS3DStuff::Color2);
    GS3DStuff::SetMaterialFlag(shadow, video::MaterialFlag1024, false);
    GS3DStuff::SetMaterialFlag(shadow, video::MaterialFlag512, false);
    GS3DStuff::SetMaterialFlag(shadow, video::MaterialFlag4, true);
    device->getSceneManager()->getRootSceneNode()->addChild(shadow);
    params[10] = shadow;
    params[11] = node->getSceneNodeFromUID(vehicleSetupWheelFrontLeft);
    params[12] = node->getSceneNodeFromUID(vehicleSetupWheelFrontRight);
    params[13] = node->getSceneNodeFromUID(vehicleSetupWheelBackLeft);
    params[14] = node->getSceneNodeFromUID(vehicleSetupWheelBackRight);
    params[15] = node->getSceneNodeFromUID(vehicleSetupBodyNode);
    params[16] = node->getSceneNodeFromUID(vehicleSetupSmokeDummy);
    if (params[16]) {
        SceneNodeManager* manager = SceneNodeManager::getInstance();
        params[17] = reinterpret_cast<void*>(manager->findOrCreatePool(vehicleSetupSmokeEffect, 5, _ZN12CGameFactory11getInstanceEv()));
        manager = SceneNodeManager::getInstance();
        params[18] = reinterpret_cast<void*>(manager->findOrCreatePool(vehicleSetupFireEffect, 5, _ZN12CGameFactory11getInstanceEv()));
    }
}
#endif

// Asset name passed to loadExplosion by Vehicle::Load.
namespace {
const char vehicleLoadExplosionAsset[] = "./anim_car_explode.bdae";
}

// Observed Vehicle words the header still declares as other types:
// offset 176 holds a float and offset 928 an int copied from the record.
#if defined(__APPLE__)
// iPad 0x4a37c stores these two Load fields at 196 and 952.
struct VehicleLoadView {
    unsigned char unknown0[196];
    float value176;
    unsigned char unknown200[952 - 200];
    int value928;
};
#else
struct VehicleLoadView {
    unsigned char unknown0[176];
    float value176;
    unsigned char unknown180[928 - 180];
    int value928;
};
#endif

#if defined(__APPLE__)
// iPad 0x4a37c: Load with setupSceneNode's per-model textures and a guarded shadow.
void Vehicle::Load(const Structs::Car& data)
{
    using namespace irr;
    VehicleLoadView* view = reinterpret_cast<VehicleLoadView*>(this);
    LevelObject::Load(data, CCarFactory::getInstance());
    vehicleIndex = data.unknown80;
    init768 = data.unknown132;
    init772 = data.unknown172;
    view->value928 = data.unknown16;
    unknown240 = data.unknown72;
    gearProfile = data.unknown124;
    init156 = data.unknown104;
    init160 = data.unknown168;
    init164 = data.unknown76;
    mass = data.unknown148;
    init180 = mass * 9.80665;
    init184 = data.unknown88;
    view->value176 = data.unknown212;
    skidThreshold = data.unknown204;
    unknown188 = (float)data.unknown160 * 1000.0f / 3600.0f;
    defaultRadioStation = data.unknown96;
    init200 = data.unknown224;
    init204 = data.unknown136;
    init208 = data.unknown192;
    init212 = data.unknown180;
    init216 = data.unknown184;
    init220 = data.unknown188;
    tireTrailWidth = data.unknown220;
    init228 = data.unknown216;
    repairPrice = data.unknown92;
    init232 = data.unknown196;
    init236 = data.unknown200;
    enterAnim = data.unknown108;
    exitAnim = data.unknown116;
    closeDoorAnim = data.unknown84;
    unknown912 = data.unknown208;
    maxHealth = data.unknown156;
    health = data.unknown128;
    cameraMinDistance = data.unknown164;
    cameraSideDistance = data.unknown152;
    cameraPositionHeight = data.unknown100;
    cameraLookHeight = data.unknown144;
    cameraLookAhead = data.unknown140;
    entryAnimationScale = data.unknown112;
    doorAnimationScale = data.unknown120;
    if (!hasSceneNodePool()) {
        GS3DStuff::SetColor(sceneNode, video::SColor(255, 102, 102, 102), GS3DStuff::Color3);
        GS3DStuff::SetColor(sceneNode, video::SColor(255, 229, 229, 229), GS3DStuff::Color2);
        IrrlichtDevice* device = Application::GetInstance()->GetDevice();
        video::IVideoDriver* driver = device->getVideoDriver();
        core::vector3d<float> angles;
        GetRotation().toEulerDegree(angles);
        rotationX = angles.X;
        rotationY = angles.Y;
        rotationZ = angles.Z;
        VehicleSetupRootRecord* record =
            reinterpret_cast<VehicleSetupRootView*>(static_cast<collada::CRootSceneNode*>(sceneNode))->record40;
        repairVisualState = reinterpret_cast<VehicleRepairVisualState*>(record->value8);
        leftDoorAnimator = collada::CColladaDatabase::constructAnimator(init768, &collada::CColladaDatabase::DefaultFactory);
        rightDoorAnimator = collada::CColladaDatabase::constructAnimator(init772, &collada::CColladaDatabase::DefaultFactory);
        sceneNode->addAnimator(leftDoorAnimator);
        leftDoorAnimator->drop();
        sceneNode->addAnimator(rightDoorAnimator);
        rightDoorAnimator->drop();
        leftDoor = sceneNode->getSceneNodeFromUID("dummy_door_front_left-node");
        rightDoor = sceneNode->getSceneNodeFromUID("dummy_door_front_right-node");
        skinnedMesh = reinterpret_cast<collada::CSkinnedMeshSceneNode*>(sceneNode->getSceneNodeFromUID("car_body-mesh-morpher-skin"));
        interior = sceneNode->getSceneNodeFromUID("interior-node");
        // Same per-model texture pair as setupSceneNode (iPad 0x41924).
        if (vehicleIndex == 0x302f || vehicleIndex == 0x3037 || vehicleIndex == 0x303c || vehicleIndex == 0x303a ||
            vehicleIndex == 0x303b || vehicleIndex == 0x3032 || vehicleIndex == 0x3031) {
            repairTexture = driver->getTexture("./car_texture_01.tga");
            damageTexture = driver->getTexture("./car_texture_damage_01.tga");
        } else if (vehicleIndex == 0x3038 || vehicleIndex == 0x3039 ||
                   (vehicleIndex == 0x3035 && unknown28String.find("pink") >= 0) || vehicleIndex == 0x3036) {
            repairTexture = driver->getTexture("./car_texture_02.tga");
            damageTexture = driver->getTexture("./car_texture_damage_02.tga");
        } else if (vehicleIndex == 0x3033 || (vehicleIndex == 0x3035 && unknown28String.find("pink") < 0) ||
                   vehicleIndex == 0x3030) {
            repairTexture = driver->getTexture("./car_texture_03.tga");
            damageTexture = driver->getTexture("./car_texture_damage_03.tga");
        } else if (vehicleIndex == 0x3034 || vehicleIndex == 0x303d) {
            repairTexture = driver->getTexture("./car_texture_04.tga");
            damageTexture = driver->getTexture("./car_texture_damage_04.tga");
        } else {
            repairTexture = driver->getTexture("./car_texture.tga");
            damageTexture = driver->getTexture("./car_texture_damage.tga");
        }
        repairMaterialNode = sceneNode->getSceneNodeFromUID("car_body-mesh-morpher-skin");
        enabledSceneNode = sceneNode->getSceneNodeFromUID("shadow-node");
        if (enabledSceneNode) {
            enabledSceneNode->getChildren().first->value->setRenderingLayer(1);
            GS3DStuff::SetColor(enabledSceneNode, video::SColor(255, 0, 0, 0), GS3DStuff::Color3);
            GS3DStuff::SetColor(enabledSceneNode, video::SColor(255, 255, 255, 255), GS3DStuff::Color0);
            GS3DStuff::SetColor(enabledSceneNode, video::SColor(255, 255, 255, 255), GS3DStuff::Color1);
            GS3DStuff::SetColor(enabledSceneNode, video::SColor(255, 255, 255, 255), GS3DStuff::Color2);
            GS3DStuff::SetMaterialFlag(enabledSceneNode, video::MaterialFlag1024, false);
            GS3DStuff::SetMaterialFlag(enabledSceneNode, video::MaterialFlag512, false);
            GS3DStuff::SetMaterialFlag(enabledSceneNode, video::MaterialFlag4, true);
        }
        wheelNodes[0] = sceneNode->getSceneNodeFromUID("wheel_front_left-node");
        wheelNodes[1] = sceneNode->getSceneNodeFromUID("wheel_front_right-node");
        wheelNodes[2] = sceneNode->getSceneNodeFromUID("wheel_back_left-node");
        wheelNodes[3] = sceneNode->getSceneNodeFromUID("wheel_back_right-node");
        exterior = sceneNode->getSceneNodeFromUID("car_body-node");
        if (unknown4 & 1u)
            CreateBody();
        enableSkinning(false);
        enableBackfaceCulling(true);
        toggleInterior(false);
        device->getSceneManager()->getRootSceneNode()->addChild(enabledSceneNode);
    }
    loadExplosion(vehicleLoadExplosionAsset);
    carSounds = new CarSounds();
    if (carSounds) {
        carSoundParameters = new CarSoundParameters();
        carSoundMode = 0;
        carSoundParameters->load = 0;
        soundMaximumSpeed = data.unknown160;
        soundLoadCountdown = 0;
        switch (data.unknown176) {
        case 0: Init4CylNaSounds(); break;
        case 2: InitV6TurboSounds(); break; // case order as laid out in iPad 0x4a37c
        case 3: InitV8Z06Sounds(); break;
        case 1: InitV6naSounds(); break;
        }
    }
    switch (GetMetatype()) { // case order as laid out in iPad 0x4a37c
    case 38:
        driverMetatype = 49;
        driverBehavior = 0;
        break;
    case 5:
        driverMetatype = 106;
        driverBehavior = 0;
        break;
    }
}
#else
void Vehicle::Load(const Structs::Car& data)
{
    using namespace irr;
    VehicleLoadView* view = reinterpret_cast<VehicleLoadView*>(this);
    LevelObject::Load(data, CCarFactory::getInstance());
    vehicleIndex = data.unknown80;
    init768 = data.unknown132;
    init772 = data.unknown172;
    view->value928 = data.unknown16;
    unknown240 = data.unknown72;
    gearProfile = data.unknown124;
    init156 = data.unknown104;
    init160 = data.unknown168;
    init164 = data.unknown76;
    mass = data.unknown148;
    init180 = mass * 9.80665;
    init184 = data.unknown88;
    view->value176 = data.unknown212;
    skidThreshold = data.unknown204;
    unknown188 = (float)data.unknown160 * 1000.0f / 3600.0f;
    defaultRadioStation = data.unknown96;
    init200 = data.unknown224;
    init204 = data.unknown136;
    init208 = data.unknown192;
    init212 = data.unknown180;
    init216 = data.unknown184;
    init220 = data.unknown188;
    tireTrailWidth = data.unknown220;
    init228 = data.unknown216;
    repairPrice = data.unknown92;
    init232 = data.unknown196;
    init236 = data.unknown200;
    enterAnim = data.unknown108;
    exitAnim = data.unknown116;
    closeDoorAnim = data.unknown84;
    unknown912 = data.unknown208;
    maxHealth = data.unknown156;
    health = data.unknown128;
    cameraMinDistance = data.unknown164;
    cameraSideDistance = data.unknown152;
    cameraPositionHeight = data.unknown100;
    cameraLookHeight = data.unknown144;
    cameraLookAhead = data.unknown140;
    entryAnimationScale = data.unknown112;
    doorAnimationScale = data.unknown120;
    if (!hasSceneNodePool()) {
        GS3DStuff::SetColor(sceneNode, video::SColor(255, 102, 102, 102), GS3DStuff::Color3);
        GS3DStuff::SetColor(sceneNode, video::SColor(255, 229, 229, 229), GS3DStuff::Color2);
        IrrlichtDevice* device = Application::GetInstance()->GetDevice();
        video::IVideoDriver* driver = device->getVideoDriver();
        core::vector3d<float> angles;
        GetRotation().toEulerDegree(angles);
        rotationX = angles.X;
        rotationY = angles.Y;
        rotationZ = angles.Z;
        scene::ISceneNode* node = sceneNode;
        VehicleSetupRootRecord* record = !node
            ? reinterpret_cast<VehicleSetupRootView*>(node)->record40
            : reinterpret_cast<VehicleSetupRootView*>(static_cast<collada::CRootSceneNode*>(node))->record40;
        repairVisualState = reinterpret_cast<VehicleRepairVisualState*>(record->value8);
        leftDoorAnimator = collada::CColladaDatabase::constructAnimator(init768, &collada::CColladaDatabase::DefaultFactory);
        rightDoorAnimator = collada::CColladaDatabase::constructAnimator(init772, &collada::CColladaDatabase::DefaultFactory);
        sceneNode->addAnimator(leftDoorAnimator);
        leftDoorAnimator->drop();
        sceneNode->addAnimator(rightDoorAnimator);
        rightDoorAnimator->drop();
        leftDoor = sceneNode->getSceneNodeFromUID(vehicleSetupDoorFrontLeft);
        rightDoor = sceneNode->getSceneNodeFromUID(vehicleSetupDoorFrontRight);
        skinnedMesh = reinterpret_cast<collada::CSkinnedMeshSceneNode*>(sceneNode->getSceneNodeFromUID(vehicleSetupBodySkin));
        interior = sceneNode->getSceneNodeFromUID(vehicleSetupInterior);
        repairTexture = driver->getTexture(vehicleSetupTexture);
        damageTexture = driver->getTexture(vehicleSetupDamageTexture);
        repairMaterialNode = sceneNode->getSceneNodeFromUID(vehicleSetupBodySkin);
        enabledSceneNode = sceneNode->getSceneNodeFromUID(vehicleSetupShadowNode);
        enabledSceneNode->getChildren().first->value->setRenderingLayer(1);
        GS3DStuff::SetColor(enabledSceneNode, video::SColor(255, 0, 0, 0), GS3DStuff::Color3);
        GS3DStuff::SetColor(enabledSceneNode, video::SColor(255, 255, 255, 255), GS3DStuff::Color0);
        GS3DStuff::SetColor(enabledSceneNode, video::SColor(255, 255, 255, 255), GS3DStuff::Color1);
        GS3DStuff::SetColor(enabledSceneNode, video::SColor(255, 255, 255, 255), GS3DStuff::Color2);
        GS3DStuff::SetMaterialFlag(enabledSceneNode, video::MaterialFlag1024, false);
        GS3DStuff::SetMaterialFlag(enabledSceneNode, video::MaterialFlag512, false);
        GS3DStuff::SetMaterialFlag(enabledSceneNode, video::MaterialFlag4, true);
        wheelNodes[0] = sceneNode->getSceneNodeFromUID(vehicleSetupWheelFrontLeft);
        wheelNodes[1] = sceneNode->getSceneNodeFromUID(vehicleSetupWheelFrontRight);
        wheelNodes[2] = sceneNode->getSceneNodeFromUID(vehicleSetupWheelBackLeft);
        wheelNodes[3] = sceneNode->getSceneNodeFromUID(vehicleSetupWheelBackRight);
        exterior = sceneNode->getSceneNodeFromUID(vehicleSetupBodyNode);
        if (unknown4 & 1u)
            CreateBody();
        enableSkinning(false);
        enableBackfaceCulling(true);
        toggleInterior(false);
        device->getSceneManager()->getRootSceneNode()->addChild(enabledSceneNode);
    }
    loadExplosion(vehicleLoadExplosionAsset);
    carSounds = new CarSounds();
    if (carSounds) {
        carSoundParameters = new CarSoundParameters();
        carSoundMode = 0;
        carSoundParameters->load = 0;
        soundMaximumSpeed = data.unknown160;
        soundLoadCountdown = 0;
        switch (data.unknown176) {
        case 0: Init4CylNaSounds(); break;
        case 1: InitV6naSounds(); break;
        case 2: InitV6TurboSounds(); break;
        case 3: InitV8Z06Sounds(); break;
        }
    }
    switch (GetMetatype()) {
    case 5:
        driverMetatype = 104;
        driverBehavior = 0;
        break;
    case 38:
        driverMetatype = 48;
        driverBehavior = 0;
        break;
    }
}
#endif

struct VehicleDropSceneView {
    unsigned char pad0[316 + WCH_VEHICLE_VIEW_SHIFT];
    irr::scene::ISceneNode* leftDoor;
    irr::scene::ISceneNode* rightDoor;
    irr::collada::CSkinnedMeshSceneNode* skinnedMesh;
    irr::scene::ISceneNode* interior;
    unsigned char pad332[408 - 332];
    irr::video::ITexture* repairTexture;
    irr::video::ITexture* damageTexture;
    irr::scene::ISceneNode* repairMaterialNode;
    unsigned char pad420[672 - 420];
    irr::scene::ISceneNode* enabledSceneNode;
    irr::scene::ISceneNode* wheelNodes[4];
    irr::scene::ISceneNode* exterior;
    unsigned char pad696[760 - 696];
    irr::scene::ISceneNodeAnimator* leftDoorAnimator;
    irr::scene::ISceneNodeAnimator* rightDoorAnimator;
    unsigned char pad768[812 - 768];
    int scenePool812;
    irr::scene::ISceneNode* repairGlassNode;
    irr::scene::ISceneNode* sceneData820;
    int lightPool824;
    int lightPool828;
    irr::scene::ISceneNode* lightNodes[3];
    irr::scene::ISceneNode* lightNode844;
    irr::scene::ISceneNode* sceneData848;
    irr::scene::ISceneNode* sceneData852;
    unsigned char pad856[880 - 856];
    int scenePool880;
    irr::scene::ISceneNode* pooledNode884;
    irr::scene::ISceneNode* sceneData888;
    int scenePool892;
    irr::scene::ISceneNode* repairLightNode;
    unsigned char pad900[908 - 900];
    VehicleRepairVisualState* repairVisualState;
};

extern "C" void _ZN7Vehicle13dropSceneNodeEv(Vehicle* self)
{
    VehicleDropSceneView* view = reinterpret_cast<VehicleDropSceneView*>(self);
    if (view->enabledSceneNode)
        view->enabledSceneNode->setVisible(false);
    self->LevelObject::dropSceneNode();
    view->repairVisualState = 0;
    view->leftDoorAnimator = 0;
    view->rightDoorAnimator = 0;
    view->leftDoor = 0;
    view->rightDoor = 0;
    view->skinnedMesh = 0;
    view->interior = 0;
    view->repairTexture = 0;
    view->damageTexture = 0;
    view->repairMaterialNode = 0;
#if defined(__APPLE__)
    view->enabledSceneNode = 0; // the iPad clears it before the wheels
#endif
    view->wheelNodes[0] = 0;
    view->wheelNodes[1] = 0;
    view->wheelNodes[2] = 0;
    view->wheelNodes[3] = 0;
    view->exterior = 0;
    view->sceneData820 = 0;
    view->sceneData848 = 0;
    view->sceneData852 = 0;
#if !defined(__APPLE__)
    view->enabledSceneNode = 0;
#endif
    view->sceneData888 = 0;
    SceneNodeManager* manager = SceneNodeManager::getInstance();
    manager->drop(view->scenePool812, view->repairGlassNode);
    manager->drop(view->scenePool892, view->repairLightNode);
    manager->drop(view->lightPool824, view->lightNodes[0]);
    manager->drop(view->lightPool824, view->lightNodes[1]);
    manager->drop(view->lightPool828, view->lightNodes[2]);
    manager->drop(view->lightPool828, view->lightNode844);
    manager->drop(view->scenePool880, view->pooledNode884);
    view->repairGlassNode = 0;
    view->repairLightNode = 0;
    view->lightNodes[0] = 0;
    view->lightNodes[1] = 0;
    view->lightNodes[2] = 0;
    view->lightNode844 = 0;
    view->pooledNode884 = 0;
}


static inline bool isDrivenByPlayer(const LevelObject* vehicle)
{
    PlayerTest* player = PlayerTest::GetPlayer();
    LevelObject* car = player->unknown312;
    if (!car)
        car = player->unknown368;
    if (car != vehicle)
        return false;
    if (!PlayerTest::GetPlayer()->unknown372)
        return false;
    return true;
}

void Vehicle::_processAIFlags()
{
    using irr::core::vector3d;
    typedef vector3d<float> vector3df;
    if (!(flags344 & 0x800u))
        return;
    EventManager* events = Application::GetInstance()->GetEventManager();
    if (flags344 & 0x08000000u)
#if defined(__APPLE__)
        SoundManager::getInstance()->setSourcePos(242, sirenChannel, GetPosition()); // iPad siren id
#else
        SoundManager::getInstance()->setSourcePos(241, sirenChannel, GetPosition());
#endif
    if (flags344 & 0x80u) {
        if (unknown132 == 1) {
            brake(1.0f);
        } else {
            Stop();
            {
                events->raise(EvNPCVehicle(23, this));
            }
        }
        return;
    }
    if ((flags344 & 0x2000u) && aiTarget) {
#if defined(__APPLE__)
        // iPad: the squared distance is written out here (inlined, no weak call).
        const float distanceSQ = (aiTarget->GetPosition() - GetPosition()).getLengthSQ();
#else
        const float distanceSQ = aiTarget->GetPosition().getDistanceFromSQ(GetPosition());
#endif
        vector3df visiblePoint;
        if (distanceSQ < 9000000.0f && canSeeLevelObject(aiTarget, visiblePoint)) {
            if (!(flags344 & 0x4000u)) {
                flags344 |= 0x4000u;
                {
                    events->raise(EvNPCVehicle(18, this));
                }
                if (unknown240 == 3 && !(flags344 & 0x08000000u) && !isDrivenByPlayer(this))
                    playSiren();
            }
            if (flags344 & 0x100000u) {
                const vector3df targetPosition = aiTarget->GetPosition();
                const float targetY = targetPosition.Y;
                const float targetX = targetPosition.X;
                const vector3df front = GetFront();
                const float frontX = front.X;
                const float frontY = front.Y;
                float resultX;
                float productY;
#if defined(__APPLE__)
                // iPad: product first in the X sum of the first copy.
                if ((irr::os::Randomizer::rand() & 1) == 0) {
                    const float productX = frontY * 200.0f;
                    resultX = productX + targetX;
                    productY = frontX * 200.0f;
                } else {
                    const float productX = frontY * -200.0f;
                    resultX = productX + targetX;
                    productY = frontX * -200.0f;
                }
#else
                if ((irr::os::Randomizer::rand() & 1) == 0) {
                    const float productX = frontY * 200.0f;
                    resultX = targetX + productX;
                    productY = frontX * 200.0f;
                } else {
                    const float productX = frontY * -200.0f;
                    resultX = targetX + productX;
                    productY = frontX * -200.0f;
                }
#endif
                destination.X = resultX;
                destination.Y = productY + targetY;
                destination.Z = targetPosition.Z;
            } else if (flags344 & 0x200000u) {
                destination = aiTarget->GetPosition() + GetFront() * 300.0f;
            } else {
                destination = aiTarget->GetPosition();
            }
            if (distanceSQ < 2250000.0f && !(flags344 & 0x40000u) && aiTarget->GetSpeed() < 10.0f) {
                flags344 |= 0x40000u;
                {
                    events->raise(EvNPCVehicle(24, this));
                }
            } else if (flags344 & 0x40000u) {
                flags344 &= ~0x40000u;
                {
                    events->raise(EvNPCVehicle(25, this));
                }
            }
        } else if (flags344 & 0x4000u) {
            cleanupTargetDetection();
            if (flags344 & 0x40000u) {
                flags344 &= ~0x40000u;
                {
                    events->raise(EvNPCVehicle(25, this));
                }
            }
        }
    }
    vector3df direction;
    if (aiTarget && !aiTarget->sceneNode)
        aiTarget = 0;

    if ((((flags344 & 0x5000u) == 0x5000u) || (flags344 & 0x400000u)) && aiTarget) {
            if (flags344 & 0x400000u) {
                if (flags344 & 0x100000u) {
                    const vector3df targetPosition = aiTarget->GetPosition();
                    const float targetY = targetPosition.Y;
                    const float targetX = targetPosition.X;
                    const vector3df front = GetFront();
                    const float frontX = front.X;
                    const float frontY = front.Y;
                    float resultX;
                    float productY;
                    if ((irr::os::Randomizer::rand() & 1) == 0) {
                        const float productX = frontY * 200.0f;
                        resultX = targetX + productX;
                        productY = frontX * 200.0f;
                    } else {
                        const float productX = frontY * -200.0f;
                        resultX = targetX + productX;
                        productY = frontX * -200.0f;
                    }
                    destination.X = resultX;
                    destination.Y = productY + targetY;
                    destination.Z = targetPosition.Z;
                } else if (flags344 & 0x200000u) {
                    destination = aiTarget->GetPosition() + GetFront() * 300.0f;
                } else {
                    destination = aiTarget->GetPosition();
                }
            }
            if (flags344 & 0x80000u) {
                flags344 |= 8;
                brakeAmount = 1.0f;
            } else {
                accelerate(1.0f);
            }
            direction = destination - GetPosition();
            direction.getLength();
            if (direction.getLengthSQ() < 2250000.0f && aiTarget->GetSpeed() < 30.0f) {
                {
                    events->raise(EvNPCVehicle(24, this));
                }
            }
        } else if (flags344 & 0x100u) {
        Stop();
        if (static_cast<unsigned int>(waitElapsed) >= static_cast<unsigned int>(waitDuration)) {
            flags344 &= ~0x100u;
            {
                events->raise(EvNPCVehicle(5, this));
            }
        }
    } else {
            direction = destination - GetPosition();
            const float distance = direction.getLength();
#if defined(__APPLE__)
            // The named flag lays the fall-through test out of line, as retail does.
            if (({ const bool starting = unknown24->info->unknown84 && unknown240 == 0; starting; })) {
#else
            if (unknown24->info->unknown84 && unknown240 == 0) {
#endif
                if (speed > 0.0f) {
                    if (distance < 500.0f) {
                        {
                            events->raise(EvNPCVehicle(1, this));
                        }
                        pathToFollow = 0;
                        brake(1.0f);
                    } else if (distance < 1000.0f) {
                        brake((distance - 600.0f) / -400.0f + 1.0f);
                    } else {
                        if (flags344 & 0x400u)
                            accelerate(0.5f);
                        else if (flags344 & 0x200u)
                            accelerate(1.0f);
                    }
                } else {
                    if (flags344 & 0x400u)
                        accelerate(0.5f);
                    else if (flags344 & 0x200u)
                        accelerate(1.0f);
                    if (distance < 500.0f) {
                        {
                            events->raise(EvNPCVehicle(1, this));
                        }
                        pathToFollow = 0;
                        brake(1.0f);
                    }
                    unknown24->info->unknown84 = false;
                }
            } else if (!(flags344 & 0x80000u)) {
                if (flags344 & 0x1000u)
                    accelerate(1.0f);
                else if (flags344 & 0x400u)
                    accelerate(0.5f);
                else if (flags344 & 0x200u)
                    accelerate(1.0f);
                if (distance < 500.0f) {
                    {
                        events->raise(EvNPCVehicle(1, this));
                    }
                    if (driveToLocationFlag) {
                        pathToFollow = 0;
                        brake(1.0f);
                    }
                }
            }
            if (sensorContactCount && !(flags344 & 0x1000u) && !(flags344 & 0x10000000u))
                brake(1.0f);
            else if (flags344 & 0x80000u) {
                flags344 |= 8;
                brakeAmount = 1.0f;
            }
        }
    vector3df steeringDirection = direction;
    steeringDirection.rotateXYBy(90.0, vector3df());
    const float side = steeringDirection.dotProduct(GetFront());
#if defined(__APPLE__)
    // iPad: no snapshot copy, and the acos call is skipped for a tiny displacement.
    const vector3df displacement = vector3df(adjustedDestination.X, adjustedDestination.Y, adjustedDestination.Z) - GetPosition();
    const float cosine = displacement.dotProduct(-GetFront()) /
        (displacement.getLength() * -GetFront().getLength());
    const float clamped = irr::core::clamp(cosine, -1.0f, 1.0f);
    float angle;
    if (static_cast<double>(displacement.getLengthSQ()) < 0.1)
        angle = 0.0f;
    else
        angle = acosf(clamped);
#else
    const vector3df adjustedSnapshot = adjustedDestination;
    const vector3df displacement = adjustedSnapshot - GetPosition();
    const float cosine = displacement.dotProduct(-GetFront()) /
        (displacement.getLength() * -GetFront().getLength());
    float angle = acosf(irr::core::clamp(cosine, -1.0f, 1.0f));
    if (static_cast<double>(displacement.getLengthSQ()) < 0.1)
        angle = 0.0f;
#endif
    if (flags344 & 0x80000u) {
        if (side > 0.0f)
            turn(false, 1.0f);
        else
            turn(true, 1.0f);
        const vector3df& turnFrontSnapshot = GetFront();
        if (((init372 * turnFrontSnapshot.X + init376 * turnFrontSnapshot.Y) + init380 * turnFrontSnapshot.Z) < 0.0f || angle < 0.2f)
            flags344 &= ~0x80000u;
    } else if (!(flags344 & 2)) {
#if defined(__APPLE__)
        float amount;
        if (angle > 1.5707963705062866f)
            amount = 1.0f;
        else
            amount = angle / 1.5707963705062866f;
#else
        const float amount = angle > 1.5707963705062866f ? 1.0f : angle / 1.5707963705062866f;
#endif
        if (side < 0.0f)
            turn(false, amount);
        else
            turn(true, amount);
    }
}

struct VehicleDoorClearView {
    unsigned char pad0[316 + WCH_VEHICLE_VIEW_SHIFT];
    irr::scene::ISceneNode* leftDoor;
    irr::scene::ISceneNode* rightDoor;
    unsigned char pad324[632 - 324];
    b2Body* collisionBody;
};

static inline bool otherGroup(b2Shape* s, const Vehicle* self)
{
    if (s->GetFilterData().groupIndex != self->getPhysicAttributes()->getIndex() + 1) return true;
    return false;
}

static inline bool skipBody(b2Shape* s, b2Body* body, const VehicleDoorClearView* v)
{
    if (body != 0) {
        if (s->GetBody() == body) return true;
        if (s->GetBody() == v->collisionBody) return true;
        return false;
    }
    if (s->GetBody() == v->collisionBody) return true;
    return false;
}

#if defined(__APPLE__)
extern "C" bool _ZNK7Vehicle11isDoorClearEbP6b2Body(const Vehicle* self, bool left, b2Body* body)
{
    const VehicleDoorClearView* view = reinterpret_cast<const VehicleDoorClearView*>(self);
    b2World* world = PhysicAttributes::s_world;
    b2Shape* shapes[20] = {0};
    irr::core::vector3d<float> pos;
    if (left)
        pos = view->leftDoor->getAbsolutePosition();
    else
        pos = view->rightDoor->getAbsolutePosition();
    b2AABB bounds;
    bounds.lowerBound.x = pos.X / 100.0f - 0.5f;
    bounds.lowerBound.y = pos.Y / 100.0f - 0.5f;
    bounds.upperBound.x = pos.X / 100.0f + 0.5f;
    bounds.upperBound.y = pos.Y / 100.0f + 0.5f;
    float fraction = 1.0f;
    b2Vec2 normal;
    b2Segment first;
    first.p1 = bounds.lowerBound;
    first.p2 = bounds.upperBound;
    b2Segment second;
    second.p1.x = bounds.upperBound.x;
    second.p1.y = bounds.lowerBound.y;
    second.p2.x = bounds.lowerBound.x;
    second.p2.y = bounds.upperBound.y;
    world->Query(bounds, shapes, 20);
    for (int i = 0; i < 20; ++i) {
        if (shapes[i] == 0)
            return true;
        // The named flag places the body test out of line, as retail does.
        if (({ const bool ignored = (shapes[i]->GetFilterData().categoryBits == 0 && (shapes[i]->GetFilterData().groupIndex != self->getPhysicAttributes()->getIndex() + 1 || shapes[i]->GetFilterData().maskBits == 0)) || shapes[i]->IsSensor(); ignored; })) continue;
        // The segment tests are written in both branches, as retail's register
        // choice shows; the compiler merges the two copies again.
        if (body) {
            if (shapes[i]->GetBody() == body || shapes[i]->GetBody() == view->collisionBody) continue;
            if (shapes[i]->TestSegment(shapes[i]->GetBody()->GetXForm(), &fraction, &normal, first, 1.0f) || shapes[i]->TestSegment(shapes[i]->GetBody()->GetXForm(), &fraction, &normal, second, 1.0f)) return false;
        } else {
            if (shapes[i]->GetBody() == view->collisionBody) continue;
            if (shapes[i]->TestSegment(shapes[i]->GetBody()->GetXForm(), &fraction, &normal, first, 1.0f) || shapes[i]->TestSegment(shapes[i]->GetBody()->GetXForm(), &fraction, &normal, second, 1.0f)) return false;
        }
    }
    return true;
}
#else
extern "C" bool _ZNK7Vehicle11isDoorClearEbP6b2Body(const Vehicle* self, bool left, b2Body* body)
{
    const VehicleDoorClearView* view = reinterpret_cast<const VehicleDoorClearView*>(self);
    b2World* world = PhysicAttributes::s_world;
    b2Shape* shapes[20] = {0};
    irr::core::vector3d<float> pos;
    if (left)
        pos = view->leftDoor->getAbsolutePosition();
    else
        pos = view->rightDoor->getAbsolutePosition();
    b2AABB bounds;
    bounds.lowerBound.x = pos.X / 100.0f - 0.5f;
    bounds.lowerBound.y = pos.Y / 100.0f - 0.5f;
    bounds.upperBound.x = pos.X / 100.0f + 0.5f;
    bounds.upperBound.y = pos.Y / 100.0f + 0.5f;
    float fraction = 1.0f;
    b2Vec2 normal;
    b2Segment first;
    first.p1 = bounds.lowerBound;
    first.p2 = bounds.upperBound;
    b2Segment second;
    second.p1.x = bounds.upperBound.x;
    second.p1.y = bounds.lowerBound.y;
    second.p2.x = bounds.lowerBound.x;
    second.p2.y = bounds.upperBound.y;
    world->Query(bounds, shapes, 20);
    for (int i = 0; i < 20; ++i) {
        b2Shape* shape = shapes[i];
        if (!shape) break;
#if defined(__APPLE__)
        // iPad: one combined filter and sensor test keeps the mask and sensor
        // checks in place (still differs: skipBody's flag moves the first
        // TestSegment block to the end; retail keeps it in place)
        if ((shape->GetFilterData().categoryBits == 0 && (shape->GetFilterData().groupIndex != self->getPhysicAttributes()->getIndex() + 1 || shape->GetFilterData().maskBits == 0)) || shape->IsSensor()) continue;
        if (skipBody(shape, body, view)) continue;
#else
        if (shape->GetFilterData().categoryBits == 0 && otherGroup(shape, self)) continue;
        if (shape->GetFilterData().categoryBits == 0 && shape->GetFilterData().maskBits == 0) continue;
        if (shape->IsSensor() || skipBody(shape, body, view)) continue;
#endif
        if (shape->TestSegment(shape->GetBody()->GetXForm(), &fraction, &normal, first, 1.0f)) return false;
        if (shapes[i]->TestSegment(shapes[i]->GetBody()->GetXForm(), &fraction, &normal, second, 1.0f)) return false;
    }
    return true;
}
#endif

#include "../vehicles/VehicleBodyShapes.h"

// Box2D 2.0.1 joint definitions (licensed SDK layout, see VehicleBodyShapes.h).
enum b2JointType { e_unknownJoint, e_revoluteJoint, e_prismaticJoint };
struct b2JointDef {
    b2JointDef() { type = e_unknownJoint; userData = 0; body1 = 0; body2 = 0; collideConnected = false; }
    b2JointType type;
    void* userData;
    b2Body* body1;
    b2Body* body2;
    bool collideConnected;
};
struct b2RevoluteJointDef : b2JointDef {
    b2RevoluteJointDef()
    {
        type = e_revoluteJoint;
        localAnchor1.SetZero();
        localAnchor2.SetZero();
        referenceAngle = 0.0f;
        lowerAngle = 0.0f;
        upperAngle = 0.0f;
        maxMotorTorque = 0.0f;
        motorSpeed = 0.0f;
        enableLimit = false;
        enableMotor = false;
    }
    void Initialize(b2Body* body1, b2Body* body2, const b2Vec2& anchor);
    b2Vec2 localAnchor1, localAnchor2;
    float referenceAngle;
    bool enableLimit;
    float lowerAngle, upperAngle;
    bool enableMotor;
    float motorSpeed, maxMotorTorque;
};
struct b2PrismaticJointDef : b2JointDef {
    b2PrismaticJointDef()
    {
        type = e_prismaticJoint;
        localAnchor1.SetZero();
        localAnchor2.SetZero();
        localAxis1.x = 1.0f; localAxis1.y = 0.0f;
        referenceAngle = 0.0f;
        enableLimit = false;
        lowerTranslation = 0.0f;
        upperTranslation = 0.0f;
        enableMotor = false;
        maxMotorForce = 0.0f;
        motorSpeed = 0.0f;
    }
    void Initialize(b2Body* body1, b2Body* body2, const b2Vec2& anchor, const b2Vec2& axis);
    b2Vec2 localAnchor1, localAnchor2, localAxis1;
    float referenceAngle;
    bool enableLimit;
    float lowerTranslation, upperTranslation;
    bool enableMotor;
    float maxMotorForce, motorSpeed;
};

class b2Joint;
struct Box2DUserInfo;
extern "C" b2Joint* _ZN7b2World11CreateJointEPK10b2JointDef(b2World* world, const b2JointDef* def);
extern "C" void _ZN12b2PolygonDef8SetAsBoxEff(b2PolygonDef* def, float hx, float hy);

namespace {
#if defined(__APPLE__)
// iPad Vehicle layout: LevelObject fields +20, Vehicle wheel state +24.
struct WheelView {
    unsigned char unknown0[164];
    float rotationZ;
    unsigned char unknown168[20];
    unsigned int mass;
    unsigned char unknown192[52];
    unsigned int tireWidth;
    unsigned int tireLength;
    unsigned char unknown252[344];
    irr::core::vector3d<float> wheelOffset0;
    irr::core::vector3d<float> wheelOffset1;
    irr::core::vector3d<float> wheelOffset2;
    irr::core::vector3d<float> wheelOffset3;
    irr::core::vector3d<float> wheelCenter;
    b2Body* collisionBody;
    b2Body* leftCollisionBody;
    b2Body* rightCollisionBody;
    b2Joint* wheelJoint;
    unsigned char unknown672[28];
    irr::scene::ISceneNode* wheelNodes[4];
};
#else
struct WheelView {
    unsigned char unknown0[144];
    float rotationZ;
    unsigned char unknown148[20];
    unsigned int mass;
    unsigned char unknown172[52];
    unsigned int tireWidth;
    unsigned int tireLength;
    unsigned char unknown232[340];
    irr::core::vector3d<float> wheelOffset0;
    irr::core::vector3d<float> wheelOffset1;
    irr::core::vector3d<float> wheelOffset2;
    irr::core::vector3d<float> wheelOffset3;
    irr::core::vector3d<float> wheelCenter;
    b2Body* collisionBody;
    b2Body* leftCollisionBody;
    b2Body* rightCollisionBody;
    b2Joint* wheelJoint;
    unsigned char unknown648[28];
    irr::scene::ISceneNode* wheelNodes[4];
};
#endif
inline b2Vec2 bodyWorldPoint(const b2Body* body, const b2Vec2& v)
{
    const float* r = body->transform.rotation;
    const b2Vec2 rotated(r[0] * v.x + r[2] * v.y, r[1] * v.x + r[3] * v.y);
    return b2Vec2(body->transform.position.x + rotated.x, body->transform.position.y + rotated.y);
}
}

inline const b2Vec2& bodyWorldCenter(const b2Body* body)
{
    return *reinterpret_cast<const b2Vec2*>(reinterpret_cast<const char*>(body) + 44);
}

#if defined(__APPLE__)
extern "C" void _ZN7Vehicle12CreateWheelsEP13Box2DUserInfo(Vehicle* self, Box2DUserInfo* info)
{
    b2World* world = PhysicAttributes::s_world;
    WheelView* view = reinterpret_cast<WheelView*>(self);
    if (!view->wheelNodes[0])
        return;
    const irr::core::vector3d<float>& front = view->wheelNodes[0]->getPosition();
    const float frontY = front.Y, frontX = front.X;
    view->wheelOffset0 = irr::core::vector3d<float>(frontX, frontY, 0.0f);
    view->wheelOffset1 = irr::core::vector3d<float>(-frontX, frontY, 0.0f);
    const irr::core::vector3d<float>& rear = view->wheelNodes[2]->getPosition();
    const float rearX = rear.X, rearY = rear.Y;
    view->wheelOffset2 = irr::core::vector3d<float>(rearX, rearY, 0.0f);
    view->wheelOffset3 = irr::core::vector3d<float>(-rearX, rearY, 0.0f);
    view->wheelCenter = (view->wheelOffset0 + view->wheelOffset1 + view->wheelOffset2 + view->wheelOffset3) / 4.0f;

    b2BodyDef frontDef;
    view->leftCollisionBody = world->CreateBody(&frontDef);
    view->leftCollisionBody->SetXForm(b2Mul(view->collisionBody->GetXForm(),
                                            b2Vec2((view->wheelOffset0.X + view->wheelOffset1.X) * 0.5f / 100.0f,
                                                   (view->wheelOffset0.Y + view->wheelOffset1.Y) * 0.5f / 100.0f)),
                                      -0.017453292f * view->rotationZ);
    view->leftCollisionBody->data = info;

    b2BodyDef rearDef;
    view->rightCollisionBody = world->CreateBody(&rearDef);
    view->rightCollisionBody->SetXForm(b2Mul(view->collisionBody->GetXForm(),
                                             b2Vec2((view->wheelOffset2.X + view->wheelOffset3.X) * 0.5f / 100.0f,
                                                    (view->wheelOffset2.Y + view->wheelOffset3.Y) * 0.5f / 100.0f)),
                                       -0.017453292f * view->rotationZ);
    view->rightCollisionBody->data = info;

    b2PolygonDef frontShape;
    _ZN12b2PolygonDef8SetAsBoxEff(&frontShape, view->tireWidth * 0.5f / 100.0f,
                                  view->tireLength / 100.0f);
    frontShape.density = 1.0f;
    frontShape.filter.categoryBits = 0;
    frontShape.filter.maskBits = 0;
    frontShape.filter.groupIndex = 0;
    view->leftCollisionBody->CreateShape(&frontShape);

    b2PolygonDef rearShape;
    _ZN12b2PolygonDef8SetAsBoxEff(&rearShape, view->tireWidth * 0.5f / 100.0f,
                                  view->tireLength / 100.0f);
    rearShape.density = 1.0f;
    rearShape.filter.categoryBits = 0;
    rearShape.filter.maskBits = 0;
    rearShape.filter.groupIndex = 0;
    view->rightCollisionBody->CreateShape(&rearShape);

    view->leftCollisionBody->SetMassFromShapes();
    view->rightCollisionBody->SetMassFromShapes();
    b2MassData massData;
    massData.I = view->leftCollisionBody->inertia;
    massData.center = view->leftCollisionBody->localCenter;
    massData.mass = view->mass / 3.0f;
    view->leftCollisionBody->SetMass(&massData);
    view->rightCollisionBody->SetMass(&massData);

    b2RevoluteJointDef revolute;
    revolute.Initialize(view->collisionBody, view->leftCollisionBody, bodyWorldCenter(view->leftCollisionBody));
    revolute.enableMotor = false;
    revolute.maxMotorTorque = 100.0f;
    view->wheelJoint = (_ZN7b2World11CreateJointEPK10b2JointDef(world, &revolute));

    b2PrismaticJointDef prismatic;
    prismatic.Initialize(view->collisionBody, view->rightCollisionBody, bodyWorldCenter(view->rightCollisionBody), b2Vec2(1.0f, 0.0f));
    prismatic.enableLimit = true;
    prismatic.upperTranslation = 0.0f;
    prismatic.lowerTranslation = 0.0f;
    _ZN7b2World11CreateJointEPK10b2JointDef(world, &prismatic);

    self->removeWheelCollisions();
}
#else
extern "C" void _ZN7Vehicle12CreateWheelsEP13Box2DUserInfo(Vehicle* self, Box2DUserInfo* info)
{
    b2World* world = PhysicAttributes::s_world;
    WheelView* view = reinterpret_cast<WheelView*>(self);
    if (!view->wheelNodes[0])
        return;
    const irr::core::vector3d<float> front = view->wheelNodes[0]->getPosition();
    view->wheelOffset0 = irr::core::vector3d<float>(front.X, front.Y, 0.0f);
    view->wheelOffset1.X = -front.X;
    view->wheelOffset1.Y = front.Y;
    view->wheelOffset1.Z = 0.0f;
    irr::scene::ISceneNode* rearNode = view->wheelNodes[2];
    const irr::core::vector3d<float> rear = rearNode->getPosition();
    view->wheelOffset2 = irr::core::vector3d<float>(rear.X, rear.Y, 0.0f);
    view->wheelOffset3 = irr::core::vector3d<float>(-rear.X, rear.Y, 0.0f);
    view->wheelCenter = (view->wheelOffset0 + view->wheelOffset1 + view->wheelOffset2 + view->wheelOffset3) * 0.25f;

    b2BodyDef frontDef;
    frontDef.linearDamping = 0.0f;
    frontDef.angularDamping = 0.0f;
    view->leftCollisionBody = world->CreateBody(&frontDef);
    view->leftCollisionBody->SetXForm(bodyWorldPoint(view->collisionBody,
                                                     b2Vec2((view->wheelOffset0.X + view->wheelOffset1.X) * 0.5f / 100.0f,
                                                            (view->wheelOffset0.Y + view->wheelOffset1.Y) * 0.5f / 100.0f)),
                                      -0.017453292f * view->rotationZ);
    view->leftCollisionBody->data = info;

    b2BodyDef rearDef;
    rearDef.linearDamping = 0.0f;
    rearDef.angularDamping = 0.0f;
    view->rightCollisionBody = world->CreateBody(&rearDef);
    view->rightCollisionBody->SetXForm(bodyWorldPoint(view->collisionBody,
                                                     b2Vec2((view->wheelOffset2.X + view->wheelOffset3.X) * 0.5f / 100.0f,
                                                            (view->wheelOffset2.Y + view->wheelOffset3.Y) * 0.5f / 100.0f)),
                                      -0.017453292f * view->rotationZ);
    view->rightCollisionBody->data = info;

    b2PolygonDef frontShape;
    _ZN12b2PolygonDef8SetAsBoxEff(&frontShape, view->tireWidth * 0.5f / 100.0f,
                                  view->tireLength / 100.0f);
    frontShape.density = 1.0f;
    frontShape.filter.categoryBits = 0;
    frontShape.filter.maskBits = 0;
    frontShape.filter.groupIndex = 0;
    view->leftCollisionBody->CreateShape(&frontShape);

    b2PolygonDef rearShape;
    _ZN12b2PolygonDef8SetAsBoxEff(&rearShape, view->tireWidth * 0.5f / 100.0f,
                                  view->tireLength / 100.0f);
    rearShape.density = 1.0f;
    rearShape.filter.categoryBits = 0;
    rearShape.filter.maskBits = 0;
    rearShape.filter.groupIndex = 0;
    view->rightCollisionBody->CreateShape(&rearShape);

    view->leftCollisionBody->SetMassFromShapes();
    view->rightCollisionBody->SetMassFromShapes();
    b2MassData massData;
    massData.I = view->leftCollisionBody->inertia;
    massData.center = view->leftCollisionBody->localCenter;
    massData.mass = view->mass / 3.0f;
    view->leftCollisionBody->SetMass(&massData);
    view->rightCollisionBody->SetMass(&massData);

    b2RevoluteJointDef revolute;
    revolute.Initialize(view->collisionBody, view->leftCollisionBody, bodyWorldCenter(view->leftCollisionBody));
    revolute.enableMotor = false;
    revolute.maxMotorTorque = 100.0f;
    view->wheelJoint = (_ZN7b2World11CreateJointEPK10b2JointDef(world, &revolute));

    b2PrismaticJointDef prismatic;
    prismatic.Initialize(view->collisionBody, view->rightCollisionBody, bodyWorldCenter(view->rightCollisionBody), b2Vec2(1.0f, 0.0f));
    prismatic.enableLimit = true;
    prismatic.upperTranslation = 0.0f;
    prismatic.lowerTranslation = 0.0f;
    _ZN7b2World11CreateJointEPK10b2JointDef(world, &prismatic);

    self->removeWheelCollisions();
}
#endif


#include "VehicleBodyShapes.h"
struct Box2DUserInfo {
    Box2DUserInfo(LevelObject* object, irr::scene::ISceneNode* mesh) : owner(object), node(mesh), lowerHeight(0), upperHeight(0), unknown16(0), unknown20(0), unknown24(false), unknown25(false) {}
    LevelObject* owner;
    irr::scene::ISceneNode* node;
    float lowerHeight, upperHeight;
    float unknown16, unknown20;
    bool unknown24, unknown25;
};

struct VehicleBodyDefView {
    VehicleBodyDefView()
    {
        // Dead integer stores, overwritten below by the float zeros (flow deletes them
        // before register allocation, no code). The first makes cse create the shared
        // constant-1 pseudo before the bool stores, so sched2 issues retail's
        // movs r3,#1 / mov sl,r3 ahead of them. Together they hold the cse1 insn count
        // at 424 (gcse1 PRE bucket count 107), which gives retail's frontCap/rearCap
        // spill slots. The union members (no pointer temp) keep the loop's address
        // operand order.
        massBits = 1;
        angleBits = 1;
        isSleeping = false;
        fixedRotation = false;
        allowSleep = true;
        isBullet = false;
        userData = 0;
        massData.centerX = 0.0f;
        massData.centerY = 0.0f;
        massData.mass = 0.0f;
        massData.I = 0.0f;
        angle = 0.0f;
        position.x = 0.0f;
        position.y = 0.0f;
        linearDamping = 0.0f;
        angularDamping = 0.0f;
    }
    union { struct { float mass, centerX, centerY, I; } massData; int massBits; };
    void* userData;
    b2Vec2 position;
    union { float angle; int angleBits; };
    float linearDamping, angularDamping;
    bool allowSleep, isSleeping, fixedRotation, isBullet;
};

#if defined(__APPLE__)
// iPad Vehicle layout: LevelObject fields +20, Vehicle fields +24.
struct VehicleCreateBodyView {
    unsigned char pad0[24];
    PhysicAttributes* physic;
    unsigned char pad28[164 - 28];
    float rotationZ;
    unsigned char pad168[188 - 168];
    unsigned int mass;
    unsigned char pad192[220 - 192];
    unsigned int init200;
    unsigned int init204;
    unsigned char pad228[348 - 228];
    irr::scene::ISceneNode* skinnedMesh;
    unsigned char pad352[656 - 352];
    b2Body* collisionBody;
    unsigned char pad660[772 - 660];
    irr::core::vector3d<float>* init748;
};
#else
struct VehicleCreateBodyView {
    unsigned char pad0[24];
    PhysicAttributes* physic;
    unsigned char pad28[144 - 28];
    float rotationZ;
    unsigned char pad148[168 - 148];
    unsigned int mass;
    unsigned char pad172[200 - 172];
    unsigned int init200;
    unsigned int init204;
    unsigned char pad208[324 - 208];
    irr::scene::ISceneNode* skinnedMesh;
    unsigned char pad328[632 - 328];
    b2Body* collisionBody;
    unsigned char pad636[748 - 636];
    irr::core::vector3d<float>* init748;
};
#endif

extern "C" void _ZN7Vehicle12CreateWheelsEP13Box2DUserInfo(Vehicle* self, Box2DUserInfo* user);

#if defined(__APPLE__)
extern "C" void _ZN7Vehicle10CreateBodyEv(Vehicle* self)
{
    VehicleCreateBodyView* view = reinterpret_cast<VehicleCreateBodyView*>(self);
    b2World* world = PhysicAttributes::s_world;
    b2BodyDef definition;
    definition.position.x = 0.0f;
    definition.position.y = 0.0f;
    definition.linearDamping = 0.0f;
    definition.angularDamping = 0.0f;
    definition.allowSleep = true;
    definition.isBullet = false;
    view->collisionBody = world->CreateBody(&definition);
    view->physic = new PhysicAttributes(5, view->collisionBody);
    view->physic->SetIsOnGround(1, true);
    view->physic->SetIsOnGround(2, true);
    view->physic->SetIsOnGround(3, true);
    view->physic->SetIsOnGround(4, true);

    const float halfWidth = view->skinnedMesh->getBoundingBox().MaxEdge.X / 100.0f;
    const float minY = view->skinnedMesh->getBoundingBox().MinEdge.Y / 100.0f;
    const float front = halfWidth + minY;
    const float rear = view->skinnedMesh->getBoundingBox().MaxEdge.Y / 100.0f - halfWidth;

    b2PolygonDef hull;
    hull.vertexCount = 4;
    hull.vertices[0].x = -halfWidth; hull.vertices[0].y = front;
    hull.vertices[1].x = halfWidth; hull.vertices[1].y = front;
    hull.vertices[2].x = halfWidth; hull.vertices[2].y = rear;
    hull.vertices[3].x = -halfWidth; hull.vertices[3].y = rear;
    hull.density = 1.0f;
    hull.restitution = 0.0f;
    hull.filter.categoryBits = 8;
    hull.filter.maskBits = 0xffff;
    hull.filter.groupIndex = view->physic->getIndex() + 1;

    b2CircleDef frontCap;
    frontCap.density = hull.density;
    frontCap.restitution = hull.restitution;
    frontCap.filter = hull.filter;
    frontCap.radius = halfWidth;
    frontCap.localPosition.x = 0.0f;
    frontCap.localPosition.y = rear;

    b2CircleDef rearCap;
    rearCap.density = hull.density;
    rearCap.restitution = hull.restitution;
    rearCap.filter = hull.filter;
    rearCap.radius = halfWidth;
    rearCap.localPosition.x = 0.0f;
    rearCap.localPosition.y = front;

    b2PolygonDef sensor;
    sensor.SetAsBox(static_cast<float>(view->init200) * 0.5f / 100.0f, 2.5f, b2Vec2(0.0f, (static_cast<float>(view->init204) + 500.0f) * -0.5f / 100.0f), 0.0f);
    sensor.isSensor = true;
    sensor.density = 1.0f;

    view->collisionBody->CreateShape(&hull);
    view->collisionBody->CreateShape(&frontCap);
    view->collisionBody->CreateShape(&rearCap);
    view->collisionBody->CreateShape(&sensor);

    b2Body* body = view->collisionBody;
    const float x = self->GetPosition().X / 100.0f;
    const float y = self->GetPosition().Y / 100.0f;
    body->SetXForm(b2Vec2(x, y), -0.017453292519943295f * view->rotationZ);
    view->collisionBody->SetMassFromShapes();
    body = view->collisionBody;
    b2MassData massData;
    massData.I = body->inertia;
    massData.center = body->localCenter;
    massData.mass = static_cast<float>(view->mass) / 3.0f;
    body->SetMass(&massData);

    view->collisionBody->data = new PhysicsBodyData(self, view->skinnedMesh);
    _ZN7Vehicle12CreateWheelsEP13Box2DUserInfo(self, static_cast<Box2DUserInfo*>(view->collisionBody->data));

    for (int i = 0; i < 4; ++i) {
        view->init748[i].X = static_cast<float>(view->mass) * 0.25f;
        view->init748[i].Y = 0.0f;
    }
}
#else
extern "C" void _ZN7Vehicle10CreateBodyEv(Vehicle* self)
{
    VehicleCreateBodyView* view = reinterpret_cast<VehicleCreateBodyView*>(self);
    b2World* world = PhysicAttributes::s_world;
    VehicleBodyDefView definition;
    view->collisionBody = world->CreateBody(reinterpret_cast<b2BodyDef*>(&definition));
    view->physic = new PhysicAttributes(5, view->collisionBody);
    view->physic->SetIsOnGround(1, true);
    view->physic->SetIsOnGround(2, true);
    view->physic->SetIsOnGround(3, true);
    view->physic->SetIsOnGround(4, true);

    b2Vec2 extent;
    extent.x = view->skinnedMesh->getBoundingBox().MaxEdge.X / 100.0f;
    const float halfWidth = extent.x;
    const float front = extent.x + view->skinnedMesh->getBoundingBox().MinEdge.Y / 100.0f;
    const float rear = view->skinnedMesh->getBoundingBox().MaxEdge.Y / 100.0f - halfWidth;

    b2PolygonDef hull;
    hull.vertexCount = 4;
    hull.vertices[0].x = -halfWidth; hull.vertices[0].y = front;
    hull.vertices[1].x = halfWidth; hull.vertices[1].y = front;
    hull.vertices[2].x = halfWidth; hull.vertices[2].y = rear;
    hull.vertices[3].x = -halfWidth; hull.vertices[3].y = rear;
    hull.density = 1.0f;
    hull.filter.categoryBits = 8;
    hull.filter.maskBits = 0xffff;
    hull.filter.groupIndex = view->physic->getIndex() + 1;

    b2CircleDef frontCap;
    // Repeats the constructor's restitution store (no behaviour change). The extra
    // use of the float-zero pseudo lifts it above the init748 pointer in local-alloc
    // priority (retail keeps 0.0f in r5); postreload deletes the store as a no-op.
    frontCap.restitution = 0.0f;
    frontCap.density = 1.0f;
    frontCap.filter = hull.filter;
    frontCap.radius = halfWidth;
    frontCap.localPosition.x = 0.0f;
    frontCap.localPosition.y = rear;

    b2CircleDef rearCap;
    // Same no-op repeat of the constructor store; postreload deletes it.
    rearCap.restitution = 0.0f;
    rearCap.density = 1.0f;
    rearCap.filter = hull.filter;
    rearCap.localPosition.y = front;
    rearCap.localPosition.x = 0.0f;
    rearCap.radius = halfWidth;

    b2PolygonDef sensor;
    sensor.SetAsBox(static_cast<float>(view->init200) * 0.5f / 100.0f, 2.5f, b2Vec2(0.0f, (static_cast<float>(view->init204) + 500.0f) * -0.5f / 100.0f), 0.0f);
    sensor.isSensor = true;
    sensor.density = 1.0f;

    view->collisionBody->CreateShape(&hull);
    view->collisionBody->CreateShape(&frontCap);
    view->collisionBody->CreateShape(&rearCap);
    view->collisionBody->CreateShape(&sensor);

    b2Body* body = view->collisionBody;
    const float x = self->GetPosition().X / 100.0f;
    const float y = self->GetPosition().Y / 100.0f;
    body->SetXForm(b2Vec2(x, y), -0.017453292519943295f * view->rotationZ);
    view->collisionBody->SetMassFromShapes();
    body = view->collisionBody;
    b2MassData massData;
    massData.I = body->inertia;
    massData.center = body->localCenter;
    massData.mass = static_cast<float>(view->mass) / 3.0f;
    body->SetMass(&massData);

    body = view->collisionBody;
    body->data = new Box2DUserInfo(self, view->skinnedMesh);
    _ZN7Vehicle12CreateWheelsEP13Box2DUserInfo(self, static_cast<Box2DUserInfo*>(view->collisionBody->data));

    for (int i = 0; i < 4; ++i) {
        view->init748[i].X = static_cast<float>(view->mass) * 0.25f;
        view->init748[i].Y = 0.0f;
    }
}
#endif
