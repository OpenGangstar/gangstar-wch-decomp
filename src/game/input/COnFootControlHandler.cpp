/*
 * COnFootControlHandler
 *
 * Original file: COnFootControlHandler.cpp
 * Area:          input
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of COnFootControlHandler.cpp here, in the order they appear in the library.
 */

// Recovered translation-unit SDK and AI startup callbacks.
#include "../core/Sections.h"
#include "COnFootControlHandler.h"
#include "../ui/VirtualButtonEvent.h"
#include "../ui/GSInGameMenu.h"
#include "../scripting/ScriptManager.h"
#include "../audio/SoundManager.h"
#include "CControlManager.h"
#include "StickMoveEvent.h"
#include "../combat/Weapon.h"
#include "../combat/WeaponManager.h"
#include "../core/SceneNode.h"
#include "../core/IrrlichtDevice.h"
#include "../app/Application.h"
#include "../ui/Shop.h"
#include "../characters/PlayerTest.h"
#include "../core/LocalStartupStorage.h"
#include "../core/LocalStartupText.h"
#include "../ai/StateMachine.h"
#if defined(__APPLE__)
extern "C" int printf(const char*, ...);
#endif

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

extern "C" {
static void __tcf_4()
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
static void _GLOBAL__I__ZN21COnFootControlHandlerC2EP15CControlManager() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN21COnFootControlHandlerC2EP15CControlManager;
static void _GLOBAL__I__ZN21COnFootControlHandlerC2EP15CControlManager()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}

COnFootControlHandler::~COnFootControlHandler()
{
    COnFootControlHandler::deactivate();
}

#if defined(__APPLE__)
// iPad (0x4ddbc, 0x4de44): no keyboard event (id 0) is attached.
void COnFootControlHandler::deactivate()
{
    EventManager* events = Application::GetInstance()->GetEventManager();
    events->detach(7, this);
    events->detach(8, this);
    events->detach(13, this);
}

void COnFootControlHandler::activate()
{
    EventManager* events = Application::GetInstance()->GetEventManager();
    events->attach(7, this);
    events->attach(8, this);
    events->attach(13, this);
}
#else
void COnFootControlHandler::deactivate()
{
    updateOnFootEvents<&EventManager::detach>();
}

void COnFootControlHandler::activate()
{
    updateOnFootEvents<&EventManager::attach>();
}
#endif

#if !defined(__APPLE__)
void COnFootControlHandler::releaseKeyboardKeys()
{
    PlayerTest* player = PlayerTest::GetPlayer();
    player->movementKeys[0] = false;
    player->movementKeys[1] = false;
    player->movementKeys[2] = false;
    player->movementKeys[3] = false;
}
#endif

inline __attribute__((always_inline)) void COnFootControlHandler::resetInput()
{
    unknown12 = true;
    unknown13 = false;
    unknown16 = 0;
}

void COnFootControlHandler::init()
{
    resetInput();
}

COnFootControlHandler::COnFootControlHandler(CControlManager* manager) : controlManager(manager)
{
    resetInput();
}

void COnFootControlHandler::handleWeaponSwitched()
{
    PlayerTest::GetPlayer()->switchWeapon(false);
}

void COnFootControlHandler::handleEnterCarPressed()
{
    PlayerTest::GetPlayer()->initDriving(true);
}

void COnFootControlHandler::handleEnterShopPressed()
{
    Shop* shop = PlayerTest::GetPlayer()->closestShop;
    if (shop)
        shop->trigger(true);
}

void COnFootControlHandler::handleLockPressed()
{
    PlayerTest* player = PlayerTest::GetPlayer();
    if (player->targetLocked)
        controlManager->resetCombatTimestamp();
    player->toggleLock();
}

void COnFootControlHandler::handleStickReleased(bool fast)
{
    PlayerTest* player = PlayerTest::GetPlayer();
    player->stopMoving(fast);
    if (player->combatMode)
        player->resumeAttacking();
    unknown13 = false;
}

void COnFootControlHandler::handleStickMove(EvStickMove* event)
{
    if (event->magnitude > 0.0f) {
        PlayerTest::GetPlayer()->move(event->direction, event->magnitude);
        unknown13 = true;
        controlManager->resetStickState();
    }
}

void COnFootControlHandler::handleAttackReleased()
{
#if defined(__APPLE__)
    printf("released\n"); // iPad debug trace (puts)
#endif
    unknown16 = 0;
    controlManager->combatTimestamp = Application::GetInstance()->GetDevice()->getTimer()->getRealTime();
    const int weaponType = static_cast<SavePrimaryInterface*>(PlayerTest::GetPlayer())->getWeapon()->getWeaponType();
    if (weaponType == 0) {
        if (controlManager->unknown44 && controlManager->unknown28[3] == 1) {
            controlManager->unknown44 = false;
            controlManager->unknown28[3] = 0;
        }
        controlManager->unknown28[2] = controlManager->combatTimestamp;
    } else {
        controlManager->unknown28[0] = controlManager->combatTimestamp;
    }
}

void COnFootControlHandler::handleAttackHeld()
{
#if defined(__APPLE__)
    printf("held\n"); // iPad debug trace (puts)
#endif
    Application* application = Application::GetInstance();
    unknown16 = 2;
    if (static_cast<SavePrimaryInterface*>(PlayerTest::GetPlayer())->getWeapon()->getWeaponType() == 0)
        return;

    controlManager->combatTimestamp = application->GetDevice()->getTimer()->getRealTime();
    if (controlManager->combatTimestamp >= controlManager->unknown28[1] + 500u)
        controlManager->unknown46 = true;

    if (unknown12) {
        handleStickReleased(true);
        unknown12 = false;
        PlayerTest::GetPlayer()->attack(true);
    } else {
        PlayerTest::GetPlayer()->attack(false);
    }
}

void COnFootControlHandler::handleAttackPressed()
{
#if defined(__APPLE__)
    printf("pressed\n"); // iPad debug trace (puts)
#endif
    Application* application = Application::GetInstance();
    unknown16 = 1;
#if defined(__APPLE__)
    // iPad: the melee case is written first
    if (application->GetWeaponManager()->getCurrentWeapon()->getWeaponType() == 0) {
        if ((PlayerTest::GetPlayer()->flags240 & 0x10000000u) && !controlManager->unknown44)
            controlManager->unknown28[3] = 1;
    } else {
        controlManager->unknown28[0] = 0;
        controlManager->unknown46 = false;
        controlManager->unknown28[1] = controlManager->combatTimestamp;
    }
#else
    if (application->GetWeaponManager()->getCurrentWeapon()->getWeaponType() != 0) {
        controlManager->unknown28[0] = 0;
        controlManager->unknown46 = false;
        controlManager->unknown28[1] = controlManager->combatTimestamp;
    } else if ((PlayerTest::GetPlayer()->flags240 & 0x10000000u) && !controlManager->unknown44) {
        controlManager->unknown28[3] = 1;
    }
#endif

    controlManager->combatTimestamp = application->GetDevice()->getTimer()->getRealTime();
    handleStickReleased(true);
    PlayerTest* player = PlayerTest::GetPlayer();
    player->attack(!controlManager->unknown45 || unknown13);
    unknown12 = false;
    controlManager->enterCombat();
}

#include "../characters/Character.h"
#include "../core/CameraManager.h"
#include "../vehicles/Vehicle.h"
#include "../core/Lock.h"
#include "../meta/Achievements.h"
#include "../meta/Item.h"
#include "../world/GameObjectManager.h"
#include "../world/Path.h"
#include "../world/SpawnPoint.h"
#if defined(__APPLE__)
#include "../hud/MenuManager.h"
#endif
static inline float cameraFarValue(irr::scene::ICameraSceneNode* camera)
{
    return reinterpret_cast<float (*)(irr::scene::ICameraSceneNode*)>((*reinterpret_cast<void***>(camera))[77])(camera);
}

struct OnFootKeyboardEvent : public IEvent {
    unsigned int character;
    int key;
    bool pressed;
};

class NPC;

// Globals of the on-foot debug key handler; npc1, npc2 and item are never
// read by any retail code, so their pointer types follow their names.
Vehicle* car;
NPC* npc1;
NPC* npc2;
Item* item;

// Character::positionInVehicle and Character::show are private members.
extern "C" void _ZN9Character17positionInVehicleEb(Character*, bool);
extern "C" void _ZN9Character4showEv(Character*);

void COnFootControlHandler::onKeyboardEvent(const IEvent* event)
{
    PlayerTest* player = PlayerTest::GetPlayer();
    if (!player)
        return;

    const OnFootKeyboardEvent* keyboard = static_cast<const OnFootKeyboardEvent*>(event);
    if (keyboard->pressed) {
        switch (keyboard->key) {
        case 125: {
            irr::core::vector3d<float> position = static_cast<SavePositionInterface*>(player)->position();
            position.X += 300.0f;
            Item::place(9, position);
            break;
        }
        case 'L': {
            static Vehicle* v = static_cast<Vehicle*>(player->getTarget());
            static int next = v->getCurrentWaypoint();
            static const Path* path = v->getPathToFollow();
            irr::core::vector3d<float> waypoint(0.0f, 0.0f, 0.0f);
            path->getWaypoint(next++, waypoint);
            v->SetPosition(waypoint);
            path->getWaypoint(next - 1, waypoint);
            reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(player))->SetPosition(waypoint);
            break;
        }
        case 37:
        case 'A':
            if (unknown12)
                player->movementKeys[1] = true;
            else
                player->movementKeys[1] = false;
            break;
        case 38:
        case 'W':
            if (unknown12)
                player->movementKeys[0] = true;
            else
                player->movementKeys[0] = false;
            break;
        case 39:
        case 'D':
            if (unknown12)
                player->movementKeys[3] = true;
            else
                player->movementKeys[3] = false;
            break;
        case '2':
            reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(player))->setAnimationSpeedMultiplier(1);
            break;
        case 'P':
            if (Lock::getInstance()->target)
                player->addPhotoTarget(Lock::getInstance()->target);
            break;
        case 'T':
            car = static_cast<Vehicle*>(SpawnPoint::spawn(153));
            break;
        case 'U':
            AchievementManager::s_achievementManager->setNextAchievementAsCompleted();
            break;
        case 'V':
            car->immobilize();
        case 'Y':
            if (car->immobilized)
                car->mobilize();
            car->unknown984 = 1.0f;
            break;
        case 'X':
            static_cast<Character*>(player->getTarget())->setAnimation(162, 1.0f, false, false, false);
            break;
        case 122:
            CameraManager::getInstance()->getCamera()->setFarValue(
                cameraFarValue(CameraManager::getInstance()->getCamera()) - 100.0f);
            break;
        case 'Z':
            reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(player))->setAnimation(162, 1.0f, false, false, false);
            break;
        case 126:
            Item::removeAllPlacedItems();
            break;
        case 128:
            CameraManager::getInstance()->getCamera()->setFarValue(
                cameraFarValue(CameraManager::getInstance()->getCamera()) + 100.0f);
            break;
        case 133: {
            const int health = static_cast<SavePositionInterface*>(player)->getHealth() - 5;
            player->health = health >= 0 ? health : 0;
            break;
        }
        case 134: {
            SavePositionInterface* character = static_cast<SavePositionInterface*>(player);
            const int health = character->getHealth() + 5;
            player->health = health <= character->getMaxHealth() ? health : character->getMaxHealth();
            break;
        }
        case '0':
            player->clearPhotoTargets();
            break;
        case 40:
        case 'S':
            if (unknown12)
                player->movementKeys[2] = true;
            else
                player->movementKeys[2] = false;
            break;
        case '1':
            reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(player))->setAnimationSpeedMultiplier(10);
            break;
        case 'B':
            car = static_cast<Vehicle*>(SpawnPoint::spawn(39));
            break;
        case 'C':
            player->addCash(10000, 3000);
            break;
        case 'F':
            if (unknown16 == 0)
                handleAttackPressed();
            else
                handleAttackHeld();
            break;
        case 'G':
            car->unknown988 = -1.0f;
            break;
        case '6':
            if (car)
                car->resetDriver();
            break;
        case '7':
            if (car && car->getDriver()) {
                _ZN9Character17positionInVehicleEb(car->getDriver(), true);
                _ZN9Character4showEv(car->getDriver());
            }
            break;
        case '5':
            if (car)
                car->openDoor(true);
            break;
        case '8':
            if (car) {
                car->immobilize();
                car->resetDriver();
                if (__builtin_expect(car->getDriver() != 0, 0)) {
                    _ZN9Character17positionInVehicleEb(car->getDriver(), true);
                    _ZN9Character4showEv(car->getDriver());
                }
                car->openDoor(true);
            }
            break;
        case '9':
            GameObjectManager::s_gom->RemoveAndDestroy(car);
            car = 0;
            break;
        case '4':
            car = static_cast<Vehicle*>(SpawnPoint::spawn(112));
            break;
        case '3':
            car = static_cast<Vehicle*>(Lock::getInstance()->target);
            break;
        case 'H':
            if (car->immobilized)
                car->mobilize();
            car->unknown984 = -1.0f;
            break;
        case 'J':
            car->unknown988 = 1.0f;
            break;
        case 'M':
            car = static_cast<Vehicle*>(SpawnPoint::spawn(5));
            break;
        }
    } else {
        switch (keyboard->key) {
        case 'G':
            car->unknown988 = 0.0f;
            break;
        case 'J':
            car->unknown988 = 0.0f;
            break;
        case 'H':
            car->unknown984 = 0.0f;
            break;
        case 'Y':
            car->unknown984 = 0.0f;
            break;
        case 'F':
            handleAttackReleased();
            break;
        case 37:
        case 'A':
            player->movementKeys[1] = false;
            player->stopMoving(false);
            break;
        case 38:
        case 'W':
            player->movementKeys[0] = false;
            player->stopMoving(false);
            break;
        case 39:
        case 'D':
            player->movementKeys[3] = false;
            player->stopMoving(false);
            break;
        case 40:
        case 'S':
            player->movementKeys[2] = false;
            player->stopMoving(false);
            break;
        }
    }
}

template<> GSInGameMenu* StateMachine::pushState<GSInGameMenu>() __attribute__((weak));

#if defined(__APPLE__)
// iPad 0x4de8c: no keyboard; weapon 9 (iPad only) is readied while the button
// is down and fired on release, so the weapon type is read for every action.
void COnFootControlHandler::onEvent(const IEvent* event, const EventManager*)
{
    if (controlManager->isLocked() || ScriptManager::getInstance()->isInCinematic()) {
        if (event->getEventID() == 13) {
            const EvVirtualButton* button = static_cast<const EvVirtualButton*>(event);
            if (button->getButtonType() == 18 && button->getAction() == EvVirtualButton::Released) {
                SoundManager::getInstance()->unknown316fc(214, false, 0, true);
                ScriptManager::getInstance()->skipCutscene();
                ScriptManager::getInstance()->screenPressed = false;
            }
        }
        return;
    }

    switch (event->getEventID()) {
    case 7:
        if (unknown12)
            handleStickMove(const_cast<EvStickMove*>(static_cast<const EvStickMove*>(event)));
        break;
    case 8:
        if (unknown12)
            handleStickReleased(false);
        break;
    case 13: {
        const EvVirtualButton* button = static_cast<const EvVirtualButton*>(event);
        switch (button->getButtonType()) {
        case 0: {
            const int weapon = Application::GetInstance()->GetWeaponManager()->getCurrentWeapon()->getWeaponType();
            switch (button->getAction()) {
            case EvVirtualButton::Pressed: {
                PlayerTest* player = PlayerTest::GetPlayer();
                player->attackPressTime = Application::GetInstance()->GetDevice()->getTimer()->getRealTime();
                if (weapon == 8 || weapon == 10) {
                    controlManager->lock();
                    controlManager->enterSniping(true);
                } else if (weapon == 9) {
                    reinterpret_cast<Character&>(static_cast<SavePositionInterface&>(*PlayerTest::GetPlayer())).ready(1.0f);
                } else {
                    handleAttackPressed();
                }
                break;
            }
            case EvVirtualButton::Held:
                if (weapon != 9)
                    handleAttackHeld();
                break;
            case EvVirtualButton::Released:
            case EvVirtualButton::Canceled:
                if (weapon == 9)
                    handleAttackPressed();
                handleAttackReleased();
                break;
            default:
                break;
            }
            break;
        }
        case 2:
            if (button->getAction() == EvVirtualButton::Released)
                handleEnterCarPressed();
            break;
        case 3:
            if (button->getAction() == EvVirtualButton::Released)
                handleEnterShopPressed();
            break;
        case 1:
            if (button->getAction() == EvVirtualButton::Pressed)
                handleLockPressed();
            break;
        case 6:
            if (button->getAction() == EvVirtualButton::Released)
                handleWeaponSwitched();
            break;
        case 7:
            if (button->getAction() == EvVirtualButton::Released && !MenuManager::getInstance()->consumedCursors()) {
                SoundManager::getInstance()->pauseAllSounds();
                StateMachine::getInstance()->pushState<GSInGameMenu>();
            }
            break;
        default:
            break;
        }
        break;
    }
    }
}
#else
void COnFootControlHandler::onEvent(const IEvent* event, const EventManager*)
{
    if (controlManager->isLocked() || ScriptManager::getInstance()->isInCinematic()) {
        if (event->getEventID() == 13) {
            const EvVirtualButton* button = static_cast<const EvVirtualButton*>(event);
            if (button->getButtonType() == 18 && button->getAction() == EvVirtualButton::Released) {
                SoundManager* sound = SoundManager::getInstance();
                sound->unknown140 = true;
                sound->playEx(214, 0, false, 1.0f, 0, true, 1.0f, 0);
                sound->unknown140 = false;
                ScriptManager::getInstance()->skipCutscene();
                ScriptManager::getInstance()->screenPressed = false;
            }
        }
        return;
    }

    switch (event->getEventID()) {
    case 0:
        onKeyboardEvent(event);
        break;
    case 7:
        if (unknown12)
            handleStickMove(const_cast<EvStickMove*>(static_cast<const EvStickMove*>(event)));
        break;
    case 8:
        if (unknown12)
            handleStickReleased(false);
        break;
    case 13: {
        const EvVirtualButton* button = static_cast<const EvVirtualButton*>(event);
        switch (button->getButtonType()) {
        case 0:
            switch (button->getAction()) {
            case EvVirtualButton::Pressed: {
                const int weapon = Application::GetInstance()->GetWeaponManager()->getCurrentWeapon()->getWeaponType();
                if (weapon == 8 || weapon == 9) {
                    controlManager->lock();
                    controlManager->enterSniping(true);
                } else {
                    handleAttackPressed();
                }
                break;
            }
            case EvVirtualButton::Held:
                handleAttackHeld();
                break;
            case EvVirtualButton::Released:
            case EvVirtualButton::Canceled:
                handleAttackReleased();
                break;
            default:
                break;
            }
            break;
        case 1:
            if (button->getAction() == EvVirtualButton::Pressed)
                handleLockPressed();
            break;
        case 2:
            if (button->getAction() == EvVirtualButton::Released)
                handleEnterCarPressed();
            break;
        case 3:
            if (button->getAction() == EvVirtualButton::Released)
                handleEnterShopPressed();
            break;
        case 6:
            if (button->getAction() == EvVirtualButton::Released)
                handleWeaponSwitched();
            break;
        case 7:
            if (button->getAction() == EvVirtualButton::Released) {
                SoundManager::getInstance()->pauseAllSounds();
                StateMachine::getInstance()->pushState<GSInGameMenu>();
            }
            break;
        default:
            break;
        }
        break;
    }
    }
}
#endif
