/*
 * Weapon
 *
 * Original file: Weapon.cpp
 * Area:          combat
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of Weapon.cpp here, in the order they appear in the library.
 */

#include "../core/Sections.h"
#include "../core/LocalStartupText.h"
#include "Weapon.h"
#include "WeaponManager.h"
#include "../core/LocalStartupStorage.h"
#include "../app/CGameFactory.h"
#include "Rocket.h"
#include "BulletTraceManager.h"
#include "../audio/SoundManager.h"
#include "../meta/Achievements.h"
#include "../app/Application.h"
#include "../core/IrrlichtDevice.h"
#include "../hud/CHudManager.h"
#include "../world/GameObjectManager.h"
#include "../core/Collada.h"
#include "../rendering/GS3DStuff.h"
#include "../world/WeaponData.h"
#include "../core/NativeStdio.h"

void operator delete(void*) throw();
extern "C" {
#if defined(__APPLE__)
void _ZN3irr4core6stringIcNS0_12irrAllocatorIcEEED2Ev(void*) __attribute__((weak));
#endif
static void __tcf_3() __attribute__((used));
static void __tcf_3()
{
    irr::scene::quake3::LocalStringStorage& value = irr::scene::quake3::irrEmptyStringc;
#if defined(__APPLE__)
    _ZN3irr4core6stringIcNS0_12irrAllocatorIcEEED2Ev(&value); // out of line in this unit
#else
    if (!value.reference && value.array && value.array != WCH_LOCAL_INLINE_BUFFER(value))
        ::operator delete(value.array);
#endif
}
}

#if defined(__APPLE__)
typedef char WeaponExtent[sizeof(Weapon) == 212 ? 1 : -1];
#endif

static const char flashNodeUid[] WCH_SECTION(".rodata.weapon_flash_uid") = "flash_dummy_gun-node";

void WepaonAnimCallback(irr::scene::ITimelineController*, void* data)
{
    static_cast<irr::scene::ISceneNode*>(data)->setVisible(false);
}

void Weapon::drawMuzzleFlash(irr::scene::ISceneNode* node, irr::scene::ITimelineController* controller)
{
    if (node) {
        node->setVisible(true);
        if (controller) {
            controller->setLoop(false);
            controller->jumpTo(controller->startTime);
            controller->callback = WepaonAnimCallback;
            controller->callbackData = node;
        }
    }
}

int Weapon::getWeaponType() const { return weaponType; }
int Weapon::getAmmoType() const { return ammoType; }
int Weapon::getClipSize() const { return clipSize; }
int Weapon::getClip() const { return clip; }
int Weapon::getRange() const { return range; }
int Weapon::getCone() const { return cone; }
int Weapon::getDamage() const { return damage; }
int Weapon::getShootfrequency() const { return shootFrequency; }
int Weapon::getDryShootfrequency() const { return dryShootFrequency; }
bool Weapon::isLocked() const { return locked; }
void Weapon::setClipSize(int value) { clipSize = value; }
void Weapon::setClip(int value) { clip = value; }
bool Weapon::isDouble() const { return (flags & 1) != 0; }
bool Weapon::isTwoHanded() const { return (flags & 4) != 0; }

bool Weapon::isGun() const
{
    return weaponType == 1 || weaponType == 2 || weaponType == 5 ||
        weaponType == 6 || weaponType == 4 || weaponType == 3 || weaponType == 8;
}

#if defined(__APPLE__)
// iPad 1.0.0 has a second projectile weapon type, 9.
bool Weapon::isProjectile() const { return weaponType == 7 || weaponType == 9; }
#else
bool Weapon::isProjectile() const { return weaponType == 7; }
#endif

void Weapon::show()
{
    if (isGun() || isProjectile()) {
        sceneNode->setVisible(true);
        if (isDouble()) secondSceneNode->setVisible(true);
    }
}

void Weapon::hide()
{
    if (isGun() || isProjectile()) {
        sceneNode->setVisible(false);
        if (isDouble()) secondSceneNode->setVisible(false);
    }
}

void Weapon::lock()
{
    AchievementManager* achievements = AchievementManager::s_achievementManager;
    achievements->recordWeapon(getWeaponType(), true);
    locked = true;
}

#if defined(__APPLE__)
// iPad 1.0.0: constructor 0x800d4, destructors 0x80138/0x801bc; the member
// initialisers keep the stores ahead of the two string constructors.
Weapon::Weapon(int id)
    : LevelObject(id), lastShot(0), silverSkin(false), goldSkin(false),
      projectile(0), muzzle(0), secondSceneNode(0), secondMuzzle(0), locked(true)
{
}

Weapon::~Weapon()
{
    if (muzzle) muzzle->remove();
    if (secondMuzzle) secondMuzzle->remove();
    if (secondSceneNode) secondSceneNode->drop();
}

namespace {
// iPad 1.0.0 (0x466b40): a weapon animation and its silver and gold variants.
struct SkinAnimation {
    int normal;
    int silver;
    int gold;
};
const SkinAnimation skinAnimations[5] = {
    {16, 52, 51}, {23, 62, 61}, {17, 54, 53}, {22, 60, 59}, {18, 56, 55},
};
}

// 0x7f290: the silver variant of a weapon animation (unchanged if none).
int Weapon::getSilverAnimation(int animation)
{
    for (int i = 0; i < 5; i++)
        if (skinAnimations[i].normal == animation)
            return skinAnimations[i].silver;
    return animation;
}

// 0x7f2dc: the gold variant of a weapon animation (unchanged if none).
int Weapon::getGoldAnimation(int animation)
{
    for (int i = 0; i < 5; i++)
        if (skinAnimations[i].normal == animation)
            return skinAnimations[i].gold;
    return animation;
}

void Weapon::replaceScene(const irr::core::string<char, irr::core::irrAllocator<char> >& name,
                          irr::scene::ISceneNode*& node, irr::scene::ISceneNode* muzzle)
{
    irr::scene::ISceneNode* replacement =
        irr::collada::CColladaDatabase::constructScene(name.c_str(), CGameFactory::getInstance());
    if (!replacement) return;
    GS3DStuff::SetMaterialFlag(replacement, irr::video::MaterialFlag2, true);
    GS3DStuff::SetMaterialFlag(replacement, irr::video::MaterialFlag4, true);
    GS3DStuff::SetMaterialFlag(replacement, irr::video::MaterialFlag16, true);
    GS3DStuff::SetColor(replacement, irr::video::SColor(255, 0, 0, 0), GS3DStuff::Color3);
    GS3DStuff::SetColor(replacement, irr::video::SColor(255, 255, 255, 255), GS3DStuff::Color0);
    GS3DStuff::SetColor(replacement, irr::video::SColor(255, 255, 255, 255), GS3DStuff::Color1);
    GS3DStuff::SetColor(replacement, irr::video::SColor(255, 255, 255, 255), GS3DStuff::Color2);
    replacement->setPosition(node->getPosition());
    replacement->setRotation(node->getRotation());
    replacement->setScale(node->getScale());
    replacement->setVisible(node->isVisible());
    replacement->updateAbsolutePosition(false);
    const irr::scene::SceneAnimatorList& animators = replacement->getAnimators();
    if (animators.size) {
        irr::scene::ITimelineController* controller = animators.first->animator->getTimelineCtrl();
        if (controller) {
            controller->setLoop(false);
            controller->jumpTo(controller->endTime);
        }
    }
    Application::GetInstance()->GetDevice()->getSceneManager()->getRootSceneNode()->addChild(replacement);
    irr::scene::ISceneNode* dummy = replacement->getSceneNodeFromUID(flashNodeUid);
    if (dummy) dummy->addChild(muzzle);
    node->remove();
    node = replacement;
}

#if defined(WCH_IRR_STRING_EDITING)
// Needs the string editing members of ObservedString.h (find, subString,
// operator+); setters must follow it to tail-call it as retail does.
void Weapon::reloadSkin()
{
    irr::core::string<char, irr::core::irrAllocator<char> > name(sceneFileName);
    int extension = name.find(".bdae");
    if (extension == -1) return;
    if (silverSkin) name = name.subString(0, extension) + "_silver.bdae";
    if (goldSkin) name = name.subString(0, extension) + "_gold.bdae";
    replaceScene(name, sceneNode, muzzle);
    if (secondSceneNode) replaceScene(name, secondSceneNode, secondMuzzle);
}
#endif

void Weapon::setSilverSkin()
{
    bool wasSilver = silverSkin;
    silverSkin = true;
    goldSkin = false;
    if (!wasSilver) reloadSkin();
}

void Weapon::setGoldSkin()
{
    bool wasGold = goldSkin;
    silverSkin = false;
    goldSkin = true;
    if (!wasGold) reloadSkin();
}

void Weapon::clearSkin()
{
    bool changed = silverSkin || goldSkin;
    silverSkin = false;
    goldSkin = false;
    if (changed) reloadSkin();
}
#else
Weapon::~Weapon()
{
    if (muzzle) muzzle->remove();
    if (secondMuzzle) secondMuzzle->remove();
    if (secondSceneNode) secondSceneNode->drop();
}

Weapon::Weapon(int id) : LevelObject(id)
{
    lastShot = 0;
    projectile = 0;
    muzzle = 0;
    secondSceneNode = 0;
    secondMuzzle = 0;
    locked = true;
}
#endif

#if defined(__APPLE__)
// iPad 1.0.0: rocket metatype 128; weapon type 9 shrinks its projectile.
void Weapon::reloadRocket()
{
    if (projectile) return;
    if (getClip() <= 0) return;
    projectile = GameObjectManager::s_gom->CreateGameObjectFromMetatype(128);
    GameObjectManager::s_gom->AddGameObjectOfType(LevelObject::s_type[projectile->getObjectType()]);
    if (weaponType == 9) {
        // The projectile's node is LevelObject's protected member; Weapon may
        // name it through its own class and apply it to any LevelObject.
        irr::scene::ISceneNode* LevelObject::* const node = &Weapon::sceneNode;
        (projectile->*node)->setScale(irr::core::vector3d<float>(0.0001f, 0.0001f, 0.0001f));
    }
}
#else
void Weapon::reloadRocket()
{
    if (projectile) return;
    if (getClip() <= 0) return;
    projectile = GameObjectManager::s_gom->CreateGameObjectFromMetatype(126);
    GameObjectManager::s_gom->AddGameObjectOfType(LevelObject::s_type[projectile->getObjectType()]);
}
#endif

void Weapon::loadWeaponFlash(const char* name, irr::scene::ISceneNode* parent,
                             irr::scene::ISceneNode*& node, irr::scene::ITimelineController*& controller)
{
    if (!name[0]) return;
    node = irr::collada::CColladaDatabase::constructScene(name, true, &irr::collada::CColladaDatabase::DefaultFactory);
    if (!node) return;
    GS3DStuff::SetMaterialFlag(node, irr::video::MaterialFlag2, false);
    GS3DStuff::SetMaterialFlag(node, irr::video::MaterialFlag16, true);
    parent->setVisible(true);
    irr::scene::ISceneNode* dummy = parent->getSceneNodeFromUID(flashNodeUid);
    if (dummy) {
        dummy->addChild(node);
        node->drop();
        node->setVisible(false);
    }
    const irr::scene::SceneAnimatorList& animators = node->getAnimators();
    if (animators.size) controller = animators.first->animator->getTimelineCtrl();
}

void Weapon::Load(const Structs::Weapon& data)
{
#if defined(__APPLE__)
    // iPad: the scene name is kept in the two member strings.
    sceneFileName = data.sceneName;
    unknownName180 = sceneFileName;
#else
    char* name = new char[strlen(data.sceneName) + 1];
    strcpy(name, data.sceneName);
#endif
    LevelObject::Load(data, CGameFactory::getInstance());
    irr::IrrlichtDevice* device = Application::GetInstance()->GetDevice();
    weaponType = data.weaponType;
    clip = clipSize = data.clipSize;
    range = data.range;
    cone = data.cone;
    damage = data.damage;
    shootFrequency = data.shootFrequency;
    dryShootFrequency = data.dryShootFrequency;
    if (data.doubleWeapon) flags |= 1; else flags &= ~1U;
    if (data.twoHanded) flags |= 4; else flags &= ~4U;
    ammoType = data.ammoType;
    if (sceneNode) loadWeaponFlash(data.muzzleName, sceneNode, muzzle, timeline);
    // Preserve the retail cold secondary-weapon setup block.
    if (__builtin_expect(!!(isDouble()), 0)) {
        irr::scene::ISceneManager* manager = device->getSceneManager();
#if defined(__APPLE__)
        secondSceneNode = irr::collada::CColladaDatabase::constructScene(sceneFileName.c_str(), CGameFactory::getInstance());
#else
        secondSceneNode = irr::collada::CColladaDatabase::constructScene(name, CGameFactory::getInstance());
#endif
        GS3DStuff::SetMaterialFlag(secondSceneNode, irr::video::MaterialFlag2, true);
        GS3DStuff::SetMaterialFlag(secondSceneNode, irr::video::MaterialFlag16, true);
        if (sceneNode && (unknown4 & 2)) sceneNode->setVisible(true);
        secondSceneNode->updateAbsolutePosition(false);
        manager->getRootSceneNode()->addChild(secondSceneNode);
        loadWeaponFlash(data.muzzleName, secondSceneNode, secondMuzzle, secondTimeline);
        const irr::scene::SceneAnimatorList& animators = secondSceneNode->getAnimators();
        if (animators.size) {
            irr::scene::ITimelineController* controller = animators.first->animator->getTimelineCtrl();
            if (controller) {
                controller->setLoop(false);
                controller->jumpTo(controller->endTime);
            }
        }
    }
    if (sceneNode) {
        const irr::scene::SceneAnimatorList& animators = sceneNode->getAnimators();
        if (animators.size) {
            irr::scene::ITimelineController* controller = animators.first->animator->getTimelineCtrl();
            if (controller) {
                controller->setLoop(false);
                controller->jumpTo(controller->endTime);
            }
        }
    }
#if !defined(__APPLE__)
    if (name) delete[] name;
#endif
    if (data.muzzleName) delete[] data.muzzleName;
    if (unknown28) delete[] unknown28;
    unknown28 = 0;
}

void Weapon::unlock()
{
    AchievementManager* achievements = AchievementManager::s_achievementManager;
    achievements->recordWeapon(getWeaponType(), false);
    if (getWeaponType() != 0) {
        Application::GetInstance()->GetHudManager()->toggleWeaponSelector(true);
    }
    locked = false;
}

void Weapon::playDrySound()
{
#if defined(__APPLE__)
    SoundManager::getInstance()->unknown316fc(260, false, 0, true);
#else
    SoundManager* sound = SoundManager::getInstance();
    sound->unknown140 = true;
    sound->playEx(258, 0, false, 1.0f, 0, true, 1.0f, 0);
    sound->unknown140 = false;
#endif
}

bool Weapon::isReady(bool ignoreClip)
{
    unsigned int now = Application::GetInstance()->GetDevice()->getTimer()->getRealTime();
    if (getClip() > 0 || ignoreClip)
        return now - lastShot >= 1000 / getShootfrequency();
    if (now - lastShot >= 1000 / getDryShootfrequency()) {
        lastShot = Application::GetInstance()->GetDevice()->getTimer()->getRealTime();
        playDrySound();
    }
    return false;
}

#if defined(__APPLE__)
// iPad 1.0.0: its own sound ids; the case order gives the retail block order.
void Weapon::playReloadSound()
{
    switch (getWeaponType()) {
    case 1:
    case 2:
        SoundManager::getInstance()->unknown316fc(255, false, 0, true);
        break;
    case 3:
        SoundManager::getInstance()->unknown316fc(258, false, 0, true);
        break;
    case 5:
        SoundManager::getInstance()->unknown316fc(266, false, 0, true);
        break;
    case 4:
        SoundManager::getInstance()->unknown316fc(246, false, 0, true);
        break;
    case 7:
        SoundManager::getInstance()->unknown316fc(252, false, 0, true);
        break;
    case 9:
        SoundManager::getInstance()->unknown316fc(263, false, 0, true);
        break;
    case 8:
        SoundManager::getInstance()->unknown316fc(274, false, 0, true);
        break;
    }
}
#else
void Weapon::playReloadSound()
{
    switch (getWeaponType()) {
    case 1:
    case 2: {
        SoundManager* sound = SoundManager::getInstance();
        sound->unknown140 = true;
        sound->playEx(254, 0, false, 1.0f, 0, true, 1.0f, 0);
        sound->unknown140 = false;
        break;
    }
    case 3: {
        SoundManager* sound = SoundManager::getInstance();
        sound->unknown140 = true;
        sound->playEx(257, 0, false, 1.0f, 0, true, 1.0f, 0);
        sound->unknown140 = false;
        break;
    }
    case 4: {
        SoundManager* sound = SoundManager::getInstance();
        sound->unknown140 = true;
        sound->playEx(261, 0, false, 1.0f, 0, true, 1.0f, 0);
        sound->unknown140 = false;
        break;
    }
    case 5: {
        SoundManager* sound = SoundManager::getInstance();
        sound->unknown140 = true;
        sound->playEx(264, 0, false, 1.0f, 0, true, 1.0f, 0);
        sound->unknown140 = false;
        break;
    }
    case 7: {
        SoundManager* sound = SoundManager::getInstance();
        sound->unknown140 = true;
        sound->playEx(251, 0, false, 1.0f, 0, true, 1.0f, 0);
        sound->unknown140 = false;
        break;
    }
    case 8: {
        SoundManager* sound = SoundManager::getInstance();
        sound->unknown140 = true;
        sound->playEx(272, 0, false, 1.0f, 0, true, 1.0f, 0);
        sound->unknown140 = false;
        break;
    }
    }
}
#endif

void Weapon::reload(bool unlimited)
{
    if (unlimited) {
        clip = clipSize;
    } else {
        WeaponManager* manager = Application::GetInstance()->GetWeaponManager();
        int ammo = manager->getAmmo(getAmmoType(), PlayerTest::AnyContext);
        if (weaponType == 7) {
            if (ammo > 0 || manager->areAmmoUnlimited()) {
                clip = 1;
                --ammo;
            }
        } else {
            if (ammo >= clipSize || manager->areAmmoUnlimited()) {
                clip = clipSize;
                ammo -= clipSize;
            } else {
                clip = ammo;
                ammo = 0;
            }
        }
        manager->setAmmo(getAmmoType(), ammo, PlayerTest::AnyContext);
    }
    playReloadSound();
}

#if defined(__APPLE__)
// iPad 1.0.0: ten weapon types and their own sound ids; the case order gives
// the retail block order.
void Weapon::playShootSound()
{
    switch (getWeaponType()) {
    case 1:
    case 2:
        SoundManager::getInstance()->unknown316fc(272, false, 0, true);
        break;
    case 3:
        if (flags & 8) {
            flags &= ~8U;
            SoundManager::getInstance()->unknown316fc(270, false, 0, true);
        } else {
            flags |= 8;
            SoundManager::getInstance()->unknown316fc(250, false, 0, true);
        }
        break;
    case 5:
    case 6:
        if (flags & 8) {
            flags &= ~8U;
            SoundManager::getInstance()->unknown316fc(267, false, 0, true);
        } else {
            flags |= 8;
            SoundManager::getInstance()->unknown316fc(254, false, 0, true);
        }
        break;
    case 4:
        SoundManager::getInstance()->unknown316fc(249, false, 0, true);
        break;
    case 7:
        SoundManager::getInstance()->unknown316fc(271, false, 0, true);
        break;
    case 9:
        SoundManager::getInstance()->unknown316fc(259, false, 0, true);
        break;
    case 8:
        SoundManager::getInstance()->unknown316fc(257, false, 0, true);
        break;
    case 10:
        SoundManager::getInstance()->unknown316fc(261, false, 0, true);
        break;
    }
}
#else
void Weapon::playShootSound()
{
    switch (getWeaponType()) {
    case 1:
    case 2: {
        SoundManager* sound = SoundManager::getInstance();
        sound->unknown140 = true;
        sound->playEx(270, 0, false, 1.0f, 0, true, 1.0f, 0);
        sound->unknown140 = false;
        break;
    }
    case 3:
        if (flags & 8) {
            flags &= ~8U;
            SoundManager* sound = SoundManager::getInstance();
            sound->unknown140 = true;
            sound->playEx(247, 0, false, 1.0f, 0, true, 1.0f, 0);
            sound->unknown140 = false;
        } else {
            flags |= 8;
            SoundManager* sound = SoundManager::getInstance();
            sound->unknown140 = true;
            sound->playEx(249, 0, false, 1.0f, 0, true, 1.0f, 0);
            sound->unknown140 = false;
        }
        break;
    case 4: {
        SoundManager* sound = SoundManager::getInstance();
        sound->unknown140 = true;
        sound->playEx(248, 0, false, 1.0f, 0, true, 1.0f, 0);
        sound->unknown140 = false;
        break;
    }
    case 5:
    case 6:
        if (flags & 8) {
            flags &= ~8U;
            SoundManager* sound = SoundManager::getInstance();
            sound->unknown140 = true;
            sound->playEx(265, 0, false, 1.0f, 0, true, 1.0f, 0);
            sound->unknown140 = false;
        } else {
            flags |= 8;
            SoundManager* sound = SoundManager::getInstance();
            sound->unknown140 = true;
            sound->playEx(253, 0, false, 1.0f, 0, true, 1.0f, 0);
            sound->unknown140 = false;
        }
        break;
    case 7: {
        SoundManager* sound = SoundManager::getInstance();
        sound->unknown140 = true;
        sound->playEx(269, 0, false, 1.0f, 0, true, 1.0f, 0);
        sound->unknown140 = false;
        break;
    }
    case 8: {
        SoundManager* sound = SoundManager::getInstance();
        sound->unknown140 = true;
        sound->playEx(256, 0, false, 1.0f, 0, true, 1.0f, 0);
        sound->unknown140 = false;
        break;
    }
    case 9: {
        SoundManager* sound = SoundManager::getInstance();
        sound->unknown140 = true;
        sound->playEx(259, 0, false, 1.0f, 0, true, 1.0f, 0);
        sound->unknown140 = false;
        break;
    }
    }
}
#endif

void Weapon::shootProjectileFromCar(const irr::core::vector3d<float>& direction)
{
    if (weaponType == 7) {
        projectile = GameObjectManager::s_gom->CreateGameObjectFromMetatype(126);
        GameObjectManager::s_gom->AddGameObjectOfType(LevelObject::s_type[projectile->getObjectType()]);
        if (projectile) {
            static_cast<Rocket*>(projectile)->launch(direction);
            --clip;
            projectile = 0;
        }
    }
    lastShot = Application::GetInstance()->GetDevice()->getTimer()->getRealTime();
    playShootSound();
}

void Weapon::photo()
{
    lastShot = Application::GetInstance()->GetDevice()->getTimer()->getRealTime();
#if defined(__APPLE__)
    // iPad (0x7fcac): Background::blackoutActive sits in HudElement's tail
    // padding, at offset 117. Indexed, not a local struct: a new type here
    // flips the operand order of a compare in string::subString (0x80860).
    reinterpret_cast<bool*>(Application::GetInstance()->GetHudManager()->component116)[117] = true;
#else
    reinterpret_cast<HudComponent116*>(Application::GetInstance()->GetHudManager()->component116)->unknown56 = true;
#endif
    playShootSound();
}

void Weapon::snipe(bool flag, const irr::core::vector3d<float>& start,
                   const irr::core::vector3d<float>& direction, irr::core::vector3d<float>& result)
{
    --clip;
    GS3DStuff::GetBulletManager()->PlayBulletTrace(start, direction, flag, result);
    lastShot = Application::GetInstance()->GetDevice()->getTimer()->getRealTime();
    playShootSound();
}

void Weapon::shootFromCar(bool flag, const irr::core::vector3d<float>& start,
                          const irr::core::vector3d<float>& direction, irr::core::vector3d<float>& result)
{
    if (weaponType == 2 && (flags & 2)) {
        flags &= ~2U;
        --clip;
        GS3DStuff::GetBulletManager()->PlayBulletTrace(start, direction, flag, result);
    } else if (weaponType == 6) {
        clip -= 2;
        GS3DStuff::GetBulletManager()->PlayBulletTrace(start, direction, flag, result);
        GS3DStuff::GetBulletManager()->PlayBulletTrace(start, direction, flag, result);
    } else {
        flags |= 2;
        --clip;
        GS3DStuff::GetBulletManager()->PlayBulletTrace(start, direction, flag, result);
    }
    lastShot = Application::GetInstance()->GetDevice()->getTimer()->getRealTime();
    playShootSound();
}

#if defined(__APPLE__)
// iPad 1.0.0 (0x7fdec): weapon type 9 launches its own way and reloads.
void Weapon::shootProjectile(const irr::core::vector3d<float>& direction)
{
    if (weaponType == 7 && projectile) {
        drawMuzzleFlash(muzzle, timeline);
        static_cast<Rocket*>(projectile)->launch(direction);
        --clip;
        projectile = 0;
    }
    if (weaponType == 9 && projectile) {
        drawMuzzleFlash(muzzle, timeline);
        static_cast<Rocket*>(projectile)->unknown94ea0(direction);
        --clip;
        projectile = 0;
        if (clip > 0)
            reloadRocket();
    }
    lastShot = Application::GetInstance()->GetDevice()->getTimer()->getRealTime();
    playShootSound();
}
#else
void Weapon::shootProjectile(const irr::core::vector3d<float>& direction)
{
    if (weaponType == 7 && projectile) {
        drawMuzzleFlash(muzzle, timeline);
        static_cast<Rocket*>(projectile)->launch(direction);
        --clip;
        projectile = 0;
    }
    lastShot = Application::GetInstance()->GetDevice()->getTimer()->getRealTime();
    playShootSound();
}
#endif

void Weapon::shoot(bool flag, const irr::core::vector3d<float>& direction,
                   irr::core::vector3d<float>& result)
{
    if (weaponType == 2 && (flags & 2)) {
        drawMuzzleFlash(secondMuzzle, secondTimeline);
        flags &= ~2U;
        --clip;
        GS3DStuff::GetBulletManager()->PlayBulletTrace(
            secondMuzzle->getParent()->getAbsolutePosition(), direction, flag, result);
    } else if (weaponType == 6) {
        drawMuzzleFlash(muzzle, timeline);
        drawMuzzleFlash(secondMuzzle, secondTimeline);
        clip -= 2;
        GS3DStuff::GetBulletManager()->PlayBulletTrace(
            muzzle->getParent()->getAbsolutePosition(), direction, flag, result);
        GS3DStuff::GetBulletManager()->PlayBulletTrace(
            secondMuzzle->getParent()->getAbsolutePosition(), direction, flag, result);
    } else {
        drawMuzzleFlash(muzzle, timeline);
        flags |= 2;
        --clip;
        GS3DStuff::GetBulletManager()->PlayBulletTrace(
            muzzle->getParent()->getAbsolutePosition(), direction, flag, result);
    }
    lastShot = Application::GetInstance()->GetDevice()->getTimer()->getRealTime();
    playShootSound();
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
static void _GLOBAL__I__ZN6WeaponC2Ei() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN6WeaponC2Ei;
static void _GLOBAL__I__ZN6WeaponC2Ei()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}
