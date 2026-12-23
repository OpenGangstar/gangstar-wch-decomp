#ifndef WCH_CHARACTERS_PLAYER_TEST_H
#define WCH_CHARACTERS_PLAYER_TEST_H

#include "../core/Array.h"
#include "Character.h"

class Vehicle;
class PhysicAttributes;
class b2Body;
class b2World;
class Weapon;
class LevelObject;
class Shop;
namespace irr { namespace scene { class ISceneNode; } namespace video { class IVideoDriver; } }
namespace irr { namespace core { class quaternion; template<class T> class vector3d; } }

// Partial observed layout and call interfaces, not the complete original class.
class PlayerTest;
typedef PlayerTest SavePrimaryInterface;
typedef Character SavePositionInterface;

namespace playertest { struct PlayerCarState { enum ePlayerCarState { MovingOut = 7 }; }; }

#include "../core/IMapTrackable.h"

class PlayerTest : public IMapTrackable, public Character {
public:
    PlayerTest(b2World*);
    // The retail destructor is pending. Its declaration keeps vtable emission with its definition.
    virtual ~PlayerTest();
    virtual void Stop();
    virtual void setVehicle(Vehicle* value);
    virtual bool shoot(float elapsed, bool pressed);
    virtual void applyDamage(int amount, LevelObject* source, bool bypassArmor);
    virtual Vehicle* getVehicle() const;
    virtual Weapon* getWeapon() const;
    virtual void walkToLocation(const irr::core::vector3d<float>& point);
    virtual void runToLocation(const irr::core::vector3d<float>& point);
#if defined(__APPLE__)
    // iPad 1.0.0 primary-vtable slot 11 (0x3856c) and its thunk (0x38564).
    virtual bool isPlayerSlot() { return true; }
#endif

    void stopMoving(bool fast);
    void move(float direction, float magnitude);
    void setAnim(int animation, bool first, bool second, bool third, float speed);

    // Reconstructed inline armor access; these names claim no retail symbols.
    int getContextArmor() const { return contextValues[contextWord]; }
    void setContextArmor(int amount) { contextValues[contextWord] = amount; }
    void addContextArmor(int amount)
    {
        setContextArmor(getContextArmor() + amount);
        if (getContextArmor() > 200)
            setContextArmor(200);
    }
    enum eContext { Context0 = 0, Context1 = 1, AnyContext = -1 };
#if defined(__APPLE__)
    // iPad 1.0.0: an inline that -Os keeps out of line (weak copy at 0x609b8,
    // called by ScriptManager::resetGame, SaveGame::LoadAndApply, the weapon
    // shop and GSBustedMenu::update). Context -1 selects the current context.
    // noinline: retail keeps this weak inline out of line at every caller.
    __attribute__((noinline)) void setArmor(int amount, int armorContext)
    {
        if (armorContext == AnyContext)
            armorContext = contextWord;
        contextValues[armorContext] = 0;
        addContextArmor(amount);
    }
#endif
    static PlayerTest* GetPlayer();
    void acquireTarget();
    static LevelObject* getAttackableTarget(LevelObject*, Weapon*, LevelObject*);
    void addPhotoTarget(LevelObject* target);
    void clearPhotoTargets();
    // Inline access to the observed target at offset 264; no standalone symbol claimed.
    LevelObject* getTarget() const { return target; }
    LevelObject* _GetTarget();
    int getMarkerType();
    void hideAllAnims();
    void hideMesh();
    void showMesh();
    void playCurAnimFromStart();
    void initMoveTo(const Vehicle* vehicle);
    void setClosestShop(Shop* shop);
    void justStoleCar(Vehicle* car);
    void _SetTarget(LevelObject* target, bool changeCamera);
    void toggleLock();
    bool attack(bool pressed);
    void initDriving(bool);
    void onTargetCancelled();
    void resumeAttacking();
    void richAsCroesus(bool enabled);
    bool isRichAsCroesus() const;
    int getAmbientSound() const;
    void setCash(int value);
    void subCash(int amount);
    void addCash(int amount, int maximum);
    void addCurrentDriftDistance(float distance);
    void addCurrentJumpDistance(float distance);
    void jumpFinished();
    void driftFinished();
    void addDistanceDriven(float distance);
    void setLastUsedVehicle(Vehicle* replacement);
    void switchContext(eContext context, bool flag);
    void switchWeapon(bool unarmed);
    void lockSwitchWeapon();
    void unlockSwitchWeapon();
    void Respawn();
    bool photo(Weapon* weapon);
    bool snipe(Weapon* weapon);
    void onObjectKilled(LevelObject* object);
    void startDriving();
    void SetSpeed() __attribute__((weak));
    void ResetPlayerTest(bool);
    void teleportTo(const LevelObject* object);
    void stopDriving(playertest::PlayerCarState::ePlayerCarState state, bool instant);
    void finishedStopDriving();
    int getCarAnimName(const char* name, bool left);
    void Update();
    void switchAnim();
    void updateAnim(float elapsed);
    void UpdateSceneNode();
    bool isFacingTarget();
    bool orientTowards(irr::core::vector3d<float> direction);
    void debug(irr::video::IVideoDriver* driver);
#if defined(__APPLE__)
    // iPad 1.0.0: an inline that -Os keeps out of line (weak copy at
    // 0x38a00, called by NPC::_arrest and Respawn). Android writes the same
    // stores at each use.
    void setArrested(bool arrested)
    {
        if (unknown417) {
            unknown424 = false;
            return;
        }
        if (arrested)
            _SetTarget(0, true);
        unknown424 = arrested;
    }
#endif
    using Character::facing;
    using Character::shadowNode;
    using Character::collisionBody;
    using Character::vehicle;
    using Character::lastHitVehicle;
    using Character::maximumHealth;
    using Character::health;
    using Character::flags240;
    using Character::unknown260;
    using Character::target;
    using LevelObject::physicAttributes;
#if defined(__APPLE__)
    // iPad 1.0.0: four more bytes before unknown308 (constructor 0x34c14
    // stores unknown308 at 0x150 and cash at 0x1c0).
    unsigned int attackPressTime; // 0x144, set by COnFootControlHandler::onEvent
    unsigned char unknown300[8];
#else
    unsigned char unknown300[8];
#endif
    float unknown308;
    LevelObject* unknown312;
    LevelObject* unknown316;
    Shop* closestShop;
    int unknown324;
    int attackState;
    int unknown332;
    float unknown336;
    float unknown340, unknown344, unknown348;
    bool unknown352;
    bool lockRequested;
    bool targetLocked;
    bool lockUpdatePending;
    bool combatMode;
    bool unknown357;
    unsigned char unknown358;
    bool unknown359;
    b2World* world;
    int unknown364;
    LevelObject* unknown368;
    int unknown372;
    bool vehicleVisibleInCinematic;
    unsigned char unknown377;
    bool movementKeys[4];
    bool damageDisabled;
    bool flag383;
    unsigned char unknown384[4];
    unsigned int unknown388;
    unsigned char unknown392[20];
    float speed;
    bool richAsCroesusEnabled;
    bool unknown417;
    unsigned char unknown418[2];
    int cash;
    bool unknown424;
    unsigned char unknown425[3];
    // Item::add reads the complete word at 428; existing enum users retain
    // their observed access width. Both views occupy the same storage.
    union { eContext context; int contextWord; };
    irr::scene::ISceneNode* inactiveContextNodes[2];
    struct ContextRecord {
        irr::scene::ISceneNode* node;
        int data0, data1, data2;
    };
    struct ContextAnimation {
        void* animator;
        irr::scene::ISceneNode* node;
        void* skinMesh;
        irr::scene::ISceneNode* shadowNode;
    };
    union {
        struct {
            int unknown440, unknown444, unknown448;
            ContextRecord contextRecords[2];
        };
        ContextAnimation contextAnimations[2];
    };
    irr::core::array<LevelObject*> photoTargets;
    bool weaponSwitchLocked;
    unsigned char unknown505[3];
    int contextValues[2];
private:
    static PlayerTest* s_player;
};


#endif
