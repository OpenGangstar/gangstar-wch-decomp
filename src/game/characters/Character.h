#ifndef WCH_CHARACTERS_CHARACTER_H
#define WCH_CHARACTERS_CHARACTER_H

#include "../world/LevelObject.h"
#include "../core/PhysicsFilterData.h"
#include "SaveVector3.h"

class Vehicle;
class b2Body;
class Weapon;

#if defined(__APPLE__)
// iPad 1.0.0: a matrix's Z axis through named components. Built as a
// rotationFromTo target, this gives retail's register order (Y, Z, X loads).
static inline irr::core::vector3d<float> matrixZAxis(const irr::core::matrix4& m)
{
    const float x = m[8], y = m[9], z = m[10];
    return irr::core::vector3d<float>(x, y, z);
}
#endif

// Character's constructor calls LevelObject and initializes storage through
// offset 295. NPC's first additional field is at 296. Other fields and virtual
// overrides remain unrecovered; keep their storage opaque.
class Character : public LevelObject {
    friend class VehicleController;
    friend class CopController;
    friend class GuardController;
    friend class CivAgressiveController;
    friend class CivPassiveController;
    friend class TaxiSideMission;
    friend class SideMission;
public:
    irr::core::vector3d<float> position() const { return GetPosition(); }
    void position(const SaveVector3& value) { SetPosition(reinterpret_cast<const irr::core::vector3d<float>&>(value)); }
    struct AnimationInfo {
        AnimationInfo() : unknown0(0), unknown4(0), skinMesh(0), shadowNode(0) {}
        irr::scene::ISceneNodeAnimator* unknown0;
        irr::scene::ISceneNode* unknown4;
        void* skinMesh;
        irr::scene::ISceneNode* shadowNode;
    };
    void bindAnimation(const char*, AnimationInfo&, irr::scene::ISceneNode*);
    Character(int type);
    virtual ~Character();
    virtual void Update(int elapsed);
    virtual void applyDamage(int, LevelObject*, bool) = 0;
    void debug(irr::video::IVideoDriver*);
    void hijacked();
    void hitByCar(int, float, LevelObject*);
    void exitVehicle(bool);
    bool attack();
    bool punch();
    bool kick();
    void punched(int, int, LevelObject*);
    static int s_fistsCombatSequence[7];
    virtual void OnSpawn();
    virtual void OnDespawn();
    void initInVehicle(Vehicle* vehicle);
    void initPhysic();
    void goToIdle();
    void goFromCombatToIdle();
    void switchWeapon();
    virtual void Stop();
    void onRocketLaunched();
    void walkToTarget();
    void startTurn(float speed);
    void enterVehicle(bool left, bool getIn, bool waitForDoor);
    void getOutOfVehicle(bool left, bool markExit);
    void ejectFromVehicle(bool left);
    void openVehicleDoorFromInside(bool left);
    void closeVehicleDoorFromInside(bool left);
    void setTurnDirection(irr::core::vector3d<float> direction);
    void CheckDestination();
#if defined(__APPLE__)
    // iPad 1.0.0: inline (weak copy in PlayerTest's object at 0x38914;
    // inlined into Character::attack).
    bool isDown() { return isCurrentAnimation(-1) || isCurrentAnimation(162); }
#else
    bool isDown();
#endif
#if defined(__APPLE__)
    // iPad 1.0.0: inline, like isDown (Character::kick and punch test the
    // animation ids in place).
    bool isDying() { return isCurrentAnimation(86) || isCurrentAnimation(175); }
#else
    bool isDying() __attribute__((weak));
#endif
    virtual bool isDead();
    virtual int getSpawnType();
    virtual void setSpawnType(int type);
    virtual void* getSkinMesh();
    virtual int getMaxHealth() const;
    virtual int getHealth() const;
    void resetAnimation();
    static void cleanTimelineController();
    static void freeBloodObjects();
    static void loadBloodObjects(const char* puddle, const char* splash);
    bool isAnimationLastFrame(float advance) const;
    bool isInFlinchAnimation();
    bool isInHitByCarAnimation();
    void setDestination(const irr::core::vector3d<float>& point, int limit);
    virtual void SetPosition(const irr::core::vector3d<float>& position);
    bool isPlayer() const;
    virtual void shooted(int amount, LevelObject* source);
    using LevelObject::sceneNode;
    using LevelObject::setAnimation;
    virtual bool setAnimation(const char* name, int speed, bool a, bool b, bool c);
    virtual void setAnimationSpeedMultiplier(int speed);
    virtual void setNextAnimation(const char* name, int speed, bool a, bool b, bool c);
    virtual void setNextAnimation(int id, int speed, bool a, bool b, bool c);
#if defined(__APPLE__)
    // iPad 1.0.0: an inline predicate that -Os keeps out of line (weak copy
    // at 0x2f5f8). The Android build writes the same test at each use.
    // Testing bit 10 by sign keeps the retail tst/moveq #0 (a mask test
    // lets GCC reuse the ands result).
    bool isInVehicle() const { return static_cast<int>(movementFlags << 21) < 0 && getVehicle(); }
    // iPad 1.0.0: an inline height helper that -Os keeps out of line (weak
    // copy at 0x62298, among FollowCamera's weak functions; also called by
    // Character::punch). The retail name is unknown.
    float groundHeight() const { return GetPosition().Z - unknown156; }
    // iPad 1.0.0: one more virtual precedes setAnimation(int, float, ...).
    // Character's entry returns 0 (0x54ec4), PlayerTest's returns 1
    // (0x3856c). The retail name is unknown; this name claims no symbol.
    virtual bool isPlayerSlot() { return false; }
#endif
    // Retail slots 40 through 55. The remaining slots are pending.
    virtual bool setAnimation(int id, float speed, bool loop, bool b, bool c);
    virtual bool shoot(float time, bool pressed);
    virtual void die(bool flag);
    virtual void updatePhysic(int elapsed);
    virtual void updateSceneNode(int elapsed);
    virtual void render();
    virtual void init();
    virtual void enable();
    virtual void disable();
    virtual void clean();
    void block(int side);
    void nextPunch();
    void nextKick();
    virtual void setVehicle(Vehicle* vehicle);
    virtual Vehicle* getVehicle() const;
    virtual void setLockTarget(Character* target);
    virtual Character* getLockTarget() const;
    virtual void setCameraOffset(const irr::core::vector3d<float>& offset);
    virtual const irr::core::vector3d<float>& getCameraOffset() const;
    virtual void walkToLocation(const irr::core::vector3d<float>& point);
    virtual void runToLocation(const irr::core::vector3d<float>& point);
    virtual Weapon* getWeapon() const = 0;
    virtual void SetTarget(LevelObject* value);
    virtual void goToVehicle(Vehicle*, bool, bool, bool, bool);
private:
    void positionAtDoor(bool left);
    void getInVehicle(bool left);
    void openVehicleDoor(bool left);
    void positionInVehicle(bool left);
    void show();
    friend class NPC;
    friend class PlayerTest;
    void updatePosition(irr::core::quaternion rotation);
    friend class Vehicle;
    static irr::scene::ITimelineController* s_timelineController;
    static bool b_isBloodOn;
    static int s_bloodpuddle;
    static int s_bloodsplash;
    static irr::scene::ISceneNode* m_bloodSplash;
    bool isCurrentAnimation(int id);
    bool canAnimationBeInterrupted(int id);
    int getSpecificAnimation(int id);
    b2FilterData collisionFilter;
    SaveVector3 facing;
    float unknown68, unknown72, unknown76;
    irr::core::vector3d<float> cameraOffset;
    irr::core::vector3d<float> destination;
    irr::core::vector3d<float> adjustedDestination;
    bool destinationReachable;
    unsigned char unknown117[3];
    int destinationLimitSquared;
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
    void* unknown164Pointer;
    void* unknown168Pointer;
    void* skinMesh;
    irr::scene::ISceneNode* shadowNode;
    b2Body* collisionBody;
    Character* lockTarget;
    Vehicle* vehicle;
    irr::scene::ISceneNode* entryDoor;
public:
    Vehicle* lastHitVehicle;
private:
    unsigned char unknown200[12];
    int unknown212;
    union { int maxHealth; int maximumHealth; };
    int health;
    int punchIndex;
    int unknown228;
    int kickIndex;
    union { unsigned int movementFlags; unsigned int flags240; };
    int driverBehavior;
    int nextAnimation;
    int unknown248;
    int unknown252;
    union { bool unknown256; bool unknown260; };
    unsigned char unknown257[3];
    LevelObject* target;
    LevelObject* unknown264;
    int spawnType;
    irr::core::vector3d<float> turnDirection;
    float turnSpeed;
    bool turning;
    bool unknown289;
    unsigned char unknown290[2];
    irr::scene::ISceneNode* bloodPuddle;
    void removeBloodPuddle();
    void cleanPhysic();
    void removeCollisions();
    void hide();
    void showBloodPuddle(irr::core::vector3d<float> position);
    void showBloodSplash(irr::core::vector3d<float> position, irr::core::vector3d<float> direction);

    void turnToward(const irr::core::vector3d<float>& point);
    bool turnToward(irr::core::vector3d<float> direction, float step);
    bool isFacingTarget(LevelObject* object);
    bool turnTowardTarget(LevelObject* object, float step);
    void turnTowardTarget(float step);
    bool isTargetInRange(float range, float degrees);
    void switchAnimation();
    bool switchMoveAnimation();
    bool switchCombatAnimation();

#if defined(__APPLE__)
public: // iPad 0x4de8c (COnFootControlHandler::onEvent) calls ready()
    void ready(float speed);
private:
#else
    void ready(float speed);
#endif
    void checkForWeaponReload();
    void setReloadWeaponAnimation(int type);
    void resetCollisions();

public:
    void goToCombatIdle();
};

#endif
