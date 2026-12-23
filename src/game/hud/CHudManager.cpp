// iPad: CHudManager.h then uses the observed vector<HudElement*>.
#define WCH_HUD_MANAGER_VECTOR 1

#include "../core/Sections.h"
#include "../core/ASprite.h"
#include "../core/PointerVector.h"
#include "../ui/VirtualButton.h"
#include "../ui/SlideControl.h"
#include "../ui/Cash.h"
#include "../ui/Background.h"
#include "../rendering/RetroEffect.h"
#include "MiniMap.h"
#include "../missions/WantedMeter.h"
#include "../audio/Radio.h"
#include "../ui/ToggleButton.h"
#include "../missions/Reward.h"
#include "../combat/HitWarning.h"

#include "CCameraHud.h"
#include "SniperHud.h"
#include "HealthBar.h"
#include "ArmorBar.h"
#include "CarBar.h"
#include "../vehicles/Wheel.h"
/*
 * CHudManager
 *
 * Original file: CHudManager.cpp
 * Area:          hud
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of CHudManager.cpp here, in the order they appear in the library.
 */

#include "CHudManager.h"
#include "CDrivingHud.h"
#include "CWalkingHud.h"
#include "SpyGauge.h"
#include "../input/AnalogStick.h"
#include "../ui/AnimatedButton.h"
#include "../ui/Message.h"
#include "../characters/PlayerTest.h"
#include "../combat/Weapon.h"
#include "../app/Application.h"
#include "../combat/Ammo.h"
#include "../combat/WeaponManager.h"

extern bool bIsInCutscene;

void CHudManager::init()
{
    defaultReceiver = 0;
    activeHud = initialHud;
}

void CHudManager::show()
{
#if defined(__APPLE__)
    // iPad 1.0.0 (0x4e968): no cutscene flag to clear.
    activeHud->show();
#else
    bIsInCutscene = false;
    activeHud->show();
#endif
}

bool CHudManager::isVisible() const { return activeHud->isVisible(); }

bool CHudManager::isMinimapVisible() { return minimap->isVisible(); }

bool CHudManager::isWeaponVisible() const { return weaponSelector->isVisible(); }

#if defined(__APPLE__)
// iPad only (0x4ea0c): shows or hides the armor bar; Item's armor pickup
// (iPad 0x96b4c) calls it with true. Its name is not known.
void CHudManager::unknown4ea0c(bool show)
{
    if (show)
        component144->show();
    else
        component144->hide();
}
#endif

void CHudManager::lock() { locked = true; }

void CHudManager::unlock() { locked = false; }

bool CHudManager::isLocked() const { return locked; }

void CHudManager::toggleWeaponSelector(bool show)
{
    static_cast<CWalkingHud*>(initialHud)->toggleWeaponSelector(show);
    static_cast<CDrivingHud*>(drivingHud)->toggleWeaponSelector(show);
}

#if defined(__APPLE__)
// iPad: AnimatedButton::setWeaponAnim(int, bool, bool) (0x55e6c) takes the
// weapon's skin flags (Weapon +0x74/+0x75), read after getWeaponType.
static inline __attribute__((always_inline)) void setSelectorWeapon(AnimatedButton* selector, Weapon* weapon)
{
    const int type = weapon->getWeaponType();
    selector->setWeaponAnim(type, weapon->isSilverSkin(), weapon->isGoldSkin());
}

void CHudManager::switchWeapon()
{
    WeaponManager* manager = Application::GetInstance()->GetWeaponManager();
    Weapon* weapon = manager->nextWeapon(1);
    setSelectorWeapon(weaponSelector, weapon);
    manager->swapWeapon();
    ammoDisplay->setWeapon(weapon);
    weapon->show();
}

void CHudManager::switchWeapon(int id)
{
    if (id < 0)
        return;
    WeaponManager* manager = Application::GetInstance()->GetWeaponManager();
    Weapon* weapon = manager->getWeaponInList(id, PlayerTest::AnyContext);
    setSelectorWeapon(weaponSelector, weapon);
    manager->swapWeapon(id);
    ammoDisplay->setWeapon(weapon);
}
#else
void CHudManager::switchWeapon()
{
    WeaponManager* manager = Application::GetInstance()->GetWeaponManager();
    Weapon* weapon = manager->nextWeapon(1);
    weaponSelector->setWeaponAnim(weapon->getWeaponType());
    manager->swapWeapon();
    ammoDisplay->setWeapon(weapon);
}

void CHudManager::switchWeapon(int id)
{
    WeaponManager* manager = Application::GetInstance()->GetWeaponManager();
    Weapon* weapon = manager->getWeaponInList(id, PlayerTest::AnyContext);
    weaponSelector->setWeaponAnim(weapon->getWeaponType());
    manager->swapWeapon(id);
    ammoDisplay->setWeapon(weapon);
}
#endif

void CHudManager::toggleRadioCB(bool enabled)
{
#if defined(__APPLE__)
    // The iPad's HUD sprite numbers these two animations 41 and 40.
    if (enabled)
        radioButton->setAnim(41);
    else
        radioButton->setAnim(40);
#else
    if (enabled)
        radioButton->setAnim(43);
    else
        radioButton->setAnim(42);
#endif
}

void CHudManager::showCash(bool show)
{
    if (activeHud->isWalkingHud())
        static_cast<CWalkingHud*>(activeHud)->showCash(show);
    else if (activeHud)
        static_cast<CDrivingHud*>(activeHud)->showCash(show);
}

void CHudManager::useSpyBGInSpyGauge() { spyGauge->useSpyBG(); }

void CHudManager::useDriveBadBGInSpyGauge() { spyGauge->useDriveBadBG(); }

void CHudManager::useDriveWellBGInSpyGauge() { spyGauge->useDriveWellBG(); }

void CHudManager::showSpyGauge(bool show)
{
    static_cast<CWalkingHud*>(initialHud)->showSpyGauge(show);
    static_cast<CDrivingHud*>(drivingHud)->showSpyGauge(show);
}

bool CHudManager::isNearShop() const
{
    if (activeHud->isWalkingHud())
        return static_cast<const CWalkingHud*>(activeHud)->isNearShop();
    return false;
}

void CHudManager::notNearShop()
{
    if (activeHud->isWalkingHud())
        static_cast<CWalkingHud*>(activeHud)->notNearShop();
}

void CHudManager::nearShop()
{
    if (activeHud->isWalkingHud())
        static_cast<CWalkingHud*>(activeHud)->nearShop();
}

void CHudManager::notNearCar()
{
    if (activeHud->isWalkingHud())
        static_cast<CWalkingHud*>(activeHud)->notNearCar();
}

void CHudManager::nearCar()
{
    if (activeHud->isWalkingHud())
        static_cast<CWalkingHud*>(activeHud)->nearCar();
}

void CHudManager::sniping()
{
    const bool wasVisible = activeHud->isVisible();
    activeHud->hide();
    SavePrimaryInterface* player = PlayerTest::GetPlayer();
#if defined(__APPLE__)
    // The iPad's camera weapon has type 10.
    if (player->getWeapon()->getWeaponType() == 10)
#else
    if (player->getWeapon()->getWeaponType() == 9)
#endif
        activeHud = cameraHud;
    else
        activeHud = sniperHud;
    if (wasVisible)
        activeHud->show();
}

void CHudManager::walking()
{
    const bool wasVisible = activeHud->isVisible();
    activeHud->hide();
    activeHud = initialHud;
    analogStick->switchMode(AnalogStick::Mode2);
    if (wasVisible)
        activeHud->show();
}

void CHudManager::driving()
{
    const bool wasVisible = activeHud->isVisible();
    activeHud->hide();
    activeHud = drivingHud;
    analogStick->switchMode(AnalogStick::Mode0);
    if (wasVisible)
        activeHud->show();
}

void CHudManager::hide()
{
#if defined(__APPLE__)
    for (unsigned int index = 0; index < resetElements.size(); ++index)
        resetElements[index]->reset();
#else
    for (unsigned int index = 0; index < static_cast<unsigned int>(resetElements.end() - resetElements.begin()); ++index)
        resetElements.begin()[index]->reset();
#endif
    activeHud->hide();
}

// Recovered module startup family; storage remains local to this TU.
#include "../core/LocalStartupStorage.h"

#include "../core/LocalStartupText.h"
void operator delete(void*) throw();
extern "C" {
static void __tcf_3() __attribute__((used));
}

#include "../ai/AITransitionTables.h"

extern void* __dso_handle;
extern "C" {
int __aeabi_atexit(void*, void (*)(void*), void*);
void* _ZN3irr4core6stringIcNS0_12irrAllocatorIcEEEaSIcEERS4_PKT_(void*, const char*) __attribute__((weak));
}

extern "C" {
static void __tcf_3()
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
static void _GLOBAL__I__ZN11CHudManagerC2Ev() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN11CHudManagerC2Ev;
static void _GLOBAL__I__ZN11CHudManagerC2Ev()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}

#if defined(__APPLE__)
// iPad only (0x4fe8c): restores every reset element (HudElement::unknown564c8).
void CHudManager::unknown4fe8c()
{
    for (unsigned int index = 0; index < resetElements.size(); ++index)
        resetElements[index]->unknown564c8();
}

// iPad only (0x4fed0): sets ipadUnknown105 of every reset element whose
// ipadUnknown104 is set.
void CHudManager::unknown4fed0(bool value)
{
    for (unsigned int index = 0; index < resetElements.size(); ++index) {
        HudElement* element = resetElements[index];
        if (element->ipadUnknown104)
            element->ipadUnknown105 = value;
    }
}
#endif

void CHudManager::retroEffect(bool enabled)
{
    if (enabled)
        retroOverlay->show();
    else
        retroOverlay->hide();
}

void CHudManager::limitToWeapon(int weaponId)
{
    Application::GetInstance()->GetWeaponManager()->limitToWeapon(weaponId, PlayerTest::AnyContext);
    switchWeapon();
    weaponSelector->grayOut(weaponId != -1);
    static_cast<AnimatedButton*>(weaponSelectorExtra)->grayOut(weaponId != -1);
}

bool CHudManager::isAnyMessageDisplayed()
{
    return static_cast<Message*>(message176)->isDisplayed() || static_cast<Message*>(message172)->isDisplayed();
}

#include "../missions/WantedMeter.h"
#include "../missions/Reward.h"
void CHudManager::unregUpdatableComponents()
{
    Application* app = Application::GetInstance();
    app->UnRegisterForUpdate(minimap);
    app->UnRegisterForUpdate(component140);
    app->UnRegisterForUpdate(component144);
    app->UnRegisterForUpdate(component148);
    app->UnRegisterForUpdate(ammoDisplay);
    app->UnRegisterForUpdate(component160);
    app->UnRegisterForUpdate(wantedMeter);
    app->UnRegisterForUpdate(spyGauge);
    app->UnRegisterForUpdate(component168);
    app->UnRegisterForUpdate(component120);
    app->UnRegisterForUpdate(component124);
    app->UnRegisterForUpdate(reinterpret_cast<IUpdatable*>(component116));
    app->UnRegisterForUpdate(radioButton);
    app->UnRegisterForUpdate(message172);
    app->UnRegisterForUpdate(message176);
    app->UnRegisterForUpdate(reward);
#if defined(__APPLE__)
    // The iPad also (un)registers the radio for updates.
    app->UnRegisterForUpdate(radio);
#endif
}

#include "../missions/WantedMeter.h"
#include "../missions/Reward.h"
void CHudManager::regUpdatableComponents()
{
    Application* app = Application::GetInstance();
    app->RegisterForUpdate(minimap);
    app->RegisterForUpdate(component140);
    app->RegisterForUpdate(component144);
    app->RegisterForUpdate(component148);
    app->RegisterForUpdate(ammoDisplay);
    app->RegisterForUpdate(component160);
    app->RegisterForUpdate(wantedMeter);
    app->RegisterForUpdate(spyGauge);
    app->RegisterForUpdate(component168);
    app->RegisterForUpdate(component120);
    app->RegisterForUpdate(component124);
    app->RegisterForUpdate(reinterpret_cast<IUpdatable*>(component116));
    app->RegisterForUpdate(radioButton);
    app->RegisterForUpdate(message172);
    app->RegisterForUpdate(message176);
    app->RegisterForUpdate(reward);
#if defined(__APPLE__)
    // The iPad also (un)registers the radio for updates.
    app->RegisterForUpdate(radio);
#endif
}

#include "../missions/WantedMeter.h"
#include "../missions/Reward.h"
void CHudManager::regDrawableComponents()
{
    Application* app = Application::GetInstance();
#if defined(__APPLE__)
    for (unsigned int index = 0; index < resetElements.size(); ++index)
        app->RegisterForDrawingOnHUD(resetElements[index]);
#else
    for (unsigned int index = 0; index < static_cast<unsigned int>(resetElements.end() - resetElements.begin()); ++index)
        app->RegisterForDrawingOnHUD(resetElements.begin()[index]);
#endif
    app->RegisterForDrawingOnHUD(component140);
    app->RegisterForDrawingOnHUD(component144);
    app->RegisterForDrawingOnHUD(component148);
    app->RegisterForDrawingOnHUD(ammoDisplay);
    app->RegisterForDrawingOnHUD(component160);
    app->RegisterForDrawingOnHUD(wantedMeter);
    app->RegisterForDrawingOnHUD(spyGauge);
    app->RegisterForDrawingOnHUD(component168);
    app->RegisterForDrawingOnHUD(message172);
    app->RegisterForDrawingOnHUD(message176);
    app->RegisterForDrawingOnHUD(reward);
}

#include "../missions/WantedMeter.h"
#include "../missions/Reward.h"
void CHudManager::unregDrawableComponents()
{
    Application* app = Application::GetInstance();
#if defined(__APPLE__)
    for (unsigned int index = 0; index < resetElements.size(); ++index)
        app->UnRegisterForDrawingOnHUD(resetElements[index]);
#else
    for (unsigned int index = 0; index < static_cast<unsigned int>(resetElements.end() - resetElements.begin()); ++index)
        app->UnRegisterForDrawingOnHUD(resetElements.begin()[index]);
#endif
    app->UnRegisterForDrawingOnHUD(component140);
    app->UnRegisterForDrawingOnHUD(component144);
    app->UnRegisterForDrawingOnHUD(component148);
    app->UnRegisterForDrawingOnHUD(ammoDisplay);
    app->UnRegisterForDrawingOnHUD(component160);
    app->UnRegisterForDrawingOnHUD(wantedMeter);
    app->UnRegisterForDrawingOnHUD(spyGauge);
    app->UnRegisterForDrawingOnHUD(component168);
    app->UnRegisterForDrawingOnHUD(message172);
    app->UnRegisterForDrawingOnHUD(message176);
    app->UnRegisterForDrawingOnHUD(reward);
}

void CHudManager::blink(int component)
{
#if defined(__APPLE__)
    // iPad 1.0.0 (0x4eaac): the same cases, laid out in this order.
    switch (component) {
    case 3:
        component76->blink(true, false);
        break;
    case 4:
        enterCarButton->blink(true, true);
        break;
    case 5:
        enterShopButton->blink(true, true);
        break;
    case 1:
        component84->blink(true, false);
        component40->blink(true, false);
        break;
    case 0:
        analogStick->blink(true, false);
        break;
    case 2:
        component80->blink(true, false);
        component52->blink(true, false);
        component60->blink(true, false);
        component56->blink(true, false);
        component64->blink(true, false);
        break;
    case 6:
        weaponSelector->blink(true, false);
        weaponSelectorExtra->blink(true, false);
        break;
    }
#else
    switch (component) {
    case 0:
        analogStick->blink(true, false);
        break;
    case 1:
        component84->blink(true, false);
        component40->blink(true, false);
        break;
    case 2:
        component80->blink(true, false);
        component52->blink(true, false);
        component60->blink(true, false);
        component56->blink(true, false);
        component64->blink(true, false);
        break;
    case 3:
        component76->blink(true, false);
        break;
    case 4:
        enterCarButton->blink(true, true);
        break;
    case 5:
        enterShopButton->blink(true, true);
        break;
    case 6:
        weaponSelector->blink(true, false);
        weaponSelectorExtra->blink(true, false);
        break;
    }
#endif
}

void CHudManager::setThrottleMode(ThrottleMode mode)
{
    throttleMode = mode;
    switch (mode) {
    case ObservedThrottleA:
        drivingHud->unknown8 |= mode;
        drivingHud->unknown8 &= 0xffbcfff3u;
        break;
    case ObservedThrottleB:
    case ObservedThrottleC:
        if (drivingHud->unknown8 & 0x00800000u) {
            drivingHud->unknown8 |= 0x00400008u;
            drivingHud->unknown8 &= 0xffe0fffbu;
        } else {
            drivingHud->unknown8 |= 0x00030004u;
            drivingHud->unknown8 &= 0xffa3fff7u;
        }
        break;
    }
    if (drivingHud->isVisible()) {
        drivingHud->hide();
        drivingHud->show();
    }
}

void CHudManager::setSteeringMode(SteeringMode mode)
{
    steeringMode = mode;
    switch (mode) {
#if defined(__APPLE__)
    // iPad block order: 0x200000, 0x800000, 2, default.
    case ObservedSteering200000:
        drivingHud->unknown8 |= 0x200000;
        drivingHud->unknown8 &= ~0x800003u;
        break;
    case ObservedSteering800000:
        drivingHud->unknown8 |= 0x800000;
        drivingHud->unknown8 &= ~0x200003u;
        break;
    case ObservedSteering2:
        drivingHud->unknown8 |= 2;
        drivingHud->unknown8 &= ~0xa00001u;
        break;
#else
    case ObservedSteering2:
        drivingHud->unknown8 |= 2;
        drivingHud->unknown8 &= ~0xa00001u;
        break;
    case ObservedSteering200000:
        drivingHud->unknown8 |= 0x200000;
        drivingHud->unknown8 &= ~0x800003u;
        break;
    case ObservedSteering800000:
        drivingHud->unknown8 |= 0x800000;
        drivingHud->unknown8 &= ~0x200003u;
        break;
#endif
    default:
        drivingHud->unknown8 |= 1;
        drivingHud->unknown8 &= ~0xa00002u;
        break;
    }
    if (mode == ObservedSteering800000) {
        if ((drivingHud->unknown8 & 0x30004u) == 0x30004u)
            setThrottleMode(ObservedThrottleB);
    } else {
        if ((drivingHud->unknown8 & 0x400008u) == 0x400008u)
            setThrottleMode(ObservedThrottleC);
    }
    if (drivingHud->isVisible()) {
        drivingHud->hide();
        drivingHud->show();
    }
}

#include "CCameraHud.h"
#include "SniperHud.h"
#include "HealthBar.h"
#include "ArmorBar.h"
#include "CarBar.h"
#include "../vehicles/Wheel.h"

#include "../input/AnalogStick.h"
#include "../core/ASprite.h"
#include "../core/PointerVector.h"
#include "../ui/VirtualButton.h"
#include "../ui/SlideControl.h"
#include "../ui/Cash.h"
#include "../ui/Background.h"
#include "../rendering/RetroEffect.h"
#include "MiniMap.h"
#include "../missions/WantedMeter.h"
#include "../audio/Radio.h"
#include "../ui/ToggleButton.h"
#include "../missions/Reward.h"
#include "../combat/HitWarning.h"

extern int sWindowWidth;
static const char hudSpriteHigh[] = "./huds.bsprite";
static const char hudSpriteLow[] = "./huds_2.bsprite";

// Sprite frames and animations that moved in the iPad's huds.bsprite.
#if defined(__APPLE__)
#define HUD_FRAME(android, ipad) (ipad)
// The iPad size of an element whose header still describes the Android layout:
// new HUD_SIZED(152) allocates that many bytes.
template<int SIZE> struct HudElementSize {};
template<int SIZE> inline void* operator new(__SIZE_TYPE__, HudElementSize<SIZE>) { return ::operator new(SIZE); }
#define HUD_SIZED(size) (HudElementSize<size>())
#else
#define HUD_FRAME(android, ipad) (android)
#define HUD_SIZED(size)
#endif

CHudManager::CHudManager()
    : activeHud(0), initialHud(new CWalkingHud(this)), drivingHud(new CDrivingHud(this)),
      sniperHud(new CSniperHud(this)), cameraHud(new CCameraHud(this)),
      steeringMode(ObservedSteering800000), throttleMode(ObservedThrottleC),
      resetElements(), defaultReceiver(0), locked(false)
#if defined(__APPLE__)
      , unknownd5(false)
#endif
{
#if defined(__APPLE__)
    // iPad: one HUD sprite whatever the window width.
    reviveSprite = new ASprite("./huds.bsprite");
#else
    if (sWindowWidth > 800)
        reviveSprite = new ASprite(hudSpriteHigh);
    else
        reviveSprite = new ASprite(hudSpriteLow);
#endif
    reviveSprite->MakeImage(0,0);
    reviveSprite->unknown33=false;
    analogStick=new AnalogStick(reviveSprite,0,1);
    component40=new HUD_SIZED(148) Wheel(reviveSprite,HUD_FRAME(115, 118));
    component44=new VirtualButton(reviveSprite,HUD_FRAME(105, 108),static_cast<EvVButton::ButtonType::Type>(2),true);
    component48=new VirtualButton(reviveSprite,HUD_FRAME(104, 107),static_cast<EvVButton::ButtonType::Type>(0),true);
    component52=new VirtualButton(reviveSprite,HUD_FRAME(106, 109),static_cast<EvVButton::ButtonType::Type>(4),true);
    component56=new VirtualButton(reviveSprite,HUD_FRAME(107, 110),static_cast<EvVButton::ButtonType::Type>(5),true);
    component60=new VirtualButton(reviveSprite,HUD_FRAME(175, 172),static_cast<EvVButton::ButtonType::Type>(4),true);
    component64=new VirtualButton(reviveSprite,HUD_FRAME(176, 173),static_cast<EvVButton::ButtonType::Type>(5),true);
    component80=new HUD_SIZED(160) SlideControl(reviveSprite,HUD_FRAME(100, 103),HUD_FRAME(101, 104),SlideControl::Vertical);
    component84=new HUD_SIZED(160) SlideControl(reviveSprite,HUD_FRAME(102, 105),HUD_FRAME(103, 106),SlideControl::Horizontal);
    component88=new VirtualButton(reviveSprite,HUD_FRAME(98, 101),static_cast<EvVButton::ButtonType::Type>(2),true);
    component92=new VirtualButton(reviveSprite,HUD_FRAME(99, 102),static_cast<EvVButton::ButtonType::Type>(0),true);
    component96=new VirtualButton(reviveSprite,HUD_FRAME(174, 171),static_cast<EvVButton::ButtonType::Type>(2),true);
    component100=new VirtualButton(reviveSprite,HUD_FRAME(173, 170),static_cast<EvVButton::ButtonType::Type>(0),true);
    enterShopButton=new VirtualButton(reviveSprite,HUD_FRAME(111, 114),static_cast<EvVButton::ButtonType::Type>(3),true);
    enterCarButton=new VirtualButton(reviveSprite,2,static_cast<EvVButton::ButtonType::Type>(2),true);
    component76=new VirtualButton(reviveSprite,3,static_cast<EvVButton::ButtonType::Type>(0),true);
    weaponSelectorExtra=new AnimatedButton(reviveSprite,0,static_cast<EvVButton::ButtonType::Type>(6));
    radioButton=new AnimatedButton(reviveSprite,HUD_FRAME(42, 40),static_cast<EvVButton::ButtonType::Type>(11));
    retroOverlay=new RetroEffect;
    minimap=new MiniMap(reviveSprite,5,6,7,22
#if defined(__APPLE__)
        ,189,190,191,192,193,194,195,196,188 // iPad-only frames
#endif
        );
    component140=new HUD_SIZED(152) HealthBar(reviveSprite,HUD_FRAME(23, 26),HUD_FRAME(24, 27),HUD_FRAME(25, 28));
    component144=new HUD_SIZED(152) ArmorBar(reviveSprite,HUD_FRAME(26, 29),HUD_FRAME(27, 30),HUD_FRAME(28, 31));
    component148=new HUD_SIZED(152) CarBar(reviveSprite,HUD_FRAME(112, 115),HUD_FRAME(113, 116),HUD_FRAME(114, 117));
    spyGauge=new HUD_SIZED(164) SpyGauge(reviveSprite,HUD_FRAME(140, 143),HUD_FRAME(141, 144),HUD_FRAME(143, 146),HUD_FRAME(109, 112),HUD_FRAME(177, 174));
    ammoDisplay=new Ammo(reviveSprite,HUD_FRAME(38, 41));
    component160=new Cash(reviveSprite,HUD_FRAME(87, 90),HUD_FRAME(86, 89),HUD_FRAME(97, 100),HUD_FRAME(172, 169),-1);
    wantedMeter=new WantedMeter(reviveSprite,1);
    radioToggle=new ToggleButton(reviveSprite,HUD_FRAME(145, 148),HUD_FRAME(147, 159));
    radio=new HUD_SIZED(168) Radio(reviveSprite,HUD_FRAME(144, 147),26,HUD_FRAME(32, 163),HUD_FRAME(37, 167),HUD_FRAME(146, 158),31);
#if defined(__APPLE__)
    ipadComponent112=new HUD_SIZED(160) Unknown87ccc(reviveSprite,149,32,39,149);
#endif
    weaponSelector=new AnimatedButton(reviveSprite,15,static_cast<EvVButton::ButtonType::Type>(-1));
    component168=new HitWarning(reviveSprite,HUD_FRAME(116, 119));
    component112=new HudElement(reviveSprite,HUD_FRAME(130, 133),false);
    component120=new VirtualButton(reviveSprite,HUD_FRAME(133, 136),static_cast<EvVButton::ButtonType::Type>(10),true);
    component124=new VirtualButton(reviveSprite,HUD_FRAME(132, 135),static_cast<EvVButton::ButtonType::Type>(0),true);
    component116=new Background(reviveSprite,HUD_FRAME(131, 134));
    message172=new Message(reviveSprite,static_cast<MenuManager::eText>(9),12,14);
    message176=new Message(reviveSprite,static_cast<MenuManager::eText>(10),-2,-3);
    reward=new Reward(reviveSprite,13);
    resetElements.push_back(minimap);
    resetElements.push_back(retroOverlay);
    resetElements.push_back(component112);
    resetElements.push_back(component116);
    resetElements.push_back(analogStick);
    resetElements.push_back(component40);
    resetElements.push_back(component44);
    resetElements.push_back(component48);
    resetElements.push_back(component52);
    resetElements.push_back(component56);
    resetElements.push_back(component60);
    resetElements.push_back(component64);
    resetElements.push_back(component80);
    resetElements.push_back(component84);
    resetElements.push_back(component88);
    resetElements.push_back(component92);
    resetElements.push_back(component96);
    resetElements.push_back(component100);
    resetElements.push_back(enterCarButton);
    resetElements.push_back(enterShopButton);
    resetElements.push_back(component76);
    resetElements.push_back(weaponSelectorExtra);
    resetElements.push_back(radioToggle);
    resetElements.push_back(radio);
#if defined(__APPLE__)
    resetElements.push_back(ipadComponent112);
#endif
    resetElements.push_back(weaponSelector);
    resetElements.push_back(component120);
    resetElements.push_back(component124);
    resetElements.push_back(radioButton);
    regDrawableComponents();
    regUpdatableComponents();
    activeHud=initialHud;
}

#include "../core/ASprite.h"
#include "../core/PointerVector.h"
#include "../missions/WantedMeter.h"
#include "../missions/Reward.h"
#include "../audio/Radio.h"
#include "../ui/ToggleButton.h"
class CSniperHud;
class CCameraHud;
template<class T> void SafeDelete(T*&) __attribute__((weak));
#if defined(__APPLE__)
#include "../core/SafeDelete.h"
#endif
namespace {
template<class T> inline void destroyHudObject(T*& object)
{
#if defined(__APPLE__)
    // The iPad calls the weak out-of-line SafeDelete<T> (0x50600...).
    SafeDelete(object);
#else
    delete object;
    object = 0;
#endif
}
}
CHudManager::~CHudManager()
{
    unregDrawableComponents();
    unregUpdatableComponents();
    destroyHudObject(reviveSprite);
    destroyHudObject(analogStick);
    destroyHudObject(component40);
    destroyHudObject(component80);
    destroyHudObject(component84);
    destroyHudObject(component88);
    destroyHudObject(component92);
    destroyHudObject(component96);
    destroyHudObject(component100);
    destroyHudObject(enterCarButton);
    destroyHudObject(enterShopButton);
    destroyHudObject(component76);
    destroyHudObject(retroOverlay);
    destroyHudObject(minimap);
    destroyHudObject(component140);
    destroyHudObject(component144);
    destroyHudObject(component148);
    destroyHudObject(spyGauge);
    destroyHudObject(ammoDisplay);
    destroyHudObject(component160);
    destroyHudObject(weaponSelector);
    destroyHudObject(weaponSelectorExtra);
    destroyHudObject(component112);
#if defined(__APPLE__)
    destroyHudObject(component116); // iPad: its own SafeDelete<Background> (0x5083c)
#else
    destroyHudObject(reinterpret_cast<HudElement*&>(component116));
#endif
    destroyHudObject(component120);
    destroyHudObject(component124);
    SafeDelete(reinterpret_cast<CDrivingHud*&>(drivingHud));
    SafeDelete(reinterpret_cast<CWalkingHud*&>(initialHud));
    SafeDelete(reinterpret_cast<CSniperHud*&>(sniperHud));
    SafeDelete(reinterpret_cast<CCameraHud*&>(cameraHud));
    destroyHudObject(wantedMeter);
    destroyHudObject(component168);
    destroyHudObject(message172);
    destroyHudObject(message176);
    destroyHudObject(reward);
    destroyHudObject(component44);
    destroyHudObject(component48);
    destroyHudObject(component52);
    destroyHudObject(component56);
    destroyHudObject(component60);
    destroyHudObject(component64);
    destroyHudObject(radio);
#if defined(__APPLE__)
    destroyHudObject(ipadComponent112);
#endif
    destroyHudObject(radioToggle);
    destroyHudObject(radioButton);

}

#include "../core/NativeStdio.h"
extern "C" void abort(void) __attribute__((noreturn));
namespace std {
void __stl_throw_overflow_error(const char* message) __attribute__((weak));
void __stl_throw_overflow_error(const char* message)
{
    puts(message);
    abort();
}
}

#include "../core/SafeDelete.h"
template void SafeDelete<CDrivingHud>(CDrivingHud*&);
template void SafeDelete<CWalkingHud>(CWalkingHud*&);
template void SafeDelete<CSniperHud>(CSniperHud*&);
template void SafeDelete<CCameraHud>(CCameraHud*&);

#include "../input/TouchScreenBase.h"
#include "../input/TouchIDListSupport.h"
#include "MenuManager.h"
#include "../core/Rect.h"
extern "C" int __android_log_print(int, const char*, const char*, ...);
static const char hudDefaultRelease[] = "m_default->processTouchRelease()";
static const char hudDefaultUsed[] = "m_default->isUsed()";
static const char hudBlockingTutorial[] = "BlockingTutorial";

#if defined(__APPLE__)
#include "../audio/SoundManager.h"
extern "C" void _ZNK11Application12unknown1f11cERfS0_(const Application*, float&, float&); // screen size over 1024x768
inline bool soundFlag32() { if (*reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(SoundManager::getInstance()) + 0x40) & 32u) return true; return false; }
void CHudManager::update(double elapsed)
{
    for (unsigned int index = 0; index < resetElements.size(); ++index)
        resetElements[index]->unknown564a8();
    if (radioToggle->toggled) {
        radio->radioFlags &= ~1u;
        if (soundFlag32())
            ipadComponent112->unknown90 |= 1u;
        else
            ipadComponent112->unknown90 &= ~1u;
        if (radio->isVisible())
            ipadComponent112->show();
        else
            ipadComponent112->hide();
    } else {
        radio->radioFlags |= 1u;
        ipadComponent112->unknown90 |= 1u;
        ipadComponent112->hide();
    }
    if (!locked && minimap) {
        if (minimap->isVisible())
            unknownd5 = minimap->unknownb8();
    }
    if (!locked && !unknownd5) {
        TouchScreenBase* screen = Application::GetInstance()->GetTouchScreen();
        TouchIDList used;
        for (unsigned int index = 0; index < resetElements.size(); ++index) {
            HudElement* element = resetElements[index];
            float scaleX, scaleY;
            _ZNK11Application12unknown1f11cERfS0_(Application::GetInstance(), scaleX, scaleY);
            irr::core::rect<float> region = element->getTouchRegion();
            region.UpperLeftCorner.X *= scaleX;
            region.UpperLeftCorner.Y *= scaleY;
            region.LowerRightCorner.X *= scaleX;
            region.LowerRightCorner.Y *= scaleY;
            long touch = screen->getTouchIDInitiatedInRegion(region);
            if (touch != -1) {
                if (element->isVisible()) {
                    element->blink(false, false);
                    element->processTouch(touch);
                    used.push_back(touch);
                }
            } else if (element->isUsed()) {
                element->blink(false, false);
                element->processTouchRelease();
            }
            if (element->isVisible() && element->isBlinking())
                element->updateBlinkTimer(static_cast<int>(elapsed));
            element->setWasInRegionLastFrame(screen->getTouchIDInRegion(region) != -1);
        }
        used.sort();
        TouchIDList ids = screen->getTouchIDList();
        const TouchIDList& usedList = used;
        const TouchIDList& idList = ids;
        if (defaultReceiver) {
            if (used.size() < ids.size()) {
                TouchIDList::const_iterator usedLink = usedList.begin();
                TouchIDList::const_iterator idLink = idList.begin();
                while (idLink != idList.end()) {
                    if (!(usedLink != usedList.end()) || *idLink != *usedLink) {
                        defaultReceiver->processTouch(*idLink);
                        break;
                    }
                    ++usedLink;
                    ++idLink;
                }
            } else if (defaultReceiver->isUsed())
                defaultReceiver->processTouchRelease();
        }
    }
    if (activeHud == drivingHud && activeHud->isVisible()) {
        unsigned int oldFlags = drivingHud->unknown8;
        if (MenuManager::getInstance()->getDepth() == 0) {
            drivingHud->unknown8 |= 0x1000000;
            drivingHud->unknown8 |= 16;
        } else if (MenuManager::getInstance()->getDepth() != 0 && !MenuManager::getInstance()->isCurrentState("BlockingTutorial")) {
            drivingHud->unknown8 &= ~0x1000000u;
            drivingHud->unknown8 &= ~16u;
        }
        if (((oldFlags >> 24) & 1u) != ((drivingHud->unknown8 >> 24) & 1u)) {
            drivingHud->hide();
            drivingHud->show();
        }
    }
    for (unsigned int index = 0; index < resetElements.size(); ++index)
        resetElements[index]->unknown56470();
}
#else
void CHudManager::update(double elapsed)
{
    if (radioToggle->toggled)
        radio->radioFlags &= ~1u;
    else
        radio->radioFlags |= 1u;
    if (!locked) {
        TouchScreenBase* screen = Application::GetInstance()->GetTouchScreen();
        TouchIDList used;
        for (unsigned int index=0; index<resetElements.size(); ++index) {
            HudElement* element=resetElements[index];
            long touch=screen->getTouchIDInitiatedInRegion(element->getTouchRegion());
            if (touch!=-1) {
                if (element->isVisible()) {
                    element->blink(false,false);
                    element->processTouch(touch);
                    used.push_back(touch);
                }
            } else if (element->isUsed()) {
                element->blink(false,false);
                element->processTouchRelease();
            }
            if (element->isVisible() && element->isBlinking())
                element->updateBlinkTimer(static_cast<int>(elapsed));
            element->setWasInRegionLastFrame(screen->getTouchIDInRegion(element->getTouchRegion())!=-1);
        }
        used.sort();
        TouchIDList ids=screen->getTouchIDList();
        if (defaultReceiver) {
            if (used.size()<ids.size()) {
                TouchIDList::const_iterator usedLink=used.begin();
                TouchIDList::const_iterator idLink=ids.begin();
                while (idLink!=ids.end()) {
                    if (usedLink==used.end() || *idLink!=*usedLink) {
                        defaultReceiver->processTouch(*idLink);
                        break;
                    }
                    ++usedLink;
                    ++idLink;
                }
            } else if (defaultReceiver->isUsed()) {
                __android_log_print(4,hudDefaultRelease,hudDefaultUsed);
                defaultReceiver->processTouchRelease();
            }
        }
    }
    if (activeHud==drivingHud && activeHud->isVisible()) {
        unsigned int oldFlags=drivingHud->unknown8;
        if (MenuManager::getInstance()->getDepth()==0) {
            drivingHud->unknown8 |= 0x1000000;
            drivingHud->unknown8 |= 16;
        } else if (MenuManager::getInstance()->getDepth()!=0 && !MenuManager::getInstance()->isCurrentState(hudBlockingTutorial)) {
            drivingHud->unknown8 &= ~0x1000000u;
            drivingHud->unknown8 &= ~16u;
        }
        if (((oldFlags>>24)&1u)!=((drivingHud->unknown8>>24)&1u)) {
            drivingHud->hide();
            drivingHud->show();
        }
    }
}
#endif
