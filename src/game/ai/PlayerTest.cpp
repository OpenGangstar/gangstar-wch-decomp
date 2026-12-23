/*
 * PlayerTest
 *
 * Original file: PlayerTest.cpp
 * Area:          ai
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of PlayerTest.cpp here, in the order they appear in the library.
 */

// Recovered translation-unit SDK and AI startup callbacks.
#if defined(__APPLE__)
// Retail's unit saw Box2D's headers too. These declarations emit nothing, but
// four or more of them ahead of Array.h give array<LevelObject*>::reallocate (0x38590)
// retail's load order.
class b2World;
class b2Joint;
class b2Contact;
class b2BroadPhase;
class b2Island;
class b2StackAllocator;
#endif
#include "../core/Sections.h"
#include "../core/LocalStartupStorage.h"
#include "../world/MapSingleton.h"
#include "../world/GameObjectManager.h"
#include "../missions/WantedLevelManagerSingleton.h"
#include "../core/LocalStartupText.h"
#include "../characters/PlayerTest.h"
#include "../app/Application.h"
#include "../combat/Weapon.h"
#include "../combat/WeaponManager.h"
#include "../hud/CHudManager.h"
#include "../input/CControlManager.h"
#include "NPC.h"
#if defined(__APPLE__)
// Before NPCVehicleEvent.h, as in Vehicle.cpp: ~EvNPCVehicle then stores its own vtable (0x388c0, 0x38af0).
#include "../core/GameEventMethods.h"
#endif
#include "../characters/NPCVehicleEvent.h"
#include "../vehicles/Vehicle.h"
#include "../core/GameEventMethods.h"
#include "../core/Physics.h"
#include "../core/SceneNode.h"
#include "../core/NativeStrings.h"
#include "../core/Quaternion.h"
#include "../core/CameraManager.h"
#include "../core/Lock.h"
#include "../meta/Achievements.h"
#include "../scripting/ScriptManager.h"
#include "../ui/Shop.h"

extern "C" float sqrtf(float);

namespace {
const char carOpenDoor[] = "car_open_door";
const char carEnterLow[] = "car_enter_car_low";
const char carEnterHigh[] = "car_enter_car_hi";
const char carCloseInsideLow[] = "car_close_door_from_inside_low";
const char carCloseInsideHigh[] = "car_close_door_from_inside_hi";
const char carExitLow[] = "car_exit_low";
const char carExitHigh[] = "car_exit_hi";
}

int PlayerTest::getCarAnimName(const char* name, bool left)
{
    if (strcmp(carOpenDoor, name) == 0) {
        if (left)
            return 22;
        return 23;
    }
    if (strcmp(carEnterLow, name) == 0) {
        if (left)
            return 11;
        return 12;
    }
    if (strcmp(carEnterHigh, name) == 0) {
        if (left)
            return 9;
        return 10;
    }
    if (strcmp(carCloseInsideLow, name) == 0) {
        if (left)
            return 3;
        return 4;
    }
    if (strcmp(carCloseInsideHigh, name) == 0) {
        if (left)
            return 1;
        return 2;
    }
    if (strcmp(carExitLow, name) == 0) {
        if (left)
            return 15;
        return 16;
    }
    if (strcmp(carExitHigh, name) == 0) {
        if (left)
            return 13;
        return 14;
    }
    return -1;
}

void PlayerTest::applyDamage(int amount, LevelObject* source, bool bypassArmor)
{
    Application::GetInstance()->GetControlManager()->exitSniping(!ScriptManager::getInstance()->isInCinematic());

    if (damageDisabled)
        return;

#if defined(__APPLE__)
    if ((flags240 & 0x400u) && vehicle) {
        vehicle->applyDamage(amount, source, bypassArmor);
        AchievementManager::s_achievementManager->recordDamage(amount);
    } else {
        int& armor = contextValues[contextWord];
        const int previousArmor = armor;
        if (previousArmor > 0 && !bypassArmor) {
            armor = previousArmor - amount;
            amount -= previousArmor;
            if (amount < 0)
                amount = 0;
        }
        health -= amount;
    }
#else
    if (!(flags240 & 0x400u) || !vehicle) {
        int& armor = contextValues[contextWord];
        const int previousArmor = armor;
        if (previousArmor > 0 && !bypassArmor) {
            armor = previousArmor - amount;
            amount -= previousArmor;
            if (amount < 0)
                amount = 0;
        }
        health -= amount;
    } else {
        vehicle->applyDamage(amount, source, bypassArmor);
        AchievementManager::s_achievementManager->recordDamage(amount);
    }
#endif
}

void PlayerTest::Stop()
{
    Character* character = reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(this));
    character->Character::Stop();
    if (vehicle)
        vehicle->Stop();

    b2Body* body = collisionBody;
    body->linearVelocity.y = 0.0f;
    body->linearVelocity.x = 0.0f;
    collisionBody->angularVelocity = 0.0f;
    _SetTarget(0, false);
}

#include "../missions/Reward.h"

static const unsigned int meshHiddenFlag = 0x800u;
static const unsigned int scriptedMovementFlag = 0x8000u;
static const unsigned int moveToTargetFlag = 0x1000u;

void operator delete(void*) throw();
extern "C" {
static void __tcf_5() __attribute__((used));
}

#include "../ai/AITransitionTables.h"

extern void* __dso_handle;
extern "C" {
int __aeabi_atexit(void*, void (*)(void*), void*);
void* _ZN3irr4core6stringIcNS0_12irrAllocatorIcEEEaSIcEERS4_PKT_(void*, const char*) __attribute__((weak));
}

extern "C" {
static void __tcf_5()
{
    irr::scene::quake3::LocalStringStorage& value = irr::scene::quake3::irrEmptyStringc;
    if (!value.reference && value.array && value.array != WCH_LOCAL_INLINE_BUFFER(value))
        ::operator delete(value.array);
}
}

PlayerTest* PlayerTest::s_player;

PlayerTest* PlayerTest::GetPlayer()
{
    return s_player;
}

LevelObject* PlayerTest::_GetTarget()
{
    return getTarget();
}

int PlayerTest::getMarkerType()
{
    return -1;
}

void PlayerTest::hideMesh()
{
    flags240 |= meshHiddenFlag;
    shadowNode->setVisible(false);
}

void PlayerTest::hideAllAnims()
{
    sceneNode->setVisible(false);
}

void PlayerTest::initMoveTo(const Vehicle* vehicle)
{
    unknown368 = const_cast<Vehicle*>(vehicle);
}

void PlayerTest::richAsCroesus(bool enabled)
{
    richAsCroesusEnabled = enabled;
}

bool PlayerTest::isRichAsCroesus() const
{
    return richAsCroesusEnabled;
}

void PlayerTest::setCash(int value)
{
    if (!richAsCroesusEnabled || cash < value)
        cash = value;
}

int PlayerTest::getAmbientSound() const
{
    switch (contextWord) {
#if defined(__APPLE__)
    // iPad 1.0.0: this case order gives the retail block order.
    case Context1: return 100;
    case Context0: return 101;
#else
    case Context0: return 101;
    case Context1: return 100;
#endif
    default: return -1;
    }
}

void PlayerTest::addCurrentDriftDistance(float distance)
{
    contextRecords[1].data1 += distance;
}

void PlayerTest::addCurrentJumpDistance(float distance)
{
    contextRecords[1].data2 += distance;
}

void PlayerTest::addPhotoTarget(LevelObject* target)
{
    photoTargets.push_back(target);
}

#if defined(__APPLE__)
// The iPad keeps irr::core::array<LevelObject*>::clear() out of line (weak, 0x38808).
// The general array template has no destructor; this is Irrlicht's ~array() body under its mangled name (weak, 0x38838).
extern "C" __attribute__((weak, noinline)) void _ZN3irr4core5arrayIP11LevelObjectNS0_12irrAllocatorIS3_EEED1Ev(irr::core::array<LevelObject*>* self)
{
    if (self->free_when_destroyed)
        ::operator delete(self->data);
}
void PlayerTest::clearPhotoTargets()
{
    photoTargets.clear();
}
#else
void PlayerTest::clearPhotoTargets()
{
    ::operator delete(photoTargets.data);
    photoTargets.used = 0;
    photoTargets.allocated = 0;
    photoTargets.data = 0;
    photoTargets.is_sorted = true;
}
#endif

void PlayerTest::setClosestShop(Shop* shop)
{
    if (closestShop && closestShop != shop)
        closestShop->trigger(false);
    closestShop = shop;
}

void PlayerTest::playCurAnimFromStart()
{
    Character* character = reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(this));
    character->resetAnimation();
}

Vehicle* PlayerTest::getVehicle() const
{
    if (ScriptManager::getInstance()->isInCinematic() && !vehicleVisibleInCinematic &&
        !ScriptManager::getInstance()->areBlockingCommandsSkipped())
        return 0;
    return vehicle;
}

void PlayerTest::toggleLock()
{
    if (targetLocked) {
        _SetTarget(0, true);
    } else {
        lockRequested = !lockRequested;
        lockUpdatePending = false;
    }
}

void PlayerTest::addCash(int amount, int maximum)
{
    if (richAsCroesusEnabled && amount <= 0)
        return;
    Application::GetInstance()->GetHudManager()->reward->setMessage(amount, maximum);
    cash += amount;
}

void PlayerTest::lockSwitchWeapon()
{
    weaponSwitchLocked = true;
}

void PlayerTest::unlockSwitchWeapon()
{
    weaponSwitchLocked = false;
}

void PlayerTest::runToLocation(const irr::core::vector3d<float>& point)
{
    SavePositionInterface* position = this;
    if (!position->isDead()) {
        flags240 |= scriptedMovementFlag;
        Character* character = reinterpret_cast<Character*>(position);
        character->setDestination(point, 100);
        character->Character::runToLocation(point);
    }
}

void PlayerTest::walkToLocation(const irr::core::vector3d<float>& point)
{
    SavePositionInterface* position = this;
    if (!position->isDead()) {
        flags240 |= scriptedMovementFlag;
        Character* character = reinterpret_cast<Character*>(position);
        character->setDestination(point, 100);
        character->Character::walkToLocation(point);
    }
}

void PlayerTest::onTargetCancelled()
{
    Stop();
    CameraManager::getInstance()->setTouchScreenInputs(true);
    unknown368 = 0;
    flags240 &= ~moveToTargetFlag;
}

void PlayerTest::showMesh()
{
    flags240 &= ~meshHiddenFlag;
    shadowNode->setVisible(true);
}

void PlayerTest::resumeAttacking()
{
    attackState = 1;
    flags240 &= ~0x200u;
}

void PlayerTest::switchWeapon(bool unarmed)
{
    if (weaponSwitchLocked)
        return;

    Application* app = Application::GetInstance();
    if (unarmed)
        app->GetHudManager()->switchWeapon(0);
    else
        app->GetHudManager()->switchWeapon();

    app->GetWeaponManager()->getCurrentWeapon();
    // The partial PlayerTest layout uses SavePositionInterface for its Character base.
    Character* character = reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(this));
    character->switchWeapon();
    LevelObject* currentTarget = getTarget();
    if (currentTarget && LevelObject::s_type[currentTarget->getObjectType()] == 5)
        static_cast<NPC*>(currentTarget)->notifyTargeted(true, character);
    static_cast<SavePrimaryInterface*>(this)->getWeapon()->show();
}

Weapon* PlayerTest::getWeapon() const
{
    return Application::GetInstance()->GetWeaponManager()->getCurrentWeapon();
}

void PlayerTest::jumpFinished()
{
    const int distance = contextRecords[1].data2 / 100;
    if (distance > 0)
        AchievementManager::s_achievementManager->recordJump(distance);
    contextRecords[1].data2 = 0;
}

void PlayerTest::driftFinished()
{
    const int distance = contextRecords[1].data1 / 100;
    if (distance > 0)
        AchievementManager::s_achievementManager->recordDrift(distance);
    contextRecords[1].data1 = 0;
}

void PlayerTest::addDistanceDriven(float distance)
{
    contextRecords[1].data0 += distance;
    if (contextRecords[1].data0 >= 100000) {
        contextRecords[1].data0 = 0;
        AchievementManager::s_achievementManager->recordKmDriven();
    }
}

bool PlayerTest::isFacingTarget()
{
    LevelObject* target = _GetTarget();
    irr::core::vector3d<float> direction = target->GetPosition() - GetPosition();
    direction.Z = 0.0f;
    direction.normalize();

    irr::core::vector3d<float> front = GetFront();
    front.Z = 0.0f;
    front.normalize();
    return front.dotProduct(direction) > 0.9f;
}

void PlayerTest::UpdateSceneNode()
{
    if (_GetTarget())
        isFacingTarget();

    SavePositionInterface* position = this;
    Character* character = reinterpret_cast<Character*>(position);
    character->updatePosition(position->GetRotation());
}

void PlayerTest::ResetPlayerTest(bool)
{
    Character* character = reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(this));
    const irr::core::vector3d<float> front = character->GetFront();
    facing.x = front.X;
    facing.y = front.Y;
    facing.z = front.Z;
    character->setCameraOffset(irr::core::vector3d<float>(0.0f, 1.0f, 0.0f));
    character->setAnimation(165, 1.0f, false, false, false);
    character->resetCollisions();
}

void PlayerTest::finishedStopDriving()
{
    CControlManager* controls = Application::GetInstance()->GetControlManager();
    unknown324 = 0;
    if (!ScriptManager::getInstance()->isInCinematic()) {
        if (unknown372 == 16) {
            Character* character = reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(this));
            CameraManager::getInstance()->enterMode(0, character, 0.0f, 1);
        }
        CameraManager::getInstance()->setTouchScreenInputs(true);
    }

    controls->exitCar(!(flags240 & 0x400u) && !ScriptManager::getInstance()->isInCinematic());
    if (!ScriptManager::getInstance()->isInCinematic())
        controls->unlock();

    static_cast<SavePrimaryInterface*>(this)->getWeapon()->show();
    if (vehicle && vehicle->immobilized)
        vehicle->mobilize();
    static_cast<SavePrimaryInterface*>(this)->setVehicle(0);
    vehicleVisibleInCinematic = true;
    unknown372 = 0;
}

void PlayerTest::setVehicle(Vehicle* value)
{
    Character* character = reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(this));
    character->Character::setVehicle(value);
    if (!value)
        return;

    if (unknown316 != value) {
        GameObjectManager* manager = GameObjectManager::s_gom;
        manager->RemoveGameObjectOfType(vehicle->getSpawnType());
        GameObjectManager::s_gom->AddGameObjectOfType(11);
        vehicle->setSpawnType(11);
    }
    setLastUsedVehicle(value);
}

void PlayerTest::SetSpeed()
{
#if defined(__APPLE__)
    // The iPad computes the length in double precision.
    const double x = collisionBody->linearVelocity.x;
    const double y = collisionBody->linearVelocity.y;
    speed = sqrt(x * x + y * y);
#else
    const float x = collisionBody->linearVelocity.x;
    const float y = collisionBody->linearVelocity.y;
    speed = sqrtf(x * x + y * y);
#endif
}

void PlayerTest::setLastUsedVehicle(Vehicle* replacement)
{
    Vehicle* previous = static_cast<Vehicle*>(unknown316);
    if (previous && (previous->flags344 & 0x10000u))
        previous->rent(false);
    unknown316 = replacement;
}

void PlayerTest::justStoleCar(Vehicle* car)
{
    if (!car)
        return;
    if (!car->getHasBeenStolen() && !car->getName() && !(car->flags344 & 0x10000u)) {
        AchievementManager* achievements = AchievementManager::s_achievementManager;
        achievements->recordCarStolen(car->getUniqueId());
    }
    car->setHasBeenStolen();
    car->resetPreviousPos();
}

extern "C" void _ZN10PlayerTest15onTargetReachedEv(PlayerTest* self)
{
    self->combatMode = false;
    self->getWeapon()->hide();
    self->justStoleCar(static_cast<Vehicle*>(self->unknown368));
    self->unknown368 = 0;
    self->unknown372 = 1;
    self->flags240 &= ~0x1000u;
}


void PlayerTest::subCash(int amount)
{
    if (richAsCroesusEnabled && amount >= 0)
        return;
    cash -= amount;
    AchievementManager::s_achievementManager->recordCashSpent(amount);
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
        __aeabi_atexit(0, reinterpret_cast<void (*)(void*)>(__tcf_5), &__dso_handle);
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
static void _GLOBAL__I__ZN10PlayerTest10switchAnimEv() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN10PlayerTest10switchAnimEv;
static void _GLOBAL__I__ZN10PlayerTest10switchAnimEv()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}

#if !defined(__APPLE__)
inline EvNPCVehicle::~EvNPCVehicle()
{
}
#endif

void PlayerTest::stopMoving(bool fast)
{
    const float speed = fast ? 2.0f : 1.0f;
    if (static_cast<int>(flags240 << 29) < 0) {
        setAnim(reinterpret_cast<Character*>(&static_cast<SavePositionInterface&>(*this))->getSpecificAnimation(198), false, true, false, speed);
    } else if (static_cast<int>(flags240 << 30) < 0) {
        setAnim(reinterpret_cast<Character*>(&static_cast<SavePositionInterface&>(*this))->getSpecificAnimation(212), false, true, false, speed);
    }

    // Use the same movement-mode update as Character::Stop.
    const int upperFlags = static_cast<int>(flags240) >> 8;
    const unsigned int preservedFlags = static_cast<unsigned int>(upperFlags) << 8;
    flags240 = preservedFlags | 1u;
}

#if defined(__APPLE__)
#define kTargetCameraBlend 0.6f
#else
#define kTargetCameraBlend 0.3f
#endif
void PlayerTest::_SetTarget(LevelObject* replacement, bool changeCamera)
{
    if (target && LevelObject::s_type[target->getObjectType()] == 5) {
        Character* character = reinterpret_cast<Character*>(&static_cast<SavePositionInterface&>(*this));
        static_cast<NPC*>(target)->notifyTargeted(false, character);
    }

    target = replacement;
    if (!replacement) {
        targetLocked = false;
        lockRequested = false;
        if (CameraManager::getInstance()->getMode() == 1 ||
            (changeCamera && !(flags240 & 0xfeu))) {
            CameraManager* camera = CameraManager::getInstance();
            Character* character = reinterpret_cast<Character*>(&static_cast<SavePositionInterface&>(*this));
            camera->enterMode(0, character, kTargetCameraBlend, 0);
        }
    } else {
        targetLocked = true;
        lockUpdatePending = false;
        if (LevelObject::s_type[replacement->getObjectType()] == 5)
            static_cast<NPC*>(replacement)->notifyTargeted(
                true, reinterpret_cast<Character*>(&static_cast<SavePositionInterface&>(*this)));
        Character* character = reinterpret_cast<Character*>(&static_cast<SavePositionInterface&>(*this));
        if (changeCamera)
            CameraManager::getInstance()->enterMode(1, character, kTargetCameraBlend, 0);
        character->goToCombatIdle();
    }
    Lock::getInstance()->setTarget(target);
}

void operator delete(void*) throw();
namespace irr { namespace core {
template<> class array<NPC*, irrAllocator<NPC*> > {
public:
    array():data(0),allocated(0),used(0),free_when_destroyed(true),is_sorted(true),unknown16(1) {}
    NPC** data;
    unsigned int allocated;
    unsigned int used;
    bool free_when_destroyed;
    bool is_sorted;
    unsigned int unknown16;
#if defined(__APPLE__)
    // iPad 1.0.0: Irrlicht's own bodies, which -Os keeps out of line (weak
    // copies at 0x38888 and 0x38858).
    // The destructor (D1, the one getAttackableTarget calls) is defined below under its mangled name.
    ~array();
    __attribute__((noinline)) void clear() { ::operator delete(data); data = 0; used = 0; allocated = 0; is_sorted = true; }
#else
    ~array() { if (free_when_destroyed) { is_sorted = true; allocated = 0; used = 0; data = 0; ::operator delete(data); } }
#endif
    NPC*& operator[](unsigned int index) { return data[index]; }
    unsigned int size() const { return used; }
#if !defined(__APPLE__)
    void clear() { ::operator delete(data); }
#endif
    void push_back(NPC* const& value) __attribute__((weak));
#if defined(__APPLE__)
    void reallocate(unsigned int new_size) __attribute__((weak));
#endif
};
} }
#if defined(__APPLE__)
// Written as a member, GCC builds D1 as a 16-byte call to D2; retail's D1 (0x38888) holds the body itself.
// The array read through its storage: these declarations also settle the operand order in reallocate (0x386cc).
struct NpcListStorage { NPC** data; unsigned int allocated; unsigned int used; bool free_when_destroyed; };
extern "C" __attribute__((weak)) void _ZN3irr4core5arrayIP3NPCNS0_12irrAllocatorIS3_EEED1Ev(NpcListStorage* self)
{
    if (self->free_when_destroyed)
        ::operator delete(self->data);
}
#endif

namespace irr { namespace core {
#if defined(__APPLE__)
// iPad 1.0.0: the same fork bodies as Array.h's generic ones (reallocate 0x386cc, push_back 0x38788).
inline void array<NPC*, irrAllocator<NPC*> >::reallocate(unsigned int new_size)
{
    int granularity = (int)unknown16;
    // Unsigned remainder and division: the iPad calls __umodsi3 and __udivsi3.
    if (granularity > 1 && new_size % granularity != 0)
        new_size = (new_size / granularity + 1) * granularity;
    if (allocated == new_size)
        return;
    NPC** old_data = data;
    data = static_cast<NPC**>(::operator new(new_size * sizeof(NPC*), irr::DefaultMemHint));
    allocated = new_size;
    int end = used < new_size ? used : new_size;
    for (int i = 0; i < end; ++i)
        arrayConstruct(&data[i], old_data[i]);
    if (used > allocated)
        used = allocated;
    ::operator delete(old_data);
}

inline void array<NPC*, irrAllocator<NPC*> >::push_back(NPC* const& element)
{
    if (used + 1 > allocated) {
        NPC* e(element);
        reallocate(used * 2 + 1);
        arrayConstruct(&data[used++], e);
    } else {
        arrayConstruct(&data[used++], element);
    }
    is_sorted = false;
}
#endif
} }
extern "C" bool _ZN3NPC12isTargetableEv(NPC*) __attribute__((weak));
LevelObject* PlayerTest::getAttackableTarget(LevelObject* source, Weapon* weapon, LevelObject* fallback)
{
#if !defined(__APPLE__)
    LevelObject* best = 0;
#endif
    bool melee = weapon->getWeaponType() == 0;
    irr::core::array<NPC*> candidates;
    for (LevelObject* object = GameObjectManager::s_gom->GetFirst(0); object; object = object->next) {
        if (LevelObject::s_type[object->getObjectType()] != 5)
            continue;
        NPC* npc = static_cast<NPC*>(object);
        if (!_ZN3NPC12isTargetableEv(npc))
            continue;
        if (!npc->isVisibleOnScreen())
            continue;
        if (npc->isHostileTo(source) || melee)
            candidates.push_back(npc);
    }
    float range = float(weapon->getRange());
    if (melee)
        range += range;
    range *= range;
    irr::core::vector3d<float> position = source->GetPosition();
#if defined(__APPLE__)
    // `i` is declared before bestScore and best: GCC orders the loop's PHI copies by declaration, and only
    // with i's zero first does `best` rank below `source` for a register (retail r8 against r6).
    int i = 0;
    float bestScore = 0.0f;
    LevelObject* best = 0;
    for (; (unsigned int)i < candidates.size(); ++i) {
#else
    float bestScore = 0.0f;
    for (int i = 0; (unsigned int)i < candidates.size(); ++i) {
#endif
        irr::core::vector3d<float> targetPosition = candidates[i]->GetPosition();
        float distanceSq = position.getDistanceFromSQ(targetPosition);
        if (melee && distanceSq > range)
            continue;
        irr::core::vector3d<float> direction = targetPosition - position;
        irr::core::vector3d<float> normal = direction.normalize();
        irr::core::vector3d<float> front;
        front = source->GetFront();
        float factor = 1.0f;
        if (candidates[i]->category428 == 1)
            factor = 0.6f;
        float score = normal.dotProduct(front) * (1.0f - distanceSq / range) * factor;
        if (!best || score > bestScore) {
            best = candidates[i];
            bestScore = score;
        }
    }
    candidates.clear();
    if (!best)
        best = fallback;
    return best;
}

void PlayerTest::acquireTarget()
{
    Weapon* weapon = Application::GetInstance()->GetWeaponManager()->getCurrentWeapon();
    if (target)
        return;
    LevelObject* replacement = getAttackableTarget(reinterpret_cast<LevelObject*>(static_cast<SavePositionInterface*>(this)), weapon, 0);
    if (replacement && replacement != target) {
        _SetTarget(replacement, true);
        lockRequested = true;
    }
}

#include "../characters/PlayerEvent.h"
#include "../core/EventManager.h"
#include "../audio/SoundManager.h"
void PlayerTest::startDriving()
{
    SoundManager::getInstance()->stop(PlayerTest::GetPlayer()->getAmbientSound(), -1, 0);
    static_cast<SavePrimaryInterface*>(this)->setVehicle(static_cast<Vehicle*>(unknown312));
    Application::GetInstance()->GetEventManager()->raise(EvPlayer(9));
    vehicle->startDriving();
    hideMesh();
    CameraManager::getInstance()->setTouchScreenInputs(true);
    ScriptManager::getInstance()->playerDrives(static_cast<Vehicle*>(unknown312));
}

#include "../characters/PlayerEvent.h"
#include "../core/EventManager.h"
bool PlayerTest::shoot(float elapsed, bool pressed)
{
    Character* character = reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(this));
    if (character->Character::shoot(elapsed, pressed)) {
        Application::GetInstance()->GetEventManager()->raise(EvPlayer(2));
        return true;
    }
    return false;
}

extern "C" long lrand48();
#if defined(__APPLE__)
// The iPad calls the C library's rand(); Android's rand() is lrand48().
extern "C" int rand();
#define lrand48 rand
#endif
extern "C" bool _ZN9Character21switchCombatAnimationEv(Character* character);
namespace {
// Reconstructed inline test of movement-flag bit 19; claims no retail symbol.
inline bool hasDriverEjectFlag(const PlayerTest* player)
{
    return static_cast<int>(player->flags240 << 12) < 0;
}
}
void PlayerTest::switchAnim()
{
    if (nextAnimation != -1) {
        static_cast<SavePositionInterface*>(this)->setAnimation(nextAnimation, 1.0f, true, true, false);
        nextAnimation = -1;
        return;
    }
    Character* character = reinterpret_cast<Character*>(&static_cast<SavePositionInterface&>(*this));
    if (_ZN9Character21switchCombatAnimationEv(character))
        return;
#if defined(__APPLE__)
    // iPad 1.0.0 block order follows this case order; sounds go through unknown316fc.
    switch (currentAnimation) {
    case 190: case 193: case 198: case 204: case 207: case 212:
        static_cast<SavePositionInterface*>(this)->setAnimation(character->getSpecificAnimation(165), 1.0f, true, false, false);
        if (combatMode || targetLocked)
            character->ready(1.0f);
        break;
    case 54: case 58: case 63: case 96:
        if (combatMode)
            character->ready(1.0f);
        else
            static_cast<SavePositionInterface*>(this)->setAnimation(character->getSpecificAnimation(165), 1.0f, true, false, false);
        break;
    case 22: case 23:
        if (static_cast<Vehicle*>(unknown312)->getDriver()) {
            unknown372 = 12;
            break;
        }
    case 26: case 28:
        unknown372 = 3;
        break;
    case 9: case 10: case 11: case 12:
        if (unknown312) {
            bool left = static_cast<Vehicle*>(unknown312)->isLeftDoor(reinterpret_cast<irr::scene::ISceneNode*>(unknown324));
            if (!static_cast<Vehicle*>(unknown312)->isDoorClosed(left))
                static_cast<Vehicle*>(unknown312)->closeDoor(left);
            setAnim(getCarAnimName(static_cast<Vehicle*>(unknown312)->getCloseDoorAnim(), left), false, false, false, 1.0f);
            animationSpeed = static_cast<Vehicle*>(unknown312)->doorAnimationScale;
            if (!ScriptManager::getInstance()->isInCinematic()) {
                left = !left;
                if (static_cast<Vehicle*>(unknown312)->isDoorOpened(left))
                    static_cast<Vehicle*>(unknown312)->closeDoor(left);
            }
        }
        break;
    case 1: case 2: case 3: case 4:
        if (hasDriverEjectFlag(this)) {
            switch (lrand48() % 3) {
            case 0:
                SoundManager::getInstance()->unknown316fc(89, false, 0, true);
                break;
            case 1:
                SoundManager::getInstance()->unknown316fc(81, false, 0, true);
                break;
            case 2:
                SoundManager::getInstance()->unknown316fc(70, false, 0, true);
                break;
            }
            static_cast<Vehicle*>(unknown312)->openDoorFromInside(true);
            Vehicle* car = static_cast<Vehicle*>(unknown312);
            car->getDriver()->setAnimation(car->getLeftEjectAnimation(), 1.0f, false, true, false);
            flags240 &= ~0x80000u;
            unknown372 = 13;
        } else {
            unknown372 = 5;
            static_cast<SavePositionInterface*>(this)->setAnimation(static_cast<Vehicle*>(unknown312)->getSeatedAnimation(), 1.0f, false, false, false);
        }
        break;
    case 13: case 15: {
        unknown372 = 7;
        irr::core::quaternion rotation;
        const irr::core::vector3d<float>& up = irr::core::vector3d<float>(0, 0, 1);
        const irr::core::matrix4& matrix = sceneNode->getAbsoluteTransformation();
        rotation.rotationFromTo(up, matrixZAxis(matrix));
        static_cast<SavePositionInterface*>(this)->SetRotation(rotation * static_cast<SavePositionInterface*>(this)->GetRotation());
        static_cast<SavePositionInterface*>(this)->setAnimation(character->getSpecificAnimation(165), 1.0f, true, false, false);
        break;
    }
    case 14: case 16: {
        unknown372 = 7;
        irr::core::quaternion rotation;
        const irr::core::vector3d<float>& up = irr::core::vector3d<float>(0, 0, 1);
        const irr::core::matrix4& matrix = sceneNode->getAbsoluteTransformation();
        rotation.rotationFromTo(up, matrixZAxis(matrix));
        static_cast<SavePositionInterface*>(this)->SetRotation(rotation * static_cast<SavePositionInterface*>(this)->GetRotation());
        static_cast<SavePositionInterface*>(this)->setAnimation(character->getSpecificAnimation(165), 1.0f, true, false, false);
        break;
    }
    case 7: case 8: {
        irr::core::quaternion rotation;
        const irr::core::vector3d<float>& up = irr::core::vector3d<float>(0, 0, 1);
        const irr::core::matrix4& matrix = sceneNode->getAbsoluteTransformation();
        rotation.rotationFromTo(up, matrixZAxis(matrix));
        static_cast<SavePositionInterface*>(this)->SetRotation(rotation * static_cast<SavePositionInterface*>(this)->GetRotation());
        unknown372 = 11;
        static_cast<SavePositionInterface*>(this)->setAnimation(-1, 1.0f, false, false, false);
        break;
    }
    case 30: case 31: case 32: case 33:
        unknown372 = 16;
        static_cast<SavePositionInterface*>(this)->setAnimation(-1, 1.0f, false, false, false);
        break;
    case 17: case 18: case 19: case 20: case 21:
        static_cast<SavePositionInterface*>(this)->setAnimation(-1, 1.0f, false, false, false);
        break;
    }
#else
    switch (currentAnimation) {
    case 1: case 2: case 3: case 4:
        if (hasDriverEjectFlag(this)) {
            switch (lrand48() % 3) {
            case 0: {
                SoundManager* sound = SoundManager::getInstance();
                sound->unknown140 = true;
                sound->playEx(89, 0, false, 1.0f, 0, true, 1.0f, 0);
                sound->unknown140 = false;
                break;
            }
            case 1: {
                SoundManager* sound = SoundManager::getInstance();
                sound->unknown140 = true;
                sound->playEx(81, 0, false, 1.0f, 0, true, 1.0f, 0);
                sound->unknown140 = false;
                break;
            }
            case 2: {
                SoundManager* sound = SoundManager::getInstance();
                sound->unknown140 = true;
                sound->playEx(70, 0, false, 1.0f, 0, true, 1.0f, 0);
                sound->unknown140 = false;
                break;
            }
            }
            static_cast<Vehicle*>(unknown312)->openDoorFromInside(true);
            Vehicle* car = static_cast<Vehicle*>(unknown312);
            car->getDriver()->setAnimation(car->getLeftEjectAnimation(), 1.0f, false, true, false);
            flags240 &= ~0x80000u;
            unknown372 = 13;
        } else {
            unknown372 = 5;
            static_cast<SavePositionInterface*>(this)->setAnimation(static_cast<Vehicle*>(unknown312)->getSeatedAnimation(), 1.0f, false, false, false);
        }
        break;
    case 9: case 10: case 11: case 12:
        if (unknown312) {
            bool left = static_cast<Vehicle*>(unknown312)->isLeftDoor(reinterpret_cast<irr::scene::ISceneNode*>(unknown324));
            if (!static_cast<Vehicle*>(unknown312)->isDoorClosed(left))
                static_cast<Vehicle*>(unknown312)->closeDoor(left);
            setAnim(getCarAnimName(static_cast<Vehicle*>(unknown312)->getCloseDoorAnim(), left), false, false, false, 1.0f);
            animationSpeed = static_cast<Vehicle*>(unknown312)->doorAnimationScale;
            if (!ScriptManager::getInstance()->isInCinematic()) {
                left = !left;
                if (static_cast<Vehicle*>(unknown312)->isDoorOpened(left))
                    static_cast<Vehicle*>(unknown312)->closeDoor(left);
            }
        }
        break;
    case 13: case 15: {
        unknown372 = 7;
        irr::core::quaternion rotation;
        const irr::core::vector3d<float>& up = irr::core::vector3d<float>(0, 0, 1);
        const irr::core::matrix4& matrix = sceneNode->getAbsoluteTransformation();
        rotation.rotationFromTo(up, irr::core::vector3d<float>(matrix[8], matrix[9], matrix[10]));
        static_cast<SavePositionInterface*>(this)->SetRotation(rotation * static_cast<SavePositionInterface*>(this)->GetRotation());
        static_cast<SavePositionInterface*>(this)->setAnimation(character->getSpecificAnimation(165), 1.0f, true, false, false);
        break;
    }
    case 14: case 16: {
        unknown372 = 7;
        irr::core::quaternion rotation;
        const irr::core::vector3d<float>& up = irr::core::vector3d<float>(0, 0, 1);
        const irr::core::matrix4& matrix = sceneNode->getAbsoluteTransformation();
        rotation.rotationFromTo(up, irr::core::vector3d<float>(matrix[8], matrix[9], matrix[10]));
        static_cast<SavePositionInterface*>(this)->SetRotation(rotation * static_cast<SavePositionInterface*>(this)->GetRotation());
        static_cast<SavePositionInterface*>(this)->setAnimation(character->getSpecificAnimation(165), 1.0f, true, false, false);
        break;
    }
    case 7: case 8: {
        irr::core::quaternion rotation;
        const irr::core::vector3d<float>& up = irr::core::vector3d<float>(0, 0, 1);
        const irr::core::matrix4& matrix = sceneNode->getAbsoluteTransformation();
        rotation.rotationFromTo(up, irr::core::vector3d<float>(matrix[8], matrix[9], matrix[10]));
        static_cast<SavePositionInterface*>(this)->SetRotation(rotation * static_cast<SavePositionInterface*>(this)->GetRotation());
        unknown372 = 11;
        static_cast<SavePositionInterface*>(this)->setAnimation(-1, 1.0f, false, false, false);
        break;
    }
    case 30: case 31: case 32: case 33:
        unknown372 = 16;
    case 17: case 18: case 19: case 20: case 21:
        static_cast<SavePositionInterface*>(this)->setAnimation(-1, 1.0f, false, false, false);
        break;
    case 22: case 23:
        if (static_cast<Vehicle*>(unknown312)->getDriver()) {
            unknown372 = 12;
            break;
        }
    case 26: case 28:
        unknown372 = 3;
        break;
    case 54: case 58: case 63: case 96:
        if (combatMode)
            character->ready(1.0f);
        else
            static_cast<SavePositionInterface*>(this)->setAnimation(character->getSpecificAnimation(165), 1.0f, true, false, false);
        break;
    case 190: case 193: case 198: case 204: case 207: case 212:
        static_cast<SavePositionInterface*>(this)->setAnimation(character->getSpecificAnimation(165), 1.0f, true, false, false);
        if (combatMode || targetLocked)
            character->ready(1.0f);
        break;
    }
#endif
    flags240 &= ~0x200u;
}

#include "../characters/PlayerEvent.h"
#include "../core/EventManager.h"
#include "../audio/SoundManager.h"
#include "../rendering/GS3DStuff.h"
extern "C" bool _ZN9Character18isCurrentAnimationEi(Character*, int);
extern "C" int _ZN9Character20getSpecificAnimationEi(Character*, int);
#if defined(__APPLE__)
#define WCH_IPAD_OR(ipad, android) ipad
#else
#define WCH_IPAD_OR(ipad, android) android
#endif
// Vehicle::entryAnimationScale/doorAnimationScale/leftDoor/immobilized are private;
// read them through a layout view.
struct PlayerCarInteractionVehicleView {
    unsigned char pad0[WCH_IPAD_OR(332, 308)];
    float entryAnimationScale;
    float doorAnimationScale;
    irr::scene::ISceneNode* leftDoor;
    unsigned char pad320[WCH_IPAD_OR(678, 686)];
    bool immobilized;
};
// Character::animationSpeed is private; write it through a PlayerTest layout view
// (Character subobject at +4).
struct PlayerCarInteractionAnimationView {
    unsigned char pad0[WCH_IPAD_OR(172, 148)];
    float animationSpeed;
};
extern "C" void _ZN9Character16removeCollisionsEv(Character*);
// Character::facing is stored as a SaveVector3; assign it as a vector3d through a
// PlayerTest layout view (Character subobject at +4).
struct PlayerCarInteractionFacingView {
    unsigned char pad0[WCH_IPAD_OR(84, 60)];
    irr::core::vector3d<float> facing;
    unsigned char pad72[120];
    Vehicle* vehicle;
};
#if defined(__APPLE__)
// iPad only, name unknown (0x33090, called by the vehicle code): false while the player
// is in a vehicle or taking part in an enter or leave sequence that blocks it.
bool unknown33090(PlayerTest& player)
{
    Character* character;
    if (player.getVehicle())
        goto check;
    if (!player.unknown372)
        goto allowed;
check:
    if (player.unknown372 != 5)
        return false;
    character = reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(&player));
    if (!_ZN9Character18isCurrentAnimationEi(character, 15))
        goto allowed;
    if (!(_ZN9Character18isCurrentAnimationEi(character, 13) ||
        _ZN9Character18isCurrentAnimationEi(character, 16) ||
        _ZN9Character18isCurrentAnimationEi(character, 14) ||
        _ZN9Character18isCurrentAnimationEi(character, 30) ||
        _ZN9Character18isCurrentAnimationEi(character, 31) ||
        _ZN9Character18isCurrentAnimationEi(character, 32) ||
        _ZN9Character18isCurrentAnimationEi(character, 33) ||
        _ZN9Character18isCurrentAnimationEi(character, 7) ||
        _ZN9Character18isCurrentAnimationEi(character, 8) ||
        _ZN9Character18isCurrentAnimationEi(character, 164)))
        return !player.vehicleVisibleInCinematic;
allowed:
    return true;
}
#endif
#if defined(__APPLE__)
// iPad 1.0.0 (0x34f2c): sounds use the flagged play helper, entering a car skips to
// a weapon usable from the vehicle, and the finished states share one case body.
extern "C" void _ZN10PlayerTest20updateCarInteractionEv(PlayerTest* self)
{
    CControlManager* controls = Application::GetInstance()->GetControlManager();
    switch (self->unknown372) {
    case 1: {
        Application::GetInstance()->GetControlManager()->lock();
        Character* character = reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(self));
        _ZN9Character16removeCollisionsEv(character);
        static_cast<Vehicle*>(self->unknown312)->immobilize();
        bool left = static_cast<Vehicle*>(self->unknown312)->isLeftDoor(reinterpret_cast<irr::scene::ISceneNode*>(self->unknown324));
        if (static_cast<Vehicle*>(self->unknown312)->isDoorOpened(left)) {
            self->unknown372 = 3;
        } else {
            static_cast<SavePositionInterface*>(self)->SetPosition(reinterpret_cast<irr::scene::ISceneNode*>(self->unknown324)->getAbsolutePosition());
            self->setAnim(self->getCarAnimName(carOpenDoor, left), false, false, false, 1.0f);
            reinterpret_cast<PlayerCarInteractionAnimationView*>(self)->animationSpeed = reinterpret_cast<PlayerCarInteractionVehicleView*>(self->unknown312)->entryAnimationScale;
            GS3DStuff::s_vehicle = static_cast<Vehicle*>(self->unknown312);
            static_cast<Vehicle*>(self->unknown312)->openDoor(left);
            self->unknown372 = 2;
        }
        break;
    }
    case 3:
        self->setAnim(self->getCarAnimName(static_cast<Vehicle*>(self->unknown312)->getEnterAnim(), static_cast<Vehicle*>(self->unknown312)->isLeftDoor(reinterpret_cast<irr::scene::ISceneNode*>(self->unknown324))), false, true, false, 1.0f);
        reinterpret_cast<PlayerCarInteractionAnimationView*>(self)->animationSpeed = reinterpret_cast<PlayerCarInteractionVehicleView*>(self->unknown312)->entryAnimationScale;
        self->unknown372 = 4;
        break;
    case 12: {
        Vehicle* car = static_cast<Vehicle*>(self->unknown312);
        if (car->getDriver()->GetMetatype() == 49)
            Application::GetInstance()->GetEventManager()->raise(EvPlayer(8));
        bool left = static_cast<Vehicle*>(self->unknown312)->isLeftDoor(reinterpret_cast<irr::scene::ISceneNode*>(self->unknown324));
        if (left) {
            self->setAnimation(static_cast<Vehicle*>(self->unknown312)->getLeftThrowAnimation(), 1.0f, false, true, false);
            static_cast<Vehicle*>(self->unknown312)->getDriver()->setAnimation(static_cast<Vehicle*>(self->unknown312)->getLeftThrownAnimation(), 1.0f, false, true, false);
            switch (lrand48() % 3) {
            case 0: SoundManager::getInstance()->unknown316fc(89, false, 0, true); break;
            case 1: SoundManager::getInstance()->unknown316fc(81, false, 0, true); break;
            case 2: SoundManager::getInstance()->unknown316fc(70, false, 0, true); break;
            }
            self->unknown372 = 13;
        } else {
            self->setAnimation(_ZN9Character20getSpecificAnimationEi(reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(self)), 165), 1.0f, true, false, false);
            self->flags240 |= 0x80000u;
            self->unknown372 = 3;
        }
        break;
    }
    case 5: {
        controls->enterCar(!ScriptManager::getInstance()->isInCinematic());
        controls->unlock();
        static_cast<SavePositionInterface*>(self)->setAnimation(-1, 1.0f, false, false, false);
        self->unknown372 = 0;
        self->flags240 |= 0x400u;
        self->setVehicle(self->vehicle);
        Character* character = reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(self));
        self->vehicle->setDriver(character);
        _ZN9Character16removeCollisionsEv(character);
        if (reinterpret_cast<PlayerCarInteractionVehicleView*>(self->vehicle)->immobilized)
            self->vehicle->mobilize();
        // iPad: skips to the next weapon until one works from the vehicle.
        for (int tries = 0; !Application::GetInstance()->GetWeaponManager()->isWeaponUsableFromVehicle(self->getWeapon()->getWeaponType()); ++tries) {
            Application::GetInstance()->GetHudManager()->switchWeapon();
            if (tries > 10 && (self->getWeapon()->getWeaponType() == 0 || tries > 21))
                break;
        }
        controls->unknown4ccfc(true);
        break;
    }
    case 6: {
        self->vehicle->immobilize();
        Vehicle* car = self->vehicle;
        bool left = car->isLeftDoor(car->getNearestDoorDummy(static_cast<SavePositionInterface*>(self)->GetPosition()));
        if (!ScriptManager::getInstance()->isInCinematic()) {
            CameraManager::getInstance()->goToSide(left);
            CameraManager::getInstance()->setTouchScreenInputs(false);
        }
        self->vehicle->openDoorFromInside(left);
        static_cast<SavePositionInterface*>(self)->setAnimation(self->getCarAnimName(self->vehicle->getExitAnim(), left), reinterpret_cast<PlayerCarInteractionVehicleView*>(self->vehicle)->doorAnimationScale, false, true, false);
        self->_SetTarget(0, !ScriptManager::getInstance()->isInCinematic());
        self->unknown372 = 8;
        break;
    }
    case 8: {
        Character* character = reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(self));
        if (!_ZN9Character18isCurrentAnimationEi(character, 15) && !_ZN9Character18isCurrentAnimationEi(character, 13)
            && !_ZN9Character18isCurrentAnimationEi(character, 16) && !_ZN9Character18isCurrentAnimationEi(character, 14))
            self->unknown372 = 7;
        break;
    }
    case 9: {
        self->SetPosition(reinterpret_cast<PlayerCarInteractionVehicleView*>(self->vehicle)->leftDoor->getAbsolutePosition());
        Character* character = reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(self));
        self->collisionBody->SetXForm(b2Vec2(character->GetPosition().X / 100.0f, character->GetPosition().Y / 100.0f), 0.0f);
        if (!ScriptManager::getInstance()->isInCinematic()) {
            CameraManager::getInstance()->enterMode(0, character, 0.0f, 1);
            CameraManager::getInstance()->setTouchScreenInputs(false);
        }
        self->vehicle->openDoorFromInside(true);
        reinterpret_cast<PlayerCarInteractionFacingView*>(self)->facing = -self->vehicle->GetRight();
        character->setAnimation(7, reinterpret_cast<PlayerCarInteractionVehicleView*>(self->vehicle)->doorAnimationScale, false, true, false);
        self->_SetTarget(0, !ScriptManager::getInstance()->isInCinematic());
        Application::GetInstance()->GetControlManager()->exitCar(true);
        self->unknown372 = 10;
        break;
    }
    case 10: {
        Character* character = reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(self));
        if (!_ZN9Character18isCurrentAnimationEi(character, 7) && !_ZN9Character18isCurrentAnimationEi(character, 8))
            self->unknown372 = 11;
        break;
    }
    case 14: {
        CameraManager::getInstance()->setTouchScreenInputs(false);
        Character* character = reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(self));
        self->collisionBody->SetXForm(b2Vec2(character->GetPosition().X / 100.0f, character->GetPosition().Y / 100.0f), 0.0f);
        reinterpret_cast<PlayerCarInteractionFacingView*>(self)->facing = -self->vehicle->GetRight();
        character->setAnimation(32, reinterpret_cast<PlayerCarInteractionVehicleView*>(reinterpret_cast<PlayerCarInteractionFacingView*>(self)->vehicle)->doorAnimationScale, false, true, false);
        self->_SetTarget(0, !ScriptManager::getInstance()->isInCinematic());
        self->unknown372 = 15;
        break;
    }
    case 15: {
        Character* character = reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(self));
        if (!_ZN9Character18isCurrentAnimationEi(character, 30) && !_ZN9Character18isCurrentAnimationEi(character, 31)
            && !_ZN9Character18isCurrentAnimationEi(character, 32) && !_ZN9Character18isCurrentAnimationEi(character, 33))
            self->unknown372 = 16;
        break;
    }
    case 7: case 11: case 16:
        self->finishedStopDriving();
        break;
    }
}
#else
extern "C" void _ZN10PlayerTest20updateCarInteractionEv(PlayerTest* self)
{
    CControlManager* controls = Application::GetInstance()->GetControlManager();
    switch (self->unknown372) {
    case 1: {
        Application::GetInstance()->GetControlManager()->lock();
        Character* character = reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(self));
        _ZN9Character16removeCollisionsEv(character);
        static_cast<Vehicle*>(self->unknown312)->immobilize();
        bool left = static_cast<Vehicle*>(self->unknown312)->isLeftDoor(reinterpret_cast<irr::scene::ISceneNode*>(self->unknown324));
        if (static_cast<Vehicle*>(self->unknown312)->isDoorOpened(left)) {
            self->unknown372 = 3;
        } else {
            static_cast<SavePositionInterface*>(self)->SetPosition(reinterpret_cast<irr::scene::ISceneNode*>(self->unknown324)->getAbsolutePosition());
            self->setAnim(self->getCarAnimName(carOpenDoor, left), false, false, false, 1.0f);
            reinterpret_cast<PlayerCarInteractionAnimationView*>(self)->animationSpeed = reinterpret_cast<PlayerCarInteractionVehicleView*>(self->unknown312)->entryAnimationScale;
            GS3DStuff::s_vehicle = static_cast<Vehicle*>(self->unknown312);
            static_cast<Vehicle*>(self->unknown312)->openDoor(left);
            self->unknown372 = 2;
        }
        break;
    }
    case 2:
        break;
    case 3:
        self->setAnim(self->getCarAnimName(static_cast<Vehicle*>(self->unknown312)->getEnterAnim(), static_cast<Vehicle*>(self->unknown312)->isLeftDoor(reinterpret_cast<irr::scene::ISceneNode*>(self->unknown324))), false, true, false, 1.0f);
        reinterpret_cast<PlayerCarInteractionAnimationView*>(self)->animationSpeed = reinterpret_cast<PlayerCarInteractionVehicleView*>(self->unknown312)->entryAnimationScale;
        self->unknown372 = 4;
        break;
    case 7:
        self->finishedStopDriving();
        break;
    case 12: {
        Vehicle* car = static_cast<Vehicle*>(self->unknown312);
        if (car->getDriver()->GetMetatype() == 48)
            Application::GetInstance()->GetEventManager()->raise(EvPlayer(8));
        bool left = static_cast<Vehicle*>(self->unknown312)->isLeftDoor(reinterpret_cast<irr::scene::ISceneNode*>(self->unknown324));
        if (left) {
            static_cast<SavePositionInterface*>(self)->setAnimation(static_cast<Vehicle*>(self->unknown312)->getLeftThrowAnimation(), 1.0f, false, true, false);
            static_cast<Vehicle*>(self->unknown312)->getDriver()->setAnimation(static_cast<Vehicle*>(self->unknown312)->getLeftThrownAnimation(), 1.0f, false, true, false);
            switch (lrand48() % 3) {
            case 0: {
                SoundManager* sound = SoundManager::getInstance();
                sound->unknown140 = true;
                sound->playEx(89, 0, false, 1.0f, 0, true, 1.0f, 0);
                sound->unknown140 = false;
                break;
            }
            case 1: {
                SoundManager* sound = SoundManager::getInstance();
                sound->unknown140 = true;
                sound->playEx(81, 0, false, 1.0f, 0, true, 1.0f, 0);
                sound->unknown140 = false;
                break;
            }
            case 2: {
                SoundManager* sound = SoundManager::getInstance();
                sound->unknown140 = true;
                sound->playEx(70, 0, false, 1.0f, 0, true, 1.0f, 0);
                sound->unknown140 = false;
                break;
            }
            }
            self->unknown372 = 13;
        } else {
            Character* character = reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(self));
            static_cast<SavePositionInterface*>(self)->setAnimation(_ZN9Character20getSpecificAnimationEi(character, 165), 1.0f, true, false, false);
            self->flags240 |= 0x80000u;
            self->unknown372 = 3;
        }
        break;
    }
    case 5: {
        controls->enterCar(!ScriptManager::getInstance()->isInCinematic());
        controls->unlock();
        static_cast<SavePositionInterface*>(self)->setAnimation(-1, 1.0f, false, false, false);
        self->unknown372 = 0;
        self->flags240 |= 0x400u;
        self->setVehicle(self->vehicle);
        Character* character = reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(self));
        self->vehicle->setDriver(character);
        _ZN9Character16removeCollisionsEv(character);
        if (reinterpret_cast<PlayerCarInteractionVehicleView*>(self->vehicle)->immobilized)
            self->vehicle->mobilize();
        if (!Application::GetInstance()->GetWeaponManager()->isWeaponUsableFromVehicle(self->getWeapon()->getWeaponType()))
            Application::GetInstance()->GetHudManager()->switchWeapon();
        break;
    }
    case 6: {
        self->vehicle->immobilize();
        Vehicle* car = self->vehicle;
        bool left = car->isLeftDoor(car->getNearestDoorDummy(static_cast<SavePositionInterface*>(self)->GetPosition()));
        if (!ScriptManager::getInstance()->isInCinematic()) {
            CameraManager::getInstance()->goToSide(left);
            CameraManager::getInstance()->setTouchScreenInputs(false);
        }
        self->vehicle->openDoorFromInside(left);
        static_cast<SavePositionInterface*>(self)->setAnimation(self->getCarAnimName(self->vehicle->getExitAnim(), left), reinterpret_cast<PlayerCarInteractionVehicleView*>(self->vehicle)->doorAnimationScale, false, true, false);
        self->_SetTarget(0, !ScriptManager::getInstance()->isInCinematic());
        self->unknown372 = 8;
        break;
    }
    case 8: {
        Character* character = reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(self));
        if (!_ZN9Character18isCurrentAnimationEi(character, 15) && !_ZN9Character18isCurrentAnimationEi(character, 13)
            && !_ZN9Character18isCurrentAnimationEi(character, 16) && !_ZN9Character18isCurrentAnimationEi(character, 14))
            self->unknown372 = 7;
        break;
    }
    case 9: {
        self->SetPosition(reinterpret_cast<PlayerCarInteractionVehicleView*>(self->vehicle)->leftDoor->getAbsolutePosition());
        Character* character = reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(self));
        self->collisionBody->SetXForm(b2Vec2(character->GetPosition().X / 100.0f, character->GetPosition().Y / 100.0f), 0.0f);
        if (!ScriptManager::getInstance()->isInCinematic()) {
            CameraManager::getInstance()->enterMode(0, character, 0.0f, 1);
            CameraManager::getInstance()->setTouchScreenInputs(false);
        }
        self->vehicle->openDoorFromInside(true);
        reinterpret_cast<PlayerCarInteractionFacingView*>(self)->facing = -self->vehicle->GetRight();
        character->setAnimation(7, reinterpret_cast<PlayerCarInteractionVehicleView*>(self->vehicle)->doorAnimationScale, false, true, false);
        self->_SetTarget(0, !ScriptManager::getInstance()->isInCinematic());
        Application::GetInstance()->GetControlManager()->exitCar(true);
        self->unknown372 = 10;
        break;
    }
    case 10: {
        Character* character = reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(self));
        if (!_ZN9Character18isCurrentAnimationEi(character, 7) && !_ZN9Character18isCurrentAnimationEi(character, 8))
            self->unknown372 = 11;
        break;
    }
    case 16:
        self->finishedStopDriving();
        break;
    case 11:
        self->finishedStopDriving();
        break;
    case 13:
        break;
    case 14: {
        CameraManager::getInstance()->setTouchScreenInputs(false);
        Character* character = reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(self));
        self->collisionBody->SetXForm(b2Vec2(character->GetPosition().X / 100.0f, character->GetPosition().Y / 100.0f), 0.0f);
        reinterpret_cast<PlayerCarInteractionFacingView*>(self)->facing = -self->vehicle->GetRight();
        character->setAnimation(32, reinterpret_cast<PlayerCarInteractionVehicleView*>(reinterpret_cast<PlayerCarInteractionFacingView*>(self)->vehicle)->doorAnimationScale, false, true, false);
        self->_SetTarget(0, !ScriptManager::getInstance()->isInCinematic());
        self->unknown372 = 15;
        break;
    }
    case 15: {
        Character* character = reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(self));
        if (!_ZN9Character18isCurrentAnimationEi(character, 30) && !_ZN9Character18isCurrentAnimationEi(character, 31)
            && !_ZN9Character18isCurrentAnimationEi(character, 32) && !_ZN9Character18isCurrentAnimationEi(character, 33))
            self->unknown372 = 16;
        break;
    }
    }
}
#endif


#include "../characters/PlayerEvent.h"
#include "../core/EventManager.h"
#include "../audio/SoundManager.h"
#include "../characters/PhysicAttributes.h"
void PlayerTest::stopDriving(playertest::PlayerCarState::ePlayerCarState state, bool left)
{
    vehicleVisibleInCinematic = false;
#if defined(__APPLE__)
    SoundManager::getInstance()->unknown316fc(PlayerTest::GetPlayer()->getAmbientSound(), true, 0, true);
#else
    SoundManager* sound = SoundManager::getInstance();
    int ambient = PlayerTest::GetPlayer()->getAmbientSound();
    sound->unknown140 = true;
    sound->playEx(ambient, 0, true, 1.0f, 0, true, 1.0f, 0);
    sound->unknown140 = false;
#endif
    if (ScriptManager::getInstance()->areBlockingCommandsSkipped())
        reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(this))->resetCollisions();
    else
        unknown260 = true;
    reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(this))->positionInVehicle(left);
    sceneNode->setRotation(vehicle->GetRotation() * irr::core::quaternion(0.0f, 0.0f, 1.57079632679489661923f));
    vehicle->stopDriving();
    Application* app = Application::GetInstance();
    app->GetControlManager()->lock();
    showMesh();
    if (physicAttributes)
        physicAttributes->SetPhysicInfo(*vehicle->getPhysicAttributes()->info, 0);
    flags240 &= ~0x400u;
    if (vehicle->GetSpeed() > 18.0f && state == static_cast<playertest::PlayerCarState::ePlayerCarState>(6)) {
        vehicle->openDoorFromInside(true);
        unknown372 = 9;
    } else {
        unknown372 = state;
    }
    app->GetEventManager()->raise(EvPlayer(10));
    ScriptManager::getInstance()->playerDrives(0);
}

bool PlayerTest::orientTowards(irr::core::vector3d<float> direction)
{
    Character* character = reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(this));
    const irr::core::vector3d<float> right = character->GetRight();
    const float dot = right.dotProduct(direction.normalize());
    float angle = dot * (700.0f * unknown336);
    sceneNode->setRotation(sceneNode->getRotation() * irr::core::quaternion(0.0f, 0.0f, angle * -0.017453292519943295f));
    const irr::core::vector3d<float> front = character->GetFront();
    facing.x = front.X;
    facing.y = front.Y;
    facing.z = front.Z;
#if defined(__APPLE__)
#define PLAYER_ORIENT_TOLERANCE 0.03f
#else
#define PLAYER_ORIENT_TOLERANCE 0.01f
#endif
    return dot < PLAYER_ORIENT_TOLERANCE && dot > -PLAYER_ORIENT_TOLERANCE;
}

extern "C" bool _ZNK7Vehicle11isDoorClearEbP6b2Body(const Vehicle*, bool, b2Body*);
extern "C" int _ZN9Character20getSpecificAnimationEi(Character*, int);

// Vehicle::leftDoor/rightDoor are private; read them through a layout view.
// iPad 1.0.0: Vehicle and Character fields sit 24 bytes later.
#if defined(__APPLE__)
#define PLAYER_MOVE_TO_PAD 24
#else
#define PLAYER_MOVE_TO_PAD 0
#endif
struct PlayerMoveToVehicleView {
    unsigned char pad0[316 + PLAYER_MOVE_TO_PAD];
    irr::scene::ISceneNode* leftDoor;
    irr::scene::ISceneNode* rightDoor;
};

// Character::destination/adjustedDestination are private; read them through a
// PlayerTest layout view (Character subobject at +4).
struct PlayerMoveToDestinationView {
    unsigned char pad0[96 + PLAYER_MOVE_TO_PAD];
    irr::core::vector3d<float> destination;
    irr::core::vector3d<float> adjustedDestination;
};

extern "C" bool _ZN10PlayerTest6moveToERK7Vehicle(PlayerTest* self, const Vehicle& car)
{
#if defined(__APPLE__)
    irr::core::vector3d<float> position = self->GetPosition();
    position.Z = 0.0f;
    irr::scene::ISceneNode* left = reinterpret_cast<const PlayerMoveToVehicleView*>(&car)->leftDoor;
    irr::scene::ISceneNode* right = reinterpret_cast<const PlayerMoveToVehicleView*>(&car)->rightDoor;
    float leftDistance;
    float rightDistance;
    {
        irr::core::vector3d<float> leftPosition = left->getAbsolutePosition();
        irr::core::vector3d<float> rightPosition = right->getAbsolutePosition();
        leftPosition.Z = 0.0f;
        rightPosition.Z = 0.0f;
        leftDistance = position.getDistanceFrom(leftPosition);
        rightDistance = position.getDistanceFrom(rightPosition);
    }
#else
    const irr::core::vector3d<float> position = self->GetPosition();
    const float y = position.Y;
    const float x = position.X;
    irr::scene::ISceneNode* left = reinterpret_cast<const PlayerMoveToVehicleView*>(&car)->leftDoor;
    irr::scene::ISceneNode* right = reinterpret_cast<const PlayerMoveToVehicleView*>(&car)->rightDoor;
    float leftDistance;
    float rightDistance;
    {
        const irr::core::vector3d<float> leftPosition = left->getAbsolutePosition();
        const irr::core::vector3d<float> rightPosition = right->getAbsolutePosition();
        leftDistance = irr::core::vector3d<float>(x - leftPosition.X, y - leftPosition.Y, 0.0f).getLength();
        rightDistance = irr::core::vector3d<float>(x - rightPosition.X, y - rightPosition.Y, 0.0f).getLength();
    }
#endif
    const bool rightClear = _ZNK7Vehicle11isDoorClearEbP6b2Body(&car, false, self->collisionBody);
    const bool leftClear = _ZNK7Vehicle11isDoorClearEbP6b2Body(&car, true, self->collisionBody);
    float distance;
    if (rightClear && (leftDistance > rightDistance || !leftClear)) {
        self->unknown324 = reinterpret_cast<int>(right);
        distance = rightDistance;
    } else if (leftClear) {
        self->unknown324 = reinterpret_cast<int>(left);
        distance = leftDistance;
    } else {
        self->initDriving(true);
        return false;
    }
    if (distance <= 30.0f) {
        irr::core::matrix4 transform(reinterpret_cast<irr::scene::ISceneNode*>(self->unknown324)->getAbsoluteTransformation(), irr::core::matrix4::EM4CONST_COPY);
        const irr::core::vector3d<float> front(transform.mutableElement(4), transform.mutableElement(5), transform.mutableElement(6));
        self->setAnim(_ZN9Character20getSpecificAnimationEi(&static_cast<Character&>(*self), 165), true, true, false, 1.0f);
        return self->orientTowards(-front);
    }
    self->setAnim(_ZN9Character20getSpecificAnimationEi(&static_cast<Character&>(*self), 188), true, true, false, 1.0f);
    reinterpret_cast<PlayerMoveToDestinationView*>(self)->destination = reinterpret_cast<irr::scene::ISceneNode*>(self->unknown324)->getAbsolutePosition();
#if defined(__APPLE__)
    self->orientTowards(self->GetPosition() - reinterpret_cast<const PlayerMoveToDestinationView*>(self)->adjustedDestination);
#else
    const irr::core::vector3d<float> current = self->GetPosition();
    const irr::core::vector3d<float> target = reinterpret_cast<const PlayerMoveToDestinationView*>(self)->adjustedDestination;
    self->orientTowards(current - target);
#endif
    const irr::core::vector3d<float> front = self->GetFront();
    self->facing.x = front.X;
    self->facing.y = front.Y;
    self->facing.z = front.Z;
    return false;
}

#include "../core/VideoDriver.h"
void PlayerTest::debug(irr::video::IVideoDriver* driver)
{
    Character* character = reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(this));
    irr::core::vector3d<float> right = character->GetRight();
    irr::core::vector3d<float> front = character->GetFront();
    const irr::core::matrix4& transform = sceneNode->getAbsoluteTransformation();
    irr::core::vector3d<float> up(transform[8], transform[9], transform[10]);
    irr::core::vector3d<float> position = character->GetPosition();
    {
    irr::core::vector3d<float> scaledRight = right * 200.0f;
    irr::core::vector3d<float> end(scaledRight.X + position.X, scaledRight.Y + position.Y, position.Z);
    driver->draw3DLine(position, end, irr::video::SColor(255, 0, 0, 255));
    }
    {
    irr::core::vector3d<float> scaledFront = front * 200.0f;
    irr::core::vector3d<float> end(scaledFront.X + position.X, scaledFront.Y + position.Y, position.Z);
    driver->draw3DLine(position, end, irr::video::SColor(255, 0, 255, 0));
    }
    {
    irr::core::vector3d<float> scaledUp = up * 200.0f;
    irr::core::vector3d<float> end(scaledUp.X + position.X, scaledUp.Y + position.Y, scaledUp.Z + position.Z);
    driver->draw3DLine(position, end, irr::video::SColor(255, 255, 0, 0));
    }
}

#include "../characters/PhysicAttributes.h"
#include "../rendering/GS3DStuff.h"
void PlayerTest::teleportTo(const LevelObject* destination)
{
    SavePositionInterface* position=static_cast<SavePositionInterface*>(this);
#if defined(__APPLE__)
    if (position->isInVehicle()) {
#else
    if ((flags240&0x400u) && position->getVehicle()) {
#endif
        stopDriving(playertest::PlayerCarState::MovingOut,true);
        if (static_cast<SavePrimaryInterface*>(this)->getVehicle())
            static_cast<SavePrimaryInterface*>(this)->getVehicle()->Stop();
        position->setAnimation(165,1.0f,false,false,false);
        unknown324=0;
        Application::GetInstance()->GetControlManager()->exitCar(!ScriptManager::getInstance()->isInCinematic());
        static_cast<SavePrimaryInterface*>(this)->getWeapon()->show();
        static_cast<SavePrimaryInterface*>(this)->setVehicle(0);
    }
    unknown372=0;
    position->setNextAnimation(165,1,false,false,false);
    GS3DStuff::s_vehicle=0;
    ResetPlayerTest(false);
    Application::GetInstance()->GetHudManager()->walking();
    sceneNode->setRotation(destination->GetRotation());
    position->SetPosition(destination->GetPosition());
    PhysicAttributes* physics=physicAttributes;
    unsigned short material=destination->GetMatID();
    unsigned short triangle=destination->GetTriID();
    physics->Init(material,triangle,position->GetPosition());
}

#include "../meta/Factions.h"
void PlayerTest::Respawn()
{
    Application* app=Application::GetInstance();
    CControlManager* controls=app->GetControlManager();
    app->GetEventManager()->raise(EvPlayer(11));
    // Both arms do the same stores: the if/else join splits cse1 so the zero
    // gets its own register, and flow2 cross-jumping later removes the branch
    // without code, as retail's bytes require.
#if defined(__APPLE__)
    flags240=0;
    setArrested(false);
#else
    if (health > 0) {
        flags240=0;
        unknown424=false;
    } else {
        flags240=0;
        unknown424=false;
    }
#endif
    _SetTarget(0,false);
    WantedLevelManager* wanted=WantedLevelManager::getInstance();
    wanted->unknown8=0;
    wanted->_processWantedLevel();
    SavePositionInterface* position=static_cast<SavePositionInterface*>(this);
    health=position->getMaxHealth();
    if (vehicle) {
        unknown324=0;
        controls->exitCar(true);
        static_cast<SavePrimaryInterface*>(this)->setVehicle(0);
        unknown316=0;
        unknown372=0;
        ResetPlayerTest(false);
#if defined(__APPLE__)
        SoundManager::getInstance()->unknown316fc(PlayerTest::GetPlayer()->getAmbientSound(),true,0,true);
#else
        SoundManager* sound=SoundManager::getInstance();
        int ambient=PlayerTest::GetPlayer()->getAmbientSound();
        sound->unknown140=true;
        sound->playEx(ambient,0,true,1.0f,0,true,1.0f,0);
        sound->unknown140=false;
#endif
    }
    LevelObject* object=GameObjectManager::s_gom->getObjectList(2)->GetFirst();
    float nearestDistance=-1.0f;
    LevelObject* nearest=0;
    for (;object;object=object->next) {
#if defined(__APPLE__)
        if (object->GetMetatype()==127) {
#else
        if (object->GetMetatype()==125) {
#endif
            float distance=position->GetPosition().getDistanceFromSQ(object->GetPosition());
            if (!nearest || distance<nearestDistance) {
                nearest=object;
                nearestDistance=distance;
            }
        }
    }
    if (nearest)
        teleportTo(nearest);
    static_cast<SavePrimaryInterface*>(this)->getWeapon()->show();
    switchWeapon(true);
    controls->unlock();
    clearPhotoTargets();
    Factions::init();
    position->setAnimation(-1,1.0f,false,false,false);
    position->setAnimation(165,1.0f,false,false,false);
    nextAnimation=-1;
}

#include "../ui/Message.h"
#include "../core/Geometry.h"
extern "C" float acosf(float);
#if defined(__APPLE__)
extern "C" double acos(double);
#endif
namespace {
template<class T> inline const T& photoClamp(const T& value,const T& low,const T& high)
{
    return irr::core::min_(irr::core::max_(value,low),high);
}
}

#if defined(__APPLE__)
// Inlined, so its temporary is numbered after photo's own locals: that
// orders the two stack vectors as the iPad does.
static inline irr::core::vector3d<float> photoDirection(LevelObject* target)
{
    return target->GetPosition()-CameraManager::getInstance()->getPosition();
}
#endif
bool PlayerTest::photo(Weapon* weapon)
{
    Application* app=Application::GetInstance();
    irr::core::vector3d<float> forward=CameraManager::getInstance()->getLookAt()-CameraManager::getInstance()->getPosition();
    forward.normalize();
    irr::core::vector3d<float> point;
    weapon->photo();
    bool found=false;
#if defined(__APPLE__)
    for (int i=0;i<photoTargets.used;++i) {
        if (photoTargets.data[i] && photoTargets.data[i]->isEnabled()) {
        const irr::core::vector3d<float> direction=photoDirection(photoTargets.data[i]);
        // The iPad takes the double acos and measures the unnormalised copy.
        double angle=acos(photoClamp(forward.dotProduct(irr::core::vector3d<float>(direction).normalize()),-1.0f,1.0f));
        if (angle < float(CameraManager::getInstance()->getFOV())*0.5f*0.01745329238474369049f*7.0f*0.125f) {
            Character* character=reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(this));
            if (character->canSeeLevelObject(photoTargets.data[i],point)) {
                float scaledDistance=direction.getLength()*float(CameraManager::getInstance()->getFOV());
                if (scaledDistance<30000.0f && scaledDistance>5000.0f) {
                    static_cast<Message*>(app->GetHudManager()->message172)->setMessage(12381,3000,static_cast<MenuManager::eText>(9));
                    photoTargets.data[i]->photographed();
                    found=true;
                }
            }
        }
        }
    }
#else
    for (int i=0;i<photoTargets.used;++i) {
        if (!photoTargets.data[i] || !photoTargets.data[i]->isEnabled())
            continue;
        const irr::core::vector3d<float>* targetPosition;
        const irr::core::vector3d<float>* cameraPosition;
        float directionY,directionZ,directionX;
        irr::core::vector3d<float> direction((
            targetPosition=&static_cast<const irr::core::vector3d<float>&>(photoTargets.data[i]->GetPosition()),
            cameraPosition=&CameraManager::getInstance()->getPosition(),
            directionY=targetPosition->Y-cameraPosition->Y,
            directionZ=targetPosition->Z-cameraPosition->Z,
            directionX=targetPosition->X-cameraPosition->X,
            irr::core::vector3d<float>(directionX,directionY,directionZ)));
        double distance=sqrt((double)direction.getLengthSQ());
        float angle=acosf(photoClamp(forward.dotProduct(direction.normalize()),-1.0f,1.0f));
        if (angle < float(CameraManager::getInstance()->getFOV())*0.5f*0.01745329238474369049f*7.0f*0.125f) {
            Character* character=reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(this));
            if (character->canSeeLevelObject(photoTargets.data[i],point)) {
                float scaledDistance=float(distance)*float(CameraManager::getInstance()->getFOV());
                if (scaledDistance<30000.0f && scaledDistance>5000.0f) {
                    static_cast<Message*>(app->GetHudManager()->message172)->setMessage(12374,3000,static_cast<MenuManager::eText>(9));
                    photoTargets.data[i]->photographed();
                    found=true;
                }
            }
        }
    }
#endif
    if (!found && photoTargets.used)
#if defined(__APPLE__)
        static_cast<Message*>(app->GetHudManager()->message172)->setMessage(12382,3000,static_cast<MenuManager::eText>(9));
#else
        static_cast<Message*>(app->GetHudManager()->message172)->setMessage(12375,3000,static_cast<MenuManager::eText>(9));
#endif
    return true;
}

bool PlayerTest::snipe(Weapon* weapon)
{
    Application* app = Application::GetInstance();
    Character* character = reinterpret_cast<Character*>(&static_cast<SavePositionInterface&>(*this));
    irr::core::vector3d<float> start = static_cast<SavePositionInterface*>(this)->GetPosition();
    start.Z += 75.0f;
    const irr::core::vector3d<float>& lookAt = CameraManager::getInstance()->getLookAt();
    const irr::core::vector3d<float>& cameraPosition = CameraManager::getInstance()->getPosition();
    irr::core::vector3d<float> direction = lookAt - cameraPosition;
    direction.normalize();
    direction *= weapon->getRange();
    irr::core::vector3d<float> point;
    irr::core::vector3d<float> normal;
    LevelObject* object = 0;
    bool ray = character->CastRay(start, direction, point, normal, object, true);
    if (object && LevelObject::s_type[object->getObjectType()] == 5) {
        character->showBloodSplash(point, normal);
        weapon->snipe(true, start, start + direction * 7500.0f, normal);
    } else {
        weapon->snipe(ray, start, ray ? start + direction * 7500.0f : point, normal);
    }
    if (object && (LevelObject::s_type[object->getObjectType()] == 5 || LevelObject::s_type[object->getObjectType()] == 3)) {
        object->shooted(weapon->getDamage(), character);
        if (object->getHealth() <= 0)
            onObjectKilled(object);
    }
    if (weapon->getClip() <= 0) {
        if (app->GetWeaponManager()->getAmmo(weapon->getAmmoType(), AnyContext) > 0)
            weapon->reload(false);
    }
    app->GetEventManager()->raise(EvPlayer(2));
    return true;
}
extern "C" bool _ZN9Character6isDownEv(Character*) __attribute__((weak));
static inline bool attackHasFlags(unsigned int flags, unsigned int mask)
{
    return (flags & mask) == mask;
}
static inline bool attackAimed(PlayerTest* self)
{
    if (!self->targetLocked)
        return true;
    return self->isFacingTarget();
}
bool PlayerTest::attack(bool pressed)
{
    float speed = pressed ? 2.0f : 1.0f;
    Weapon* weapon = Application::GetInstance()->GetWeaponManager()->getCurrentWeapon();
#if defined(__APPLE__)
    // iPad 1.0.0 numbers the camera weapon 10.
    const int photoWeaponType = 10;
#else
    const int photoWeaponType = 9;
#endif
    if (weapon->getWeaponType() == 8 || weapon->getWeaponType() == photoWeaponType) {
        if (weapon->isReady(false) && CameraManager::getInstance()->getMode() == 4) {
            if (weapon->getWeaponType() == 8)
                return snipe(weapon);
            if (weapon->getWeaponType() == photoWeaponType)
                return photo(weapon);
        }
        return false;
    }
    acquireTarget();
    if (weapon->isGun() || weapon->isProjectile()) {
        if (attackHasFlags(flags240, 0x4000000) || pressed) {
            if (attackAimed(this))
                return shoot(speed, pressed);
        } else
            ready(speed);
        return false;
    }
    if (target && (LevelObject::s_type[target->getObjectType()] == 5 || LevelObject::s_type[target->getObjectType()] == 8)
#if defined(__APPLE__)
        && static_cast<Character*>(target)->isDown()
#else
        && _ZN9Character6isDownEv(static_cast<Character*>(target))
#endif
        && isTargetInRange(weapon->getRange() * 2, weapon->getCone()))
        return kick();
    if (pressed)
        goToIdle();
    return punch();
}

#if !defined(__APPLE__)
extern "C" long lrand48();
#endif
namespace {
inline __attribute__((always_inline)) void playKilledReaction(int id)
{
#if defined(__APPLE__)
    SoundManager::getInstance()->unknown316fc(id,false,0,true);
#else
    SoundManager* sound=SoundManager::getInstance();
    sound->unknown140=true;
    sound->playEx(id,0,false,1.0f,0,true,1.0f,0);
    sound->unknown140=false;
#endif
}
}
void PlayerTest::onObjectKilled(LevelObject* object)
{
    if (LevelObject::s_type[object->getObjectType()]==5) {
        NPC* npc=static_cast<NPC*>(object);
        unsigned int category=npc->category428;
        if (category==0) {
            if (lrand48()%2==1)
                playKilledReaction(93);
        } else if (category==1) {
            int value=lrand48()%3;
            if (value==1) playKilledReaction(83);
            else if (value==2) playKilledReaction(71);
        } else if (category==2) {
            int value=lrand48()%3;
            if (value==1) playKilledReaction(83);
            else if (value==2) playKilledReaction(71);
        } else if (category==3) {
            if (lrand48()%2==1)
                playKilledReaction(77);
        }
        if (!(object->unknown4&0x80u))
            Application::GetInstance()->GetEventManager()->raise(EvPlayer(1));
        else if (npc->category428==3)
            Application::GetInstance()->GetEventManager()->raise(EvPlayer(7));
        else
            Application::GetInstance()->GetEventManager()->raise(EvPlayer(0));
    } else if (LevelObject::s_type[object->getObjectType()]==3) {
        if (!(object->unknown4&0x80u))
            Application::GetInstance()->GetEventManager()->raise(EvPlayer(1));
        else if (static_cast<Vehicle*>(object)->unknown240==3)
            Application::GetInstance()->GetEventManager()->raise(EvPlayer(7));
        else
            Application::GetInstance()->GetEventManager()->raise(EvPlayer(0));
    }
}

#include "../core/IrrlichtDevice.h"

PlayerTest::~PlayerTest()
{
    cleanPhysic();
    irr::scene::ISceneNode* root = Application::GetInstance()->GetDevice()->getSceneManager()->getRootSceneNode();
    for (int i=0;i<2;++i) {
        if (i!=contextWord) {
            if (inactiveContextNodes[i]) {
                inactiveContextNodes[i]->remove();
                inactiveContextNodes[i]->drop();
            }
            root->removeChild(contextRecords[i].node);
        }
    }
    s_player=0;
#if defined(__APPLE__)
    // The iPad keeps irr::core::array<LevelObject*>::~array() out of line (weak, 0x38838).
    _ZN3irr4core5arrayIP11LevelObjectNS0_12irrAllocatorIS3_EEED1Ev(&photoTargets);
#else
    if (__builtin_expect(photoTargets.free_when_destroyed, 1)) ::operator delete(photoTargets.data);
#endif
}


#include "../characters/PhysicInfo.h"
#include "../characters/PhysicAttributes.h"
// Character::updateAnimation is not declared in Character.h; a declaration there
// changes ServiceCarRental::Notify in ai-startup-menustate.
extern "C" bool _ZN9Character15updateAnimationEf(Character*, float);

extern "C" float atan2f(float, float);
#if defined(__APPLE__)
extern "C" double atan2(double, double);
extern "C" int abs(int);
#endif
extern "C" float fabsf(float);
extern "C" float cosf(float);
extern "C" float sinf(float);
#if defined(__APPLE__)
// iPad 1.0.0 (0x36ae4). The flag bits are tested by sign and the state byte is
// cleared in its own statement, which gives the retail tst and bic forms.
void PlayerTest::move(float direction, float magnitude)
{
    using irr::core::vector3d;
    Character* character = reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(this));
    if (!character->canAnimationBeInterrupted(currentAnimation))
        return;
    if (unknown372 == 14 || unknown372 == 15)
        return;
    unknown357 = false;
    const float multiplier = static_cast<float>(animationSpeedMultiplier);
    const float walkLimit = multiplier * 0.5f;
    if (physicAttributes->info->unknown0 == PhysicAttributes::MATERIAL_TYPE_WATER)
        magnitude = irr::core::clamp(magnitude, 0.0f, walkLimit);
    if (magnitude <= walkLimit) {
        const float low = multiplier * 0.3f;
        const float high = multiplier * 2.5f;
        animationSpeed = magnitude * (high - low) + low;
    } else {
        const float low = multiplier * 0.75000006f;
        const float high = multiplier * 1.25f;
        animationSpeed = magnitude * (high - low) + low;
    }
    if (targetLocked && target) {
        const vector3d<float>& aim = (target->GetPosition() - character->GetPosition()).normalize();
        const float aimX = aim.X, aimY = aim.Y;
        vector3d<float> front = character->GetFront();
        vector3d<float> right = character->GetRight();
        const float difference = atan2(front.Y, front.X) - atan2(aimY, aimX);
        sceneNode->setRotation(sceneNode->getRotation() * irr::core::quaternion(0.0f, 0.0f, difference));
        front = character->GetFront();
        right = character->GetRight();
        // The iPad resolves abs() to the int overload.
        const bool forward = abs(static_cast<int>(direction)) < 1.5707964f;
        if (magnitude <= walkLimit) {
            if (!(static_cast<int>(flags240 << 30) < 0)) {
                if (static_cast<int>(flags240 << 29) < 0) {
                    if (forward)
                        setAnim(character->getSpecificAnimation(200), false, true, true, 1.0f);
                    else
                        setAnim(150, false, true, true, 1.0f);
                } else {
                    if (forward)
                        setAnim(character->getSpecificAnimation(180), false, true, true, 1.0f);
                    else
                        setAnim(150, false, true, true, 1.0f);
                }
                flags240 &= ~0xffu;
            flags240 |= 0x202u;
                character->resetAnimation();
            } else if (!(static_cast<int>(flags240 << 22) < 0)) {
                if (forward)
                    setAnim(character->getSpecificAnimation(202), true, true, true, 1.0f);
                else if (static_cast<SavePrimaryInterface*>(this)->getWeapon()
                               && static_cast<SavePrimaryInterface*>(this)->getWeapon()->getWeaponType() == 7)
                    setAnim(155, true, true, true, 1.0f);
                else
                    setAnim(154, true, true, true, 1.0f);
            }
            if (unknown308 < 200.0f)
                unknown308 += 100.0f;
            else if (unknown308 > 200.0f)
                unknown308 = 200.0f;
        } else {
            if (!(static_cast<int>(flags240 << 29) < 0)) {
                if (static_cast<int>(flags240 << 30) < 0) {
                    if (forward)
                        setAnim(character->getSpecificAnimation(0), false, true, true, 1.0f);
                    else
                        setAnim(156, false, true, true, 1.0f);
                } else {
                    if (forward)
                        setAnim(character->getSpecificAnimation(179), false, true, true, 1.0f);
                    else
                        setAnim(173, false, true, true, 1.0f);
                }
                flags240 &= ~0xffu;
            flags240 |= 0x204u;
                character->resetAnimation();
            } else if (!(static_cast<int>(flags240 << 22) < 0)) {
                if (forward)
                    setAnim(character->getSpecificAnimation(188), true, true, true, 1.0f);
                else if (static_cast<SavePrimaryInterface*>(this)->getWeapon()
                               && static_cast<SavePrimaryInterface*>(this)->getWeapon()->getWeaponType() == 7)
                    setAnim(149, true, true, true, 1.0f);
                else
                    setAnim(148, true, true, true, 1.0f);
            }
            if (unknown308 < 625.0f)
                unknown308 += 100.0f;
            else if (unknown308 > 625.0f)
                unknown308 = 625.0f;
        }
        const float angle = -direction;
        if (character->GetPosition().getDistanceFrom(target->GetPosition()) >= 100.0f || cos(static_cast<double>(angle)) < 0.0) {
            const vector3d<float> along = front * cosf(angle);
            facing.x = along.X;
            facing.y = along.Y;
            facing.z = along.Z;
            const vector3d<float> strafe = right * sinf(angle);
            facing.x += strafe.X;
            facing.y += strafe.Y;
            facing.z += strafe.Z;
        } else {
            // Close in front of the target: strafe only.
            const vector3d<float> strafe = right * sinf(angle);
            facing.x = strafe.X;
            facing.y = strafe.Y;
            facing.z = strafe.Z;
        }
    } else {
    vector3d<float> toCamera = character->GetPosition() - CameraManager::getInstance()->getPosition();
    if (target)
        toCamera = target->GetPosition() - character->GetPosition();
    toCamera = toCamera.normalize();
    vector3d<float> side = vector3d<float>(0.0f, 0.0f, 1.0f).crossProduct(toCamera);
    side = side.normalize();
    irr::core::quaternion rotation(0.0f, 0.0f, direction);
    const vector3d<float> heading = rotation * character->LevelObject::GetFront();
    const float dot = side.dotProduct(heading);
    float turn;
    if (dot > 0.1f)
        turn = (dot - 0.1f) * -90.0f * magnitude;
    else if (dot < -0.1f)
        turn = (dot + 0.1f) * -90.0f * magnitude;
    else
        turn = dot * (-700.0f * magnitude * unknown336);
    sceneNode->setRotation(sceneNode->getRotation() * irr::core::quaternion(0.0f, 0.0f, turn * -0.017453292519943295f));
    if (magnitude <= walkLimit) {
        if (!(static_cast<int>(flags240 << 30) < 0)) {
            if (static_cast<int>(flags240 << 29) < 0)
                setAnim(character->getSpecificAnimation(200), false, true, false, 1.0f);
            else
                setAnim(character->getSpecificAnimation(180), false, true, false, 1.0f);
            flags240 &= ~0xffu;
            flags240 |= 0x202u;
            character->resetAnimation();
        } else if (!(static_cast<int>(flags240 << 22) < 0)) {
            setAnim(character->getSpecificAnimation(202), true, true, false, 1.0f);
        }
        if (unknown308 < 200.0f)
            unknown308 += 100.0f;
        else if (unknown308 > 200.0f)
            unknown308 = 200.0f;
    } else {
        if (!(static_cast<int>(flags240 << 29) < 0)) {
            if (static_cast<int>(flags240 << 30) < 0)
                setAnim(character->getSpecificAnimation(0), false, true, false, 1.0f);
            else
                setAnim(character->getSpecificAnimation(179), false, true, false, 1.0f);
            flags240 &= ~0xffu;
            flags240 |= 0x204u;
            character->resetAnimation();
        } else if (!(static_cast<int>(flags240 << 22) < 0)) {
            setAnim(character->getSpecificAnimation(188), true, true, false, 1.0f);
        }
        if (unknown308 < 625.0f)
            unknown308 += 100.0f;
        else if (unknown308 > 625.0f)
            unknown308 = 625.0f;
    }
    const vector3d<float> front = character->GetFront();
    cameraOffset += -front * (unknown308 / 600.0f) * unknown336;
    cameraOffset.normalize();
    facing.x = front.X;
    facing.y = front.Y;
    facing.z = front.Z;
    }
}
#else
void PlayerTest::move(float direction, float magnitude)
{
    Character* character = reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(this));
    const bool canInterrupt = character->canAnimationBeInterrupted(currentAnimation);
    if (!canInterrupt)
        return;
    if (unknown372 == 14 || unknown372 == 15)
        return;
    unknown357 = false;
    if (({ struct L { int k; } u = { canInterrupt }; L t = u; t.k > 1; })) goto probeLbl;
  probeLbl:;
    const float multiplier = static_cast<float>(animationSpeedMultiplier);
    const float walkLimit = multiplier * 0.5f;
    // No-code frequency hint (canInterrupt is true, folded by DOM).
    if (({ struct L { int k; } u = { canInterrupt + 1 }; L t = u; t.k == 1; }))
        goto clampDone;
    if (physicAttributes->info->unknown0 == PhysicAttributes::MATERIAL_TYPE_WATER)
        magnitude = irr::core::clamp(magnitude, 0.0f, walkLimit);
  clampDone:;
    if (magnitude <= walkLimit) {
        const float low = multiplier * 0.3f;
        const float high = multiplier * 2.5f;
        animationSpeed = magnitude * (high - low) + low;
    } else {
        const float low = multiplier * 0.75000006f;
        const float high = multiplier * 1.25f;
        animationSpeed = magnitude * (high - low) + low;
    }

    if (targetLocked && target) {
        irr::core::vector3d<float> aim = (target->GetPosition() - character->GetPosition()).normalize();
        irr::core::vector3d<float> front = character->GetFront();
        irr::core::vector3d<float> right = character->GetRight();
        float frontAngle = atan2f(front.Y, front.X);
        float aimAngle = atan2f(aim.Y, aim.X);
        sceneNode->setRotation(sceneNode->getRotation() * irr::core::quaternion(0.0f, 0.0f, frontAngle - aimAngle));
        front = character->GetFront();
        right = character->GetRight();
        const bool forward = fabsf(direction) < 1.5707964f;
        if (magnitude <= walkLimit) {
            const unsigned int flags = flags240;
            // No-code frequency hint (canInterrupt is true, folded by DOM).
            if (({ struct L { int k; } u = { canInterrupt + 1 }; L t = u; t.k == 1; }))
                goto walkLockedPlaying;
            if (!(static_cast<int>(flags << 30) < 0)) {
                // No-code prediction hint: the copied one-field aggregate delays the
                // fold so the opcode-positive heuristic (79%) applies; folds to flags & 4.
                if (({ struct S { int k; } u = { static_cast<int>(flags & 4u) }; S t = u; t.k > 0; })) {
                    // No-code prediction hint: one-field aggregate inequality (71%);
                    // folds back to the forward test.
                    if (({ struct { unsigned int k; } fwd = { static_cast<unsigned int>(forward) + 1u }; fwd.k != 1u; })) {
                        setAnim(character->getSpecificAnimation(200), false, true, true, 1.0f);
                        // No-code frequency hint (canInterrupt is true, folded by DOM).
                        if (({ struct L { int k; } u = { canInterrupt }; L t = u; t.k < 1; }))
                            goto walkLockedElse;
                    } else
                        setAnim(150, false, true, true, 1.0f);
                } else {
                walkLockedElse:
                    // No-code frequency hint (canInterrupt is true, folded by DOM).
                    if (({ struct L { int k; } u = { canInterrupt }; L t = u; t.k > 1; }))
                        goto walkLockedStore;
                    // No-code hint: the dead tests below hide both calls from the call
                    // heuristic.
                    if (!forward) {
                        if (({ struct L { int k; } u = { canInterrupt + 1 }; L t = u; t.k == 1; }))
                            goto walkLockedStore;
                        setAnim(150, false, true, true, 1.0f);
                    } else {
                        if (({ struct L { int k; } u = { canInterrupt + 1 }; L t = u; t.k == 1; }))
                            goto walkLockedStore;
                        setAnim(character->getSpecificAnimation(180), false, true, true, 1.0f);
                    }
                }
              walkLockedStore:
                {
                    const int upperFlags = static_cast<int>(flags240) >> 8;
                    flags240 = static_cast<unsigned int>(upperFlags) << 8 | 0x202u;
                }
                playCurAnimFromStart();
            } else {
            walkLockedPlaying:
                // No-code prediction hint: an animation already playing is the
                // expected case; folds to the plain bit test.
                if (__builtin_expect(!(static_cast<int>(flags << 22) < 0), 0)) {
                    if (forward) {
                        setAnim(character->getSpecificAnimation(202), true, true, true, 1.0f);
                    } else if (static_cast<SavePrimaryInterface*>(this)->getWeapon()
                               && static_cast<SavePrimaryInterface*>(this)->getWeapon()->getWeaponType() == 7) {
                        setAnim(155, true, true, true, 1.0f);
                    } else {
                        setAnim(154, true, true, true, 1.0f);
                    }
                }
            }
            if (unknown308 < 200.0f)
                unknown308 += 100.0f;
            else if (unknown308 > 200.0f)
                unknown308 = 200.0f;
        } else {
            const unsigned int flags = flags240;
            // No-code frequency hint (canInterrupt is true, folded by DOM).
            if (({ struct L { int k; } u = { canInterrupt }; L t = u; t.k < 1; }))
                goto runLockedPlaying;
            if (!(static_cast<int>(flags << 29) < 0)) {
                // No-code prediction hint: aggregate equality (29%); folds to the bit test.
                if (({ struct S { int k; } u = { static_cast<int>(flags << 30) < 0 }; S t = u; t.k == 1; })) {
                    // No-code frequency hints (canInterrupt is true, folded by DOM).
                    if (({ struct L { int k; } u = { canInterrupt }; L t = u; t.k > 1; }))
                        goto runLockedStore;
                    if (({ struct L { int k; } u = { canInterrupt + 1 }; L t = u; t.k != 2; }))
                        goto runLockedSel156;
                    if (forward) {
                        // No-code frequency hint (canInterrupt is true, folded by DOM).
                        if (({ struct L { int k; } u = { canInterrupt }; L t = u; t.k > 1; }))
                            goto runLockedStore;
                        setAnim(character->getSpecificAnimation(0), false, true, true, 1.0f);
                    } else {
                    runLockedSel156:
                        setAnim(156, false, true, true, 1.0f);
                    }
                } else {
                    // No-code frequency hint (canInterrupt is true, folded by DOM).
                    if (({ struct L { int k; } u = { canInterrupt }; L t = u; t.k < 1; }))
                        goto runLockedStore;
                    // No-code prediction hint: opcode-positive aggregate (21%); folds to !forward.
                    if (({ struct S { int k; } u = { forward }; S t = u; t.k < 1; })) {
                        setAnim(173, false, true, true, 1.0f);
                    } else {
                        // No-code frequency hint (canInterrupt is true, folded by DOM).
                        if (({ struct L { int k; } u = { canInterrupt + 1 }; L t = u; t.k == 1; }))
                            goto runLockedStore;
                        setAnim(character->getSpecificAnimation(179), false, true, true, 1.0f);
                    }
                }
              runLockedStore:
                {
                    const int upperFlags = static_cast<int>(flags240) >> 8;
                    flags240 = static_cast<unsigned int>(upperFlags) << 8 | 0x204u;
                }
                playCurAnimFromStart();
            } else {
            runLockedPlaying:
                // No-code prediction hint: an animation already playing is the
                // expected case; folds to the plain bit test.
                if (__builtin_expect(!(static_cast<int>(flags << 22) < 0), 0)) {
                    if (forward) {
                        setAnim(character->getSpecificAnimation(188), true, true, true, 1.0f);
                    } else if (static_cast<SavePrimaryInterface*>(this)->getWeapon()
                               && static_cast<SavePrimaryInterface*>(this)->getWeapon()->getWeaponType() == 7) {
                        setAnim(149, true, true, true, 1.0f);
                    } else {
                        setAnim(148, true, true, true, 1.0f);
                    }
                }
            }
            if (unknown308 < 625.0f)
                unknown308 += 100.0f;
            else if (unknown308 > 625.0f)
                unknown308 = 625.0f;
        }
        const float angle = -direction;
        irr::core::vector3d<float> offset = character->GetPosition() - target->GetPosition();
        // No-code prediction hint: aggregate inequality (71%); folds to the length test.
        const bool far = offset.getLength() >= 100.0f;
        if (({ struct S { int k; } u = { far + 1 }; S t = u; t.k != 1; }) || cosf(angle) < 0.0f) {
        } else {
            // Close in front of the target: strafe only.
            const irr::core::vector3d<float> strafe = right * sinf(angle);
            facing.x = strafe.X;
            facing.y = strafe.Y;
            facing.z = strafe.Z;
            return;
        }
        // No-code hint: the dead test hides the cosf call from the call heuristic.
        if (({ struct L { int k; } u = { canInterrupt + 1 }; L t = u; t.k == 1; }))
            goto moveDone;
        const irr::core::vector3d<float> along = front * cosf(angle);
        facing.x = along.X;
        facing.y = along.Y;
        facing.z = along.Z;
        const irr::core::vector3d<float> strafe = right * sinf(angle);
        facing.x += strafe.X;
        facing.y += strafe.Y;
        facing.z += strafe.Z;
    } else {
    irr::core::vector3d<float> toCamera = character->GetPosition() - CameraManager::getInstance()->getPosition();
    if (target)
        toCamera = target->GetPosition() - character->GetPosition();
    toCamera = toCamera.normalize();
    const irr::core::vector3d<float> up(0.0f, 0.0f, 1.0f);
    irr::core::vector3d<float> side = up.crossProduct(toCamera);
    side = side.normalize();
    irr::core::quaternion rotation(0.0f, 0.0f, direction);
    irr::core::vector3d<float> heading = rotation * character->LevelObject::GetFront();
    const float dot = side.dotProduct(heading);
    float turn;
    // No-code layout hint: an int comparison against zero makes the second
    // comparison the then-edge of the first test (same code).
    const int greater = dot > 0.1f;
    if (greater == 0) {
    turnLess:
        // No-code layout hint: both turn arms are emitted after the -0.1 arm.
        if (({ struct S { int k; } u = { dot < -0.1f }; S t = u; t.k > 0; }))
            goto turnArmP;
        goto turnMid;
    } else {
        turn = (dot - 0.1f) * -90.0f * magnitude;
        // No-code frequency hints (canInterrupt is true, DOM folds them).
        if (({ struct L { int k; } u = { canInterrupt + 1 }; L t = u; t.k == 1; }))
            goto turnLess;
        if (({ struct L { int k; } u = { canInterrupt }; L t = u; t.k == 0; }))
            goto walkEntry;
        if (({ struct L { int k; } u = { canInterrupt }; L t = u; t.k == 0; }))
            goto runEntry;
        goto turnDone;
    }
  turnArmP:
    turn = (dot + 0.1f) * -90.0f * magnitude;
    // No-code frequency hints (canInterrupt is true, DOM folds them).
    if (({ struct L { int k; } u = { canInterrupt + 1 }; L t = u; t.k == 1; }))
        goto turnMid;
    if (({ struct L { int k; } u = { canInterrupt + 1 }; L t = u; t.k == 1; }))
        goto walkEntry;
    if (({ struct L { int k; } u = { canInterrupt }; L t = u; t.k == 0; }))
        goto runEntry;
    goto turnDone;
  turnMid:
    turn = dot * (-700.0f * magnitude * unknown336);
    // No-code frequency hints (canInterrupt is true, DOM folds them).
    if (({ struct L { int k; } u = { canInterrupt + 1 }; L t = u; t.k != 2; }))
        goto walkEntry;
    if (({ struct L { int k; } u = { canInterrupt + 1 }; L t = u; t.k == 1; }))
        goto runEntry;
  turnDone:
    sceneNode->setRotation(sceneNode->getRotation() * irr::core::quaternion(0.0f, 0.0f, turn * -0.017453292519943295f));
    if (magnitude <= walkLimit) {
        unsigned int flags;
    walkEntry:
        // No-code frequency hint (71%, folded by DOM) into the playing test.
        if (({ struct L { int k; } u = { canInterrupt }; L t = u; t.k != 1; }))
            goto walkPlaying;
        ({ walkTest: void* const l = &&walkTest; (void)l; });
        flags = flags240;

        if (!(static_cast<int>(flags << 30) < 0)) {
            // No-code frequency hint (canInterrupt is true, folded by DOM).
            if (({ struct L { int k; } u = { canInterrupt }; L t = u; t.k > 1; }))
                goto walkSel200;
            if (static_cast<int>(flags << 29) < 0) {
            walkSel200:
                setAnim(character->getSpecificAnimation(200), false, true, false, 1.0f);
            }
            else
                setAnim(character->getSpecificAnimation(180), false, true, false, 1.0f);
            {
                const int upperFlags = static_cast<int>(flags240) >> 8;
                flags240 = static_cast<unsigned int>(upperFlags) << 8 | 0x202u;
            }
            playCurAnimFromStart();
        } else {
        walkPlaying:
            // No-code prediction hint: the copied one-field aggregate hides the
            // test from the opcode heuristic, so only the call heuristic (30%)
            // applies; folds back to the plain bit test.
            if (({ struct S { int k; } u = { static_cast<int>(flags << 22) < 0 }; S t = u; t.k < 1; }))
                setAnim(character->getSpecificAnimation(202), true, true, false, 1.0f);
        }
        if (unknown308 < 200.0f)
            unknown308 += 100.0f;
        else if (unknown308 > 200.0f)
            unknown308 = 200.0f;
    } else {
        unsigned int flags;
    runEntry:
        // No-code frequency hint (50%, folded by DOM) into the playing test.
        if (({ struct L { int k; } u = { canInterrupt }; L t = u; t.k == 0; }))
            goto runPlaying;
        // No-code hint: an unused user label keeps this block separate (own
        // frequency) without forcing a preserved label, so RTL CSE still follows
        // the magnitude-test jump and reuses its zero result for the setAnim flag.
        runTest:;
        flags = flags240;
        // No-code frequency hints (canInterrupt is true, folded by DOM).
        if (({ struct L { int k; } u = { canInterrupt }; L t = u; t.k < 1; }))
            goto runPlaying;
        if (({ struct L { int k; } u = { canInterrupt }; L t = u; t.k > 1; }))
            goto runSel0;
        if (({ struct L { int k; } u = { canInterrupt + 1 }; L t = u; t.k == 1; }))
            goto runSel0;

        if (!(static_cast<int>(flags << 29) < 0)) {
            // No-code frequency hint (canInterrupt is true, folded by DOM).
            if (({ struct L { int k; } u = { canInterrupt + 1 }; L t = u; t.k == 1; }))
                goto runSelDone;
            if (static_cast<int>(flags << 30) < 0) {
            runSel0:
                setAnim(character->getSpecificAnimation(0), false, true, false, 1.0f);
            } else
                setAnim(character->getSpecificAnimation(179), false, true, false, 1.0f);
          runSelDone:
            {
                const int upperFlags = static_cast<int>(flags240) >> 8;
                flags240 = static_cast<unsigned int>(upperFlags) << 8 | 0x204u;
            }
            playCurAnimFromStart();
        } else {
        runPlaying:
            // No-code prediction hint: the copied one-field aggregate hides the
            // test from the opcode heuristic, so only the call heuristic (30%)
            // applies; folds back to the plain bit test.
            if (({ struct S { int k; } u = { static_cast<int>(flags << 22) < 0 }; S t = u; t.k == 0; }))
                setAnim(character->getSpecificAnimation(188), true, true, false, 1.0f);
        }
        if (unknown308 < 625.0f)
            unknown308 += 100.0f;
        else if (unknown308 > 625.0f)
            unknown308 = 625.0f;
    }
    if (({ struct L { int k; } u = { canInterrupt }; L t = u; t.k > 1; })) goto probe1;
  probe1:;
    if (({ struct L { int k; } u = { canInterrupt }; L t = u; t.k > 1; })) goto probe2;
  probe2:;
    if (({ struct L { int k; } u = { canInterrupt }; L t = u; t.k > 1; })) goto probe3;
  probe3:;
    if (({ struct L { int k; } u = { canInterrupt }; L t = u; t.k > 1; })) goto probe4;
  probe4:;
    const irr::core::vector3d<float> front = character->GetFront();
    const float fz = front.Z;
    const float fy = front.Y;
    const float fx = front.X;
    cameraOffset += -front * (unknown308 / 600.0f) * unknown336;
    cameraOffset.normalize();
    facing.x = fx;
    facing.y = fy;
    facing.z = fz;
    }
  moveDone:;
}
#endif
void PlayerTest::updateAnim(float elapsed)
{
    if (currentAnimation != -1 && unknown164Pointer) {
        if (_ZN9Character15updateAnimationEf(this, elapsed))
            switchAnim();
    }
    PhysicInfo* info = physicAttributes->info;
    if (info->unknown0 == PhysicAttributes::MATERIAL_TYPE_CLIFF) {
        b2Vec2 push(info->vector48.X, info->vector48.Y);
        b2Body* body = collisionBody;
#if defined(__APPLE__)
        b2Vec2 velocity = body->linearVelocity;
        body->linearVelocity = b2Vec2(velocity.x + 5.0f * push.x, velocity.y + 5.0f * push.y);
#else
        const float velocityY = body->linearVelocity.y;
        const float velocityX = body->linearVelocity.x;
        b2Vec2 velocity(velocityX, velocityY);
        body->linearVelocity.y = velocity.y + push.y * 5.0f;
        body->linearVelocity.x = velocity.x + push.x * 5.0f;
#endif
    }
}

extern "C" float cosf(float);

// Separate mask and compare statements keep the retail and/cmp form.
static inline bool hasFlags(unsigned int flags, unsigned int mask)
{
    return (flags & mask) == mask;
}
extern "C" void _ZN15CControlManager6updateEv(CControlManager*);
extern "C" void _ZN10PlayerTest20updateCarInteractionEv(PlayerTest*);
extern "C" bool _ZN10PlayerTest6moveToERK7Vehicle(PlayerTest*, const Vehicle&);
extern "C" void _ZN10PlayerTest15onTargetReachedEv(PlayerTest*);

#if defined(__APPLE__)
// iPad 1.0.0: helpers that -Os keeps out of line; the retail names are unknown.
// 0x32a90: maps a value from one range onto another.
float __attribute__((noinline)) unknown32a90(float value, float inMin, float inMax, float outMin, float outMax)
{
    if (inMax - inMin == 0.0f)
        return (outMin + outMax) * 0.5f;
    return (value - inMin) / (inMax - inMin) * (outMax - outMin) + outMin;
}
// 0x38530: the 0x4000 state bit is set and the 0x2000 one is not.
struct CharacterStateView { unsigned char pad0[0x104]; unsigned int flags; };
bool __attribute__((noinline)) unknown38530(const CharacterStateView& character)
{
    if (static_cast<int>(character.flags << 17) < 0) // tested by sign: keeps tst
        return !(character.flags & 0x2000u);
    return false;
}

// iPad 1.0.0 (0x375a0): the gotos keep the retail block order.
void PlayerTest::Update()
{
    using irr::core::vector3d;
    Application* application = Application::GetInstance();
    irr::IrrlichtDevice* device = application->GetDevice();
    if (turning && turnToward(turnDirection, turnSpeed)) {
        setAnimation(getSpecificAnimation(165), 1.0f, false, false, false);
        turning = false;
        turnDirection = vector3d<float>(0.0f, 0.0f, 0.0f);
    }
    int now;
    int previousTime;
    bool hitByCar;
    CHudManager* hud;
    int storage[(sizeof(EvNPCVehicle) + 3) / 4];
    now = device->getTimer()->getRealTime();
    previousTime = unknown388;
    if (!ScriptManager::getInstance()->isInCinematic())
        goto checkDestination;
    if (!(flags240 & 0x1000u))
        goto keepDestination;
checkDestination:
    CheckDestination();
destinationDone:
    if (physicAttributes->info->unknown0 == PhysicAttributes::MATERIAL_TYPE_DEATH_WATER)
        health = 0;
    if (static_cast<int>(flags240 << 17) < 0)
        goto checkWanted;
    if (static_cast<int>(flags240 << 18) < 0)
        goto checkWanted;
    if (health > 0)
        goto checkWanted;
    hitByCar = isInHitByCarAnimation();
    // Tested as a function pointer: GCC's tree passes then do not learn that
    // hitByCar is false below, only its register passes do.
    if (reinterpret_cast<void (*)()>(static_cast<int>(hitByCar)) != 0)
        goto checkWanted;
    // die(!isInVehicle() && !flag). hitByCar is false here, so hitByCar >> 1 is
    // false too; that form keeps the vehicle block second, for retail's r1.
    die(({
        bool ragdoll;
        if (static_cast<Character*>(this)->isInVehicle())
            goto riding;
        ragdoll = !reinterpret_cast<const bool&>(unknown384[0]);
        goto dying;
    riding:
        ragdoll = static_cast<unsigned int>(hitByCar) >> 1;
    dying:
        ragdoll;
    }));
    {
        const int soundChoice = lrand48() % 2;
        if (soundChoice == 0)
            SoundManager::getInstance()->unknown316fc(138, false, 0, true);
        else if (soundChoice == 1)
            SoundManager::getInstance()->unknown316fc(127, false, 0, true);
    }
    goto afterWanted;
wanted: {
        WantedLevelManager* wanted = WantedLevelManager::getInstance();
        wanted->unknown8 = 0;
        wanted->_processWantedLevel();
    }
afterWanted:
    collisionBody->angularVelocity = 0.0f;
    if (!(flags240 & 0x800u)) {
        checkForWeaponReload();
        if (flags240 & 0x8000u) {
            turnToward(vector3d<float>(adjustedDestination));
            animationFlag149 = true;
            vector3d<float> position = GetPosition();
            position.Z = destination.Z;
            const float dx = destination.X - position.X, dy = destination.Y - position.Y, dz = destination.Z - position.Z;
            if (dx * dx + dy * dy + dz * dz < destinationLimitSquared) {
                flags240 &= ~0x8000u;
                Stop();
                startTurn(8.0f);
            }
        }
        // 0.12 and 0.08 scaled by 0.625: retail's two literals are one bit below 0.075 and 0.05.
        unknown336 = unknown32a90((device->getTimer()->getRealTime() - unknown332) / 1000.0f, 0.0f, 0.4f, 0.12f * 0.625f, 0.08f * 0.625f);
        if (movementKeys[0] && unknown336 >= -0.001f)
            move(0.0f, 1.0f);
        if (movementKeys[1])
            move(1.5707964f, 1.0f);
        if (movementKeys[2])
            move(3.1415927f, 1.0f);
        if (movementKeys[3])
            move(-1.5707964f, 1.0f);
        if (targetLocked && target) {
            if (target->isDead()) {
                onObjectKilled(target);
                _SetTarget(0, !ScriptManager::getInstance()->isInCinematic());
            } else if (!GS3DStuff::isObjectVisible(target)) {
                _SetTarget(0, !ScriptManager::getInstance()->isInCinematic());
            } else if (!(flags240 & 0xfeu)) {
                lockUpdatePending = orientTowards(GetPosition() - target->GetPosition());
            }
            if (target) {
                const vector3d<float>& normal = (target->GetPosition() - GetPosition()).normalize();
                const float dot = normal.X * 0.0f + normal.Y * 0.0f + normal.Z * 1.0f;
                if (!(abs(static_cast<int>(dot)) > cos(0.2617994f)))
                    goto targetDone;
                _SetTarget(0, true);
            }
        }
targetDone:
        if (unknown368) {
            if (!ScriptManager::getInstance()->isInCinematic())
                goto checkRaised;
            if (!unknown377)
                goto checkRaised;
            unknown368 = 0;
            goto carDone;
raise:
            {
                // Raw storage: the retail code does not run the event's empty destructor.
                application->GetEventManager()->raise(*new (storage) EvNPCVehicle(10, static_cast<Vehicle*>(unknown312)));
            }
            flags240 |= 0x1000u;
raised:
            if (!unknown312)
                goto cancelled;
            if (!unknown368->isDead())
                goto moveToCar;
cancelled:
            onTargetCancelled();
            goto carDone;
reached:
            _ZN10PlayerTest15onTargetReachedEv(this);
        }
carDone:
        if (unknown372)
            _ZN10PlayerTest20updateCarInteractionEv(this);
        else if (!vehicleVisibleInCinematic)
            finishedStopDriving();
        if (!sceneNode->isVisible())
            sceneNode->setVisible(true);
        if (!shadowNode->isVisible())
            shadowNode->setVisible(true);
        updateAnim(static_cast<float>(now - previousTime));
        vector3d<float> position = GetPosition();
        shadowBaseHeight = physicAttributes->GetHeight(GetPosition(), 0, false);
        sceneNode->setPosition(vector3d<float>(position.X, position.Y,
            shadowBaseHeight + unknown156));
        sceneNode->updateAbsolutePosition(false);
        if (isCurrentAnimation(-1) && health > 0)
            setAnimation(164, 1.0f, false, false, false);
        if (unknown260 && !isCurrentAnimation(15) &&
            !isCurrentAnimation(13) && !isCurrentAnimation(16) &&
            !isCurrentAnimation(14) && !isCurrentAnimation(30) &&
            !isCurrentAnimation(31) && !isCurrentAnimation(32) &&
            !isCurrentAnimation(33) && !isCurrentAnimation(7) &&
            !isCurrentAnimation(8)) {
            resetCollisions();
            unknown260 = false;
        }
        unknown332 = device->getTimer()->getRealTime();
    } else if (vehicle) {
        checkForWeaponReload();
        if (sceneNode->isVisible())
            sceneNode->setVisible(false);
        if (shadowNode->isVisible())
            shadowNode->setVisible(false);
    }
    _ZN15CControlManager6updateEv(application->GetControlManager());
    if (unknown4 & 16u)
        vehicle->GetSpeed();
    else
        SetSpeed();
    hud = application->GetHudManager();
    if (closestShop && !unknown312) {
        int radius = closestShop->getRadius();
        float radiusSquared = radius * radius;
        float distance = closestShop->GetPosition().getDistanceFromSQ(GetPosition());
        if (!(radiusSquared > distance))
            goto awayFromShop;
        if (!hud->isNearShop())
            hud->nearShop();
        goto shopDone;
awayFromShop:
        if (hud->isNearShop()) {
            hud->notNearShop();
            closestShop = 0;
        }
    } else if (hud->isNearShop()) {
        hud->notNearShop();
        closestShop = 0;
    }
shopDone:
    unknown388 = now;
    return;
keepDestination:
    adjustedDestination = destination;
    goto destinationDone;
checkWanted:
    if (unknown38530(reinterpret_cast<const CharacterStateView&>(static_cast<SavePositionInterface&>(*this))))
        goto wanted;
    goto afterWanted;
checkRaised:
    if (flags240 & 0x1000u)
        goto raised;
    goto raise;
moveToCar:
    if (_ZN10PlayerTest6moveToERK7Vehicle(this, *static_cast<Vehicle*>(unknown368)))
        goto reached;
    goto carDone;
}
#else
void PlayerTest::Update()
{
    using irr::core::vector3d;
    Application* application = Application::GetInstance();
    irr::IrrlichtDevice* device = application->GetDevice();
    if (turning && turnToward(turnDirection, turnSpeed)) {
        setAnimation(getSpecificAnimation(165), 1.0f, false, false, false);
        turning = false;
        turnDirection = vector3d<float>(0.0f, 0.0f, 0.0f);
    }
    int now = device->getTimer()->getRealTime();
    int previousTime = unknown388;
    if (!ScriptManager::getInstance()->isInCinematic() || (flags240 & 0x1000u))
        CheckDestination();
    else
        adjustedDestination = destination;
    if (physicAttributes->info->unknown0 == PhysicAttributes::MATERIAL_TYPE_DEATH_WATER)
        health = 0;
    if (!hasFlags(flags240, 0x4000u)) {
        if (!(flags240 & 0x2000u) && health <= 0) {
            if (!isInHitByCarAnimation()) {
                die(!(((flags240 & 0x400u) && static_cast<Character*>(this)->getVehicle()) || unknown384[0]));
                int soundChoice = lrand48() % 2;
                if (soundChoice == 0) {
                    SoundManager* sound = SoundManager::getInstance();
                    sound->unknown140 = true;
                    sound->playEx(138, 0, false, 1.0f, 0, true, 1.0f, 0);
                    sound->unknown140 = false;
                } else if (soundChoice == 1) {
                    SoundManager* sound = SoundManager::getInstance();
                    sound->unknown140 = true;
                    sound->playEx(127, 0, false, 1.0f, 0, true, 1.0f, 0);
                    sound->unknown140 = false;
                }
                goto afterWanted;
            }
            if (hasFlags(flags240, 0x4000u))
                goto checkWanted;
        }
    } else {
checkWanted:
        if (!hasFlags(flags240, 0x2000u)) {
            WantedLevelManager* wanted = WantedLevelManager::getInstance();
            wanted->unknown8 = 0;
            wanted->_processWantedLevel();
        }
    }
afterWanted:
    collisionBody->angularVelocity = 0.0f;
    if (flags240 & 0x800u) {
        if (vehicle) {
            if (sceneNode->isVisible())
                sceneNode->setVisible(false);
            if (shadowNode->isVisible())
                shadowNode->setVisible(false);
        }
    } else {
        checkForWeaponReload();
        if (flags240 & 0x8000u) {
            turnToward(vector3d<float>(adjustedDestination));
            animationFlag149 = true;
            vector3d<float> position = GetPosition();
            position.Z = destination.Z;
            if (destination.getDistanceFromSQ(position) < destinationLimitSquared) {
                flags240 &= ~0x8000u;
                Stop();
                startTurn(8.0f);
            }
        }
        unknown336 = (device->getTimer()->getRealTime() - unknown332) / 1000.0f;
        if (movementKeys[0] && unknown336 >= -0.001f)
            move(0.0f, 1.0f);
        if (movementKeys[1])
            move(1.5707964f, 1.0f);
        if (movementKeys[2])
            move(3.1415927f, 1.0f);
        if (movementKeys[3])
            move(-1.5707964f, 1.0f);
        if (targetLocked && target) {
            if (target->isDead()) {
                onObjectKilled(target);
                _SetTarget(0, !ScriptManager::getInstance()->isInCinematic());
            } else if (target->sceneNode && target->sceneNode->isVisible()) {
                if (!(flags240 & 0xfeu))
                    lockUpdatePending = orientTowards(GetPosition() - target->GetPosition());
            } else {
                _SetTarget(0, !ScriptManager::getInstance()->isInCinematic());
            }
            if (target) {
                const vector3d<float> normal = (target->GetPosition() - GetPosition()).normalize();
                const float dot = normal.dotProduct(vector3d<float>(0.0f, 0.0f, 1.0f));
                if (__builtin_fabsf(dot) > cosf(0.2617994f))
                    _SetTarget(0, true);
            }
        }
        if (unknown368) {
            if (ScriptManager::getInstance()->isInCinematic() && unknown377) {
                unknown368 = 0;
            } else {
                if (!hasFlags(flags240, 0x1000u)) {
                    application->GetEventManager()->raise(EvNPCVehicle(10, static_cast<Vehicle*>(unknown312)));
                    flags240 |= 0x1000u;
                }
                if (unknown312 && !unknown368->isDead()) {
                    if (_ZN10PlayerTest6moveToERK7Vehicle(this, *static_cast<Vehicle*>(unknown368)))
                        _ZN10PlayerTest15onTargetReachedEv(this);
                } else {
                    onTargetCancelled();
                }
            }
        }
        if (unknown372)
            _ZN10PlayerTest20updateCarInteractionEv(this);
        else if (!vehicleVisibleInCinematic)
            finishedStopDriving();
        if (!sceneNode->isVisible())
            sceneNode->setVisible(true);
        if (!shadowNode->isVisible())
            shadowNode->setVisible(true);
        updateAnim(static_cast<float>(now - previousTime));
        vector3d<float> position = GetPosition();
        shadowBaseHeight = physicAttributes->GetHeight(GetPosition(), 0, false);
        sceneNode->setPosition(vector3d<float>(position.X, position.Y,
            shadowBaseHeight + unknown156));
        sceneNode->updateAbsolutePosition(false);
        if (isCurrentAnimation(-1) && health > 0)
            setAnimation(164, 1.0f, false, false, false);
        if (unknown260 && !isCurrentAnimation(15) &&
            !isCurrentAnimation(13) && !isCurrentAnimation(16) &&
            !isCurrentAnimation(14) && !isCurrentAnimation(30) &&
            !isCurrentAnimation(31) && !isCurrentAnimation(32) &&
            !isCurrentAnimation(33) && !isCurrentAnimation(7) &&
            !isCurrentAnimation(8)) {
            resetCollisions();
            unknown260 = false;
        }
        unknown332 = device->getTimer()->getRealTime();
    }
    _ZN15CControlManager6updateEv(application->GetControlManager());
    if (unknown4 & 16u)
        vehicle->GetSpeed();
    else
        SetSpeed();
    CHudManager* hud = application->GetHudManager();
    if (closestShop && !unknown312) {
        int radius = closestShop->getRadius();
        float radiusSquared = radius * radius;
        float distance = (closestShop->GetPosition() - GetPosition()).getLengthSQ();
        if (radiusSquared > distance) {
            if (!hud->isNearShop())
                hud->nearShop();
        } else if (hud->isNearShop()) {
            hud->notNearShop();
            closestShop = 0;
        }
    } else if (hud->isNearShop()) {
        hud->notNearShop();
        closestShop = 0;
    }
    unknown388 = now;
}
#endif

void PlayerTest::setAnim(int animation, bool loop, bool force, bool mirror, float speed)
{
    Character* character = this;
    if (character->setAnimation(animation, speed, loop, force, mirror) && unknown168Pointer) {
#if defined(__APPLE__)
        const irr::core::vector3d<float>& rootPosition = static_cast<irr::scene::ISceneNode*>(unknown168Pointer)->getPosition();
#else
        const irr::core::vector3d<float> rootPosition = static_cast<irr::scene::ISceneNode*>(unknown168Pointer)->getPosition();
#endif
        const float x = rootPosition.X;
        const float y = rootPosition.Y;
        unknown68 = x;
        unknown72 = y;
    }
}

#if defined(__APPLE__)
void PlayerTest::initDriving(bool value)
{
    CControlManager* controls = Application::GetInstance()->GetControlManager();
    unknown377 = value;
    if (ScriptManager::getInstance()->isInCinematic() && value)
        return;

    _SetTarget(0, true);
    if (!unknown368) {
        controls->unknown4ccfc(false);
        unknown368 = unknown312;
        if (ScriptManager::getInstance()->isInCinematic())
            return;
        CameraManager::getInstance()->goBehind(unknown368);
        CameraManager::getInstance()->setTouchScreenInputs(false);
        return;
    }
    {
        controls->unknown4ccfc(true);
        if (!ScriptManager::getInstance()->isInCinematic())
            CameraManager::getInstance()->setTouchScreenInputs(true);

        Character* character = reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(this));
        setAnim(character->getSpecificAnimation(165), true, false, false, 1.0f);
        justStoleCar(static_cast<Vehicle*>(unknown312));

        unknown368 = 0;
        const unsigned int flags = flags240;
        unknown312 = 0;
        flags240 = flags & ~moveToTargetFlag;
    }
}
#else
void PlayerTest::initDriving(bool value)
{
    unknown377 = value;
    if (ScriptManager::getInstance()->isInCinematic() && value)
        return;

    _SetTarget(0, true);
    if (!unknown368) {
        unknown368 = unknown312;
        if (ScriptManager::getInstance()->isInCinematic())
            return;
        CameraManager::getInstance()->goBehind(unknown368);
        CameraManager::getInstance()->setTouchScreenInputs(false);
        return;
    }
    {
        if (!ScriptManager::getInstance()->isInCinematic())
            CameraManager::getInstance()->setTouchScreenInputs(true);

        Character* character = reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(this));
        setAnim(character->getSpecificAnimation(165), true, false, false, 1.0f);
        justStoleCar(static_cast<Vehicle*>(unknown312));

        unknown368 = 0;
        const unsigned int flags = flags240;
        unknown312 = 0;
        flags240 = flags & ~moveToTargetFlag;
    }
}
#endif

#include "../world/Map.h"
#include "../core/Material.h"
#include "../core/Collada.h"
#include "../rendering/GS3DStuff.h"
#include "../persistence/SaveGame.h"
namespace retail_player_context_text {
// Context model and bone names, placed at their retail addresses.
extern const char normal[] __attribute__((visibility("hidden")));
extern const char jail[] __attribute__((visibility("hidden")));
// The bone name is the retail string NPC.cpp also uses.
extern const char bip[] __attribute__((visibility("hidden")));
}
struct PlayerContextStorageView {
    irr::scene::ISceneNode* nodes[2];
    Character::AnimationInfo animations[2];
};
typedef char PlayerContextStorageExtent[sizeof(PlayerContextStorageView)==40?1:-1];
class Box2DUserInfo {
public:
    Box2DUserInfo(LevelObject* owner,irr::scene::ISceneNode* node)
        : owner(owner),node(node),lowerHeight(0),upperHeight(0),unknown16(0),unknown20(0),flag24(false),flag25(false) {}
    LevelObject* owner;
    irr::scene::ISceneNode* node;
    float lowerHeight,upperHeight,unknown16,unknown20;
    bool flag24,flag25;
};
typedef char PlayerBodyDataExtent[sizeof(Box2DUserInfo)==28?1:-1];
void PlayerTest::switchContext(eContext next,bool save)
{
    int previous=contextWord;
    if(previous==next)return;
    ScriptManager* scripts=ScriptManager::getInstance();
    scripts->freezeRunningScripts(0,context);
    contextWord=next;
    ScriptManager::getInstance()->unlockFrozenScripts();
    Application* app=Application::GetInstance();
    irr::core::vector3d<float> position;
    irr::core::quaternion rotation;
    if(sceneNode) {
        position=sceneNode->getPosition();
        rotation=sceneNode->getRotation();
    }
    WantedLevelManager::getInstance()->resetWantedLevel();
    const int nodeIndex=contextWord;
    if(!inactiveContextNodes[contextWord]) {
        const char* filename=0;
        switch(contextWord) {
        case Context1: filename=retail_player_context_text::jail; break;
        case Context0: filename=retail_player_context_text::normal; break;
        }
        sceneNode=irr::collada::CColladaDatabase::constructScene(filename,&irr::collada::CColladaDatabase::DefaultFactory);
        inactiveContextNodes[nodeIndex]=sceneNode;
        Character* const self=reinterpret_cast<Character*>(reinterpret_cast<char*>(this)+4);
        Character::AnimationInfo& animation=*reinterpret_cast<Character::AnimationInfo*>(&self->unknown164Pointer);
#if defined(__APPLE__)
        self->bindAnimation("Bip01-node",animation,0); // iPad: addresses the literal directly
#else
        self->bindAnimation(retail_player_context_text::bip,animation,0);
#endif
        contextAnimations[contextWord]=*reinterpret_cast<ContextAnimation*>(&animation);
        GS3DStuff::SetMaterialFlag(sceneNode,irr::video::MaterialFlag16,true);
        GS3DStuff::SetMaterialFlag(sceneNode,irr::video::MaterialFlag2,true);
        GS3DStuff::SetMaterialFlag(sceneNode,irr::video::MaterialFlag4,true);
        GS3DStuff::SetMaterialFiltering(sceneNode,false,true);
        GS3DStuff::SetColor(sceneNode,irr::video::SColor(255,63,63,63),GS3DStuff::Color3);
        GS3DStuff::SetColor(sceneNode,irr::video::SColor(255,255,255,255),GS3DStuff::Color0);
        GS3DStuff::SetColor(sceneNode,irr::video::SColor(255,255,255,255),GS3DStuff::Color1);
        GS3DStuff::SetColor(sceneNode,irr::video::SColor(255,229,229,229),GS3DStuff::Color2);
        GS3DStuff::SetCulling(sceneNode,static_cast<irr::scene::E_CULLING_TYPE>(2));
        GS3DStuff::CleanNode(sceneNode);
        irr::IrrlichtDevice* device=app->GetDevice();
        device->getVideoDriver();
        device->getSceneManager()->getRootSceneNode()->addChild(sceneNode);
    } else {
        sceneNode=inactiveContextNodes[contextWord];
        *reinterpret_cast<ContextAnimation*>(&unknown164Pointer)=contextAnimations[contextWord];
    }
    sceneNode->setRotation(rotation);
    sceneNode->setPosition(position);
    if(collisionBody->data) ::operator delete(collisionBody->data);
#if defined(__APPLE__)
    // iPad: the shared class, whose constructor is called out of line (0x2f550).
    collisionBody->data=new PhysicsBodyData(this,GS3DStuff::FindAMesh(sceneNode));
#else
    collisionBody->data=new Box2DUserInfo(this,GS3DStuff::FindAMesh(sceneNode));
#endif
    irr::core::vector3d<float> direction=GetFront();
    facing.x=direction.X;facing.y=direction.Y;facing.z=direction.Z;
    setAnimation(165,1.0f,false,false,false);
    resetCollisions();
    app->GetHudManager()->switchWeapon(0);
    app->GetHudManager()->showCash(contextWord==Context0);
    irr::video::ITexture* sky=contextWord==Context1?0:GS3DStuff::getSkyBoxTexture();
    if(sky!=GS3DStuff::getSkyBox()->getMaterial(0).layers[0].texture) {
        GS3DStuff::setSkyColor(contextWord==Context1);
        GS3DStuff::getSkyBox()->setMaterialTexture(0,sky);
        GS3DStuff::getSkyBox()->notifyMaterialChanged();
    }
    Map::getInstance()->setMap(static_cast<Map::eMapType>(contextWord==Context1));
    app->GetHudManager()->retroEffect(contextWord==Context1);
    if(save && previous!=AnyContext) {
        SaveGame game;
        game.SampleAndSave(SaveGame::GetDefaultFilename());
    }
#if defined(__APPLE__)
    GS3DStuff::getSkyBox()->notifyMaterialChanged();
#endif
}

#include "../vehicles/VehicleBodyShapes.h"
#include "../meta/Factions.h"

PlayerTest::PlayerTest(b2World* world)
    : Character(8)
{
    unknown308 = 0.0f;
    unknown312 = 0;
    unknown316 = 0;
    closestShop = 0;
    unknown324 = 0;
    attackState = 0;
#if defined(__APPLE__)
    unknown336 = 0.0f;
#endif
    unknown340 = 0.0f;
    unknown344 = 0.0f;
    unknown348 = 0.0f;
    unknown352 = false;
    lockRequested = false;
    targetLocked = false;
    lockUpdatePending = false;
    combatMode = false;
    unknown357 = false;
    unknown359 = false;
    unknown364 = 0;
    unknown368 = 0;
    unknown372 = 0;
    vehicleVisibleInCinematic = true;
    unknown377 = 0;
    movementKeys[0] = false;
    movementKeys[1] = false;
    movementKeys[2] = false;
    movementKeys[3] = false;
    damageDisabled = false;
    flag383 = false;
    unknown384[0] = 0;
    speed = 0.0f;
    richAsCroesusEnabled = false;
    unknown417 = false;
    cash = 10000;
    unknown424 = false;
    contextWord = -1;
    unknown440 = 0;
    unknown444 = 0;
    unknown448 = 0;
    contextRecords[0].node = 0;
    contextRecords[0].data0 = 0;
    contextRecords[0].data1 = 0;
    contextRecords[0].data2 = 0;
    contextRecords[1].node = 0;
    contextRecords[1].data0 = 0;
    contextRecords[1].data1 = 0;
    contextRecords[1].data2 = 0;
    photoTargets.data = 0;
    photoTargets.allocated = 0;
    photoTargets.used = 0;
    photoTargets.free_when_destroyed = true;
    photoTargets.is_sorted = true;
    photoTargets.unknown16 = 1;
    weaponSwitchLocked = false;
    __builtin_memset(inactiveContextNodes, 0, sizeof(inactiveContextNodes));
    __builtin_memset(contextValues, 0, sizeof(contextValues));
    s_player = this;
    irr::IrrlichtDevice* device = Application::GetInstance()->GetDevice();
    int moveFlags = static_cast<int>(movementFlags) >> 8;
    movementFlags = (moveFlags << 8) | 1;
    device->getSceneManager();
    currentAnimation = 999999;
    unknown332 = 0;
    physicAttributes = new PhysicAttributes(1, 0);
    _SetTarget(0, false);
    b2BodyDef bodyDef;
#if !defined(__APPLE__)
    bodyDef.linearDamping = 0.0f;
    bodyDef.angularDamping = 0.0f;
    bodyDef.isBullet = false;
#endif
    bodyDef.position.SetZero();
    bodyDef.allowSleep = true;
    collisionBody = world->CreateBody(&bodyDef);
    b2CircleDef shape;
    shape.radius = 0.5f;
    shape.density = 1.0f;
#if defined(__APPLE__)
    shape.restitution = 0.0f;
#endif
    shape.friction = 0.3f;
    shape.filter.categoryBits = 2;
    shape.filter.maskBits = 0xffff;
    shape.filter.groupIndex = physicAttributes->getIndex() + 1;
    collisionFilter = shape.filter;
    collisionBody->CreateShape(&shape);
    collisionBody->SetMassFromShapes();
    b2MassData massData;
    massData.I = collisionBody->inertia;
    massData.center = collisionBody->localCenter;
    massData.mass = 0.01f;
    collisionBody->SetMass(&massData);
    this->world = world;
    unknown388 = device->getTimer()->getRealTime();
    maxHealth = 300;
    health = 300;
    unknown4 = 3;
    objectType = 254;
    LevelObject::s_type[254] = 8;
    Factions::init();
}

// The context model names switchContext loads.
const char retail_player_context_text::normal[] = "./char_pthug.bdae";
const char retail_player_context_text::jail[] = "./char_pthug_jail.bdae";
