/*
 * Item
 *
 * Original file: Item.cpp
 * Area:          meta
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of Item.cpp here, in the order they appear in the library.
 */

#if defined(__APPLE__)
// iPad: retail's unit compiled its own copy of these singletons; the guard
// pointer slots after its data stay (docs/IPAD.md, "Guard slots").
#include "../core/CCustomIrrFactory.h"
#include "../persistence/SaveGameInterfaces.h"
#include "../hud/TargetMarker.h"
#include "../core/Rect.h"
#include "../missions/WantedLevelManagerSingleton.h"
#endif
#include "../core/Sections.h"
#include "../core/LocalStartupText.h"
#include "Item.h"
#include "Achievements.h"
#include "ItemScalarMath.h"
#include "../world/SceneNodeManager.h"
#include "../world/GameObjectManager.h"
#include "../scripting/ScriptManager.h"
#include "../missions/WantedLevelManager.h"
#include "../world/ObjectData.h"
#include "../app/CGameFactory.h"
#include "../app/Application.h"
#include "../combat/WeaponManager.h"
#include "../combat/Weapon.h"
#include "../hud/CHudManager.h"
#include "../audio/SoundManager.h"
#include "../core/CameraManager.h"
#include "../rendering/GameBillboardFactory.h"
#include "../core/Array.h"
#include "../core/Vector3.h"
#include "../core/IPadArray.h"
#include "../core/LocalStartupStorage.h"

#if defined(__APPLE__)
// The iPad defines it zero-initialised: retail keeps it in __data.
int Item::s_numHealthCrate = 0;
#else
int Item::s_numHealthCrate;
#endif
#if defined(__APPLE__)
// The iPad defines it zero-initialised: retail keeps it in __data.
int Item::s_numArmorVest = 0;
#else
int Item::s_numArmorVest;
#endif
irr::core::array<Item*, irr::core::irrAllocator<Item*> > Item::s_placedItems;

// The startup helper constructs the factory in one aligned word. Item.ld gives
// the original object name a typed view of this same storage, without extra data.
static unsigned int s_billboardFactoryStorage[1];
#if defined(__APPLE__)
// Mach-O has no linker-script alias: name the storage itself, which the
// iPad's code addresses PC-relative as a local object.
#define s_billboardFactory (*reinterpret_cast<CGameBillboardFactory*>(s_billboardFactoryStorage))
#else
extern CGameBillboardFactory s_billboardFactory __attribute__((visibility("hidden")));
#endif

// Retail storage for the header-defined WantedLevelManager singleton.
extern WantedLevelManager _ZZN18WantedLevelManager11getInstanceEvE3wlm;

void operator delete(void*) throw();
extern "C" {
static void __tcf_2(void*) __attribute__((used));
static void __tcf_2(void*)
{
    _ZZN18WantedLevelManager11getInstanceEvE3wlm.WantedLevelManager::~WantedLevelManager();
}
static void __tcf_4(void*) __attribute__((used));
static void __tcf_4(void*)
{
    irr::scene::quake3::LocalStringStorage& value = irr::scene::quake3::irrEmptyStringc;
    if (!value.reference && value.array && value.array != WCH_LOCAL_INLINE_BUFFER(value))
        ::operator delete(value.array);
}
static void __tcf_5(void*) __attribute__((used));
static void __tcf_5(void*)
{
    reinterpret_cast<CGameBillboardFactory*>(s_billboardFactoryStorage)->CGameBillboardFactory::~CGameBillboardFactory();
}
static void __tcf_6(void*) __attribute__((used));
static void __tcf_6(void*)
{
#if defined(__APPLE__)
    irr::core::arrayDestroy(Item::s_placedItems); // out of line on iPad (0x976e0)
#else
    if (Item::s_placedItems.free_when_destroyed)
        ::operator delete(Item::s_placedItems.data);
#endif
}
}

void Item::resetAchievementCounters()
{
    s_numHealthCrate = 0;
    s_numArmorVest = 0;
}

void Item::debug(irr::video::IVideoDriver*)
{
}

void Item::unlock()
{
    unknown96 = unknown92;
}

bool Item::unlocked() const
{
    return unknown96 >= unknown92;
}

int Item::getId() const
{
    return id;
}

void Item::SetPosition(const irr::core::vector3d<float>& value)
{
    LevelObject::SetPosition(value);
    Transformation::SetPosition(value);
}

void Item::WarmUp()
{
    LevelObject::WarmUp();
    if (s_nodePoolID[getObjectType()] != 0xff)
        SceneNodeManager::getInstance()->manage(s_nodePoolID[getObjectType()], this, 2);
}

namespace ItemNodeNames {
static const char collectibleGlow[] WCH_SECTION(".rodata.item_collectible_glow") = "collectible_glow_dummy-node";
static const char badgeGlow[] WCH_SECTION(".rodata.item_badge_glow") = "badge_glow_dummy-node";
static const char badgeScene[] WCH_SECTION(".rodata.item_badge_scene") = "./badge_glow.bdae";
static const char collectibleScene[] WCH_SECTION(".rodata.item_collectible_scene") = "./collectible_glow.bdae";
}
struct ItemSceneParameters {
    irr::scene::ISceneNode* node;
    int pool;
};

void Item::setupSceneNode(int id, irr::scene::ISceneNode* node, int count, void** parameters)
{
    LevelObject::setupSceneNode(id, node, count, parameters);
    ItemSceneParameters& values = *reinterpret_cast<ItemSceneParameters*>(parameters);
    values.node = node->getSceneNodeFromUID(ItemNodeNames::collectibleGlow);
#if defined(__APPLE__)
    if (!values.node) {
        values.node = node->getSceneNodeFromUID(ItemNodeNames::badgeGlow);
        values.pool = SceneNodeManager::getInstance()->findOrCreatePool(
            ItemNodeNames::badgeScene, s_nodePoolMinimumSize[getObjectType()],
            &s_billboardFactory);
    } else {
        values.pool = SceneNodeManager::getInstance()->findOrCreatePool(
            ItemNodeNames::collectibleScene, s_nodePoolMinimumSize[getObjectType()] * 2,
            &s_billboardFactory);
    }
#else
    if (values.node) {
        values.pool = SceneNodeManager::getInstance()->findOrCreatePool(
            ItemNodeNames::collectibleScene, s_nodePoolMinimumSize[getObjectType()] * 2,
            &s_billboardFactory);
    } else {
        values.node = node->getSceneNodeFromUID(ItemNodeNames::badgeGlow);
        values.pool = SceneNodeManager::getInstance()->findOrCreatePool(
            ItemNodeNames::badgeScene, s_nodePoolMinimumSize[getObjectType()],
            &s_billboardFactory);
    }
#endif
}

void Item::dropSceneNode()
{
    Transformation::dropSceneNode();
    attachedNode = 0;
    SceneNodeManager::getInstance()->drop(billboardPool,
        reinterpret_cast<const irr::scene::ISceneNode*>(
            static_cast<const irr::collada::CSceneNode*>(billboard)));
    billboard = 0;
}

Item::~Item()
{
}

Item::Item(int type) : Transformation(type)
{
    billboard = 0;
    itemType = -1;
    unknown92 = 0;
    unknown96 = static_cast<unsigned int>(-1);
    attachedNode = 0;
    unknown104 = 0;
    billboardPool = -1;
    id = -1;
}

#if defined(__APPLE__)
// iPad: Irrlicht accessors and the out-of-line array clear() (0x9783c).
void Item::removeAllPlacedItems()
{
    for (int i = 0; i < s_placedItems.size(); ++i) // int index: retail cmp order
        GameObjectManager::s_gom->RemoveAndDestroy(s_placedItems[i]);
    s_placedItems.clear();
}
#else
void Item::removeAllPlacedItems()
{
    for (int i = 0; i < s_placedItems.used; ++i)
        GameObjectManager::s_gom->RemoveAndDestroy(s_placedItems.data[i]);
    ::operator delete(s_placedItems.data);
    s_placedItems.data = 0;
    s_placedItems.used = 0;
    s_placedItems.allocated = 0;
    s_placedItems.is_sorted = true;
}
#endif

int Item::isUsable()
{
    int value = 0;
    switch (itemType) {
    case 1: {
        PlayerTest* player = PlayerTest::GetPlayer();
        value = player->contextValues[*reinterpret_cast<const int*>(&player->context)] < 200;
        break;
    }
    case 2:
        value = PlayerTest::GetPlayer()->getHealth() < PlayerTest::GetPlayer()->getMaxHealth();
        break;
    case 3: {
#if defined(__APPLE__)
        // iPad: the flag is tested in place (subs/movne).
        value = WantedLevelManager::getInstance()->unknown8;
        if (value)
            value = 1;
#else
        int wanted = WantedLevelManager::getInstance()->unknown8;
        // The retail code lays out the nonzero path as the fallthrough.
        if (__builtin_expect(wanted != 0, 1))
            wanted = 1;
        value = wanted;
#endif
        break;
    }
    case 0: case 4: case 5: case 6: case 7: case 8: case 9:
        value = 1;
        break;
    }
    return value;
}

void Item::hide()
{
    dropSceneNode();
    unknown4 &= ~2u;
    if (unknown44 != -1 && itemType != 3)
        ScriptManager::displayOnMinimap(this, false, true);
    objectList->Remove(this);
    GameObjectManager::s_gom->Add(this, 1);
}

void Item::show()
{
    grabSceneNode(0, 0);
    unknown4 |= 2;
    reinterpret_cast<irr::scene::ISceneNode&>(
        static_cast<irr::collada::CSceneNode&>(*billboard)).setVisible(true);
    if (unknown44 != -1 && itemType != 3)
        ScriptManager::displayOnMinimap(this, true, true);
    objectList->Remove(this);
    GameObjectManager::s_gom->Add(this, 0);
}

void Item::place(int type, irr::core::vector3d<float> position)
{
    int metatype;
#if defined(__APPLE__)
    // iPad 1.0.0 (0x975c0): the iPad's metatype numbers (two more from 69 on).
    // This case order lays the blocks out 0 to 9, as the iPad has them.
    switch (type) {
    case 2: metatype = 71; break;
    case 3: metatype = 116; break;
    case 4: metatype = 9; break;
    case 5: metatype = 1; break;
    case 6: metatype = 131; break;
    case 7: metatype = 158; break;
    case 8: metatype = 126; break;
    case 9: metatype = 133; break;
    case 0: metatype = 16; break;
    case 1: metatype = 6; break;
    default: return;
    }
#else
    switch (type) {
    case 0: metatype = 16; break;
    case 1: metatype = 6; break;
    case 2: metatype = 69; break;
    case 3: metatype = 114; break;
    case 4: metatype = 9; break;
    case 5: metatype = 1; break;
    case 6: metatype = 129; break;
    case 7: metatype = 156; break;
    case 8: metatype = 124; break;
    case 9: metatype = 131; break;
    default: return;
    }
#endif
    Item* item = static_cast<Item*>(GameObjectManager::s_gom->CreateGameObjectFromMetatype(metatype));
    GameObjectManager::s_gom->AddGameObjectOfType(s_type[item->getObjectType()]);
    item->SetPosition(position);
    item->unknown4 |= 1;
    GameObjectManager::s_gom->Add(item, 1);
    item->unlock();
    s_placedItems.push_back(item);
}

void Item::lock()
{
    if (unknown4 & 0x100) {
        dropSceneNode();
        GameObjectManager::s_gom->RemoveAndDestroy(this);
    } else {
        if (unknown4 & 2)
            hide();
        unknown96 = 0;
    }
}

void Item::Load(const Structs::Item& data)
{
    Transformation::Load(data, CGameFactory::getInstance());
    itemType = data.unknown80;
    unknown92 = data.unknown88;
    unknown104 = data.unknown84;
    if (itemType == 3 && WantedLevelManager::getInstance()->unknown8 == 0) {
        lock();
        unknown96 = unknown92 - 1;
    } else {
        unlock();
    }
    delete[] unknown28;
    unknown28 = 0;
#if defined(__APPLE__)
    switch (itemType) {
    case 2: id = s_numHealthCrate++; break;
    case 1: id = s_numArmorVest++; break;
    }
#else
    switch (itemType) {
    case 1: id = s_numArmorVest++; break;
    case 2: id = s_numHealthCrate++; break;
    }
#endif
}

void Item::Update(int elapsed)
{
    LevelObject::Update(elapsed);
    if (unlocked()) {
        if (itemType == 3 && WantedLevelManager::getInstance()->unknown8 == 0) {
            lock();
            unknown96 = unknown92 - 1;
            return;
        }
        float distanceSquared = GetPosition().getDistanceFromSQ(
            CameraManager::getInstance()->getCamera()->getPosition());
#if defined(__APPLE__)
        // Early returns: retail's quiet vcmp and block order.
        switch (unknown4 & 2) {
        default:
            if (!(distanceSquared > 25000000.0f)) return;
            hide(); break;
        case 0:
            if (!(distanceSquared <= 25000000.0f)) return;
            show();
        }
#else
        if (unknown4 & 2) {
            if (distanceSquared > 25000000.0f)
                hide();
        } else if (distanceSquared <= 25000000.0f) {
            show();
        }
#endif
    } else if (itemType != 3 || WantedLevelManager::getInstance()->unknown8 != 0) {
        unknown96 += elapsed;
        if (unknown96 >= unknown92)
            unlock();
    }
}

#if defined(__APPLE__)
// No-code DECL_UID pad (3 enumerators; 1 to 7 declarations work): keeps the
// compare order in array<Item*>::reallocate (0x97700) as in retail.
enum { ITEM_DROP_UID_PAD_0, ITEM_DROP_UID_PAD_1, ITEM_DROP_UID_PAD_2 };
#endif

void Item::drop(int type, irr::core::vector3d<float> position, int amount)
{
#if defined(__APPLE__)
    // Retail crashes on purpose for type 70 by storing 0 through a null
    // pointer (0x97104). This is undefined behaviour, allowed here as the one
    // exception because the iPad's bytes contain it. Android has no such case.
    switch (type) {
    case 70: *(int*)0 = 0; break;
    case 125: type = 126; break;
    case 8: case 42: type = 9; break;
    case 43: case 157: type = 158; break;
    case 0: type = 1; break;
    case 130: type = 131; break;
    case 132: type = 133; break;
    }
#else
    switch (type) {
    case 42: type = 156; break;
    case 155: type = 156; break;
    case 0: type = 1; break;
    case 8: type = 9; break;
    case 41: type = 9; break;
    case 123: type = 124; break;
    case 128: type = 129; break;
    case 130: type = 131; break;
    }
#endif
    Item* item = static_cast<Item*>(GameObjectManager::s_gom->CreateGameObjectFromMetatype(type));
    GameObjectManager::s_gom->AddGameObjectOfType(s_type[item->getObjectType()]);
    item->SetPosition(position);
    if (amount)
        item->unknown104 = amount;
    item->unknown4 |= 0x101;
    GameObjectManager::s_gom->Add(item, 1);
    item->unlock();
    item->OnSpawn();
}

void Item::addAmmo(int type, int amount)
{
    WeaponManager* manager = Application::GetInstance()->GetWeaponManager();
    manager->setAmmo(type, manager->getAmmo(type, PlayerTest::AnyContext) + amount,
        PlayerTest::AnyContext);
}

void Item::addWeapon(int type)
{
    WeaponManager* manager = Application::GetInstance()->GetWeaponManager();
    Weapon* weapon = manager->getWeaponInList(type, PlayerTest::AnyContext);
#if defined(__APPLE__)
    // iPad 1.0.0 (0x96824): the branches the other way round, and weapon
    // type 10 where Android has 9 (the iPad adds a weapon type 9).
    if (weapon->isLocked()) {
        weapon->unlock();
        if (manager->getWeaponLimitedTo(PlayerTest::AnyContext) == -1 &&
                (manager->getCurrentWeapon()->getWeaponType() < weapon->getWeaponType() ||
                 manager->getCurrentWeapon()->getWeaponType() == 10))
            Application::GetInstance()->GetHudManager()->switchWeapon(weapon->getWeaponType());
    } else {
        Weapon* secondary = 0;
        switch (type) {
        case 1: secondary = manager->getWeaponInList(2, PlayerTest::AnyContext); break;
        case 5: secondary = manager->getWeaponInList(6, PlayerTest::AnyContext); break;
        default: break;
        }
        if (secondary && secondary->isLocked()) {
            secondary->unlock();
            if (manager->getWeaponLimitedTo(PlayerTest::AnyContext) == -1 &&
                (manager->getCurrentWeapon()->getWeaponType() < weapon->getWeaponType() ||
                 manager->getCurrentWeapon()->getWeaponType() == 10))
                Application::GetInstance()->GetHudManager()->switchWeapon(secondary->getWeaponType());
        }
    }
#else
    if (!weapon->isLocked()) {
        Weapon* secondary = 0;
        switch (type) {
        case 1: secondary = manager->getWeaponInList(2, PlayerTest::AnyContext); break;
        case 5: secondary = manager->getWeaponInList(6, PlayerTest::AnyContext); break;
        default: break;
        }
        if (secondary && secondary->isLocked()) {
            secondary->unlock();
            if (manager->getWeaponLimitedTo(PlayerTest::AnyContext) == -1 &&
                (manager->getCurrentWeapon()->getWeaponType() < weapon->getWeaponType() ||
                 manager->getCurrentWeapon()->getWeaponType() == 9))
                Application::GetInstance()->GetHudManager()->switchWeapon(secondary->getWeaponType());
        }
    } else {
        weapon->unlock();
        if (manager->getWeaponLimitedTo(PlayerTest::AnyContext) == -1 &&
                (manager->getCurrentWeapon()->getWeaponType() < weapon->getWeaponType() ||
                 manager->getCurrentWeapon()->getWeaponType() == 9))
            Application::GetInstance()->GetHudManager()->switchWeapon(weapon->getWeaponType());
    }
#endif
}


void Item::animate(bool start, bool loop, bool)
{
    irr::scene::ISceneNode* node = sceneNode;
    if (start && node) {
        const irr::scene::SceneAnimatorList& animators = node->getAnimators();
        if (animators.getSize()) {
            irr::scene::ITimelineController* controller = (*animators.begin())->getTimelineCtrl();
            if (controller) {
                controller->setLoop(loop);
                controller->jumpTo(controller->startTime);
            }
        }
    }
}

#if defined(__APPLE__)
// The iPad code loads this pointer as a constant (ahead of the stores before it).
extern "C" AchievementManager* const _ZN18AchievementManager20s_achievementManagerE;
#define WCH_ACHIEVEMENTS _ZN18AchievementManager20s_achievementManagerE
#else
#define WCH_ACHIEVEMENTS AchievementManager::s_achievementManager
#endif

void Item::add()
{
    switch (itemType) {
    case 0:
        PlayerTest::GetPlayer()->addCash(unknown104, 3000);
        WCH_ACHIEVEMENTS->recordDroppedCash(unknown104);
        break;
    case 1: {
        PlayerTest* player = PlayerTest::GetPlayer();
        player->addContextArmor(unknown104);
        WCH_ACHIEVEMENTS->recordArmor(*this);
#if defined(__APPLE__)
        // CHudManager iPad helper 0x4ea0c: shows the armor gauge
        Application::GetInstance()->GetHudManager()->unknown4ea0c(true);
#endif
        break;
    }
    case 2: {
        PlayerTest* player = PlayerTest::GetPlayer();
        player->health += unknown104;
        if (player->health > player->maximumHealth)
            player->health = player->maximumHealth;
        WCH_ACHIEVEMENTS->recordHealthPack(*this);
        break;
    }
    case 3: {
        WantedLevelManager* manager = WantedLevelManager::getInstance();
        int wanted = WantedLevelManager::getInstance()->unknown8 - unknown104;
        wanted = ItemScalarMath::clamp(wanted, 0, 5);
        manager->unknown8 = wanted;
        manager->_processWantedLevel();
        WCH_ACHIEVEMENTS->recordBadgesEscaped(unknown104);
        break;
    }
    case 4: addWeapon(1); addAmmo(0, unknown104); break;
    case 5: addWeapon(3); addAmmo(1, unknown104); break;
    case 6: addWeapon(4); addAmmo(2, unknown104); break;
    case 7: addWeapon(5); addAmmo(3, unknown104); break;
    case 8: addWeapon(7); addAmmo(4, unknown104); break;
    case 9: addWeapon(8); addAmmo(5, unknown104); break;
    }
}


irr::scene::ISceneNode* Item::grabSceneNode(int, void***)
{
    void** parameters = 0;
    Transformation::grabSceneNode(2, &parameters);
    irr::scene::ISceneNode* root = sceneNode;
    ItemSceneParameters& values = *reinterpret_cast<ItemSceneParameters*>(parameters);
    billboardPool = values.pool;
    attachedNode = values.node;
    billboard = static_cast<CustomBillboardSceneNode*>(
        static_cast<irr::collada::CSceneNode*>(
            SceneNodeManager::getInstance()->grab(billboardPool, 0, 0, 0)));
    animate(true, true, true);
    billboard->setScale(attachedNode->getScale());
    billboard->setPosition(root->getPosition() + attachedNode->getPosition());
    billboard->updateAbsolutePosition(false);
    return root;
}

#if defined(__APPLE__)
// iPad: each case calls the out-of-line SoundManager helper (0x316fc).
void Item::playPickupSound()
{
    switch (itemType) {
    case 0: SoundManager::getInstance()->unknown316fc(147, false, 0, true); break;
    case 1: SoundManager::getInstance()->unknown316fc(150, false, 0, true); break;
    case 2: SoundManager::getInstance()->unknown316fc(130, false, 0, true); break;
    case 3: SoundManager::getInstance()->unknown316fc(156, false, 0, true); break;
    case 4: case 5: case 6: case 7: case 8: case 9:
        SoundManager::getInstance()->unknown316fc(143, false, 0, true);
        break;
    }
}
#else
void Item::playPickupSound()
{
    switch (itemType) {
    case 0: {
        SoundManager* sound = SoundManager::getInstance();
        sound->unknown140 = true;
        sound->playEx(147, 0, false, 1.0f, 0, true, 1.0f, 0);
        sound->unknown140 = false;
        break;
    }
    case 1: {
        SoundManager* sound = SoundManager::getInstance();
        sound->unknown140 = true;
        sound->playEx(150, 0, false, 1.0f, 0, true, 1.0f, 0);
        sound->unknown140 = false;
        break;
    }
    case 2: {
        SoundManager* sound = SoundManager::getInstance();
        sound->unknown140 = true;
        sound->playEx(130, 0, false, 1.0f, 0, true, 1.0f, 0);
        sound->unknown140 = false;
        break;
    }
    case 3: {
        SoundManager* sound = SoundManager::getInstance();
        sound->unknown140 = true;
        sound->playEx(156, 0, false, 1.0f, 0, true, 1.0f, 0);
        sound->unknown140 = false;
        break;
    }
    case 4: case 5: case 6: case 7: case 8: case 9: {
        SoundManager* sound = SoundManager::getInstance();
        sound->unknown140 = true;
        sound->playEx(143, 0, false, 1.0f, 0, true, 1.0f, 0);
        sound->unknown140 = false;
        break;
    }
    }
}
#endif

void Item::pickup()
{
    if (unlocked() && isUsable()) {
        add();
        playPickupSound();
        lock();
    }
}

#include "../ai/AITransitionTables.h"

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
        __aeabi_atexit(0, __tcf_4, &__dso_handle);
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
        new (s_billboardFactoryStorage) CGameBillboardFactory;
        __aeabi_atexit(0, __tcf_5, &__dso_handle);
        Item::s_placedItems.data = 0;
        Item::s_placedItems.allocated = 0;
        Item::s_placedItems.used = 0;
        Item::s_placedItems.free_when_destroyed = true;
        Item::s_placedItems.is_sorted = true;
        Item::s_placedItems.unknown16 = 1;
        __aeabi_atexit(0, __tcf_6, &__dso_handle);
    }
}

extern "C" {
static void _GLOBAL__I__ZN4Item16s_numHealthCrateE() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN4Item16s_numHealthCrateE;
static void _GLOBAL__I__ZN4Item16s_numHealthCrateE()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}
