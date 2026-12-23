/*
 * Character
 *
 * Original file: Character.cpp
 * Area:          characters
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of Character.cpp here, in the order they appear in the library.
 */

// Recovered translation-unit SDK and AI startup callbacks.
#if defined(__APPLE__)
#if defined(__APPLE__)
// iPad: retail's unit compiled its own copy of these singletons; the guard
// pointer slots after its data stay (docs/IPAD.md, "Guard slots").
#include "../app/CGameFactory.h"
#endif
#include "../core/IPadBox2D.h" // operand order of Character::show (0x79538)
#endif
#include "../core/Sections.h"
#include "../core/LocalStartupStorage.h"
#include "../core/LocalStartupText.h"
#include "../ai/AIManagerSingleton.h"
#include "Character.h"
#include "../core/Lock.h"
#include "../rendering/CustomBillboardSceneNode.h"
#include "../core/IrrlichtDevice.h"
#include "../audio/SoundManager.h"
#include "../world/GameObjectManager.h"
#include "../vehicles/Vehicle.h"
#include "PlayerTest.h"
#include "../ai/NPC.h"
#include "PhysicAttributes.h"
#include "PhysicInfo.h"
#include "../core/Physics.h"
#include "../app/Application.h"
#include "../input/CControlManager.h"
#include "../combat/Weapon.h"
#include "../combat/WeaponManager.h"
#include "../rendering/GS3DStuff.h"
#include "../world/SceneNodeManager.h"
#include "../meta/Achievements.h"
#include "../scripting/ScriptManager.h"
#include "../core/CameraManager.h"
#include "../meta/Factions.h"
#include "../hud/CHudManager.h"
#include "../combat/HitWarning.h"

irr::scene::ITimelineController* Character::s_timelineController;
bool Character::b_isBloodOn = true;
int Character::s_bloodpuddle = -1;
int Character::s_bloodsplash = -1;
#if defined(__APPLE__)
// The iPad defines it zero-initialised: retail keeps it in __data.
irr::scene::ISceneNode* Character::m_bloodSplash = 0;
#else
irr::scene::ISceneNode* Character::m_bloodSplash;
#endif

extern "C" float acosf(float);
#if defined(__APPLE__)
extern "C" double acos(double);
#endif
extern "C" long lrand48();
#if defined(__APPLE__)
// The iPad calls the C library's rand(); Android's rand() is lrand48().
extern "C" int rand();
#define lrand48 rand
#endif
extern "C" irr::collada::CColladaFactory* _ZN12CGameFactory11getInstanceEv() __attribute__((weak));
void operator delete(void*) throw();
extern "C" {
static void __tcf_4() __attribute__((used));
}

#include "../ai/AITransitionTables.h"

extern void* __dso_handle;
extern "C" {
int __aeabi_atexit(void*, void (*)(void*), void*);
void* _ZN3irr4core6stringIcNS0_12irrAllocatorIcEEEaSIcEERS4_PKT_(void*, const char*) __attribute__((weak));
}

int __attribute__((weak)) Character::getSpawnType()
{
    return spawnType;
}

void __attribute__((weak)) Character::setSpawnType(int type)
{
    spawnType = type;
}

Vehicle* __attribute__((weak)) Character::getVehicle() const
{
    return vehicle;
}

Character* __attribute__((weak)) Character::getLockTarget() const
{
    return lockTarget;
}

const irr::core::vector3d<float>& __attribute__((weak)) Character::getCameraOffset() const
{
    return cameraOffset;
}

int __attribute__((weak)) Character::getMaxHealth() const
{
    return maxHealth;
}

int __attribute__((weak)) Character::getHealth() const
{
    return health;
}

void __attribute__((weak)) Character::SetTarget(LevelObject* value)
{
    target = value;
}

void* __attribute__((weak)) Character::getSkinMesh()
{
    return skinMesh;
}

bool Character::canAnimationBeInterrupted(int id)
{
    switch (id) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 86:
    case 164:
    case 175:
        return false;
#if defined(__APPLE__)
    // iPad 1.0.0: the player's fist-combat clips can also be interrupted
    // (s_fistsCombatSequence[0..5]).
    default:
        break;
    }
    if (isPlayerSlot()) {
        for (int i = 0; i < 6; ++i)
            if (s_fistsCombatSequence[i] == id)
                return false;
    }
    return true;
#else
    default:
        return true;
    }
#endif
}

void Character::setVehicle(Vehicle* value)
{
    vehicle = value;
}

void Character::updatePhysic(int)
{
}

void Character::render()
{
}

void Character::nextPunch()
{
    if (++punchIndex > 4)
        punchIndex = 1;
}

void Character::nextKick()
{
    if (++kickIndex > 6)
        kickIndex = 5;
}

void Character::init()
{
    health = maxHealth;
    unknown4 &= ~0x10u;
    movementFlags = 0;
}

void Character::block(int side)
{
    if (__builtin_expect(side == 0, 1))
        setAnimation(81, 1.0f, false, false, false);
    else if (side == 1)
        setAnimation(82, 1.0f, false, false, false);
}

void Character::enable()
{
    const bool wasEnabled = isEnabled();
    LevelObject::enable();
    if (!wasEnabled) {
        setAnimation(-1, 1.0f, false, false, false);
        init();
    }
}

void Character::disable()
{
    if (isEnabled()) {
        LevelObject::disable();
        clean();
    }
}

void Character::clean()
{
    const bool preserveFlag = unknown4 & 4;
    unknown4 = 0;
    if (preserveFlag)
        unknown4 |= 4;
    else
        unknown4 &= ~4u;

    unknown264 = 0;
    turnDirection = irr::core::vector3d<float>();
    turning = false;
    cleanPhysic();
    vehicle = 0;
    target = 0;
    removeBloodPuddle();
}

void Character::updateSceneNode(int)
{
}

void Character::cleanTimelineController()
{
    if (s_timelineController) {
        s_timelineController->drop();
        s_timelineController = 0;
    }
}

void Character::setAnimationSpeedMultiplier(int speed)
{
    animationSpeedMultiplier = speed;
}

bool Character::setAnimation(const char* name, int speed, bool a, bool b, bool c)
{
    const int id = s_timelineController->getClipIndex(name);
    return setAnimation(id, static_cast<float>(speed), a, b, c);
}

void Character::resetAnimation()
{
    animationFrame = 0.0f;
}

bool Character::isCurrentAnimation(int id)
{
    return currentAnimation == id;
}

#if !defined(__APPLE__)
// The iPad defines isDown inline in Character.h.
bool __attribute__((weak)) Character::isDown()
{
    if (isCurrentAnimation(-1))
        return true;
    return isCurrentAnimation(162);
}
#endif

#if !defined(__APPLE__)
bool __attribute__((weak)) Character::isDying()
{
    if (isCurrentAnimation(86))
        return true;
    return isCurrentAnimation(175);
}
#endif

bool Character::isAnimationLastFrame(float advance) const
{
    if (!animationLoops && static_cast<int>(advance + animationFrame) >= animationFrameCount)
        return true;
    if (currentAnimation != -1) {
        bool wrapped = false;
        int current = static_cast<int>(animationFrame) % animationFrameCount;
        int next = static_cast<int>(advance + animationFrame) % animationFrameCount;
        if (current > next)
            wrapped = true;
        return wrapped;
    }
    return false;
}

namespace {
struct CharacterAnimatorView {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void animateNode(irr::scene::ISceneNode* node, int frame);
};
// File-local view of Character's private animation state; offsets follow
// the Character.h layout (facing 56, root position 68, animation 124..180).
struct CharacterAnimationView {
    unsigned char unknown0[16];
    irr::scene::ISceneNode* sceneNode;
#if defined(__APPLE__)
    // iPad 1.0.0: LevelObject is 24 bytes longer.
    unsigned char unknown20[60];
#else
    unsigned char unknown20[36];
#endif
    b2Vec2 facing;
    float facingZ;
    irr::core::vector3d<float> lastRootPosition;
    unsigned char unknown80[44];
    int currentAnimation;
    int animationStartFrame;
    int animationEndFrame;
    int animationFrameCount;
    float animationFrame;
    float animationSpeed;
    bool animationLoops;
    bool animationFlag149;
    bool animationFlag150;
    unsigned char unknown151;
    int animationSpeedMultiplier;
    float unknown156;
    float shadowBaseHeight;
    CharacterAnimatorView* animator;
    irr::scene::ISceneNode* rootNode;
    void* skinMesh;
    irr::scene::ISceneNode* shadowNode;
    b2Body* collisionBody;
};
struct CharacterBodySleepView {
    unsigned short flags;
    unsigned char unknown2[138];
    float sleepTime;
};
}

#if defined(__APPLE__)
// Irrlicht's CMatrix4::rotateVect(vector3df&), weak and out of line at 0x7baf8.
// Matrix4.h's copy is inline and stores X last, as the Android build does.
extern "C" __attribute__((weak, noinline)) void rotateVectOutOfLine(
    const irr::core::matrix4* matrix, irr::core::vector3d<float>& vect)
    __asm__("__ZNK3irr4core8CMatrix4IfE10rotateVectERNS0_8vector3dIfEE");
extern "C" void rotateVectOutOfLine(const irr::core::matrix4* matrix, irr::core::vector3d<float>& vect)
{
    const irr::core::matrix4& M = *matrix;
    // Three floats, not a vector copy: retail reserves no stack.
    const float x = vect.X, y = vect.Y, z = vect.Z;
    vect.X = x*M[0] + y*M[4] + z*M[8];
    vect.Y = x*M[1] + y*M[5] + z*M[9];
    vect.Z = x*M[2] + y*M[6] + z*M[10];
}

// The X and Y of a vector as a Box2D vector (keeps the vector a temporary).
static inline b2Vec2 planarOf(const irr::core::vector3d<float>& v)
{
    return b2Vec2(v.X, v.Y);
}
#endif

static inline void wakeCharacterBody(b2Body* body)
{
    CharacterBodySleepView* view = reinterpret_cast<CharacterBodySleepView*>(body);
    view->flags &= ~8;
    view->sleepTime = 0.0f;
}

static inline b2Vec2 scaleVelocity(const b2Vec2& velocity, float scale)
{
    return b2Vec2(velocity.x * scale, velocity.y * scale);
}

// Character::updateAnimation is not declared in Character.h (a declaration
// there changes MenuState matches); define it by its mangled name.
extern "C" bool _ZN9Character15updateAnimationEf(Character* self, float elapsed)
{
    CharacterAnimationView* c = reinterpret_cast<CharacterAnimationView*>(self);
    if (!c->rootNode || c->currentAnimation == -1)
        return true;
    const float advance = elapsed * c->animationSpeed;
    const bool lastFrame = self->isAnimationLastFrame(advance);
    c->animationFrame += advance;
    irr::core::vector3d<float> position;
    irr::core::vector3d<float> delta(0.0f, 0.0f, 0.0f);
    if (lastFrame) {
        c->animator->animateNode(c->sceneNode, c->animationStartFrame + c->animationFrameCount - 1);
        position = c->rootNode->getPosition();
        delta = (position - c->lastRootPosition) * 0.001f;
        if (c->animationLoops) {
            c->animator->animateNode(c->sceneNode, c->animationStartFrame);
            position = c->rootNode->getPosition();
            c->lastRootPosition.X = position.X;
            c->lastRootPosition.Y = position.Y;
            c->lastRootPosition.Z = position.Z;
        }
    }
    if (!lastFrame || c->animationLoops) {
        c->animator->animateNode(c->sceneNode,
            static_cast<int>(c->animationFrame) % c->animationFrameCount + c->animationStartFrame);
        position = c->rootNode->getPosition();
        delta += (position - c->lastRootPosition) * 0.001f;
    }
#if defined(__APPLE__)
    // iPad 1.0.0: the velocities divide through the out-of-line
    // vector3d::operator/.
    if (advance > 0.0f && c->animationFlag149) {
        const float time = elapsed * 0.0001f;
        if (c->animationFlag150) {
            const float length = delta.getLength();
            const b2Vec2 velocity = planarOf(irr::core::vector3d<float>(
                length * c->facing.x, length * c->facing.y, length * c->facingZ) / time);
            if (c->collisionBody) {
                if (velocity.x != 0.0f || velocity.y != 0.0f)
                    wakeCharacterBody(c->collisionBody);
                c->collisionBody->linearVelocity = velocity;
            }
        } else {
            const irr::core::vector3d<float> scaled = delta / time;
            const b2Vec2 velocity(scaled.X, scaled.Y);
            if (c->collisionBody) {
                if (velocity.x != 0.0f || velocity.y != 0.0f)
                    wakeCharacterBody(c->collisionBody);
                rotateVectOutOfLine(&c->sceneNode->getAbsoluteTransformation(), delta);
                c->collisionBody->linearVelocity = b2Vec2(delta.X / time, delta.Y / time);
            }
        }
    }
#else
    if (advance > 0.0f && c->animationFlag149) {
        const float time = elapsed * 0.0001f;
        if (c->animationFlag150) {
            const float length = delta.getLength();
            b2Vec2 velocity(length * c->facing.x, length * c->facing.y);
            velocity = scaleVelocity(velocity, 1.0f / time);
            b2Body* body = c->collisionBody;
            if (body) {
                if (velocity.x != 0.0f || velocity.y != 0.0f) {
                    wakeCharacterBody(body);
                    // Re-read the body pointer after waking, as retail reloads it on this path.
                    body = c->collisionBody;
                }
                body->linearVelocity = velocity;
            }
        } else {
            const float scale = 1.0f / time;
            const b2Vec2 velocity(delta.X * scale, delta.Y * scale);
            if (c->collisionBody) {
                if (velocity.x != 0.0f || velocity.y != 0.0f)
                    wakeCharacterBody(c->collisionBody);
                c->sceneNode->getAbsoluteTransformation().rotateVect(delta);
                c->collisionBody->linearVelocity = b2Vec2(delta.X / time, delta.Y / time);
            }
        }
    }
#endif
    c->lastRootPosition.X = position.X;
    c->lastRootPosition.Y = position.Y;
    c->lastRootPosition.Z = position.Z;
    c->unknown156 = c->rootNode->getPosition().Z;
    c->rootNode->setPosition(irr::core::vector3d<float>(0.0f, 0.0f, 0.0f));
    return lastFrame;
}

void Character::setLockTarget(Character*)
{
}

bool Character::isInFlinchAnimation()
{
    return static_cast<unsigned int>(currentAnimation) - 83u <= 3u
        || currentAnimation == 162;
}

bool Character::isInHitByCarAnimation()
{
    return static_cast<unsigned int>(currentAnimation) - 17u <= 4u;
}

void Character::walkToTarget()
{
    if (target && !isCurrentAnimation(83) && !isCurrentAnimation(84) && !isCurrentAnimation(85))
        walkToLocation(target->GetPosition());
}

void __attribute__((weak)) Character::setCameraOffset(const irr::core::vector3d<float>& offset)
{
    cameraOffset = offset;
}

extern "C" {
static void __tcf_4()
{
    irr::scene::quake3::LocalStringStorage& value = irr::scene::quake3::irrEmptyStringc;
    if (!value.reference && value.array && value.array != WCH_LOCAL_INLINE_BUFFER(value))
        ::operator delete(value.array);
}
}

void Character::removeBloodPuddle()
{
    if (b_isBloodOn && bloodPuddle) {
        bloodPuddle->setVisible(false);
        if (sceneNode)
            sceneNode->removeChild(bloodPuddle);
        bloodPuddle = 0;
    }
}

void Character::freeBloodObjects()
{
    if (b_isBloodOn) {
        SceneNodeManager::getInstance()->drop(s_bloodpuddle, 0);
        SceneNodeManager::getInstance()->drop(s_bloodsplash, m_bloodSplash);
        s_bloodpuddle = -1;
        s_bloodsplash = -1;
        m_bloodSplash = 0;
    }
}

void Character::loadBloodObjects(const char* puddle, const char* splash)
{
    if (b_isBloodOn) {
        s_bloodpuddle = SceneNodeManager::getInstance()->findOrCreatePool(
            puddle, 8, _ZN12CGameFactory11getInstanceEv());
        s_bloodsplash = SceneNodeManager::getInstance()->findOrCreatePool(
            splash, 8, _ZN12CGameFactory11getInstanceEv());
    }
}

bool Character::isPlayer() const
{
    return this == reinterpret_cast<Character*>(
        static_cast<SavePositionInterface*>(PlayerTest::GetPlayer()));
}

void Character::shooted(int amount, LevelObject* source)
{
    if (isDying() || currentAnimation == 164 || isDead() || (movementFlags & 0x10000u))
        return;

    applyDamage(amount, source, false);
    if (!isPlayer()) {
        if (isDown()) {
            setAnimation(162, 1.0f, false, false, false);
        } else if (!(lrand48() & 1)) {
            setAnimation(84, 1.0f, false, false, false);
        } else {
            setAnimation(85, 1.0f, false, false, false);
        }
    }
    if (isPlayer()) {
#if defined(__APPLE__)
        SoundManager::getInstance()->unknown316fc(129, false, 0, true);
#else
        SoundManager* sound = SoundManager::getInstance();
        sound->unknown140 = true;
        sound->playEx(129, 0, false, 1.0f, 0, true, 1.0f, 0);
        sound->unknown140 = false;
#endif
    }
    if (reinterpret_cast<Character*>(Lock::getInstance()->target) != this)
        return;
    Lock::getInstance()->billboard->activateAnimation();
}

void Character::goToIdle()
{
    if (!isCurrentAnimation(getSpecificAnimation(165)))
        setAnimation(getSpecificAnimation(165), 1.0f, true, false, false);
}

namespace {
inline unsigned int withMovementMode(unsigned int flags, unsigned int mode)
{
    // Keep the shifts separate so GCC retains the retail byte-clearing sequence.
    const int upperFlags = static_cast<int>(flags) >> 8;
    const unsigned int preservedFlags = static_cast<unsigned int>(upperFlags) << 8;
    return preservedFlags | mode;
}
}

void Character::Stop()
{
    LevelObject::Stop();
    movementFlags = withMovementMode(movementFlags, 1);
    setAnimation(getSpecificAnimation(212), 1.0f, false, false, false);
}

void Character::onRocketLaunched()
{
    union {
        unsigned int word;
        struct {
            unsigned int : 29;
            unsigned int rocketLaunched : 1;
        } bits;
    } flags;
    flags.word = movementFlags & 0xefffffffu;
    flags.bits.rocketLaunched = 1;
    movementFlags = flags.word;
}

static inline bool isAnimationLocked(unsigned int flags)
{
    return static_cast<int>(flags << 20) < 0;
}

bool Character::setAnimation(int id, float speed, bool loop, bool flag149, bool flag150)
{
    if (isAnimationLocked(movementFlags))
        return false;

    if (id == -1) {
        currentAnimation = -1;
        animationStartFrame = 0;
        animationEndFrame = 0;
        animationFrameCount = 0;
        animationSpeed = 0.0f;
        animationLoops = false;
        animationFlag149 = false;
        animationFlag150 = false;
        animationFrame = 0.0f;
        return false;
    }

    if (currentAnimation == id)
        return false;
    if (!animationLoops && animationFrame < static_cast<float>(animationFrameCount)
        && !canAnimationBeInterrupted(currentAnimation)
        && !ScriptManager::getInstance()->isInCinematic()) {
        if (!canAnimationBeInterrupted(id))
            setNextAnimation(id, static_cast<int>(speed), loop, flag149, flag150);
        return false;
    }

#if defined(__APPLE__)
    // iPad 1.0.0: weapon type 9 reloads like type 7.
    if (currentAnimation == 67 && (getWeapon()->getWeaponType() == 7 || getWeapon()->getWeaponType() == 9))
        getWeapon()->reloadRocket();
#else
    if (currentAnimation == 67 && getWeapon()->getWeaponType() == 7)
        getWeapon()->reloadRocket();
#endif
    if (id == 164)
        movementFlags |= 0x80000000u;

    nextAnimation = -1;
    currentAnimation = id;
    animationStartFrame = s_timelineController->getClipStart(currentAnimation);
    animationEndFrame = s_timelineController->getClipEnd(currentAnimation);
    animationFrameCount = s_timelineController->getClipLength(currentAnimation);
    animationSpeed = static_cast<float>(animationSpeedMultiplier) * speed;
    animationLoops = loop;
    animationFlag149 = flag149;
    animationFlag150 = flag150;
    animationFrame = 0.0f;
    return true;
}

bool __attribute__((weak)) Character::isDead()
{
#if defined(__APPLE__)
    if (movementFlags & 0x4000u) // iPad: written as a mask test
        return true;
    return movementFlags & 0x2000u;
#else
    if (static_cast<int>(movementFlags << 17) < 0)
        return true;
    return static_cast<int>(movementFlags << 18) < 0;
#endif
}

void Character::setNextAnimation(int id, int, bool, bool, bool)
{
    if (!(movementFlags & 0x800u))
        nextAnimation = id;
}

void Character::setNextAnimation(const char* name, int speed, bool a, bool b, bool c)
{
    if (!(movementFlags & 0x800u)) {
        const int id = s_timelineController->getClipIndex(name);
        setNextAnimation(id, speed, a, b, c);
    }
}

#if defined(__APPLE__)
// iPad 1.0.0: weapon type 9 reloads like type 7.
void Character::setReloadWeaponAnimation(int type)
{
    switch (type) {
    case 1:
        if (s_type[getObjectType()] == 5 && static_cast<NPC*>(this)->category428 == 3)
            setAnimation(56, 1.0f, true, false, false);
        else
            setAnimation(51, 1.0f, true, false, false);
        break;
    case 2:
    case 6:
        setAnimation(60, 1.0f, true, false, false);
        break;
    case 4:
        setAnimation(75, 1.0f, true, false, false);
        break;
    case 3:
        setAnimation(76, 1.0f, true, false, false);
        break;
    case 5:
        setAnimation(51, 1.0f, true, false, false);
        break;
    case 7:
    case 9:
        setAnimation(67, 1.0f, true, false, false);
        break;
    case 8:
        setAnimation(68, 1.0f, true, false, false);
        break;
    }
}
#else
void Character::setReloadWeaponAnimation(int type)
{
    switch (type) {
    case 1:
        if (s_type[getObjectType()] == 5 && static_cast<NPC*>(this)->category428 == 3)
            setAnimation(56, 1.0f, true, false, false);
        else
            setAnimation(51, 1.0f, true, false, false);
        break;
    case 2:
        setAnimation(60, 1.0f, true, false, false);
        break;
    case 3:
        setAnimation(76, 1.0f, true, false, false);
        break;
    case 4:
        setAnimation(75, 1.0f, true, false, false);
        break;
    case 5:
        setAnimation(51, 1.0f, true, false, false);
        break;
    case 6:
        // GCC merges this with case 2 in the retail jump-table layout.
        setAnimation(60, 1.0f, true, false, false);
        break;
    case 7:
        setAnimation(67, 1.0f, true, false, false);
        break;
    case 8:
        setAnimation(68, 1.0f, true, false, false);
        break;
    }
}
#endif

void Character::checkForWeaponReload()
{
    Weapon* weapon = getWeapon();
    if (!weapon)
        return;
    const int type = weapon->getWeaponType();
#if defined(__APPLE__)
    // iPad: two separate early returns keep the type test in line
    if (type == 0)
        return;
    if (weapon->getClip() > 0)
        return;
#else
    if (type == 0 || weapon->getClip() > 0)
        return;
#endif

#if defined(__APPLE__)
    if (s_type[getObjectType()] == 8) { // iPad: the player's branch comes first
        if (Application::GetInstance()->GetWeaponManager()->getAmmo(weapon->getAmmoType(), PlayerTest::AnyContext) > 0) {
            weapon->reload(false);
            setReloadWeaponAnimation(type);
        }
    } else {
        weapon->reload(true);
        setReloadWeaponAnimation(type);
    }
#else
    if (s_type[getObjectType()] != 8) {
        weapon->reload(true);
        setReloadWeaponAnimation(type);
    } else if (Application::GetInstance()->GetWeaponManager()->getAmmo(weapon->getAmmoType(), PlayerTest::AnyContext) > 0) {
        weapon->reload(false);
        setReloadWeaponAnimation(type);
    }
#endif
}

void Character::setDestination(const irr::core::vector3d<float>& point, int limit)
{
    destination = point;
    destinationLimitSquared = limit * limit;
}

void Character::SetPosition(const irr::core::vector3d<float>& position)
{
    LevelObject::SetPosition(position);
    if (collisionBody) {
        collisionBody->SetXForm(b2Vec2(position.X / 100.0f, position.Y / 100.0f), collisionBody->angle);
        for (b2Shape* shape = collisionBody->shapeList; shape; shape = shape->next)
            PhysicAttributes::s_world->Refilter(shape);
    }
}

void Character::positionAtDoor(bool left)
{
    if (!vehicle)
        return;

    irr::core::matrix4 transform;
    if (left)
        transform = vehicle->leftDoor->getAbsoluteTransformation();
    else
        transform = vehicle->rightDoor->getAbsoluteTransformation();

    const float x = transform[12];
    const float y = transform[13];
    irr::core::quaternion rotation(transform);
#if defined(__APPLE__)
    rotation *= irr::core::quaternion(0.0f, 0.0f, 3.14159265358979323846f);
#else
    rotation = irr::core::quaternion(0.0f, 0.0f, 3.14159265358979323846f) * rotation;
#endif
    sceneNode->setRotation(rotation);
    collisionBody->SetXForm(b2Vec2(x / 100.0f, y / 100.0f), 0.0f);
}

void Character::getInVehicle(bool left)
{
    if (!vehicle || (movementFlags & 0x10000))
        return;

    movementFlags |= 0x10000;
    removeCollisions();
    vehicle->immobilize();
    if (left) {
        positionAtDoor(true);
        if (vehicle->getDriver()) {
            movementFlags |= 0x20000;
        } else {
            setAnimation(vehicle->getLeftEnterAnimation(), vehicle->entryAnimationScale, false, true, false);
            vehicle->setDriver(this);
        }
    } else {
        positionAtDoor(false);
        setAnimation(vehicle->getRightEnterAnimation(), vehicle->entryAnimationScale, false, true, false);
        if (vehicle->getDriver())
            movementFlags |= 0x40000;
        else
            vehicle->setDriver(this);
    }
}

void Character::enterVehicle(bool left, bool getIn, bool waitForDoor)
{
    if (vehicle->isDoorClosed(left)) {
        openVehicleDoor(left);
        if (getIn)
            movementFlags |= 0x60000;
        else if (waitForDoor)
            movementFlags |= 0x100000;
    } else if (getIn) {
        getInVehicle(left);
        movementFlags |= 0x40000;
    }
}

void Character::getOutOfVehicle(bool left, bool markExit)
{
    if (!vehicle)
        return;

    if (markExit)
        unknown289 = 1;
    vehicle->showHighlight(-1);
    movementFlags |= 0x10000;
    vehicle->immobilize();
    unknown256 = 1;
    movementFlags &= ~0x400u;
    getPhysicAttributes()->SetPhysicInfo(*vehicle->getPhysicAttributes()->info, 0);
    show();
    positionInVehicle(left);
    if (left) {
        setAnimation(vehicle->getLeftExitAnimation(), vehicle->doorAnimationScale, false, true, false);
        vehicle->openDoorFromInside(true);
    } else {
        setAnimation(vehicle->getRightExitAnimation(), vehicle->doorAnimationScale, false, true, left);
        vehicle->openDoorFromInside(false);
    }
    if (vehicle->getDriver() == this)
        vehicle->setDriver(0);
}

void Character::ejectFromVehicle(bool left)
{
    if (!vehicle)
        return;

    getPhysicAttributes()->SetPhysicInfo(*vehicle->getPhysicAttributes()->info, 0);
    positionInVehicle(left);
    show();
    if (left) {
        setAnimation(vehicle->getLeftEjectAnimation(), 1.0f, false, true, false);
        vehicle->openDoor(true);
    } else {
        positionInVehicle(true);
        setAnimation(vehicle->getRightEjectAnimation(), 1.0f, false, true, left);
        vehicle->openDoor(false);
    }
    vehicle->setDriver(0);
}

void Character::openVehicleDoor(bool left)
{
    if (!vehicle)
        return;

    vehicle->immobilize();
    if (vehicle->getDriver()->isPlayer())
        Application::GetInstance()->GetControlManager()->lock();
    if (this == reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(PlayerTest::GetPlayer())))
        Application::GetInstance()->GetControlManager()->lock();

    if (left) {
        if (vehicle->isDoorClosed(true)) {
            positionAtDoor(true);
            setAnimation(22, 1.0f, false, false, false);
            vehicle->openDoor(true);
        }
    } else if (vehicle->isDoorClosed(false)) {
        positionAtDoor(false);
        setAnimation(23, 1.0f, false, left, left);
        vehicle->openDoor(false);
    }

    if (vehicle->getDriver()) {
        vehicle->getDriver()->positionInVehicle(true);
        vehicle->getDriver()->show();
    }
}

void Character::openVehicleDoorFromInside(bool left)
{
    positionInVehicle(left);
    show();
    if (left) {
        if (vehicle->isDoorClosed(true))
            vehicle->openDoor(true);
    } else if (vehicle->isDoorClosed(false)) {
        vehicle->openDoor(false);
    }
}

void Character::closeVehicleDoorFromInside(bool left)
{
    if (!vehicle)
        return;
    if (left) {
        if (vehicle->isDoorOpened(true)) {
            setAnimation(vehicle->getLeftCloseDoorFromInsideAnimation(), 1.0f, false, false, false);
            vehicle->closeDoor(true);
        }
    } else if (vehicle->isDoorOpened(false)) {
        setAnimation(vehicle->getRightCloseDoorFromInsideAnimation(), 1.0f, false, false, false);
        vehicle->closeDoor(false);
    }
}

void Character::startTurn(float speed)
{
#if defined(__APPLE__)
    // iPad 1.0.0: the length test reads the member directly (no local copy).
    if (turnDirection.getLengthSQ() > 0.0f) {
#else
    const irr::core::vector3d<float> direction = turnDirection;
    if (direction.getLengthSQ() > 0.0f) {
#endif
        turnSpeed = speed;
        turning = true;
        setAnimation(201, 1.0f, true, false, false);
    }
}

void Character::setTurnDirection(irr::core::vector3d<float> direction)
{
    turnDirection = direction;
}

void Character::CheckDestination()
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

namespace {
inline __attribute__((always_inline)) void turnSceneNode(irr::scene::ISceneNode& node, float sign, float step)
{
    const float radiansPerDegree = 0.017453292519943295f;
    node.setRotation(node.getRotation()
        * irr::core::quaternion(0.0f, 0.0f, sign * step * -radiansPerDegree));
}
}

void Character::turnToward(const irr::core::vector3d<float>& point)
{
    using irr::core::vector3d;
    using irr::core::quaternion;

    const vector3d<float> position = GetPosition();
    const float x = point.X - position.X;
    const float y = point.Y - position.Y;
    vector3d<float> direction(x, y, 0.0f);
    direction.normalize();

    quaternion rotation;
    const float dot = vector3d<float>(-direction.X, direction.Y, direction.Z)
        .dotProduct(vector3d<float>(0.0f, -1.0f, 0.0f));
    if (dot <= -1.0f)
        rotation.fromAngleAxis(3.14159265358979323846f, vector3d<float>(0.0f, 0.0f, 1.0f));
    else
        rotation.rotationFromTo(vector3d<float>(0.0f, -1.0f, 0.0f), vector3d<float>(-x, y, 0.0f));

    rotation.normalize();
    sceneNode->setRotation(rotation);
}

bool Character::turnToward(irr::core::vector3d<float> direction, float step)
{

    const float dot = GetRight().dotProduct(direction);
    const float sign = dot > 0.0f ? 1.0f : -1.0f;
    turnSceneNode(*sceneNode, sign, step);
    return GetFront().dotProduct(direction) < -0.99f;
}

namespace {
const unsigned int switchWeaponFlag = 0x400000u;
}

void Character::goFromCombatToIdle()
{
    movementFlags &= 0xf3ffffffu;
    switch (currentAnimation) {
    case 89:
        setAnimation(96, 1.0f, false, false, false);
        return;
    case 50:
        setAnimation(54, 1.0f, false, false, false);
        return;
    case 55:
        setAnimation(58, 1.0f, false, false, false);
        return;
    case 59:
        setAnimation(63, 1.0f, false, false, false);
        return;
#if defined(__APPLE__)
    case 73:
        setAnimation(80, 1.0f, false, false, false);
        return;
#endif
    case 64:
        if (getWeapon()->getWeaponType() == 7)
            setAnimation(66, 1.0f, false, false, false);
        else
            setAnimation(71, 1.0f, false, false, false);
        return;
#if !defined(__APPLE__)
    case 73:
        setAnimation(80, 1.0f, false, false, false);
        return;
#endif
    default:
        setAnimation(getSpecificAnimation(165), 1.0f, false, false, false);
        break;
    }

    if (movementFlags & switchWeaponFlag) {
        ready(1.0f);
        movementFlags &= ~switchWeaponFlag;
    }
}

void Character::switchWeapon()
{
    if (isCurrentAnimation(89) || isCurrentAnimation(50) ||
        isCurrentAnimation(55) || isCurrentAnimation(59) ||
        isCurrentAnimation(73) || isCurrentAnimation(64) ||
        isCurrentAnimation(96) || isCurrentAnimation(54) ||
        isCurrentAnimation(58) || isCurrentAnimation(63) ||
        isCurrentAnimation(80) || isCurrentAnimation(71) ||
        isCurrentAnimation(66) || isCurrentAnimation(143) ||
        isCurrentAnimation(140) || isCurrentAnimation(141) ||
        isCurrentAnimation(142) || isCurrentAnimation(146) ||
        isCurrentAnimation(145) || isCurrentAnimation(138)) {
        movementFlags |= switchWeaponFlag;
        goFromCombatToIdle();
    } else if (!(movementFlags & 0xfeu)) {
        goToIdle();
    }
}

void Character::OnDespawn()
{
    LevelObject::OnDespawn();
    getPhysicAttributes()->ResetPhysicInfo();
    setVehicle(0);
    unknown4 &= ~2u;
    sceneNode->setVisible(false);
    shadowNode->setVisible(false);
    clean();
    if (hasSceneNodePool())
        dropSceneNode();
}

void Character::OnSpawn()
{
    if (hasSceneNodePool() && !sceneNode)
        grabSceneNode(0, 0);
    setAnimation(-1, 1.0f, false, false, false);
    unknown4 |= 2u;
    LevelObject::OnSpawn();
    sceneNode->setVisible(true);
    shadowNode->setVisible(true);
    init();
}

void BloodSplashAnimCallback(irr::scene::ITimelineController*, void* data)
{
    irr::scene::ISceneNode* node = static_cast<irr::scene::ISceneNode*>(data);
    irr::scene::ITimelineController* timeline = node->getAnimators().first->animator->getTimelineCtrl();
    timeline->jumpTo(timeline->startTime);
    timeline->setScale(0.0f);
}

void Character::showBloodPuddle(irr::core::vector3d<float>)
{
    if (b_isBloodOn) {
        if (!bloodPuddle)
            bloodPuddle = SceneNodeManager::getInstance()->grab(s_bloodpuddle, 0, 0, 0);
        GS3DStuff::SetMaterialFlag(bloodPuddle, irr::video::MaterialFlag2, true);
        GS3DStuff::SetMaterialFlag(bloodPuddle, irr::video::MaterialFlag4, true);
        GS3DStuff::SetMaterialFlag(bloodPuddle, irr::video::MaterialFlag16, true);
        sceneNode->addChild(bloodPuddle);
        bloodPuddle->setVisible(true);
        bloodPuddle->getAnimators().first->animator->getTimelineCtrl()->setLoop(false);
        bloodPuddle->setPosition(irr::core::vector3d<float>(0.0f, 0.0f, -13.0f));
    }
    shadowNode->setVisible(false);
}

void Character::hide()
{
    unknown4 &= ~2u;
    if (sceneNode) {
        sceneNode->setVisible(false);
        shadowNode->setVisible(false);
    }
    if (!isPlayer()) {
        if (Lock::getInstance()->target == this)
            Lock::getInstance()->setTarget(0);
        objectList->Remove(this);
        GameObjectManager::s_gom->Add(this, 2);
    }
}

static inline irr::core::vector3d<float> scaleVector(const irr::core::vector3d<float>& vector, const float& scale)
{
    return vector * scale;
}

void Character::show()
{
    unknown4 |= 2u;
    if (sceneNode) {
        sceneNode->setVisible(true);
        shadowNode->setVisible(true);
    }
    if (!isPlayer()) {
        if (vehicle) {
            SetPosition(vehicle->GetPosition());
            irr::core::matrix4 transform(vehicle->sceneNode->getAbsoluteTransformation(), irr::core::matrix4::EM4CONST_COPY);
            irr::core::quaternion rotation(transform);
#if defined(__APPLE__)
            rotation *= irr::core::quaternion(0.0f, 0.0f, 1.57079637f);
#else
            rotation = irr::core::quaternion(0.0f, 0.0f, 1.57079637f) * rotation;
#endif
            sceneNode->setRotation(rotation);

            irr::core::vector3d<float> point;
#if defined(__APPLE__)
            // iPad 1.0.0: integer offsets, converted at each use.
            int rightOffset;
            int frontOffset;
            if (vehicle->isLowVehicle()) {
                rightOffset = 111;
                frontOffset = 11;
            } else {
                rightOffset = 118;
                frontOffset = 21;
            }
            if (vehicle->getDriver() == this)
                point = vehicle->leftDoor->getAbsolutePosition()
                    + scaleVector(vehicle->GetRight(), rightOffset) + scaleVector(vehicle->GetFront(), frontOffset);
            else
                point = vehicle->rightDoor->getAbsolutePosition()
                    + scaleVector(-vehicle->GetRight(), rightOffset) + scaleVector(vehicle->GetFront(), frontOffset);
#else
            float rightOffset;
            irr::core::vector3d<float> offset;
            if (vehicle->isLowVehicle()) {
                rightOffset = 111.0f;
                offset.Y = 11.0f;
            } else {
                rightOffset = 118.0f;
                offset.Y = 21.0f;
            }
            if (vehicle->getDriver() == this)
                point = vehicle->leftDoor->getAbsolutePosition()
                    + scaleVector(vehicle->GetRight(), rightOffset) + scaleVector(vehicle->GetFront(), offset.Y);
            else
                point = vehicle->rightDoor->getAbsolutePosition()
                    + scaleVector(-vehicle->GetRight(), rightOffset) + scaleVector(vehicle->GetFront(), offset.Y);
#endif
            collisionBody->SetXForm(b2Vec2(point.X / 100.0f, point.Y / 100.0f), 0.0f);
        }
        objectList->Remove(this);
        GameObjectManager::s_gom->Add(this, 0);
    }
}

void Character::initInVehicle(Vehicle* value)
{
    hide();
    setVehicle(value);
    vehicle->setDriver(this);
    movementFlags |= 0x400;
    removeCollisions();
    SetPosition(vehicle->GetPosition());

    irr::core::matrix4 transform(vehicle->sceneNode->getAbsoluteTransformation(), irr::core::matrix4::EM4CONST_COPY);
    irr::core::quaternion rotation(transform);
#if defined(__APPLE__)
    rotation *= irr::core::quaternion(0.0f, 0.0f, 1.57079637f);
#else
    rotation = irr::core::quaternion(0.0f, 0.0f, 1.57079637f) * rotation;
#endif
    sceneNode->setRotation(rotation);

#if defined(__APPLE__)
    // iPad 1.0.0: integer offsets, converted at each use.
    int rightOffset;
    int frontOffset;
    if (vehicle->isLowVehicle()) {
        rightOffset = 111;
        frontOffset = 11;
    } else {
        rightOffset = 118;
        frontOffset = 21;
    }
#else
    float rightOffset;
    float frontOffset;
    if (vehicle->isLowVehicle()) {
        rightOffset = 111.0f;
        frontOffset = 11.0f;
    } else {
        rightOffset = 118.0f;
        frontOffset = 21.0f;
    }
#endif
    irr::core::vector3d<float> point = vehicle->leftDoor->getAbsolutePosition()
        + scaleVector(vehicle->GetRight(), rightOffset) + scaleVector(vehicle->GetFront(), frontOffset);
    collisionBody->SetXForm(b2Vec2(point.X / 100.0f, point.Y / 100.0f), 0.0f);
    setAnimation(vehicle->getSeatedAnimation(), 1.0f, false, false, false);
}


void Character::positionInVehicle(bool left)
{
    irr::core::matrix4 transform(vehicle->sceneNode->getAbsoluteTransformation(), irr::core::matrix4::EM4CONST_COPY);
    if (!left) {
        irr::core::quaternion rotation(transform);
#if defined(__APPLE__)
        rotation *= irr::core::quaternion(0.0f, 0.0f, 1.57079637f);
#else
        rotation = irr::core::quaternion(0.0f, 0.0f, 1.57079637f) * rotation;
#endif
        sceneNode->setRotation(rotation);
    }
#if defined(__APPLE__)
    // iPad 1.0.0: integer offsets, converted at each use.
    int rightOffset;
    int frontOffset;
    if (vehicle->isLowVehicle()) {
        rightOffset = 111;
        frontOffset = 11;
    } else {
        rightOffset = 118;
        frontOffset = 21;
    }
    irr::core::vector3d<float> point;
    if (left)
        point = vehicle->leftDoor->getAbsolutePosition()
            + vehicle->GetRight() * rightOffset + vehicle->GetFront() * frontOffset;
    else
        point = vehicle->rightDoor->getAbsolutePosition()
            + -vehicle->GetRight() * rightOffset + vehicle->GetFront() * frontOffset;
#else
    irr::core::vector3d<float> right;
    irr::core::vector3d<float> front;
    if (vehicle->isLowVehicle()) {
        right.X = 111.0f;
        front.X = 11.0f;
    } else {
        right.X = 118.0f;
        front.X = 21.0f;
    }
    irr::core::vector3d<float> point;
    if (left)
        point = vehicle->leftDoor->getAbsolutePosition()
            + vehicle->GetRight() * right.X + vehicle->GetFront() * front.X;
    else
        point = vehicle->rightDoor->getAbsolutePosition()
            + -vehicle->GetRight() * right.X + vehicle->GetFront() * front.X;
#endif
    if (isPlayer())
        SetPosition(point);
    else
        collisionBody->SetXForm(b2Vec2(point.X / 100.0f, point.Y / 100.0f), 0.0f);
}

void Character::removeCollisions()
{
    if (collisionBody) {
        for (b2Shape* shape = collisionBody->shapeList; shape; shape = shape->next) {
            if (shape->filter.maskBits) {
                shape->filter.groupIndex = 0;
                shape->filter.categoryBits = 0;
                shape->filter.maskBits = 0;
                PhysicAttributes::s_world->Refilter(shape);
            }
        }
    }
}

void Character::cleanPhysic()
{
    if (collisionBody) {
        if (collisionBody->GetUserData()) {
            delete static_cast<PhysicsBodyData*>(collisionBody->GetUserData());
            collisionBody->data = 0;
        }
        PhysicAttributes::s_world->DestroyBody(collisionBody);
        collisionBody = 0;
    }
    if (unknown24) {
        delete unknown24;
        unknown24 = 0;
    }
}

void Character::resetCollisions()
{
    if (collisionBody) {
        for (b2Shape* shape = collisionBody->shapeList; shape; shape = shape->next) {
#if defined(__APPLE__)
            shape->filter = collisionFilter;
#else
            shape->filter.categoryBits = collisionFilter.categoryBits;
            shape->filter.maskBits = collisionFilter.maskBits;
            shape->filter.groupIndex = collisionFilter.groupIndex;
#endif
            PhysicAttributes::s_world->Refilter(shape);
        }
    }
}

void Character::showBloodSplash(irr::core::vector3d<float> position, irr::core::vector3d<float>)
{
    if (!b_isBloodOn)
        return;
    if (!m_bloodSplash) {
        m_bloodSplash = SceneNodeManager::getInstance()->grab(s_bloodsplash, 0, 0, 0);
        GS3DStuff::SetMaterialFlag(m_bloodSplash, irr::video::MaterialFlag2, false);
        GS3DStuff::SetMaterialFlag(m_bloodSplash, irr::video::MaterialFlag16, true);
        GS3DStuff::SetMaterialFlag(m_bloodSplash, irr::video::MaterialFlag128, false);
        Application::GetInstance()->GetDevice()->getSceneManager()->getRootSceneNode()->addChild(m_bloodSplash);
    }

    m_bloodSplash->setVisible(true);
    m_bloodSplash->setPosition(position);
    m_bloodSplash->updateAbsolutePosition(true);
    irr::scene::ITimelineController* timeline = m_bloodSplash->getAnimators().first->animator->getTimelineCtrl();
    if (timeline) {
        timeline->setLoop(false);
        timeline->jumpTo(timeline->startTime);
        timeline->setScale(1.0f);
        void (*callback)(irr::scene::ITimelineController*, void*) = BloodSplashAnimCallback;
        void* data = m_bloodSplash;
        timeline->callback = callback;
        timeline->callbackData = data;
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
        __aeabi_atexit(0, reinterpret_cast<void (*)(void*)>(__tcf_4), &__dso_handle);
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
static void _GLOBAL__I__ZN9Character20s_timelineControllerE() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN9Character20s_timelineControllerE;
static void _GLOBAL__I__ZN9Character20s_timelineControllerE()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}

bool Character::isFacingTarget(LevelObject* object)
{
    const float threshold = s_type[object->getObjectType()] == 3 ? 0.95f : 0.99f;
    irr::core::vector3d<float> direction = object->GetPosition() - GetPosition();
    direction.Z = 0.0f;
    direction.normalize();

    irr::core::vector3d<float> front = GetFront();
    front.Z = 0.0f;
    front.normalize();
    return front.dotProduct(direction) > threshold;
}

bool Character::turnTowardTarget(LevelObject* object, float step)
{
    using irr::core::vector3d;

    vector3d<float> direction = GetPosition() - object->GetPosition();
    direction.normalize();
    const vector3d<float> right = GetRight();
    const float dot = right.dotProduct(direction);
    const float sign = dot > 0.0f ? 1.0f : -1.0f;
    turnSceneNode(*sceneNode, sign, step);
    return dot < 0.01f && dot > -0.01f;
}

void Character::turnTowardTarget(float step)
{
    if (target && !isFacingTarget(target))
        turnTowardTarget(target, step);
}

bool Character::isTargetInRange(float range, float degrees)
{
    if (!target)
        return false;

    irr::core::vector3d<float> direction = target->GetPosition() - GetPosition();
    if (direction.getLength() <= range) {
        direction.normalize();
        const irr::core::vector3d<float> front = GetFront();
        // The retail check squares the vertical component of the target direction.
        const float dot = direction.X * front.X + direction.Y * front.Y + direction.Z * direction.Z;
        const float lower = -1.0f;
        const float upper = 1.0f;
        const float* bounded = dot < lower ? &lower : &dot;
#if defined(__APPLE__)
        // The named bool gives retail's compare.
        const bool inside = *bounded < upper;
        bounded = inside ? bounded : &upper;
#else
        bounded = *bounded < upper ? bounded : &upper;
#endif
        const float degreesPerRadian = 180.0f / 3.14159265358979323846f;
#if defined(__APPLE__)
        // iPad 1.0.0: the double acos, scaled in double precision.
        const float angle = acos(*bounded) * degreesPerRadian;
#else
        const float angle = acosf(*bounded) * degreesPerRadian;
#endif
        const float minimum = -degrees;
        if (angle < degrees) {
            bool within = false;
            if (angle > minimum)
                within = true;
            return within;
        }
    }
    return false;
}

void Character::runToLocation(const irr::core::vector3d<float>& point)
{
    if (isDead() || isDown())
        return;
    movementFlags = withMovementMode(movementFlags, 4);
    turnToward(point);
    setAnimation(getSpecificAnimation(188), 1.0f, true, true, false);
}

void Character::walkToLocation(const irr::core::vector3d<float>& point)
{
    if (isDead())
        return;
    movementFlags = withMovementMode(movementFlags, 2);
    turnToward(point);
    setAnimation(getSpecificAnimation(202), 1.0f, true, true, false);
}


void Character::switchAnimation()
{
    if (nextAnimation != -1) {
        setAnimation(nextAnimation, 1.0f, true, true, false);
        nextAnimation = -1;
    } else if (!switchMoveAnimation()) {
        switchCombatAnimation();
    }
}

void Character::updatePosition(irr::core::quaternion rotation)
{
    using irr::core::quaternion;
    using irr::core::vector3d;

    if (collisionBody) {
        const float x = 100.0f * collisionBody->GetXForm().position.x;
        const float y = 100.0f * collisionBody->GetXForm().position.y;
        LevelObject::SetPosition(vector3d<float>(x, y, GetPosition().Z));
    }

    sceneNode->setRotation(rotation);
    sceneNode->setPosition(GetPosition());

    vector3d<float> shadowPosition = GetPosition();
    shadowPosition.Z = shadowBaseHeight + 3.0f;
    shadowNode->setPosition(shadowPosition);

    PhysicAttributes* physics = getPhysicAttributes();
    const PhysicInfo* info = physics->info;
    if (info->unknown60) {
#if defined(__APPLE__)
        const vector3d<float> normal(info->vector48.X, info->vector48.Y, info->vector48.Z);
        quaternion shadowRotation;
        const float dot = normal.dotProduct(vector3d<float>(0.0f, 0.0f, 1.0f));
#else
        const vector3d<float> normal = info->vector48;
        quaternion shadowRotation;
        const float dot = normal.dotProduct(vector3d<float>(0.0f, 0.0f, 1.0f));
#endif
        if (dot <= -1.0f)
            shadowRotation.fromAngleAxis(3.14159265358979323846f, vector3d<float>(0.0f, 0.0f, 1.0f));
        else
            shadowRotation.rotationFromTo(physics->info->vector48, vector3d<float>(0.0f, 0.0f, 1.0f));
        shadowNode->setRotation(shadowRotation);
    }
}

extern "C" {
extern irr::collada::CColladaFactory _ZZN12CGameFactory11getInstanceEvE2gf __attribute__((weak));
void _ZN12CGameFactoryD1Ev(irr::collada::CColladaFactory*) __attribute__((weak));
static void __tcf_1() __attribute__((used));
static void __tcf_1()
{
    _ZN12CGameFactoryD1Ev(&_ZZN12CGameFactory11getInstanceEvE2gf);
}
}

namespace { struct HitWarningView : HudElement { int timers[4]; int frames[4]; }; }

#if defined(__APPLE__)
// iPad 1.0.0 (0x7ac44): case and block order follow retail; the gotos share its exits.
bool Character::shoot(float speed, bool pressed)
{
    struct ShootingGuard { unsigned int& flags; ShootingGuard(unsigned int& flags): flags(flags) {} ~ShootingGuard() { flags &= ~0x20000000u; } } guard(movementFlags);
    {
        Application* app = Application::GetInstance();
        app->GetDevice()->getTimer()->getRealTime();
        Weapon* weapon = getWeapon();
        int type = weapon->getWeaponType();
        if (!weapon->isReady(s_type[objectType] == 5))
            goto fail;
        movementFlags &= ~0x10000000u;
        // No-code hint (PRED_CALL on the ready edge): balances the fail-block
        // prefetch so the isReady branch is predicted even.
        if (pressed) {
            movementFlags &= ~0x200000u;
            goToIdle();
            ready(1.0f);
            movementFlags |= 0x4000000u;
            switchCombatAnimation();
        }
        // iPad 1.0.0 block order follows this case order.
        // Four cases clear the flag themselves, two leave it to the common end: retail reloads the word for the four.
        if (movementFlags & 0x200000u) {
            switch (currentAnimation) {
            case 140:
                movementFlags |= 0x10000000u;
                switch (type) {
                    case 1: setAnimation(53,speed,false,false,false); break;
                    case 5: setAnimation(52,speed,false,false,false); break;
                    }
                movementFlags &= ~0x200000u;
                goto fail;
            case 141:
                movementFlags |= 0x10000000u;
                setAnimation(57,speed,false,false,false);
                break;
            case 142:
                movementFlags |= 0x10000000u;
                switch (type) {
                    case 2: setAnimation(62,speed,false,false,false); break;
                    case 6: setAnimation(61,speed,false,false,false); break;
                    }
                movementFlags &= ~0x200000u;
                goto fail;
            case 146:
                movementFlags |= 0x10000000u;
                switch (type) {
                    case 3: setAnimation(78,speed,false,false,false); break;
                    case 4: setAnimation(77,speed,false,false,false); break;
                    }
                movementFlags &= ~0x200000u;
                goto fail;
            case 145:
                movementFlags |= 0x10000000u;
                switch (type) {
                    case 8: setAnimation(70,speed,false,false,false); break;
                    case 7: setAnimation(69,speed,false,false,false); break;
                    }
                movementFlags &= ~0x200000u;
                goto fail;
            case 138:
                movementFlags |= 0x10000000u;
                setAnimation(69,speed,false,false,false);
                break;
            }
            movementFlags &= ~0x200000u;
            goto fail;
        }
        LevelObject* hit;
        bool result; // one shared exit: retail clears the shooting flag in a single place
        switch (currentAnimation) {
        case 50:
            movementFlags |= 0x10000000u;
            switch (type) {
                case 1: setAnimation(53,speed,false,false,false); break;
                case 5: setAnimation(52,speed,false,false,false); break;
                }
            goto fail;
        case 55:
            movementFlags |= 0x10000000u;
            setAnimation(57,speed,false,false,false);
            goto fail;
        case 59:
            movementFlags |= 0x10000000u;
            switch (type) {
                case 2: setAnimation(62,speed,false,false,false); break;
                case 6: setAnimation(61,speed,false,false,false); break;
                }
            goto fail;
        // iPad 1.0.0 block order follows this case order; weapon type 9 is iPad-only.
        case 73:
            movementFlags |= 0x10000000u;
            switch (type) {
                case 3: setAnimation(78,speed,false,false,false); break;
                case 4: setAnimation(77,speed,false,false,false); break;
                case 9: setAnimation(77,speed,false,false,false); break;
                }
            goto fail;
        case 64:
            movementFlags |= 0x10000000u;
            switch (type) {
                case 8: setAnimation(70,speed,false,false,false); break;
                case 7: setAnimation(69,speed,false,false,false); break;
                }
            goto fail;
        case 36: case 42: case 165: case 166: case 169:
            movementFlags |= 0x200000u;
            ready(1.0f);
            goto fail;
        fail:
            movementFlags = movementFlags; // keeps this block separate (emits only the load retail has)
            result = false;
            goto done;
        // Retail places the two shot bodies before the case labels that reach them.
        gun: {
                irr::core::vector3d<float> point, direction, rayDirection, normal;
                irr::core::vector3d<float> source = GetPosition();
                source.Z = weapon->GetPosition().Z;
                if (target) {
                    float randomX=(float(lrand48()%100)-50.0f)/50.0f;
                    float randomY=(float(lrand48()%100)-50.0f)/50.0f;
                    float randomZ=(float(lrand48()%100)-50.0f)/50.0f;
                    irr::core::vector3d<float> noise(randomX,randomY,randomZ);
                    direction = target->GetPosition()+noise*(200.0f-float(unknown252*2))-weapon->GetPosition();
                    rayDirection = target->GetPosition()+noise*(200.0f-float(unknown252*2))-source;
                    if (s_type[target->getObjectType()] == 3) {
                        direction.Z += 100.0f;
                        rayDirection.Z += 100.0f;
                    }
                    direction.normalize(); rayDirection.normalize();
                } else {
                    direction=GetFront(); rayDirection=GetFront();
                }
                bool blocked=CastRay(source,rayDirection*float(weapon->getRange()),point,normal,hit,false);
                if (hit) {
                    if (s_type[hit->getObjectType()]!=8 && hit!=PlayerTest::GetPlayer()->getVehicle() && !(static_cast<Character*>(hit)->unknown4&4u)) {
                        blocked=true;
                    } else if (s_type[hit->getObjectType()]==5) {
                        if (s_type[objectType]==5) {
                            int hitFaction=static_cast<NPC*>(hit)->faction;
                            if (static_cast<NPC*>(this)->faction!=0 && hitFaction==static_cast<NPC*>(this)->faction)
                                blocked=true;
                        } else if (s_type[objectType]==8 && Factions::isFactionFriendly(static_cast<NPC*>(hit)->faction)) {
                            blocked=true;
                        }
                    }
                }
                if (hit && (s_type[hit->getObjectType()]==8 || s_type[hit->getObjectType()]==5)) {
                    showBloodSplash(point,normal);
                    weapon->shoot(true,weapon->GetPosition()+direction*7500.0f,normal);
                } else {
                    weapon->shoot(blocked,blocked ? weapon->GetPosition()+direction*7500.0f : point,normal);
                }
                if (!blocked && hit) {
                    if ((s_type[hit->getObjectType()]==8 && PlayerTest::GetPlayer()->unknown372==0)
                        || s_type[hit->getObjectType()]==5 || s_type[hit->getObjectType()]==3)
                        hit->shooted(weapon->getDamage(),this);
                    if (hit) switch (s_type[hit->getObjectType()]) {
                    case 8: {
                        irr::core::vector3d<float> incoming=weapon->GetPosition()-point;
                        incoming.normalize();
                        irr::core::vector3d<float> camera=CameraManager::getInstance()->getPosition()-CameraManager::getInstance()->getLookAt();
                        camera.normalize();
                        float dot=incoming.dotProduct(camera);
                        CHudManager* hud=app->GetHudManager();
                        if (dot>0.5f) reinterpret_cast<HitWarningView*>(hud->component168)->timers[1]=255;
                        else if (dot< -0.5f) reinterpret_cast<HitWarningView*>(hud->component168)->timers[0]=255;
                        // The sideways vector is built in place: retail's operand order.
                        else if (incoming.dotProduct(irr::core::vector3d<float>(-camera.Y,camera.X,camera.Z))<0.0f) reinterpret_cast<HitWarningView*>(hud->component168)->timers[2]=255;
                        else reinterpret_cast<HitWarningView*>(hud->component168)->timers[3]=255;
                        goto ok;
                    }
                    default:
                        ;
                    }
                }
            }
            goto ok;
        notGun:
            if (weapon->isProjectile()) {
                irr::core::vector3d<float> direction;
                if (target) {
                    direction = target->GetPosition() - GetPosition();
                    direction.Z -= 25.0f;
                } else direction=GetFront();
                direction.normalize();
                weapon->shootProjectile(direction);
            }
        ok:
            movementFlags = movementFlags; // as above
            result = true;
            goto done;
        case 52: case 53: case 57: case 61: case 62: case 69: case 70: case 77: case 78:
            hit = 0;
            if (weapon->isGun())
                goto gun;
            goto notGun;
        default:
            goto fail;
        }
    done: return result;
    }
}
#else
bool Character::shoot(float speed, bool pressed)
{
    struct ShootingGuard { unsigned int& flags; ShootingGuard(unsigned int& flags): flags(flags) {} ~ShootingGuard() { flags &= ~0x20000000u; } } guard(movementFlags);
    {
        Application* app = Application::GetInstance();
        app->GetDevice()->getTimer()->getRealTime();
        Weapon* weapon = getWeapon();
        int type = weapon->getWeaponType();
        if (!weapon->isReady(s_type[objectType] == 5))
            goto fail;
        movementFlags &= ~0x10000000u;
        // No-code hint (PRED_CALL on the ready edge): balances the fail-block
        // prefetch so the isReady branch is predicted even.
#if !defined(__APPLE__)
        __builtin_prefetch(this);
#endif
        if (pressed) {
            movementFlags &= ~0x200000u;
            goToIdle();
            ready(1.0f);
            movementFlags |= 0x4000000u;
            switchCombatAnimation();
        }
#if defined(__APPLE__)
        // iPad 1.0.0 block order follows this case order.
        if (movementFlags & 0x200000u) {
            switch (currentAnimation) {
            case 140:
                movementFlags |= 0x10000000u;
                switch (type) {
                    case 1: setAnimation(53,speed,false,false,false); break;
                    case 5: setAnimation(52,speed,false,false,false); break;
                    }
                movementFlags &= ~0x200000u;
                goto fail;
            case 141:
                movementFlags |= 0x10000000u;
                setAnimation(57,speed,false,false,false);
                movementFlags &= ~0x200000u;
                goto fail;
            case 142:
                movementFlags |= 0x10000000u;
                switch (type) {
                    case 2: setAnimation(62,speed,false,false,false); break;
                    case 6: setAnimation(61,speed,false,false,false); break;
                    }
                movementFlags &= ~0x200000u;
                goto fail;
            case 146:
                movementFlags |= 0x10000000u;
                switch (type) {
                    case 3: setAnimation(78,speed,false,false,false); break;
                    case 4: setAnimation(77,speed,false,false,false); break;
                    }
                movementFlags &= ~0x200000u;
                goto fail;
            case 145:
                movementFlags |= 0x10000000u;
                switch (type) {
                    case 8: setAnimation(70,speed,false,false,false); break;
                    case 7: setAnimation(69,speed,false,false,false); break;
                    }
                movementFlags &= ~0x200000u;
                goto fail;
            case 138:
                movementFlags |= 0x10000000u;
                setAnimation(69,speed,false,false,false);
                movementFlags &= ~0x200000u;
                goto fail;
            default:
                movementFlags &= ~0x200000u;
                goto fail;
            }
        }
#else
        if (movementFlags & 0x200000u) {
            switch (currentAnimation) {
            case 138:
                movementFlags |= 0x10000000u;
                setAnimation(69,speed,false,false,false);
                movementFlags &= ~0x200000u;
                goto fail;
            case 140:
                movementFlags |= 0x10000000u;
                switch (type) {
                    case 1: setAnimation(53,speed,false,false,false); break;
                    case 5: setAnimation(52,speed,false,false,false); break;
                    }
                movementFlags &= ~0x200000u;
                goto fail;
            case 141:
                movementFlags |= 0x10000000u;
                setAnimation(57,speed,false,false,false);
                movementFlags &= ~0x200000u;
                goto fail;
            case 142:
                movementFlags |= 0x10000000u;
                switch (type) {
                    case 2: setAnimation(62,speed,false,false,false); break;
                    case 6: setAnimation(61,speed,false,false,false); break;
                    }
                movementFlags &= ~0x200000u;
                goto fail;
            case 145:
                movementFlags |= 0x10000000u;
                switch (type) {
                    case 7: setAnimation(69,speed,false,false,false); break;
                    case 8: setAnimation(70,speed,false,false,false); break;
                    }
                movementFlags &= ~0x200000u;
                goto fail;
            case 146:
                movementFlags |= 0x10000000u;
                switch (type) {
                    case 3: setAnimation(78,speed,false,false,false); break;
                    case 4: setAnimation(77,speed,false,false,false); break;
                    }
                movementFlags &= ~0x200000u;
                goto fail;
            default:
                movementFlags &= ~0x200000u;
                goto fail;
            }
        }
#endif
        switch (currentAnimation) {
#if !defined(__APPLE__)
        case 36: case 42: case 165: case 166: case 169:
            movementFlags |= 0x200000u;
            ready(1.0f);
            break;
#endif
        case 50:
            movementFlags |= 0x10000000u;
            switch (type) {
                case 1: setAnimation(53,speed,false,false,false); break;
                case 5: setAnimation(52,speed,false,false,false); break;
                }
            break;
        case 55:
            movementFlags |= 0x10000000u;
            setAnimation(57,speed,false,false,false);
            break;
        case 59:
            movementFlags |= 0x10000000u;
            switch (type) {
                case 2: setAnimation(62,speed,false,false,false); break;
                case 6: setAnimation(61,speed,false,false,false); break;
                }
            break;
#if defined(__APPLE__)
        // iPad 1.0.0 block order follows this case order; weapon type 9 is iPad-only.
        case 73:
            movementFlags |= 0x10000000u;
            switch (type) {
                case 3: setAnimation(78,speed,false,false,false); break;
                case 4: setAnimation(77,speed,false,false,false); break;
                case 9: setAnimation(77,speed,false,false,false); break;
                }
            break;
        case 64:
            movementFlags |= 0x10000000u;
            switch (type) {
                case 8: setAnimation(70,speed,false,false,false); break;
                case 7: setAnimation(69,speed,false,false,false); break;
                }
            break;
        case 36: case 42: case 165: case 166: case 169:
            movementFlags |= 0x200000u;
            ready(1.0f);
            break;
#else
        case 64:
            movementFlags |= 0x10000000u;
            switch (type) {
                case 7: setAnimation(69,speed,false,false,false); break;
                case 8: setAnimation(70,speed,false,false,false); break;
                }
            break;
        case 73:
            movementFlags |= 0x10000000u;
            switch (type) {
                case 3: setAnimation(78,speed,false,false,false); break;
                case 4: setAnimation(77,speed,false,false,false); break;
                }
            break;
#endif
        case 52: case 53: case 57: case 61: case 62: case 69: case 70: case 77: case 78:
        {
            LevelObject* hit = 0;
            if (weapon->isGun()) {
                irr::core::vector3d<float> point, direction, rayDirection, normal;
                irr::core::vector3d<float> source = GetPosition();
                source.Z = weapon->GetPosition().Z;
                if (target) {
                    float randomX=(float(lrand48()%100)-50.0f)/50.0f;
                    float randomY=(float(lrand48()%100)-50.0f)/50.0f;
                    float randomZ=(float(lrand48()%100)-50.0f)/50.0f;
                    irr::core::vector3d<float> noise(randomX,randomY,randomZ);
                    direction = target->GetPosition()+noise*(200.0f-float(unknown252*2))-weapon->GetPosition();
                    rayDirection = target->GetPosition()+noise*(200.0f-float(unknown252*2))-source;
                    if (s_type[target->getObjectType()] == 3) {
                        direction.Z += 100.0f;
                        rayDirection.Z += 100.0f;
                    }
                    direction.normalize(); rayDirection.normalize();
                } else {
                    direction=GetFront(); rayDirection=GetFront();
                }
                bool blocked=CastRay(source,rayDirection*float(weapon->getRange()),point,normal,hit,false);
                if (hit) {
                    if (s_type[hit->getObjectType()]!=8 && hit!=PlayerTest::GetPlayer()->getVehicle() && !(static_cast<Character*>(hit)->unknown4&4u)) {
                        blocked=true;
                    } else if (s_type[hit->getObjectType()]==5) {
                        if (s_type[objectType]==5) {
                            int hitFaction=static_cast<NPC*>(hit)->faction;
                            if (static_cast<NPC*>(this)->faction!=0 && hitFaction==static_cast<NPC*>(this)->faction)
                                blocked=true;
                        } else if (s_type[objectType]==8 && Factions::isFactionFriendly(static_cast<NPC*>(hit)->faction)) {
                            blocked=true;
                        }
                    }
                }
                if (hit && (s_type[hit->getObjectType()]==8 || s_type[hit->getObjectType()]==5)) {
                    showBloodSplash(point,normal);
                    weapon->shoot(true,weapon->GetPosition()+direction*7500.0f,normal);
                } else {
                    weapon->shoot(blocked,blocked ? weapon->GetPosition()+direction*7500.0f : point,normal);
                }
                if (!blocked && hit) {
                    if ((s_type[hit->getObjectType()]==8 && PlayerTest::GetPlayer()->unknown372==0)
                        || s_type[hit->getObjectType()]==5 || s_type[hit->getObjectType()]==3)
                        hit->shooted(weapon->getDamage(),this);
                    if (hit) switch (s_type[hit->getObjectType()]) {
                    case 8: {
                        float incomingY, incomingX, cameraX;
                        irr::core::vector3d<float> incoming=weapon->GetPosition()-point;
                        incoming.normalize();
                        irr::core::vector3d<float> camera=CameraManager::getInstance()->getPosition()-CameraManager::getInstance()->getLookAt();
                        camera.normalize();
                        float dot=(incomingX=incoming.X)*(cameraX=camera.X)+(incomingY=incoming.Y)*camera.Y+incoming.Z*camera.Z;
                        CHudManager* hud=app->GetHudManager();
                        if (dot>0.5f) reinterpret_cast<HitWarningView*>(hud->component168)->timers[1]=255;
                        else if (dot< -0.5f) reinterpret_cast<HitWarningView*>(hud->component168)->timers[0]=255;
                        else if (incoming.Z*camera.Z+(incoming.X*-camera.Y+camera.X*incoming.Y)<0.0f) reinterpret_cast<HitWarningView*>(hud->component168)->timers[2]=255;
                        else reinterpret_cast<HitWarningView*>(hud->component168)->timers[3]=255;
                        break;
                    }
                    default:
#if !defined(__APPLE__)
                        // No-code hint (PRED_CALL): balances the call heuristic on case 8.
                        __builtin_prefetch(this);
#endif
                        ;
                    }
                }
            } else if (weapon->isProjectile()) {
                irr::core::vector3d<float> direction;
                if (target) {
                    const irr::core::vector3d<float>& targetPosition = target->GetPosition();
                    const irr::core::vector3d<float>& ownPosition = GetPosition();
                    float x=targetPosition.X-ownPosition.X;
                    float y=targetPosition.Y-ownPosition.Y;
                    float targetZ=targetPosition.Z;
                    float ownZ=ownPosition.Z;
                    // Y is stored twice: the extra use keeps the Y value live past the Z
                    // loads as in retail; flow removes this first, dead store.
                    direction.Y=y;
                    direction.X=x;
                    direction.Y=y;
                    direction.Z=targetZ-ownZ-25.0f;
                } else direction=GetFront();
                direction.normalize();
                weapon->shootProjectile(direction);
            }
            return true;
        }
        }
        fail:
        // No-code hint (Thumb-1 has no prefetch insn): keeps the shared
        // return-false block from being removed as a tree forwarder.
#if !defined(__APPLE__)
        __builtin_prefetch(this);
#endif
        return false;
    }
}
#endif

bool Character::attack()
{
    switch (getWeapon()->getWeaponType()) {
    case 0:
        if (target && (s_type[target->getObjectType()] == 5 || s_type[target->getObjectType()] == 8)
            && static_cast<Character*>(target)->isDown()
            && isTargetInRange(getWeapon()->getRange() * 2, getWeapon()->getCone()))
            return kick();
        return punch();
#if defined(__APPLE__)
    case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9:
#else
    case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8:
#endif
        return shoot(1.0f, false);
    default: return false;
    }
}

bool Character::kick()
{
    Character* victim;
    bool kicked = isCurrentAnimation(89);
    if (kicked) {
        movementFlags |= 0x10000000u;
        setAnimation(s_fistsCombatSequence[kickIndex], 1.0f, false, false, false);
    } else if (isCurrentAnimation(getSpecificAnimation(165))) {
        movementFlags |= 0x1c000000u;
        setAnimation(s_fistsCombatSequence[5], 1.0f, false, false, false);
        kickIndex = 5;
    } else {
        goto done;
    }
    victim = static_cast<Character*>(target);
    if (!victim->isDying() && victim->currentAnimation != 164 && !victim->isDead()
        && (!victim->isDown() || (unsigned)(currentAnimation - 90) <= 1u)) {
        showBloodSplash(irr::core::vector3d<float>(target->GetPosition().X, target->GetPosition().Y, target->GetPosition().Z),
            irr::core::vector3d<float>(0.0f, 0.0f, 0.0f));
        victim->punched(currentAnimation, getWeapon()->getDamage(), this);
        nextKick();
    }
    kicked = true;
done:
    movementFlags &= ~0x20000000u;
    return kicked;
}

bool Character::punch()
{
    Character* victim;
    bool punched = isCurrentAnimation(89);
    if (punched) {
        if (punchIndex == unknown228)
            punchIndex = 1;
        movementFlags |= 0x10000000u;
        setAnimation(s_fistsCombatSequence[punchIndex], 1.0f, false, true, false);
        unknown228 = punchIndex;
    } else if (isCurrentAnimation(getSpecificAnimation(165))) {
        movementFlags |= 0x1c000000u;
        setAnimation(s_fistsCombatSequence[0], 1.0f, false, true, false);
        punchIndex = 1;
        unknown228 = 1;
    } else {
        goto done;
    }
    {
        SoundManager* sound;
        switch (lrand48() % 3) {
        case 0:
#if defined(__APPLE__)
            SoundManager::getInstance()->unknown316fc(145, false, 0, true);
#else
            sound = SoundManager::getInstance();
            sound->unknown140 = true;
            sound->playEx(145, 0, false, 1.0f, 0, true, 1.0f, 0);
            sound->unknown140 = false;
#endif
            break;
        case 1:
#if defined(__APPLE__)
            SoundManager::getInstance()->unknown316fc(146, false, 0, true);
#else
            sound = SoundManager::getInstance();
            sound->unknown140 = true;
            sound->playEx(146, 0, false, 1.0f, 0, true, 1.0f, 0);
            sound->unknown140 = false;
#endif
            break;
        case 2:
#if defined(__APPLE__)
            SoundManager::getInstance()->unknown316fc(154, false, 0, true);
#else
            sound = SoundManager::getInstance();
            sound->unknown140 = true;
            sound->playEx(154, 0, false, 1.0f, 0, true, 1.0f, 0);
            sound->unknown140 = false;
#endif
            break;
        }
    }
    if (target) {
#if defined(__APPLE__)
        // iPad 1.0.0: the gotos keep the retail block order.
        if (s_type[target->getObjectType()] != 8) {
            if (static_cast<Character*>(target)->unknown4 & 4u)
                goto person;
            goto skip;
        }
        if (!PlayerTest::GetPlayer()->unknown372)
            goto hit;
    person:
        if (s_type[target->getObjectType()] != 5)
            goto other;
    hit:
        if (!isTargetInRange(getWeapon()->getRange(), getWeapon()->getCone()))
            goto skip;
        victim = static_cast<Character*>(target);
        if (!victim->isDying() && victim->currentAnimation != 164 && !victim->isDead()
            && (!victim->isDown() || (unsigned)(currentAnimation - 90) <= 1u)) {
            float height = unknown156 * 0.5f;
            victim->groundHeight();
            showBloodSplash(irr::core::vector3d<float>(target->GetPosition().X, target->GetPosition().Y,
                                target->GetPosition().Z + height),
                irr::core::vector3d<float>(0.0f, 0.0f, 0.0f));
            victim->punched(currentAnimation, getWeapon()->getDamage(), this);
            goto next;
        }
        goto skip;
    damage:
        target->applyDamage(5, this, true);
    next:
        nextPunch();
    }
skip:
    // The self-assignment holds this block in its retail place.
    movementFlags = movementFlags;
    punched = true;
    goto done;
other:
    if (s_type[target->getObjectType()] != 3)
        goto skip;
    goto damage;
#else
        if (s_type[target->getObjectType()] == 8) {
            if (!PlayerTest::GetPlayer()->unknown372)
                goto hit;
        } else if (!(static_cast<Character*>(target)->unknown4 & 4u)) {
            goto skip;
        }
        if (s_type[target->getObjectType()] == 5) {
        hit:
            if (isTargetInRange(getWeapon()->getRange(), getWeapon()->getCone())) {
                victim = static_cast<Character*>(target);
                if (!victim->isDying() && victim->currentAnimation != 164 && !victim->isDead()
                    && (!victim->isDown() || (unsigned)(currentAnimation - 90) <= 1u)) {
                    float height = unknown156 * 0.5f;
                    victim->position();
                    showBloodSplash(irr::core::vector3d<float>(target->GetPosition().X, target->GetPosition().Y,
                                        target->GetPosition().Z + height),
                        irr::core::vector3d<float>(0.0f, 0.0f, 0.0f));
                    victim->punched(currentAnimation, getWeapon()->getDamage(), this);
                    nextPunch();
                }
            }
        } else if (s_type[target->getObjectType()] == 3) {
            target->applyDamage(5, this, true);
            nextPunch();
        }
    }
skip:
    punched = true;
#endif
done:
    movementFlags &= ~0x20000000u;
    return punched;
}

Character::~Character()
{
    if (__builtin_expect(s_nodePoolID[objectType] == 255, 1) && shadowNode)
        Application::GetInstance()->GetDevice()->getSceneManager()->getRootSceneNode()->removeChild(shadowNode);
    if (bloodPuddle) {
        s_bloodpuddle = -1;
        bloodPuddle = 0;
    }
}

void Character::die(bool animate)
{
    unknown264 = 0;
    if (!isPlayer() && Lock::getInstance()->target == this)
        Lock::getInstance()->setTarget(0);
    if (animate && !isCurrentAnimation(86) && !isCurrentAnimation(162) && !isCurrentAnimation(175)
        && !isCurrentAnimation(24) && !isCurrentAnimation(25) && !isCurrentAnimation(17)
        && !isCurrentAnimation(18) && !isCurrentAnimation(19) && !isCurrentAnimation(20) && !isCurrentAnimation(21)) {
#if defined(__APPLE__)
        // The sign-bit form keeps a tst; a masked test becomes ands, whose
        // zero result the compiler then reuses for the false arguments.
        if ((int)(movementFlags << 4) < 0)
            setAnimation(86, 1.0f, false, false, false);
        else
            setAnimation(175, 1.0f, false, false, false);
#else
        if (__builtin_expect(!(movementFlags & 0x08000000u), 0))
            setAnimation(175, 1.0f, false, false, false);
        else
            setAnimation(86, 1.0f, false, false, false);
#endif
        movementFlags |= 0x2000u;
    } else {
        movementFlags |= 0x4000u;
    }
    showBloodPuddle(shadowNode->getAbsolutePosition());
    if (isPlayer())
        removeBloodPuddle();
    AchievementManager::s_achievementManager->recordDeath(*this);
}

void Character::goToVehicle(Vehicle* value, bool left, bool run, bool, bool)
{
    setVehicle(value);
    irr::core::vector3d<float> point;
    if (left)
        point = vehicle->leftDoor->getAbsolutePosition() + vehicle->GetRight() * 75.0f;
    else
        point = vehicle->rightDoor->getAbsolutePosition() + (-vehicle->GetRight()) * 75.0f;
    if (run)
        runToLocation(point);
    else
        walkToLocation(point);
}

Character::Character(int type)
    : LevelObject(type), facing(0.0f, 0.0f, 0.0f),
      unknown68(0.0f), unknown72(0.0f), unknown76(0.0f), destinationLimitSquared(10000),
      animationSpeedMultiplier(1), unknown156(0.0f), shadowBaseHeight(0.0f),
      unknown164Pointer(0), unknown168Pointer(0), skinMesh(0), shadowNode(0), collisionBody(0),
      vehicle(0), entryDoor(0), lastHitVehicle(0), unknown212(0), maxHealth(100), health(100),
      movementFlags(0), nextAnimation(-1), unknown248(0), unknown252(100), unknown256(false),
      target(0), unknown264(0), turnSpeed(1.0f), turning(false), unknown289(false), bloodPuddle(0)
{
    punchIndex = 0;
    unknown228 = 0;
    kickIndex = 5;
    setAnimation(-1, 1.0f, false, false, false);
}

#include "PlayerEvent.h"

#include "../core/VideoDriver.h"
void Character::debug(irr::video::IVideoDriver* driver)
{
    irr::core::vector3d<float> right = GetRight();
    irr::core::vector3d<float> front = GetFront();
    const irr::core::matrix4& transform = sceneNode->getAbsoluteTransformation();
    irr::core::vector3d<float> up(transform[8], transform[9], transform[10]);
    irr::core::vector3d<float> position = GetPosition();
    {
    irr::core::vector3d<float> scaledRight = right * 300.0f;
    irr::core::vector3d<float> end(scaledRight.X + position.X, scaledRight.Y + position.Y, position.Z);
    driver->draw3DLine(position, end, irr::video::SColor(255, 0, 0, 255));
    }
    {
    irr::core::vector3d<float> scaledFront = front * 300.0f;
    irr::core::vector3d<float> end(scaledFront.X + position.X, scaledFront.Y + position.Y, position.Z);
    driver->draw3DLine(position, end, irr::video::SColor(255, 0, 255, 0));
    }
    {
    irr::core::vector3d<float> scaledUp = up * 300.0f;
    irr::core::vector3d<float> end(scaledUp.X + position.X, scaledUp.Y + position.Y, scaledUp.Z + position.Z);
    driver->draw3DLine(position, end, irr::video::SColor(255, 255, 0, 0));
    }
}

void Character::hijacked()
{
    movementFlags &= ~0x10400u;
    setAnimation(164, 1.0f, false, false, false);
    irr::core::quaternion rotation;
    irr::core::vector3d<float> forward(0.0f, 0.0f, 1.0f);
    const irr::core::matrix4& transform = sceneNode->getAbsoluteTransformation();
#if defined(__APPLE__)
    rotation.rotationFromTo(forward, matrixZAxis(transform));
#else
    rotation.rotationFromTo(forward, irr::core::vector3d<float>(transform[8], transform[9], transform[10]));
#endif
    SetRotation(rotation * GetRotation());
    if (vehicle) {
        getPhysicAttributes()->SetPhysicInfo(*vehicle->getPhysicAttributes()->info, 0);
        resetCollisions();
        SetTarget(vehicle);
        setVehicle(0);
    }
#if defined(__APPLE__)
    // iPad 1.0.0: one flagged play helper call per branch (cross-jumped tails).
    if (!isPlayer()) {
        SoundManager* sound;
        int id;
        if (lrand48() % 2 == 1) {
            sound = SoundManager::getInstance();
            switch (driverBehavior) { case 0: id = 61; break; default: id = 90; break; }
            sound->unknown316fc(id, false, 0, true);
        } else {
            sound = SoundManager::getInstance();
            switch (driverBehavior) { case 0: id = 235; break; default: id = 233; break; }
            sound->unknown316fc(id, false, 0, true);
        }
#else
    if (!isPlayer()) {
        SoundManager* sound;
        int id;
        if (lrand48() % 2 == 1) {
            sound = SoundManager::getInstance();
            switch (driverBehavior) { case 0: id = 61; break; default: id = 90; break; }
        } else {
            sound = SoundManager::getInstance();
            switch (driverBehavior) { case 0: id = 235; break; default: id = 233; break; }
        }
        sound->unknown140 = true;
        sound->playEx(id, 0, false, 1.0f, 0, true, 1.0f, 0);
        sound->unknown140 = false;
#endif
        movementFlags |= 0x40000000u;
    }
}

#include "NPCDespawnEvent.h"
#include "../core/EventManager.h"
extern "C" void _ZN9Character14throwOutDriverEb(Character* self, bool left);
static inline bool isGettingInVehicle(unsigned int flags)
{
    return static_cast<int>(flags << 14) < 0;
}

#if defined(__APPLE__)
// iPad 1.0.0: retail's case order (Apple GCC keeps source block order), and
// the chase setup calls Vehicle::setChasing.
bool Character::switchMoveAnimation()
{
    switch(currentAnimation) {
    case 38:case 43:case 168:case 171:case 180:case 191:case 194:case 200:
        setAnimation(getSpecificAnimation(202),1.0f,true,true,false); break;
    case 0:case 173:case 205:
        setAnimation(getSpecificAnimation(188),1.0f,true,true,false); break;
    case 151:case 157:
        setAnimation(getSpecificAnimation(165),1.0f,true,false,false); break;
    case 150:case 174:
        if(getWeapon() && getWeapon()->getWeaponType()==7) setAnimation(155,1.0f,true,true,false);
        else setAnimation(154,1.0f,true,true,false);
        break;
    case 156:
        if(getWeapon() && getWeapon()->getWeaponType()==7) setAnimation(149,1.0f,true,true,false);
        else setAnimation(148,1.0f,true,true,false);
        break;
    case 37:
        setAnimation(34,1.0f,true,true,false); break;
    case 35:
        setAnimation(getSpecificAnimation(165),1.0f,true,true,false); break;
    case 41:
        setAnimation(36,1.0f,true,true,false); break;
    case 49:
        setAnimation(42,1.0f,true,true,false); break;
    case 17:case 18:case 19:case 20:case 21:
        if(!isDead()) removeCollisions();
        setAnimation(-1,1.0f,false,false,false); break;
    case 22:
        if(movementFlags & 0x20000u) { movementFlags &= ~0x20000u; getInVehicle(true); }
        else if(movementFlags & 0x100000u) { _ZN9Character14throwOutDriverEb(this, true); movementFlags &= ~0x100000u; }
        break;
    case 23:
        if(isGettingInVehicle(movementFlags)) { movementFlags &= ~0x20000u; getInVehicle(false); }
        else if(movementFlags & 0x100000u) { _ZN9Character14throwOutDriverEb(this, false); movementFlags &= ~0x100000u; }
        break;
    case 9:case 11:
        shadowNode->setVisible(false);
        if(movementFlags & 0x40000u) { closeVehicleDoorFromInside(true); movementFlags &= ~0x40000u; }
        break;
    case 10:case 12:
        shadowNode->setVisible(false);
        if(movementFlags & 0x40000u) { closeVehicleDoorFromInside(false); movementFlags &= ~0x40000u; }
        if(movementFlags & 0x80000u) { _ZN9Character14throwOutDriverEb(this, false); movementFlags &= ~0x80000u; }
        break;
    case 2:case 4:
        positionInVehicle(false);
    case 1:case 3:
        movementFlags &= ~0x10000u;
        movementFlags |= 0x400u;
        setAnimation(vehicle->getSeatedAnimation(),1.0f,true,false,false);
        hide();
        if(vehicle->immobilized) {
            vehicle->mobilize();
            if(vehicle->getDriver()->isPlayer()) Application::GetInstance()->GetControlManager()->unlock();
        }
        if(!vehicle->unknown28) vehicle->unknown4 |= 0x80u;
        if(vehicle->getDriver()!=this) break;
        if(s_type[getObjectType()]==5 && (static_cast<NPC*>(this)->flags356 & 0x40u)) {
            AIManager::getInstance()->addAI(vehicle,static_cast<gameloft::ai::StateID>(8));
            PlayerTest* player=PlayerTest::GetPlayer();
            if(reinterpret_cast<Character&>(static_cast<SavePositionInterface&>(*player)).isInVehicle())
                vehicle->aiTarget=player->getVehicle();
            else
                vehicle->aiTarget=reinterpret_cast<LevelObject*>(static_cast<SavePositionInterface*>(player));
            vehicle->setChasing(true);
            Vehicle* pursuer = vehicle;
            if(pursuer->aiTarget) {
                pursuer->unknown776 = pursuer->unknown188;
                pursuer->flags344 |= 0x1000u;
            }
        } else AIManager::getInstance()->addAI(vehicle,static_cast<gameloft::ai::StateID>(0));
        Application::GetInstance()->GetEventManager()->raise(EvNPCDespawn(this));
        break;
    case 13:case 15:
        exitVehicle(true); break;
    case 14:case 16:
        exitVehicle(false); break;
    case 26:case 28:
        if(isGettingInVehicle(movementFlags)) { getInVehicle(true); movementFlags &= ~0x20000u; }
        else { setAnimation(89,1.0f,true,false,false); movementFlags &= ~0x10000000u; }
        break;
    case 27:case 29:
        if(isGettingInVehicle(movementFlags)) { getInVehicle(false); movementFlags &= ~0x20000u; }
        else { setAnimation(89,1.0f,true,false,false); movementFlags &= ~0x10000000u; }
        break;
    case 7:case 8:case 30:case 31:case 32:case 33:
        hijacked(); break;
    default: return false;
    }
    return true;
}
#else
bool Character::switchMoveAnimation()
{
    switch(currentAnimation) {
    case 7:case 8:
        hijacked(); return true;
    case 30:case 31:case 32:case 33:
        hijacked(); return true;
    case 2:case 4:
        positionInVehicle(false);
    case 1:case 3:
        movementFlags &= ~0x10000u;
        movementFlags |= 0x400u;
        setAnimation(vehicle->getSeatedAnimation(),1.0f,true,false,false);
        hide();
        if(vehicle->immobilized) {
            vehicle->mobilize();
            if(vehicle->getDriver()->isPlayer()) Application::GetInstance()->GetControlManager()->unlock();
        }
        if(!vehicle->unknown28) vehicle->unknown4 |= 0x80u;
        if(vehicle->getDriver()!=this) return true;
        if(s_type[getObjectType()]==5 && (static_cast<NPC*>(this)->flags356 & 0x40u)) {
            AIManager::getInstance()->addAI(vehicle,static_cast<gameloft::ai::StateID>(8));
            PlayerTest* player=PlayerTest::GetPlayer();
            if((player->flags240 & 0x400u) && static_cast<SavePositionInterface*>(player)->getVehicle())
                vehicle->aiTarget=player->getVehicle();
            else
                vehicle->aiTarget=reinterpret_cast<LevelObject*>(static_cast<SavePositionInterface*>(player));
            Vehicle* fleeing = vehicle;
            const unsigned int flags = fleeing->flags344 | 0x400800u;
            fleeing->flags344 = flags;
            unsigned int randomFlag = 0x100000u;
            if (!(lrand48() & 1)) randomFlag = 0x200000u;
            fleeing->flags344 = flags | randomFlag;
            Vehicle* pursuer = vehicle;
            if(pursuer->aiTarget) {
                pursuer->unknown776 = pursuer->unknown188;
                pursuer->flags344 |= 0x1000u;
            }
        } else AIManager::getInstance()->addAI(vehicle,static_cast<gameloft::ai::StateID>(0));
        Application::GetInstance()->GetEventManager()->raise(EvNPCDespawn(this));
        return true;
    case 17:case 18:case 19:case 20:case 21:
        if(!isDead()) removeCollisions();
        setAnimation(-1,1.0f,false,false,false); return true;
    case 14:case 16:
        exitVehicle(false); return true;
    case 10:case 12:
        shadowNode->setVisible(false);
        if(movementFlags & 0x40000u) { closeVehicleDoorFromInside(false); movementFlags &= ~0x40000u; }
        if(movementFlags & 0x80000u) { _ZN9Character14throwOutDriverEb(this, false); movementFlags &= ~0x80000u; }
        return true;
    case 174:
        if(getWeapon() && getWeapon()->getWeaponType()==7) setAnimation(155,1.0f,true,true,false);
        else setAnimation(154,1.0f,true,true,false);
        return true;
    case 13:case 15:
        exitVehicle(true); return true;
    case 9:case 11:
        shadowNode->setVisible(false);
        if(movementFlags & 0x40000u) { closeVehicleDoorFromInside(true); movementFlags &= ~0x40000u; }
        return true;
    case 26:case 28:
        if(isGettingInVehicle(movementFlags)) { getInVehicle(true); movementFlags &= ~0x20000u; }
        else { setAnimation(89,1.0f,true,false,false); movementFlags &= ~0x10000000u; }
        return true;
    case 22:
        if(movementFlags & 0x20000u) { movementFlags &= ~0x20000u; getInVehicle(true); }
        else if(movementFlags & 0x100000u) { _ZN9Character14throwOutDriverEb(this, true); movementFlags &= ~0x100000u; }
        return true;
    case 156:
        if(getWeapon() && getWeapon()->getWeaponType()==7) setAnimation(149,1.0f,true,true,false);
        else setAnimation(148,1.0f,true,true,false);
        return true;
    case 37:
        setAnimation(34,1.0f,true,true,false); return true;
    case 27:case 29:
        if(isGettingInVehicle(movementFlags)) { getInVehicle(false); movementFlags &= ~0x20000u; }
        else { setAnimation(89,1.0f,true,false,false); movementFlags &= ~0x10000000u; }
        return true;
    case 38:case 43:case 168:case 171:case 180:case 191:case 194:case 200:
        setAnimation(getSpecificAnimation(202),1.0f,true,true,false); return true;
    case 0:case 173:case 205:
        setAnimation(getSpecificAnimation(188),1.0f,true,true,false); return true;
    case 151:case 157:
        setAnimation(getSpecificAnimation(165),1.0f,true,false,false); return true;
    case 150:
        if(getWeapon() && getWeapon()->getWeaponType()==7) setAnimation(155,1.0f,true,true,false);
        else setAnimation(154,1.0f,true,true,false);
        return true;
    case 23:
        if(movementFlags & 0x20000u) { movementFlags &= ~0x20000u; getInVehicle(false); }
        else if(movementFlags & 0x100000u) { _ZN9Character14throwOutDriverEb(this, false); movementFlags &= ~0x100000u; }
        return true;
    case 41:
        setAnimation(36,1.0f,true,true,false); return true;
    case 49:
        setAnimation(42,1.0f,true,true,false); return true;
    case 35:
        setAnimation(getSpecificAnimation(165),1.0f,true,true,false); return true;
    default: return false;
    }
}
#endif

void Character::hitByCar(int direction, float speed, LevelObject* source)
{
    if (movementFlags & 0x10000u)
        return;
    int damage = 0;
    if (speed < 50.0f) {
        if (isPlayer()) {
            speed = 1.0f;
            damage = int(float(getMaxHealth()) / 3.0f * 0.2999999821186065673828125f);
        } else {
            speed = 1.0f;
            damage = int(float(getMaxHealth()) * 0.2999999821186065673828125f);
        }
    }
    if (speed >= 50.0f) {
        if (isPlayer())
            damage = int(float(getMaxHealth()) / 3.0f);
        else
            damage = int(float(getMaxHealth()));
        speed = 2.0f;
    }
    applyDamage(damage, source, true);
    switch (direction) {
    case 0: case 1: setAnimation(19, speed, false, true, false); break;
    case 2: setAnimation(18, speed, false, true, false); break;
    case 3: setAnimation(17, speed, false, true, false); break;
    case 6: case 7: setAnimation(20, speed, false, true, false); break;
    case 4: case 5: setAnimation(21, speed, false, true, false); break;
    }
#if defined(__APPLE__)
    // iPad 1.0.0: the NPC branch comes first; the player's sounds use the
    // out-of-line flagged play helper.
    if (!isPlayer()) {
        if (health <= 0)
            die(false);
        static_cast<NPC*>(this)->setHitByCar(true);
    } else {
        PlayerTest::GetPlayer()->unknown384[0] = 1;
        if (lrand48() % 100 < 50)
            SoundManager::getInstance()->unknown316fc(151, false, 0, true);
        else
            SoundManager::getInstance()->unknown316fc(129, false, 0, true);
    }
#else
    if (isPlayer()) {
        PlayerTest::GetPlayer()->unknown384[0] = 1;
        if (lrand48() % 100 < 50) {
            SoundManager* sound = SoundManager::getInstance();
            sound->unknown140 = true;
            sound->playEx(151, 0, false, 1.0f, 0, true, 1.0f, 0);
            sound->unknown140 = false;
        } else {
            SoundManager* sound = SoundManager::getInstance();
            sound->unknown140 = true;
            sound->playEx(129, 0, false, 1.0f, 0, true, 1.0f, 0);
            sound->unknown140 = false;
        }
    } else {
        if (health <= 0)
            die(false);
        static_cast<NPC*>(this)->setHitByCar(true);
    }
#endif
}

#include "../core/Collada.h"
static const char characterAnimationResource[] = "./anim_ingame.bdae";
static const char characterShadowNodeName[] = "shadow-node";
void Character::bindAnimation(const char* rootName, AnimationInfo& info, irr::scene::ISceneNode* node)
{
    if (!node) node = sceneNode;
    info.unknown0 = irr::collada::CColladaDatabase::constructAnimator(characterAnimationResource, &irr::collada::CColladaDatabase::DefaultFactory);
    if (!s_timelineController) {
        s_timelineController = info.unknown0->getTimelineCtrl();
        ++s_timelineController->references;
        s_fistsCombatSequence[0] = 144;
        s_fistsCombatSequence[1] = 94;
        s_fistsCombatSequence[2] = 92;
        s_fistsCombatSequence[3] = 93;
        s_fistsCombatSequence[4] = 95;
        s_fistsCombatSequence[5] = 90;
        s_fistsCombatSequence[6] = 91;
    }
    info.unknown0->setTimelineCtrl(0);
    info.unknown0->onBind(node);
    info.unknown0->drop();
    info.unknown4 = node->getSceneNodeFromUID(rootName);
    info.shadowNode = node->getSceneNodeFromUID(characterShadowNodeName);
    info.shadowNode->getChildren().first->value->setRenderingLayer(1);
    GS3DStuff::SetColor(info.shadowNode, irr::video::SColor(255, 0, 0, 0), GS3DStuff::Color3);
    GS3DStuff::SetColor(info.shadowNode, irr::video::SColor(255, 255, 255, 255), GS3DStuff::Color0);
    GS3DStuff::SetColor(info.shadowNode, irr::video::SColor(255, 255, 255, 255), GS3DStuff::Color1);
    GS3DStuff::SetColor(info.shadowNode, irr::video::SColor(255, 255, 255, 255), GS3DStuff::Color2);
    GS3DStuff::SetMaterialFlag(info.shadowNode, irr::video::MaterialFlag1024, false);
    GS3DStuff::SetMaterialFlag(info.shadowNode, irr::video::MaterialFlag512, false);
    GS3DStuff::SetMaterialFlag(info.shadowNode, irr::video::MaterialFlag4, true);
    GS3DStuff::SetMaterialFlag(info.shadowNode, irr::video::MaterialFlag16, true);
    Application::GetInstance()->GetDevice()->getSceneManager()->getRootSceneNode()->addChild(info.shadowNode);
    info.skinMesh = GS3DStuff::FindAMesh(node);
}

void Character::Update(int elapsed)
{
    LevelObject::Update(elapsed);
    if (unknown24->info->unknown0 == PhysicAttributes::MATERIAL_TYPE_DEATH_WATER)
        health = 0;
    if (movementFlags & 0x4000u) goto pursue;
    if (movementFlags & 0x2000u) goto pursue;
    if (health <= 0) die(true);
pursue:
    if (unknown264) {
        if (isDead() || unknown264->isDead()) {
            unknown264 = 0;
        } else if (!vehicle) {
            if (reinterpret_cast<LevelObject*>(static_cast<SavePositionInterface*>(PlayerTest::GetPlayer())) == unknown264) {
                PlayerTest* player = PlayerTest::GetPlayer();
#if defined(__APPLE__)
                if (static_cast<SavePositionInterface&>(*player).isInVehicle())
#else
                if ((player->flags240 & 0x400u) && static_cast<SavePositionInterface&>(*player).getVehicle())
#endif
                    goto turningStep;
            }
            {
                const irr::core::vector3d<float> position = GetPosition();
                const float distance = position.getDistanceFromSQ(unknown264->GetPosition());
                if (distance > 90000.0f)
                    runToLocation(unknown264->GetPosition());
                else if (distance > 22500.0f)
                    walkToLocation(unknown264->GetPosition());
                else {
                    goToIdle();
                    turnToward(unknown264->GetPosition());
                }
            }
        }
    }
turningStep:
    if (turning && turnToward(turnDirection, turnSpeed)) {
        setAnimation(getSpecificAnimation(165), 1.0f, false, false, false);
        turning = false;
        turnDirection = irr::core::vector3d<float>(0.0f, 0.0f, 0.0f);
    }
    checkForWeaponReload();
    if (unknown256 && !isCurrentAnimation(15) && !isCurrentAnimation(13)
        && !isCurrentAnimation(16) && !isCurrentAnimation(14)) {
        movementFlags &= ~0x400u;
        resetCollisions();
        setVehicle(0);
        unknown256 = false;
    }
}

#include "NPCEvent.h"
#include "../core/EventManager.h"
#if defined(__APPLE__)
// iPad 1.0.0: retail's case order (Apple GCC keeps source block order),
// weapon type 9 reloads like type 7, and the default clears both shot flags.
bool Character::switchCombatAnimation()
{
    bool result = true;
    switch (currentAnimation) {
    case 143:
        movementFlags |= 0x4000000u; setAnimation(89,1.0f,true,false,false); break;
    // The expect hints keep retail's branch sense in the next four cases.
    case 140: {
        unsigned int f = movementFlags | 0x4000000u; movementFlags = f;
        if (__builtin_expect(static_cast<int>(f << 10) >= 0, 0)) { setAnimation(50,1.0f,true,false,false); break; }
        shoot(1.0f,false); break; }
    case 141: {
        unsigned int f = movementFlags | 0x4000000u; movementFlags = f;
        if (__builtin_expect(static_cast<int>(f << 10) >= 0, 0)) { setAnimation(55,1.0f,true,false,false); break; }
        shoot(1.0f,false); break; }
    case 142: {
        unsigned int f = movementFlags | 0x4000000u; movementFlags = f;
        if (__builtin_expect(static_cast<int>(f << 10) >= 0, 0)) { setAnimation(59,1.0f,true,false,false); break; }
        shoot(1.0f,false); break; }
    case 146: {
        unsigned int f = movementFlags | 0x4000000u; movementFlags = f;
        if (__builtin_expect(static_cast<int>(f << 10) >= 0, 0)) { setAnimation(73,1.0f,true,false,false); break; }
        shoot(1.0f,false); break; }
    case 145: {
        unsigned int f = movementFlags | 0x4000000u; movementFlags = f;
        if (static_cast<int>(f << 10) < 0) shoot(1.0f,false);
        else setAnimation(64,1.0f,true,false,false); break; }
    case 138:
        setAnimation(64,1.0f,true,false,false); break;
    case 64:
        if (getWeapon()->getWeaponType()==7) {
            unsigned int f = movementFlags | 0x4000000u; movementFlags = f;
            if (static_cast<int>(f << 10) < 0) shoot(1.0f,false);
        } break;
    case 90: case 91: case 92: case 93: case 94: case 95: case 144:
        movementFlags &= ~0x10000000u; movementFlags |= 0x20000000u;
        setAnimation(89,1.0f,true,false,false); break;
    case 52: case 53:
        shoot(1.0f,false); movementFlags &= ~0x10000000u; movementFlags |= 0x20000000u;
        setAnimation(50,1.0f,true,false,false); break;
    case 57:
        shoot(1.0f,false); movementFlags &= ~0x10000000u; movementFlags |= 0x20000000u;
        setAnimation(55,1.0f,true,false,false); break;
    case 61: case 62:
        shoot(1.0f,false); movementFlags &= ~0x10000000u; movementFlags |= 0x20000000u;
        setAnimation(59,1.0f,true,false,false); break;
    case 77: case 78:
        shoot(1.0f,false); movementFlags &= ~0x10000000u; movementFlags |= 0x20000000u;
        setAnimation(73,1.0f,true,false,false); break;
    case 70:
        shoot(1.0f,false); movementFlags &= ~0x10000000u; movementFlags |= 0x20000000u;
        setAnimation(64,1.0f,true,false,false); break;
    case 69:
        shoot(1.0f,false); if (getWeapon()->getClip()<=0) setAnimation(138,1.0f,false,false,false); break;
    case 54: case 58: case 63: case 71: case 80: case 96:
        setAnimation(getSpecificAnimation(165),1.0f,true,false,false);
        if (static_cast<int>(movementFlags << 9) < 0) { ready(1.0f); movementFlags &= ~0x400000u; } break;
    case 66:
        setAnimation(169,1.0f,true,false,false);
        if (static_cast<int>(movementFlags << 9) < 0) { ready(1.0f); movementFlags &= ~0x400000u; } break;
    case 86: case 175:
        if (movementFlags & 0x2000u) { movementFlags &= ~0x2000u; movementFlags |= 0x4000u; }
    case 87: case 88: case 162:
        setAnimation(-1,1.0f,false,false,false); break;
    case 164:
        setAnimation(getSpecificAnimation(165),1.0f,true,false,false);
        movementFlags &= ~0x80000000u;
        if (!isPlayer()) {
            resetCollisions();
            static_cast<NPC*>(this)->setHitByCar(false);
            if (static_cast<int>(movementFlags << 1) < 0) {
                AIManager::getInstance()->addAI(static_cast<NPC*>(this),static_cast<gameloft::ai::StateID>(9));
                Application::GetInstance()->GetEventManager()->raise(EvNPC(static_cast<EvNPC::State>(22),static_cast<NPC*>(this)));
                movementFlags &= ~0x40000000u;
            }
            break;
        }
        PlayerTest::GetPlayer()->lastHitVehicle=0;
        PlayerTest::GetPlayer()->unknown384[0]=0;
        Application::GetInstance()->GetControlManager()->unlock();
        break;
    case 81: case 82:
        setAnimation(89,1.0f,true,false,false); break;
    case 67:
        if (getWeapon()->getWeaponType()==7 || getWeapon()->getWeaponType()==9) getWeapon()->reloadRocket();
        goToCombatIdle(); break;
    case 83: case 84: case 85:
        if (isPlayer()) goToCombatIdle(); break;
    case 51: case 56: case 60: case 68: case 75: case 76:
        goToCombatIdle(); break;
    default:
        movementFlags &= ~0x30000000u; result = false; break;
    }
    return result;
}
#else
bool Character::switchCombatAnimation()
{
    switch (currentAnimation) {
    case 86: case 175:
        if (movementFlags & 0x2000u) { movementFlags &= ~0x2000u; movementFlags |= 0x4000u; }
    case 87: case 88: case 162:
        setAnimation(-1,1.0f,false,false,false); return true;
    case 83: case 84: case 85:
        if (isPlayer()) goToCombatIdle(); return true;
    case 67:
        if (getWeapon()->getWeaponType()==7) getWeapon()->reloadRocket();
    case 51: case 56: case 60: case 68: case 75: case 76:
        goToCombatIdle(); return true;
    case 164:
        setAnimation(getSpecificAnimation(165),1.0f,true,false,false);
        movementFlags &= ~0x80000000u;
        if (!isPlayer()) {
            resetCollisions();
            static_cast<NPC*>(this)->setHitByCar(false);
            if (static_cast<int>(movementFlags << 1) < 0) {
                AIManager::getInstance()->addAI(static_cast<NPC*>(this),static_cast<gameloft::ai::StateID>(9));
                Application::GetInstance()->GetEventManager()->raise(EvNPC(static_cast<EvNPC::State>(22),static_cast<NPC*>(this)));
                movementFlags &= ~0x40000000u;
            }
            return true;
        }
        PlayerTest::GetPlayer()->lastHitVehicle=0;
        PlayerTest::GetPlayer()->unknown384[0]=0;
        Application::GetInstance()->GetControlManager()->unlock();
        return true;
    case 81: case 82:
        setAnimation(89,1.0f,true,false,false); return true;
    case 78:
        shoot(1.0f,false); movementFlags &= ~0x10000000u; movementFlags |= 0x20000000u;
        setAnimation(73,1.0f,true,false,false); return true;
    case 77:
        shoot(1.0f,false); movementFlags &= ~0x10000000u; movementFlags |= 0x20000000u;
        setAnimation(73,1.0f,true,false,false); return true;
    case 70:
        shoot(1.0f,false); movementFlags &= ~0x10000000u; movementFlags |= 0x20000000u;
        setAnimation(64,1.0f,true,false,false); return true;
    case 69:
        shoot(1.0f,false); if (getWeapon()->getClip()<=0) setAnimation(138,1.0f,false,false,false); return true;
    case 146: {
        unsigned int f = movementFlags | 0x4000000u; movementFlags = f;
        if (static_cast<int>(f << 10) < 0) shoot(1.0f,false);
        else setAnimation(73,1.0f,true,false,false); return true; }
    case 145: {
        unsigned int f = movementFlags | 0x4000000u; movementFlags = f;
        if (__builtin_expect(static_cast<int>(f << 10) < 0, 1)) shoot(1.0f,false);
        else setAnimation(64,1.0f,true,false,false); return true; }
    case 138:
        setAnimation(64,1.0f,true,false,false); return true;
    case 143:
        movementFlags |= 0x4000000u; setAnimation(89,1.0f,true,false,false); return true;
    case 142: {
        unsigned int f = movementFlags | 0x4000000u; movementFlags = f;
        if (static_cast<int>(f << 10) < 0) shoot(1.0f,false);
        else setAnimation(59,1.0f,true,false,false); return true; }
    case 141: {
        unsigned int f = movementFlags | 0x4000000u; movementFlags = f;
        if (static_cast<int>(f << 10) < 0) shoot(1.0f,false);
        else setAnimation(55,1.0f,true,false,false); return true; }
    case 140: {
        unsigned int f = movementFlags | 0x4000000u; movementFlags = f;
        if (static_cast<int>(f << 10) < 0) shoot(1.0f,false);
        else setAnimation(50,1.0f,true,false,false); return true; }
    case 66:
        setAnimation(169,1.0f,true,false,false);
        if (static_cast<int>(movementFlags << 9) < 0) { ready(1.0f); movementFlags &= ~0x400000u; } return true;
    case 64:
        if (getWeapon()->getWeaponType()==7) {
            unsigned int f = movementFlags | 0x4000000u; movementFlags = f;
            if (static_cast<int>(f << 10) < 0) shoot(1.0f,false);
        } return true;
    case 54: case 58: case 63: case 71: case 80: case 96:
        setAnimation(getSpecificAnimation(165),1.0f,true,false,false);
        if (static_cast<int>(movementFlags << 9) < 0) { ready(1.0f); movementFlags &= ~0x400000u; } return true;
    case 90: case 91: case 92: case 93: case 94: case 95: case 144:
        movementFlags &= ~0x10000000u; movementFlags |= 0x20000000u;
        setAnimation(89,1.0f,true,false,false); return true;
    case 61: case 62:
        shoot(1.0f,false); movementFlags &= ~0x10000000u; movementFlags |= 0x20000000u;
        setAnimation(59,1.0f,true,false,false); return true;
    case 57:
        shoot(1.0f,false); movementFlags &= ~0x10000000u; movementFlags |= 0x20000000u;
        setAnimation(55,1.0f,true,false,false); return true;
    case 52: case 53:
        shoot(1.0f,false); movementFlags &= ~0x10000000u; movementFlags |= 0x20000000u;
        setAnimation(50,1.0f,true,false,false); return true;
    default:
        movementFlags &= ~0x10000000u; return false;
    }
}
#endif

void Character::exitVehicle(bool left)
{
    if (vehicle) {
        vehicle->flags344 &= ~0x800u;
        if (vehicle->getDriver() == this)
            vehicle->setDriver(0);
        if (vehicle->immobilized) {
            vehicle->mobilize();
            if (vehicle->getDriver()->isPlayer())
                Application::GetInstance()->GetControlManager()->unlock();
        }
    }
    movementFlags &= ~0x30400u;
    setAnimation(getSpecificAnimation(165), 1.0f, true, false, false);
    irr::core::quaternion rotation;
    irr::core::vector3d<float> forward(0.0f, 0.0f, 1.0f);
    const irr::core::matrix4& transform = sceneNode->getAbsoluteTransformation();
#if defined(__APPLE__)
    // Reading Y first gives the iPad's register choice for the up vector.
    const float y = transform[9];
    rotation.rotationFromTo(forward, irr::core::vector3d<float>(transform[8], y, transform[10]));
#else
    rotation.rotationFromTo(forward, irr::core::vector3d<float>(transform[8], transform[9], transform[10]));
#endif
    SetRotation(rotation * GetRotation());
    positionAtDoor(left);
    resetCollisions();
    setVehicle(0);
    unknown256 = false;
    if (s_type[objectType] == 5) {
        NPC* npc = static_cast<NPC*>(this);
        if (npc->category428 == 3) {
            AIManager::getInstance()->removeAI(npc);
            AIManager::getInstance()->addAI(npc, static_cast<gameloft::ai::StateID>(8));
        } else if (unknown289) {
            AIManager::getInstance()->addAI(npc, static_cast<gameloft::ai::StateID>(8));
            if (s_type[target->getObjectType()] == 3 && static_cast<Vehicle*>(target)->getDriver())
                npc->attackTarget(static_cast<Vehicle*>(target)->getDriver());
            else
                npc->attackTarget(target);
        } else if (npc->category428 <= 2) {
            Application::GetInstance()->GetEventManager()->raise(EvNPC(static_cast<EvNPC::State>(1), npc));
        }
    }
}

// Existing partial Box2D SDK destructor interface reused from GS3DStuff.cpp.
#include "../vehicles/VehicleBodyShapes.h"

int Character::getSpecificAnimation(int id)
{
    switch (id) {
#if defined(__APPLE__)
    // iPad 1.0.0: the case order that gives the retail block order.
    case 188:
        switch (unknown212) {
        case 0:
            if (getWeapon()->getWeaponType() == 7) return 192;
            if (getWeapon()->isTwoHanded()) return 189;
            return 188;
        case 1: return 39;
        case 2: return 44;
        }
        break;
    case 202:
        switch (unknown212) {
        case 0:
            if (getWeapon()->getWeaponType() == 7) return 206;
            if (getWeapon()->isTwoHanded()) return 203;
            return 202;
        case 1: return 40;
        case 2: return 48;
        }
        break;
    case 165:
        switch (unknown212) {
        case 0:
            if (getWeapon()->getWeaponType() == 7) return 169;
            if (getWeapon()->isTwoHanded()) return 166;
            return 165;
        case 1: return 36;
        case 2: return 42;
        }
        break;
    case 212:
        switch (unknown212) {
        case 0:
            if (getWeapon()->getWeaponType() == 7) return 207;
            if (getWeapon()->isTwoHanded()) return 204;
            return 212;
        case 1: return 41;
        case 2: return 49;
        }
        break;
    case 180:
        switch (unknown212) {
        case 0:
            if (getWeapon()->getWeaponType() == 7) return 171;
            if (getWeapon()->isTwoHanded()) return 168;
            return 180;
        case 1: return 38;
        case 2: return 43;
        }
        break;
    case 179:
        switch (unknown212) {
        case 0:
            if (getWeapon()->getWeaponType() == 7) return 170;
            if (getWeapon()->isTwoHanded()) return 167;
            return 179;
        case 1: return 179;
        case 2: return 179;
        }
        break;
    case 200:
        switch (unknown212) {
        case 0:
            if (getWeapon()->getWeaponType() == 7) return 194;
            if (getWeapon()->isTwoHanded()) return 191;
            return 200;
        case 1: return 200;
        case 2: return 200;
        }
        break;
    case 0:
        switch (unknown212) {
        case 0:
            if (getWeapon()->getWeaponType() == 7) return 208;
            if (getWeapon()->isTwoHanded()) return 205;
            return 0;
        case 1: return 0;
        case 2: return 0;
        }
        break;
    case 198:
        switch (unknown212) {
        case 0:
            if (getWeapon()->getWeaponType() == 7) return 193;
            if (getWeapon()->isTwoHanded()) return 190;
            return 198;
        case 1: return 198;
        case 2: return 198;
        }
        break;
#else
    case 0:
        switch (unknown212) {
        case 0:
            if (getWeapon()->getWeaponType() == 7) return 208;
            if (getWeapon()->isTwoHanded()) return 205;
            return 0;
        case 1: return 0;
        case 2: return 0;
        }
        break;
    case 165:
        switch (unknown212) {
        case 0:
            if (getWeapon()->getWeaponType() == 7) return 169;
            if (getWeapon()->isTwoHanded()) return 166;
            return 165;
        case 1: return 36;
        case 2: return 42;
        }
        break;
    case 179:
        switch (unknown212) {
        case 0:
            if (getWeapon()->getWeaponType() == 7) return 170;
            if (getWeapon()->isTwoHanded()) return 167;
            return 179;
        case 1: return 179;
        case 2: return 179;
        }
        break;
    case 180:
        switch (unknown212) {
        case 0:
            if (getWeapon()->getWeaponType() == 7) return 171;
            if (getWeapon()->isTwoHanded()) return 168;
            return 180;
        case 1: return 38;
        case 2: return 43;
        }
        break;
    case 188:
        switch (unknown212) {
        case 0:
            if (getWeapon()->getWeaponType() == 7) return 192;
            if (getWeapon()->isTwoHanded()) return 189;
            return 188;
        case 1: return 39;
        case 2: return 44;
        }
        break;
    case 198:
        switch (unknown212) {
        case 0:
            if (getWeapon()->getWeaponType() == 7) return 193;
            if (getWeapon()->isTwoHanded()) return 190;
            return 198;
        case 1: return 198;
        case 2: return 198;
        }
        break;
    case 200:
        switch (unknown212) {
        case 0:
            if (getWeapon()->getWeaponType() == 7) return 194;
            if (getWeapon()->isTwoHanded()) return 191;
            return 200;
        case 1: return 200;
        case 2: return 200;
        }
        break;
    case 202:
        switch (unknown212) {
        case 0:
            if (getWeapon()->getWeaponType() == 7) return 206;
            if (getWeapon()->isTwoHanded()) return 203;
            return 202;
        case 1: return 40;
        case 2: return 48;
        }
        break;
    case 212:
        switch (unknown212) {
        case 0:
            if (getWeapon()->getWeaponType() == 7) return 207;
            if (getWeapon()->isTwoHanded()) return 204;
            return 212;
        case 1: return 41;
        case 2: return 49;
        }
        break;
#endif
    }
    return -1;
}

extern "C" void _ZN5EvNPCD1Ev(void*) __attribute__((weak));
extern "C" void _ZN8EvPlayerD1Ev(void*) __attribute__((weak));
#include "../characters/NPCEvent.h"
#include "../core/EventManager.h"
#include "PlayerEvent.h"
inline __attribute__((always_inline)) void playPunchedSound(int id)
{
    SoundManager* sound = SoundManager::getInstance();
    sound->unknown140 = true;
    sound->playEx(id, 0, false, 1.0f, 0, true, 1.0f, 0);
    sound->unknown140 = false;
}
#if defined(__APPLE__)
// iPad 1.0.0: voice ids one higher, the flagged play helper, retail's case
// order, and the events raised as temporaries.
void Character::punched(int animation, int damage, LevelObject* attacker)
{
    if (movementFlags & 0x10000u)
        return;
    applyDamage(damage, attacker, true);
    int voice = -1;
    if (!isPlayer() && lrand48() % 100 < 30) {
        switch (lrand48() % 3) {
        case 0: switch (driverBehavior) { case 0: voice = 245; break; default: voice = 243; break; } break;
        case 1: switch (driverBehavior) { case 0: voice = 231; break; default: voice = 239; break; } break;
        case 2: switch (driverBehavior) { case 0: voice = 241; break; default: voice = 238; break; } break;
        }
    }
    switch (animation) {
    case 144:
        setAnimation(83, 1.0f, false, false, false);
        if (isPlayer()) SoundManager::getInstance()->unknown316fc(151, false, 0, true);
        if (voice != -1) SoundManager::getInstance()->unknown316fc(voice, false, 0, true);
        break;
    case 93: case 94:
        setAnimation(84, 1.0f, false, false, false);
        if (isPlayer()) SoundManager::getInstance()->unknown316fc(151, false, 0, true);
        if (voice != -1) SoundManager::getInstance()->unknown316fc(voice, false, 0, true);
        break;
    case 92:
        setAnimation(85, 1.0f, false, false, false);
        if (isPlayer()) SoundManager::getInstance()->unknown316fc(129, false, 0, true);
        if (voice != -1) SoundManager::getInstance()->unknown316fc(voice, false, 0, true);
        break;
    case 95:
        setAnimation(86, 1.0f, false, false, false);
        if (isPlayer()) SoundManager::getInstance()->unknown316fc(129, false, 0, true);
        if (voice != -1) SoundManager::getInstance()->unknown316fc(voice, false, 0, true);
        break;
    case 90: case 91:
        setAnimation(162, 1.0f, false, false, false);
        if (isPlayer()) SoundManager::getInstance()->unknown316fc(129, false, 0, true);
        break;
    }
    switch (lrand48() % 3) {
    case 0: SoundManager::getInstance()->unknown316fc(152, false, 0, true); break;
    case 1: SoundManager::getInstance()->unknown316fc(128, false, 0, true); break;
    case 2: SoundManager::getInstance()->unknown316fc(139, false, 0, true); break;
    }
    if (s_type[getObjectType()] == 5) {
        EventManager* events = Application::GetInstance()->GetEventManager();
        events->raise(EvNPC(static_cast<EvNPC::State>(8), static_cast<NPC*>(this)));
        if (static_cast<NPC*>(this)->category428 == 3)
            events->raise(EvPlayer(3));
    }
    if (Lock::getInstance()->target == this)
        Lock::getInstance()->billboard->activateAnimation();
}
#else
void Character::punched(int animation, int damage, LevelObject* attacker)
{
    if (movementFlags & 0x10000u)
        return;
    applyDamage(damage, attacker, true);
    int voice = -1;
    if (!isPlayer() && lrand48() % 100 < 30) {
        switch (lrand48() % 3) {
        case 0: switch (driverBehavior) { case 0: voice = 245; break; default: voice = 242; break; } break;
        case 1: switch (driverBehavior) { case 0: voice = 231; break; default: voice = 238; break; } break;
        case 2: switch (driverBehavior) { case 0: voice = 240; break; default: voice = 237; break; } break;
        }
    }
    switch (animation) {
    case 90: case 91:
        setAnimation(162, 1.0f, false, false, false);
        if (isPlayer()) playPunchedSound(129);
        break;
    case 92:
        setAnimation(85, 1.0f, false, false, false);
        if (isPlayer()) playPunchedSound(129);
        if (voice != -1) playPunchedSound(voice);
        break;
    case 93: case 94:
        setAnimation(84, 1.0f, false, false, false);
        if (isPlayer()) playPunchedSound(151);
        if (voice != -1) playPunchedSound(voice);
        break;
    case 95:
        setAnimation(86, 1.0f, false, false, false);
        if (isPlayer()) playPunchedSound(129);
        if (voice != -1) playPunchedSound(voice);
        break;
    case 144:
        setAnimation(83, 1.0f, false, false, false);
        if (isPlayer()) playPunchedSound(151);
        if (voice != -1) playPunchedSound(voice);
        break;
    }
    switch (lrand48() % 3) {
    case 0: playPunchedSound(152); break;
    case 1: playPunchedSound(128); break;
    case 2: playPunchedSound(139); break;
    }
    if (s_type[getObjectType()] == 5) {
        EventManager* events = Application::GetInstance()->GetEventManager();
        unsigned int storage[sizeof(EvNPC) / sizeof(unsigned int)];
        EvNPC* event = new (storage) EvNPC(static_cast<EvNPC::State>(8), static_cast<NPC*>(this));
        events->raise(*event);
        _ZN5EvNPCD1Ev(event);
        if (static_cast<NPC*>(this)->category428 == 3) {
            unsigned int storage[sizeof(EvPlayer) / sizeof(unsigned int)];
            EvPlayer* event = new (storage) EvPlayer(3);
            events->raise(*event);
            _ZN8EvPlayerD1Ev(event);
        }
    }
    if (Lock::getInstance()->target == this)
        Lock::getInstance()->billboard->activateAnimation();
}
#endif
#if defined(__APPLE__)
// iPad 1.0.0: weapon type 9 idles like types 3 and 4.
void Character::goToCombatIdle()
{
    const unsigned int combatIdleFlag = 0x04000000u;
    switch (getWeapon()->getWeaponType()) {
    case 0:
        movementFlags |= combatIdleFlag;
        setAnimation(89, 1.0f, true, false, false);
        break;
    case 1:
        movementFlags |= combatIdleFlag;
        if (s_type[getObjectType()] == 5 &&
            static_cast<NPC*>(this)->category428 == 3)
            setAnimation(55, 1.0f, true, false, false);
        else
            setAnimation(50, 1.0f, true, false, false);
        break;
    case 5:
        movementFlags |= combatIdleFlag;
        setAnimation(50, 1.0f, true, false, false);
        break;
    case 2:
    case 6:
        movementFlags |= combatIdleFlag;
        setAnimation(59, 1.0f, true, false, false);
        break;
    case 7:
    case 8:
        movementFlags |= combatIdleFlag;
        setAnimation(64, 1.0f, true, false, false);
        break;
    case 3:
    case 4:
    case 9:
        movementFlags |= combatIdleFlag;
        setAnimation(73, 1.0f, true, false, false);
        break;
    }
}
#else
void Character::goToCombatIdle()
{
    const unsigned int combatIdleFlag = 0x04000000u;
    switch (getWeapon()->getWeaponType()) {
    case 0:
        movementFlags |= combatIdleFlag;
        setAnimation(89, 1.0f, true, false, false);
        break;
    case 1:
        movementFlags |= combatIdleFlag;
        if (s_type[getObjectType()] == 5 &&
            static_cast<NPC*>(this)->category428 == 3)
            setAnimation(55, 1.0f, true, false, false);
        else
            setAnimation(50, 1.0f, true, false, false);
        break;
    case 2:
        movementFlags |= combatIdleFlag;
        setAnimation(59, 1.0f, true, false, false);
        break;
    case 4:
        movementFlags |= combatIdleFlag;
        setAnimation(73, 1.0f, true, false, false);
        break;
    case 3:
        movementFlags |= combatIdleFlag;
        setAnimation(73, 1.0f, true, false, false);
        break;
    case 5:
        movementFlags |= combatIdleFlag;
        setAnimation(50, 1.0f, true, false, false);
        break;
    case 6:
        movementFlags |= combatIdleFlag;
        setAnimation(59, 1.0f, true, false, false);
        break;
    case 7:
        movementFlags |= combatIdleFlag;
        setAnimation(64, 1.0f, true, false, false);
        break;
    case 8:
        movementFlags |= combatIdleFlag;
        setAnimation(64, 1.0f, true, false, false);
        break;
    }
}
#endif

#if defined(__APPLE__)
// iPad 1.0.0: weapon type 9 readies like types 3 and 4.
void Character::ready(float speed)
{
    if (!isCurrentAnimation(getSpecificAnimation(165))) return;
    switch (getWeapon()->getWeaponType()) {
    case 0:
        setAnimation(143, speed, false, false, false);
        punchIndex = 0;
        unknown228 = 0;
        kickIndex = 5;
        break;
    case 1:
        if (s_type[objectType] == 5 && static_cast<NPC*>(this)->category428 == 3)
            setAnimation(141, speed, false, false, false);
        else
            setAnimation(140, speed, false, false, false);
        break;
    case 2:
    case 6:
        setAnimation(142, speed, false, false, false);
        break;
    case 3:
    case 4:
    case 9:
        setAnimation(146, speed, false, false, false);
        break;
    case 7:
        setAnimation(138, speed, false, false, false);
        break;
    case 8:
        setAnimation(145, speed, false, false, false);
        break;
    case 5:
        setAnimation(140, speed, false, false, false);
        break;
    }
}
#else
void Character::ready(float speed)
{
    if (!isCurrentAnimation(getSpecificAnimation(165))) return;
    switch (getWeapon()->getWeaponType()) {
    case 0:
        setAnimation(143, speed, false, false, false);
        punchIndex = 0;
        unknown228 = 0;
        kickIndex = 5;
        break;
    case 1:
        if (s_type[objectType] == 5 && static_cast<NPC*>(this)->category428 == 3)
            setAnimation(141, speed, false, false, false);
        else
            setAnimation(140, speed, false, false, false);
        break;
    case 2:
        setAnimation(142, speed, false, false, false);
        break;
    case 4:
        setAnimation(146, speed, false, false, false);
        break;
    case 3:
        setAnimation(146, speed, false, false, false);
        break;
    case 5:
        setAnimation(140, speed, false, false, false);
        break;
    case 6:
        setAnimation(142, speed, false, false, false);
        break;
    case 7:
        setAnimation(138, speed, false, false, false);
        break;
    case 8:
        setAnimation(145, speed, false, false, false);
        break;
    }
}
#endif

void Character::initPhysic()
{
    if (collisionBody) return;
    if (!unknown24) unknown24 = new PhysicAttributes(1,0);
    if (vehicle) unknown24->SetPhysicInfo(*vehicle->unknown24->info,0);
    b2BodyDef body;
#if !defined(__APPLE__)
    // iPad 1.0.0 leaves these to the out-of-line b2BodyDef constructor.
    body.linearDamping = 0.0f;
    body.angularDamping = 0.0f;
    body.isBullet = false;
#endif
    body.position = b2Vec2(GetPosition().X / 100.0f, GetPosition().Y / 100.0f);
    body.allowSleep = false;
    collisionBody = PhysicAttributes::s_world->CreateBody(&body);
    b2CircleDef shape;
#if defined(__APPLE__)
    // iPad: restitution last, for the retail store order.
    shape.radius = 0.5f;
    shape.density = 1.0f;
    shape.friction = 0.3f;
    shape.restitution = 0.0f;
#else
    shape.radius = 0.5f;
    shape.restitution = 0.0f;
    shape.density = 1.0f;
    shape.friction = 0.3f;
#endif
    if (static_cast<void*>(static_cast<SavePositionInterface*>(PlayerTest::GetPlayer())) == this) {
        shape.filter.categoryBits = 2;
        shape.filter.maskBits = 0xffff;
    } else {
        shape.filter.categoryBits = 4;
        shape.filter.maskBits = 0xffff;
    }
    shape.filter.groupIndex = unknown24->getIndex()+1;
    collisionFilter = shape.filter;
    collisionBody->CreateShape(&shape);
    collisionBody->SetMassFromShapes();
    collisionBody->data = new PhysicsBodyData(this,static_cast<irr::scene::ISceneNode*>(getSkinMesh()));
}



struct CharacterThrowOutView {
#if defined(__APPLE__)
    unsigned char unknown0[0xd4];
#else
    unsigned char unknown0[0xbc];
#endif
    Vehicle* vehicle;
};

extern "C" {
void _ZN9Character17positionInVehicleEb(Character* self, bool left);
void _ZN9Character4showEv(Character* self);
}

static inline bool hasDriver(const Character* driver)
{
    return driver != 0;
}

extern "C" void _ZN9Character14throwOutDriverEb(Character* self, bool left)
{
    CharacterThrowOutView* view = reinterpret_cast<CharacterThrowOutView*>(self);
    if (!view->vehicle)
        return;
    Character* driver = view->vehicle->getDriver();
    if (!hasDriver(driver))
        return;

    self->getPhysicAttributes()->SetPhysicInfo(*view->vehicle->getPhysicAttributes()->info, 0);
    if (driver->isPlayer()) {
        view->vehicle->Stop();
        self->setAnimation(view->vehicle->getLeftThrowAnimation(), 1.0f, false, true, false);
        static_cast<PlayerTest*>(driver)->stopDriving(static_cast<playertest::PlayerCarState::ePlayerCarState>(14), true);
        return;
    }
    _ZN9Character17positionInVehicleEb(driver, left);
    _ZN9Character4showEv(driver);
    if (left) {
        self->setAnimation(view->vehicle->getLeftThrowAnimation(), 1.0f, false, true, false);
        driver->setAnimation(view->vehicle->getLeftThrownAnimation(), 1.0f, false, true, false);
        view->vehicle->setDriver(0);
    } else {
        _ZN9Character17positionInVehicleEb(self, false);
        _ZN9Character4showEv(self);
        view->vehicle->openDoorFromInside(true);
        driver->setAnimation(view->vehicle->getLeftEjectAnimation(), 1.0f, false, true, left);
        view->vehicle->setDriver(self);
    }
}

struct CharacterRunToTargetView {
#if defined(__APPLE__)
    unsigned char unknown0[0x94];
    int animation;
    unsigned char unknown98[0x104 - 0x98];
    unsigned int movementFlags;
    unsigned char unknown108[0x11c - 0x108];
#else
    unsigned char unknown0[0xec];
    unsigned int movementFlags;
    unsigned char unknownF0[0x104 - 0xf0];
#endif
    LevelObject* target;
};

extern "C" {
bool _ZN9Character18isCurrentAnimationEi(Character* self, int id);
}

static inline irr::core::vector3d<float> positionOf(const LevelObject* object) { return object->GetPosition(); }

extern "C" void _ZN9Character11runToTargetEi(Character* self, int distance)
{
    CharacterRunToTargetView* view = reinterpret_cast<CharacterRunToTargetView*>(self);
    if (!view->target)
        return;
#if defined(__APPLE__)
    // iPad 0x7ab08: isCurrentAnimation is inlined.
    if (view->animation == 83)
        return;
    if (view->animation == 84)
        return;
    if (view->animation == 85)
        return;
#else
    if (_ZN9Character18isCurrentAnimationEi(self, 83))
        return;
    if (_ZN9Character18isCurrentAnimationEi(self, 84))
        return;
    if (_ZN9Character18isCurrentAnimationEi(self, 85))
        return;
#endif
    if (view->movementFlags & 0x10000000u)
        return;

    if (distance > 0) {
        irr::core::vector3d<float> point;
        const irr::core::vector3d<float> targetPosition = positionOf(view->target);
        irr::core::vector3d<float> direction = self->GetPosition() - targetPosition;
        direction.normalize();
        point = direction * (float)distance + targetPosition;
        self->runToLocation(point);
    } else {
        self->runToLocation(view->target->GetPosition());
    }
}

int Character::s_fistsCombatSequence[7];
