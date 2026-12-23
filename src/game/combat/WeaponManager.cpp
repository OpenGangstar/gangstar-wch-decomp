/*
 * WeaponManager
 *
 * Original file: WeaponManager.cpp
 * Area:          combat
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of WeaponManager.cpp here, in the order they appear in the library.
 */

#include "../core/Sections.h"
#include "../core/LocalStartupText.h"
#include "WeaponManager.h"
#include "../core/LocalStartupStorage.h"
#include "Weapon.h"
#include "../world/GameObjectManager.h"
#include "../characters/Character.h"
#include "../core/NativeStdio.h"
#include "../app/Application.h"
#include "../core/IrrlichtDevice.h"
#include "../hud/CHudManager.h"
#include "../hud/MenuManager.h"

// TU-local storage observed by the compiler-generated cleanup callback.
// This is only its accessed layout; the engine string implementation is external.

void operator delete(void*) throw();
extern "C" {
static void __tcf_3() __attribute__((used));
static void __tcf_3()
{
    irr::scene::quake3::LocalStringStorage& value = irr::scene::quake3::irrEmptyStringc;
    if (!value.reference && value.array && value.array != WCH_LOCAL_INLINE_BUFFER(value))
        ::operator delete(value.array);
}
}

void WeaponManager::unlimitedAmmo(bool enabled) { unlimited = enabled; }
bool WeaponManager::areAmmoUnlimited() const { return unlimited; }
irr::scene::ISceneNode* WeaponManager::getLHWeaponNode() { return leftNode; }
irr::scene::ISceneNode* WeaponManager::getRHWeaponNode() { return rightNode; }
void WeaponManager::setPlayer(Character* value) { player = value; }

#if defined(__APPLE__)
// iPad 1.0.0: eleven weapon types; fists can be used from a vehicle, and the
// dual weapons (2 and 6) cannot.
bool WeaponManager::isWeaponUsableFromVehicle(int type)
{
    switch (type) {
    case 0: return true;
    case 1: return true;
    case 2: return false;
    case 3: return true;
    case 4: return true;
    case 5: return true;
    case 6: return false;
    case 7: return false;
    case 8: return false;
    case 9: return false;
    case 10: return false;
    }
}
#else
bool WeaponManager::isWeaponUsableFromVehicle(int type)
{
    // Separate case returns preserve the retail switch/return layout.
    switch (type) {
    case 0: return false;
    case 1: return true;
    case 2: return true;
    case 3: return true;
    case 4: return true;
    case 5: return true;
    case 6: return true;
    case 7: return false;
    case 8: return false;
    case 9: return false;
    }
}
#endif

int WeaponManager::getWeaponLimitedTo(PlayerTest::eContext) const
{
    return limitedTo[PlayerTest::GetPlayer()->context];
}

int WeaponManager::getAmmo(int type, PlayerTest::eContext context)
{
    if (context == PlayerTest::AnyContext) context = PlayerTest::GetPlayer()->context;
    if (ammunition[context][type] <= 0 && areAmmoUnlimited()) return 1;
    return ammunition[context][type];
}

void WeaponManager::limitToWeapon(int id, PlayerTest::eContext context)
{
    if (context == PlayerTest::AnyContext) context = PlayerTest::GetPlayer()->context;
    limitedTo[context] = id;
}

Weapon* WeaponManager::getCurrentWeapon() const
{
    PlayerTest::eContext context = PlayerTest::GetPlayer()->context;
    return weapons[context][current[context]];
}

Weapon* WeaponManager::getWeaponInList(int id, PlayerTest::eContext context)
{
    if (context == PlayerTest::AnyContext) context = PlayerTest::GetPlayer()->context;
    return weapons[context][id];
}

#if defined(__APPLE__)
// iPad 1.0.0 (0x80b0c, weapon shop): an unlocked weapon with this skin.
bool WeaponManager::ownsWeapon(int type, bool gold, bool silver)
{
    Weapon* weapon = getWeaponInList(type, PlayerTest::AnyContext);
    weapon->isLocked(); // retail makes this call twice and drops the first result
    return !weapon->isLocked() && weapon->isGoldSkin() == gold && weapon->isSilverSkin() == silver;
}
#endif

void WeaponManager::setAmmo(int type, int count, PlayerTest::eContext context)
{
    if (context == PlayerTest::AnyContext) context = PlayerTest::GetPlayer()->context;
#if defined(__APPLE__)
    if (unlimited && ammunition[context][type] >= count) return;
#else
    if (areAmmoUnlimited() && ammunition[context][type] >= count) return;
#endif
    if (type != 6) ammunition[context][type] = count;
}

void WeaponManager::setLHWeapon(Weapon* value) { leftNode = setWeapon(value, true); }
void WeaponManager::setRHWeapon(Weapon* value) { rightNode = setWeapon(value, false); }

void WeaponManager::clean()
{
    for (int context = 0; context < 2; ++context) {
        if (weapons[context]) {
#if defined(__APPLE__)
            for (int id = 0; id < 11; ++id) {
#else
            for (int id = 0; id < 10; ++id) {
#endif
                delete weapons[context][id];
                weapons[context][id] = 0;
            }
            delete[] weapons[context];
            weapons[context] = 0;
        }
        delete[] ammunition[context];
        ammunition[context] = 0;
    }
}

WeaponManager::~WeaponManager()
{
    clean();
}

WeaponManager::WeaponManager()
{
    unlimited = false;
    rightNode = 0;
    leftNode = 0;
    memset(limitedTo, -1, sizeof(limitedTo));
    for (int context = 0; context < 2; ++context) {
        weapons[context] = 0;
        ammunition[context] = 0;
        limitedTo[context] = -1;
        current[context] = 0;
        unknown28[context] = -1;
    }
}

void WeaponManager::unlockAllWeapons()
{
    PlayerTest::eContext context = PlayerTest::GetPlayer()->context;
    if (weapons[context]) {
#if defined(__APPLE__)
        for (int id = 0; id < 11; ++id) {
#else
        for (int id = 0; id < 10; ++id) {
#endif
            if (weapons[context][id]->isLocked()) weapons[context][id]->unlock();
        }
    }
}

void WeaponManager::lockAllWeapons()
{
    PlayerTest::eContext context = PlayerTest::GetPlayer()->context;
    unknown28[context] = -1;
    if (weapons[context]) {
#if defined(__APPLE__)
        for (int id = 0; id < 11; ++id) {
#else
        for (int id = 0; id < 10; ++id) {
#endif
            if (id == 0) continue;
            if (weapons[context][id]) weapons[context][id]->lock();
        }
    }
    if (ammunition[context]) {
        for (int type = 0; type < 7; ++type) ammunition[context][type] = 0;
    }
    Application::GetInstance()->GetHudManager()->toggleWeaponSelector(false);
}

static const char leftWeaponUid[] WCH_SECTION(".rodata.weapon_hand_uids") = "l_h_weapon-node";
static const char rightWeaponUid[] WCH_SECTION(".rodata.weapon_hand_uids") = "r_h_weapon-node";

irr::scene::ISceneNode* WeaponManager::setWeapon(Weapon* value, bool left)
{
    const char* uid;
    irr::scene::ISceneNode* node;
    if (left) {
        if (value->isDouble()) {
            node = value->secondSceneNode;
            uid = leftWeaponUid;
        } else {
            node = 0;
            uid = leftWeaponUid;
        }
    } else {
        node = value->sceneNode;
        uid = rightWeaponUid;
    }
    Application::GetInstance()->GetDevice()->getSceneManager();
    irr::scene::ISceneNode* parent = player->sceneNode->getSceneNodeFromUID(uid);
    if (parent) {
        irr::scene::ISceneNode* primary = value->sceneNode;
        if (primary || value->getWeaponType() == 0) {
            parent->removeAll();
            if (value->getWeaponType() != 0) {
                parent->addChild(node);
                parent->setVisible(true);
                primary->setVisible(true);
#if defined(__APPLE__)
                // iPad 1.0.0: the weapon also shows itself.
                value->show();
#endif
            }
        }
    }
    return node;
}

void WeaponManager::swapWeapon()
{
    PlayerTest::eContext context = PlayerTest::GetPlayer()->context;
    Weapon* value = weapons[context][current[context]];
    setRHWeapon(value);
    if (!value->isDouble()) {
        irr::scene::ISceneNode* parent = PlayerTest::GetPlayer()->sceneNode->getSceneNodeFromUID(leftWeaponUid);
        if (parent) parent->removeAll();
    }
#if defined(__APPLE__)
    if (value->getWeaponType() == 7 || value->getWeaponType() == 9) value->reloadRocket();
#else
    if (value->getWeaponType() == 7) value->reloadRocket();
#endif
    if (value->isDouble() || value->isTwoHanded() || value->getWeaponType() == 0)
        setLHWeapon(value);
}

void WeaponManager::swapWeapon(int id)
{
    current[PlayerTest::GetPlayer()->context] = id;
    swapWeapon();
}

bool WeaponManager::isWeaponUsable(int type)
{
    PlayerTest* value = PlayerTest::GetPlayer();
#if defined(__APPLE__)
    if (!static_cast<SavePositionInterface&>(*value).isInVehicle())
        return true;
    return isWeaponUsableFromVehicle(type);
#else
    if ((value->flags240 & 1024) && static_cast<SavePositionInterface*>(value)->getVehicle())
        return isWeaponUsableFromVehicle(type);
    return true;
#endif
}

#if defined(__APPLE__)
#define kNextWeaponCount 11
#else
#define kNextWeaponCount 10
#endif

Weapon* WeaponManager::nextWeapon(int count)
{
    PlayerTest::eContext context = PlayerTest::GetPlayer()->context;
    if (static_cast<unsigned int>(limitedTo[context]) < kNextWeaponCount) {
        unknown28[context] = current[context];
        current[context] = limitedTo[context];
#if defined(__APPLE__)
    } else if (unknown28[context] == -1 || !weapons[context][unknown28[context]] ||
               weapons[context][unknown28[context]]->isLocked() ||
               !isWeaponUsable(weapons[context][unknown28[context]]->getWeaponType())) {
        int attempts = 0;
        while (count > 0 && attempts < kNextWeaponCount) {
            current[context] = (current[context] + 1) % kNextWeaponCount;
            if (weapons[context][current[context]] &&
                !weapons[context][current[context]]->isLocked() &&
                isWeaponUsable(weapons[context][current[context]]->getWeaponType())) --count;
            else ++attempts;
        }
    } else {
        current[context] = unknown28[context];
        unknown28[context] = -1;
    }
#else
    } else if (unknown28[context] != -1 && weapons[context][unknown28[context]] &&
               !weapons[context][unknown28[context]]->isLocked() &&
               isWeaponUsable(weapons[context][unknown28[context]]->getWeaponType())) {
        current[context] = unknown28[context];
        unknown28[context] = -1;
    } else {
        int attempts = 0;
        while (count > 0 && attempts < kNextWeaponCount) {
            current[context] = (current[context] + 1) % kNextWeaponCount;
            if (weapons[context][current[context]] &&
                !weapons[context][current[context]]->isLocked() &&
                isWeaponUsable(weapons[context][current[context]]->getWeaponType())) --count;
            else ++attempts;
        }
    }
#endif
    return weapons[context][current[context]];
}

void WeaponManager::addWeapon(Weapon* value)
{
    PlayerTest::eContext context = PlayerTest::GetPlayer()->context;
    if (weapons[context][value->getWeaponType()]) {
        Weapon* existing = weapons[context][value->getWeaponType()];
        existing->setClipSize(existing->getClipSize() + value->getClipSize());
    } else {
        weapons[context][value->getWeaponType()] = value;
    }
}

int WeaponManager::unlockWeapon(int id)
{
    Weapon* value = getWeaponInList(id, PlayerTest::AnyContext);
    int result = value->getWeaponType();
    int extra;
    int reserve;
#if defined(__APPLE__)
    if (value->isLocked()) {
        value->unlock();
    } else {
        Weapon* other = 0;
        switch (id) {
        case 1: other = getWeaponInList(2, PlayerTest::AnyContext); break;
        case 5: other = getWeaponInList(6, PlayerTest::AnyContext); break;
        }
        if (other) {
            if (other->isLocked()) other->unlock();
            result = other->getWeaponType();
            reserve = getAmmo(value->getAmmoType(), PlayerTest::AnyContext);
            extra = other->getClipSize();
            goto grant;
        }
    }
#else
    if (!value->isLocked()) {
        Weapon* other = 0;
        switch (id) {
        case 1: other = getWeaponInList(2, PlayerTest::AnyContext); break;
        case 5: other = getWeaponInList(6, PlayerTest::AnyContext); break;
        }
        if (other) {
            if (other->isLocked()) other->unlock();
            result = other->getWeaponType();
            reserve = getAmmo(value->getAmmoType(), PlayerTest::AnyContext);
            extra = other->getClipSize();
            goto grant;
        }
    } else {
        value->unlock();
    }
#endif
    reserve = getAmmo(value->getAmmoType(), PlayerTest::AnyContext);
    extra = value->getClipSize() * 2;
grant:
    setAmmo(value->getAmmoType(), extra + reserve, PlayerTest::AnyContext);
    return result;
}

#if defined(__APPLE__)
// iPad 1.0.0 metatypes; type 9 has no weapon object here.
Weapon* WeaponManager::createWeapon(int type)
{
    Weapon* value = 0;
    switch (type) {
    case 0: value = static_cast<Weapon*>(GameObjectManager::s_gom->CreateGameObjectFromMetatype(51)); break;
    case 1: value = static_cast<Weapon*>(GameObjectManager::s_gom->CreateGameObjectFromMetatype(8)); break;
    case 2: value = static_cast<Weapon*>(GameObjectManager::s_gom->CreateGameObjectFromMetatype(42)); break;
    case 5: value = static_cast<Weapon*>(GameObjectManager::s_gom->CreateGameObjectFromMetatype(157)); break;
    case 6: value = static_cast<Weapon*>(GameObjectManager::s_gom->CreateGameObjectFromMetatype(43)); break;
    case 3: value = static_cast<Weapon*>(GameObjectManager::s_gom->CreateGameObjectFromMetatype(0)); break;
    case 4: value = static_cast<Weapon*>(GameObjectManager::s_gom->CreateGameObjectFromMetatype(130)); break;
    case 7: value = static_cast<Weapon*>(GameObjectManager::s_gom->CreateGameObjectFromMetatype(125)); break;
    case 8: value = static_cast<Weapon*>(GameObjectManager::s_gom->CreateGameObjectFromMetatype(132)); break;
    case 10: value = static_cast<Weapon*>(GameObjectManager::s_gom->CreateGameObjectFromMetatype(11)); break;
    }
    if (value && value->sceneNode) value->sceneNode->setVisible(false);
    GameObjectManager::s_gom->AddGameObjectOfType(LevelObject::s_type[value->getObjectType()]);
    return value;
}
#else
Weapon* WeaponManager::createWeapon(int type)
{
    Weapon* value = 0;
    switch (type) {
    case 0: value = static_cast<Weapon*>(GameObjectManager::s_gom->CreateGameObjectFromMetatype(50)); break;
    case 1: value = static_cast<Weapon*>(GameObjectManager::s_gom->CreateGameObjectFromMetatype(8)); break;
    case 2: value = static_cast<Weapon*>(GameObjectManager::s_gom->CreateGameObjectFromMetatype(41)); break;
    case 3: value = static_cast<Weapon*>(GameObjectManager::s_gom->CreateGameObjectFromMetatype(0)); break;
    case 4: value = static_cast<Weapon*>(GameObjectManager::s_gom->CreateGameObjectFromMetatype(128)); break;
    case 5: value = static_cast<Weapon*>(GameObjectManager::s_gom->CreateGameObjectFromMetatype(155)); break;
    case 6: value = static_cast<Weapon*>(GameObjectManager::s_gom->CreateGameObjectFromMetatype(42)); break;
    case 7: value = static_cast<Weapon*>(GameObjectManager::s_gom->CreateGameObjectFromMetatype(123)); break;
    case 8: value = static_cast<Weapon*>(GameObjectManager::s_gom->CreateGameObjectFromMetatype(130)); break;
    case 9: value = static_cast<Weapon*>(GameObjectManager::s_gom->CreateGameObjectFromMetatype(11)); break;
    }
    if (value && value->sceneNode) value->sceneNode->setVisible(false);
    GameObjectManager::s_gom->AddGameObjectOfType(LevelObject::s_type[value->getObjectType()]);
    return value;
}
#endif

#if defined(__APPLE__)
// iPad 1.0.0: eleven weapons, created with the iPad's metatypes. The
// builtin is spelled out because NativeStdio.h declares memset with an
// Android size type, which on Darwin disables GCC's builtin expansion.
void WeaponManager::init()
{
    for (int context = 0; context < 2; ++context) {
        weapons[context] = new Weapon*[11];
        __builtin_memset(weapons[context], 0, 11 * sizeof(Weapon*));
        weapons[context][0] = static_cast<Weapon*>(GameObjectManager::s_gom->CreateGameObjectFromMetatype(51));
        weapons[context][0]->unlock();
        weapons[context][1] = static_cast<Weapon*>(GameObjectManager::s_gom->CreateGameObjectFromMetatype(8));
        weapons[context][2] = static_cast<Weapon*>(GameObjectManager::s_gom->CreateGameObjectFromMetatype(42));
        weapons[context][3] = static_cast<Weapon*>(GameObjectManager::s_gom->CreateGameObjectFromMetatype(0));
        weapons[context][4] = static_cast<Weapon*>(GameObjectManager::s_gom->CreateGameObjectFromMetatype(130));
        weapons[context][5] = static_cast<Weapon*>(GameObjectManager::s_gom->CreateGameObjectFromMetatype(157));
        weapons[context][6] = static_cast<Weapon*>(GameObjectManager::s_gom->CreateGameObjectFromMetatype(43));
        weapons[context][7] = static_cast<Weapon*>(GameObjectManager::s_gom->CreateGameObjectFromMetatype(125));
        weapons[context][8] = static_cast<Weapon*>(GameObjectManager::s_gom->CreateGameObjectFromMetatype(132));
        weapons[context][10] = static_cast<Weapon*>(GameObjectManager::s_gom->CreateGameObjectFromMetatype(11));
        weapons[context][9] = static_cast<Weapon*>(GameObjectManager::s_gom->CreateGameObjectFromMetatype(70));
        ammunition[context] = new int[7];
        __builtin_memset(ammunition[context], 0, 7 * sizeof(int));
        ammunition[context][0] = 0;
        ammunition[context][1] = 0;
        ammunition[context][2] = 0;
        ammunition[context][3] = 0;
        ammunition[context][4] = 0;
        ammunition[context][5] = 0;
        ammunition[context][6] = 0;
    }
    Application::GetInstance()->GetHudManager()->toggleWeaponSelector(false);
}
#else
void WeaponManager::init()
{
    for (int context = 0; context < 2; ++context) {
        weapons[context] = new Weapon*[10];
        memset(weapons[context], 0, 10 * sizeof(Weapon*));
        weapons[context][0] = static_cast<Weapon*>(GameObjectManager::s_gom->CreateGameObjectFromMetatype(50));
        weapons[context][0]->unlock();
        weapons[context][1] = static_cast<Weapon*>(GameObjectManager::s_gom->CreateGameObjectFromMetatype(8));
        weapons[context][2] = static_cast<Weapon*>(GameObjectManager::s_gom->CreateGameObjectFromMetatype(41));
        weapons[context][3] = static_cast<Weapon*>(GameObjectManager::s_gom->CreateGameObjectFromMetatype(0));
        weapons[context][4] = static_cast<Weapon*>(GameObjectManager::s_gom->CreateGameObjectFromMetatype(128));
        weapons[context][5] = static_cast<Weapon*>(GameObjectManager::s_gom->CreateGameObjectFromMetatype(155));
        weapons[context][6] = static_cast<Weapon*>(GameObjectManager::s_gom->CreateGameObjectFromMetatype(42));
        weapons[context][7] = static_cast<Weapon*>(GameObjectManager::s_gom->CreateGameObjectFromMetatype(123));
        weapons[context][8] = static_cast<Weapon*>(GameObjectManager::s_gom->CreateGameObjectFromMetatype(130));
        weapons[context][9] = static_cast<Weapon*>(GameObjectManager::s_gom->CreateGameObjectFromMetatype(11));
        ammunition[context] = new int[7];
        memset(ammunition[context], 0, 7 * sizeof(int));
        ammunition[context][0] = 0;
        ammunition[context][1] = 0;
        ammunition[context][2] = 0;
        ammunition[context][3] = 0;
        ammunition[context][4] = 0;
        ammunition[context][5] = 0;
        ammunition[context][6] = 0;
    }
    Application::GetInstance()->GetHudManager()->toggleWeaponSelector(false);
}
#endif

#if defined(__APPLE__)
// iPad 1.0.0 shop categories (+2).
#define SHOP_CATEGORY_WEAPON 165
#define SHOP_CATEGORY_ARMOR 75
#else
#define SHOP_CATEGORY_WEAPON 163
#define SHOP_CATEGORY_ARMOR 73
#endif

#if defined(__APPLE__)
// iPad: one load of the code word (category is its low half); 24-byte rows
// (MenuManager::WeaponShopData unknown8[16] on Apple); quantity 1 is the else arm.
int WeaponManager::getKeepWeaponsWhenBustedCost()
{
    // iPad (0x814ac): explicit goto layout. The weapon and armour costs share
    // one "total +=" join; the armour test and quantity 1 sit after the loop.
    int total = 0;
    PlayerTest* value = PlayerTest::GetPlayer();
    PlayerTest::eContext context = value->context;
    int count = MenuManager::s_WeaponShopDataCount;
    int i = 0;
    int code, index, quantity, cost;
    unsigned short category;
    goto test;
body:
    code = MenuManager::s_WeaponShopData[i].code;
    category = code;
    index = code >> 16;
    if (category != SHOP_CATEGORY_WEAPON)
        goto other;
    if (weapons[context][index]->isLocked())
        goto next;
    if ((index == 1 && !weapons[context][2]->isLocked())
        || (index == 5 && !weapons[context][6]->isLocked()))
        quantity = 2;
    else
        goto single;
weapon:
    cost = MenuManager::s_WeaponShopData[i].price * 10 * quantity / 100;
    goto add;
armor:
    quantity = value->contextValues[value->context];
    if (quantity <= 0)
        goto next;
    cost = MenuManager::s_WeaponShopData[i].price * 10 * quantity / 20000;
add:
    total += cost;
next:
    ++i;
test:
    if (i < count)
        goto body;
    goto done;
other:
    if (category == SHOP_CATEGORY_ARMOR && index == 1)
        goto armor;
    goto next;
single:
    quantity = 1;
    goto weapon;
done:
    return total;
}
#else
int WeaponManager::getKeepWeaponsWhenBustedCost()
{
    PlayerTest* value = PlayerTest::GetPlayer();
    PlayerTest::eContext context = value->context;
    int count = MenuManager::s_WeaponShopDataCount;
    int total = 0;
    int i = 0;
    for (; i < count; ++i) {
        unsigned short category = MenuManager::s_WeaponShopData[i].category;
        int index = MenuManager::s_WeaponShopData[i].code >> 16;
        if (category == SHOP_CATEGORY_WEAPON) {
            if (!weapons[context][index]->isLocked()) {
                int quantity = 1;
                if (index == 1) {
                    if (!weapons[context][2]->isLocked()) quantity = 2;
                } else if (index == 5) {
                    if (!weapons[context][6]->isLocked()) quantity = 2;
                }
                total += MenuManager::s_WeaponShopData[i].price * 10 * quantity / 100;
            }
        } else if (category == SHOP_CATEGORY_ARMOR && index == 1) {
            int quantity = value->contextValues[value->context];
            if (quantity > 0)
                total += MenuManager::s_WeaponShopData[i].price * 10 * quantity / 20000;
        }
    }
    return total;
}
#endif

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
static void _GLOBAL__I__ZN13WeaponManagerC2Ev() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN13WeaponManagerC2Ev;
static void _GLOBAL__I__ZN13WeaponManagerC2Ev()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}
