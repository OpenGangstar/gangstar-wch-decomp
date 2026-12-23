#ifndef WCH_VEHICLES_VEHICLE_H
#define WCH_VEHICLES_VEHICLE_H
#include "../world/LevelObject.h"
#include "../core/Physics.h"
namespace Structs { struct Car; }
class Character;
struct VehicleRepairVisualState;
namespace irr { namespace video { class ITexture; } }
class Trail;
class CarSounds;
struct CarSoundParameters;
class Path;
namespace irr { namespace collada { class CSkinnedMeshSceneNode; } }
#include "../core/IMapTrackable.h"

// The secondary marker interface starts at offset 52 in the 1012-byte extent.
class Vehicle : public LevelObject, public IMapTrackable {
    friend class AIManager;
    friend class MissionConditionDriveWell;
public:
    void explode();
    void collision(irr::core::vector3d<float>, int);
    static const int s_smallImpactSounds[3];
    static const int s_mediumImpactSounds[3];
    static const int s_hardImpactSounds[3];
    bool hasExplosionFlag() const { return explosionFlag != 0; }
    Vehicle(int type);
    virtual ~Vehicle();
    virtual void dropSceneNode();
    virtual void setupSceneNode(int, irr::scene::ISceneNode*, int, void**);
    virtual void OnDespawn();
    virtual void Update(int);
    virtual void disable();
    virtual void* getSkinMesh();
    virtual int getSpawnType();
    virtual void setSpawnType(int type);
    virtual int getMaxHealth() const;
    virtual int getHealth() const;
    virtual bool isDead();
    virtual float GetSpeed() const;
    virtual void shooted(int amount, LevelObject* source);
    virtual void applyDamage(int amount, LevelObject* source, bool flag);
    void postExplosion();
    virtual void photographed();
    virtual void clearPhotographed();
    virtual bool isPhotographed() const;
    void Load(const Structs::Car&);
    void initializeDriver();
    void UpdatePhysic(float);
    void stepPhysic();
    void step();
    void CheckDestination();
    void flee(const irr::core::vector3d<float>& point);
    void driveToLocation(const irr::core::vector3d<float>& point, bool flag);
    void wait(int seconds);
    void freeze();
    void accelerate(float amount);
    void brake(float amount);
    void turn(bool left, float amount);
    void resetVehicle();
    void DestroyWheels();
    virtual void WarmUp();
    virtual void enable();
    virtual void OnSpawn();
    virtual irr::scene::ISceneNode* grabSceneNode(int, void***);
    virtual void init();
    virtual void clean();
    void CreateBody();
    virtual void Stop();
    virtual void SetPosition(const irr::core::vector3d<float>& position);
    virtual void SetRotation(const irr::core::quaternion& rotation);
    void immobilize();
    void setDriver(Character* value);
    void resetDriver();
    void mobilize();
    void startDriving();
    void stopDriving();
    void playHorn();
    void shoot();
    void debug(irr::video::IVideoDriver* videoDriver);
    void getCollisionRect(irr::core::vector3d<float>* corners, float margin);
    irr::scene::ISceneNode* getNearestDoorDummy(irr::core::vector3d<float> point);
    virtual void cleanTargets();
    virtual int getMarkerType();
    void stopSiren();
    void playSiren();
#if defined(__APPLE__)
    // iPad 0x5c82c: weak out-of-line chase-flag setter (first emitted by Script.cpp).
    inline void setChasing(bool on) __attribute__((noinline));
#endif
    void clearOnAlert();
    void cleanupTargetDetection();
    void notifyHitNPCofDespawn();
    void onCameraEnter();
    void UpdateCarSounds();
#if defined(__APPLE__)
    // iPad 0x3eb9c, retail name unknown: switches the body material to the reflective type.
    void unknown3eb9c(bool reflective);
#endif
    void UpdateCarTireTrails(int, int alpha);
    static void UnRegisterCarSoundsCallbacks();
    static void RegisterCarSoundsCallbacks();
    void repair();
    int getRepairPrice() const { return repairPrice; }
    void resetCollisions();
    void removeWheelCollisions();
    void setPathToFollow(const Path* path);
    const Path* getPathToFollow() const;
    int getCurrentWaypoint() const;
    void setCurrentWaypoint(int waypoint);
    bool isLoopingOnPathToFollow() const;
    void setSpeed();
    void loopPathToFollow(bool loop);
    void _yaw(float radians);
    void _roll(float radians);
    void _pitch(float radians);
    void _setYaw(float radians);
    void _setRoll(float radians);
    void _setPitch(float radians);
    void _adjustTraction(b2Body* body, float amount);
    void _shiftWeight(irr::core::vector3d<float>&, float);
    const char* getEnterAnim() const;
    const char* getExitAnim() const;
    const char* getCloseDoorAnim() const;
    void toggleInterior(bool visible);
    bool isLeftDoor(const irr::scene::ISceneNode* door) const;
    bool isDoorOpened(bool left) const;
    bool isDoorClosed(bool left) const;
    bool isDoorAnim(const char* name, bool left) const;
    void setDoorAnim(const char* name, bool left);
    void onDoorClosed();
    void openDoor(bool left);
    void openDoorFromInside(bool left);
    void closeDoor(bool left);
    void startAnim(irr::scene::ISceneNodeAnimator* animator, bool loop);
    bool isCurrentAnim(const char* name);
    irr::scene::ITimelineController* getTimeline(irr::scene::ISceneNode* node);
    void playCurAnimFromStart();
    void setTransitionCallback(irr::scene::ISceneNode* node);
    void setAnim(const char* name, bool loop, float scale);
    bool isLowVehicle();
    bool isHiVehicle();
    irr::scene::ISceneNode* getMesh();
    int getSeatedAnimation();
    int getRightThrownAnimation();
    int getLeftThrownAnimation();
    int getRightThrowAnimation();
    int getLeftThrowAnimation();
    int getRightEjectAnimation();
    int getLeftEjectAnimation();
    int getRightExitAnimation();
    int getLeftExitAnimation();
    int getRightCloseDoorFromInsideAnimation();
    int getLeftCloseDoorFromInsideAnimation();
    int getRightEnterAnimation();
    int getLeftEnterAnimation();
    void enableSkinning(bool enabled);
    const irr::core::aabbox3d<float>& GetMeshBoundingBox(const irr::scene::ISceneNode* node) const;
    void enableBackfaceCulling(bool enabled);
    void _resetLights();
    void rent(bool rented);
    void tagForKill(bool tagged);
    void loadExplosion(const char* name);
    void showWheels();
    void hideWheels();
    void _notifyTargeted(bool targeted, Character* source);
    void AddTurboSounds();
    void Init4CylTurboSounds();
    void Init4CylNaSounds();
    void InitV8Z06Sounds();
    void InitV6TurboSounds();
    void InitV6naSounds();
    void InitSuperbikeSounds();
    void InitV12LamborghiniSounds();
    void setHasBeenStolen();
    bool getHasBeenStolen();
    int getUniqueId();
    // Observed driver pointer at 696; inline accessor claims no separate symbol.
    Character* getDriver() const { return driver; }
private:
    friend class NPC;
    friend class VehicleController;
    friend class CopVehicleController;
    void _cleanupSounds();
    void resetPreviousPos();
    void _processAIFlags();
    void ResetBodyPosition();
    int getVelDirec();
    void _shiftGears(unsigned int speed);
    float _adjustEnginePitch(unsigned int speed);
    void openDoorWithClip(const char* clip, bool left);
    void setWheelVisibility(bool visible);
    friend class Race;
    friend class Character;
    friend class PlayerTest;
    friend class CameraManager;
    friend class VehicleCamera;
    friend class COnFootControlHandler;
    friend class ContactListener;
    friend void doorTransitionCallback(irr::scene::ITimelineController*, void*);
    friend void VehicleCallBack(irr::scene::ITimelineController*, void*);
    float unknown56;
    float unknown60;
    float unknown64;
    irr::core::vector3d<float> basisY;
    irr::core::vector3d<float> basisX;
    irr::core::vector3d<float> basisZ;
    float init104;
    float init108;
    float init112;
    float unknown116;
    float unknown120;
    float unknown124;
    float unknown128;
    int unknown132;
    int init136;
    LevelObject* aiTarget;
    float rotationZ;
    float rotationX;
    float rotationY;
    float init156;
    float init160;
    float init164;
    unsigned int mass;
    float skidThreshold;
    unsigned char init176;
    unsigned char init177;
    unsigned char init178;
    unsigned char init179;
    float init180;
    float init184;
    float unknown188;
    int repairPrice;
    int savedRadioStation;
    int init200;
    int init204;
    float init208;
    float init212;
    float init216;
    float init220;
    unsigned int tireTrailWidth;
    int init228;
    float init232;
    float init236;
    int unknown240;
    Character* targetingCharacter;
    irr::core::vector3d<float> destination;
    irr::core::vector3d<float> adjustedDestination;
    bool destinationReachable;
    bool driveToLocationFlag;
    unsigned char unknown274[2];
    unsigned int gearProfile;
    float gearProgress;
    const char* enterAnim;
    const char* exitAnim;
    const char* closeDoorAnim;
    int defaultRadioStation;
    const Path* pathToFollow;
    int currentWaypoint;
#if defined(__APPLE__)
    // The iPad has one more word here: entryAnimationScale is at 0x14c
    // (Vehicle::Load), doorAnimationScale at 0x150 and leftDoor at 0x154.
    // A byte flag: the constructor, repair and OnDespawn set it.
    bool ipadUnknown148;
    unsigned char ipadUnknown149[3];
#endif
    float entryAnimationScale;
    float doorAnimationScale;
    irr::scene::ISceneNode* leftDoor;
    irr::scene::ISceneNode* rightDoor;
    irr::collada::CSkinnedMeshSceneNode* skinnedMesh;
    irr::scene::ISceneNode* interior;
    unsigned char unknown332[4];
    bool turnLeft;
    unsigned char unknown337[3];
    float turnAmount;
    float _calculatePercentSkid(float amount);
    unsigned int flags344;
    int init348;
    float init352;
    float accelerationAmount;
    float brakeAmount;
    int init364;
    unsigned int gear;
    float init372;
    float init376;
    float init380;
    int sirenChannel;
    unsigned char init388;
    unsigned char init389;
    unsigned char init390;
    unsigned char init391;
    float init392;
    float init396;
    int waitElapsed;
    int waitDuration;
    irr::video::ITexture* repairTexture;
    irr::video::ITexture* damageTexture;
    irr::scene::ISceneNode* repairMaterialNode;
    bool repairFlag420;
#if defined(__APPLE__)
    bool explosionFlag; // iPad 0x1bd: the stores do not alias pointer loads, so it is a bool there
#else
    unsigned char explosionFlag;
#endif
    unsigned char unknown422[2];
    int vehicleIndex;
    CarSounds* carSounds;
    CarSoundParameters* carSoundParameters;
    int soundMaximumRpm;
    unsigned char unknown440[4];
    int previousSoundRpm;
    int carSoundMode;
    bool carSoundTrigger;
    unsigned char unknown453[3];
    int soundMinimumRpm;
    int soundRpmRange;
    float enginePitchFalloff;
    float enginePitchSpeed;
    float soundMaximumSpeed;
    int previousSoundLoad;
    int soundLoadDuration;
    int soundLoadCountdown;
    float previousSoundGear;
    irr::core::vector3d<float> previousPosition;
    bool hasBeenStolen;
    unsigned char unknown505;
    bool unknown506;
    bool unknown507;
    bool unknown508;
    bool unknown509;
    unsigned char unknown510;
    unsigned char unknown511;
    irr::core::vector3d<float> wheelPosition0;
    irr::core::vector3d<float> wheelPosition1;
    irr::core::vector3d<float> wheelPosition2;
    irr::core::vector3d<float> wheelPosition3;
    float init560;
    float init564;
    float init568;
    float init572;
    float init576;
    float init580;
    float init584;
    float init588;
    float init592;
    float init596;
    float init600;
    float init604;
    float init608;
    float init612;
    float init616;
    irr::core::vector3d<float> bodyOffset;
    b2Body* collisionBody;
    b2Body* leftCollisionBody;
    b2Body* rightCollisionBody;
    int init644;
    float skidAmount;
    float init652;
    float wheelGroundHeights[4];
    irr::scene::ISceneNode* enabledSceneNode;
    irr::scene::ISceneNode* wheelNodes[4];
    irr::scene::ISceneNode* exterior;
    Character* driver;
    float init700;
    float init704;
    float init708;
    float init712;
    float init716;
    float init720;
    float init724;
    float init728;
    float init732;
    float init736;
    float init740;
    float init744;
    irr::core::vector3d<float>* init748;
    float unknown752;
    float unknown756;
    irr::scene::ISceneNodeAnimator* leftDoorAnimator;
    irr::scene::ISceneNodeAnimator* rightDoorAnimator;
    const char* init768;
    const char* init772;
    float unknown776;
    unsigned char unknown780[4];
    int sensorContactCount;
    int spawnType;
    bool turnSoundPlaying;
    bool skidSoundPlaying;
    unsigned char unknown794[2];
    Trail* wheelTrails[4];
    int scenePool812;
    irr::scene::ISceneNode* repairGlassNode;
    irr::scene::ISceneNode* sceneData820;
    int lightPool824;
    int lightPool828;
    irr::scene::ISceneNode* lightNodes[4];
    irr::scene::ISceneNode* sceneData848;
    irr::scene::ISceneNode* sceneData852;
    irr::core::vector3d<float> sceneOffset856;
    irr::core::vector3d<float> sceneOffset868;
    int scenePool880;
    irr::scene::ISceneNode* pooledNode884;
    irr::scene::ISceneNode* sceneData888;
    int scenePool892;
    irr::scene::ISceneNode* repairLightNode;
    bool exploding;
    bool explosionFinished;
    unsigned char unknown902[2];
    int doorSoundSuppression;
    VehicleRepairVisualState* repairVisualState;
    float unknown912;
    int maxHealth;
    int health;
    int unknown924;
    unsigned char unknown928[4];
    int cameraMinDistance;
    int cameraSideDistance;
    int cameraPositionHeight;
    int cameraLookHeight;
    int cameraLookAhead;
    irr::scene::ISceneNodeAnimator* explosionAnimator;
    irr::scene::ITimelineController* explosionTimeline;
    int unknown960Word;
    int animationClipIndex;
    int driverMetatype;
    int driverBehavior;
    float speed;
    float init980;
    friend class CDrivingControlHandler;
    friend class CControlManager;
#if defined(__APPLE__)
    // The iPad has one steering word here (0x3f0): the constructor clears
    // 0x3e8..0x3f0, Vehicle::Update turns by it, and collisionFilter follows
    // at 0x3f4 (the door flags are at 0x3fa). The three Android names alias
    // it so the shared input handlers still build; they need iPad bodies.
    union {
        float unknown984;
        float unknown988;
        float unknown992;
    };
#else
    float unknown984;
    float unknown988;
    float unknown992;
#endif
    b2FilterData collisionFilter;
    bool leftDoorClosed;
    bool rightDoorClosed;
    bool leftDoorTransition;
    bool rightDoorTransition;
    friend class TaxiSideMission;
    friend class ScriptManager;
    bool immobilized;
    unsigned char init1007;
    float init1008;
};
#if defined(__APPLE__)
extern "C" int rand();
inline void Vehicle::setChasing(bool on)
{
    if (on) {
        const unsigned int savedFlags = flags344 | 0x400800;
        flags344 = savedFlags;
        flags344 = savedFlags | (!(rand() & 1) ? 0x200000 : 0x100000);
    } else
        flags344 &= ~0x400000;
}
#endif
#endif
