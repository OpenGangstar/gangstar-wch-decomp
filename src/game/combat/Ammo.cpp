/*
 * Ammo
 *
 * Original file: Ammo.cpp
 * Area:          combat
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of Ammo.cpp here, in the order they appear in the library.
 */

#include "../core/Sections.h"
#include "../core/LocalStartupText.h"
#include "Ammo.h"
#include "../core/ASprite.h"
#include "../core/VideoDriver.h"
#include "../core/SceneNode.h"
#include "../core/IrrlichtDevice.h"
#include "../app/Application.h"
#include "Weapon.h"
#include "WeaponManager.h"
#include "../core/NativeStdio.h"
#include "../core/LocalStartupStorage.h"

void Ammo::setWeapon(Weapon* value)
{
    weapon = value;
}

void Ammo::update(double)
{
}

static const char ammoNumberFormat[] WCH_SECTION(".rodata.ammo_number_format") = "%i";

void Ammo::drawNumber(int value, const int* digits, int& x, int y, int spacing) const
{
#if defined(__APPLE__)
#define AMMO_NUMBER_SIZE 12 // iPad buffer holds any int
#else
#define AMMO_NUMBER_SIZE 5
#endif
    char number[AMMO_NUMBER_SIZE];
    sprintf(number, ammoNumberFormat, value);
    int length = 0;
    while (number[length] && length < AMMO_NUMBER_SIZE) ++length;
    for (int i = length-1; i >= 0; --i) {
#if defined(__APPLE__)
        // iPad: frame width read without a named temporary (register order)
        x -= spacing + sprite->GetFrameWidth(digits[number[i]-'0']);
#else
        int frame = digits[number[i]-'0'];
        x -= spacing + sprite->GetFrameWidth(frame);
#endif
        sprite->PaintFrame(digits[number[i]-'0'], x, y, 0);
    }

}

#if defined(__APPLE__)
#define AMMO_RIGHT 980 // iPad 1024x768 screen
#define AMMO_TOP 115
#else
#define AMMO_RIGHT 470
#define AMMO_TOP 55
#endif
void Ammo::draw2d() const
{
    if (weapon && (flags & 1)) {
        Application* application = Application::GetInstance();
        irr::video::IVideoDriver* driver = application->GetDevice()->getVideoDriver();
        driver->setTransform(irr::video::ETS_WORLD, irr::core::matrix4());
        int ammoType = weapon->getAmmoType();
        if (ammoType > -1 && ammoType != 6) {
            int total = application->GetWeaponManager()->getAmmo(ammoType, static_cast<PlayerTest::eContext>(-1));
            int x = AMMO_RIGHT;
            int clip = weapon->getClip();
            drawNumber(total, largeDigits, x, AMMO_TOP, -7);
            x = x + 9 - sprite->GetFrameWidth(separatorFrame);
            sprite->PaintFrame(separatorFrame, x, AMMO_TOP, 0);
            x -= 3;
            drawNumber(clip, smallDigits, x, AMMO_TOP, -4);
        }
    }
}

#if !defined(__APPLE__)
// Android layouts; the iPad's differ (docs/IPAD.md) and its bytes check them.
typedef char HudElementExtent[sizeof(HudElement)==56?1:-1];
typedef char AmmoExtent[sizeof(Ammo)==148?1:-1];
#endif
Ammo::~Ammo() {}
Ammo::Ammo(ASprite* sprite, int firstFrame) : HudElement(sprite,firstFrame,false)
{
    unknown60=firstFrame;
    weapon=0;
    smallDigits[1]=firstFrame;
    smallDigits[2]=firstFrame+1;
    smallDigits[3]=firstFrame+2;
    smallDigits[4]=firstFrame+3;
    smallDigits[5]=firstFrame+4;
    smallDigits[6]=firstFrame+5;
    smallDigits[7]=firstFrame+6;
    smallDigits[8]=firstFrame+7;
    smallDigits[9]=firstFrame+8;
    smallDigits[0]=firstFrame+9;
    separatorFrame=firstFrame+10;
    largeDigits[1]=firstFrame+11;
    largeDigits[2]=firstFrame+12;
    largeDigits[3]=firstFrame+13;
    largeDigits[4]=firstFrame+14;
    largeDigits[5]=firstFrame+15;
    largeDigits[6]=firstFrame+16;
    largeDigits[7]=firstFrame+17;
    largeDigits[8]=firstFrame+18;
    largeDigits[9]=firstFrame+19;
    largeDigits[0]=firstFrame+20;
}

void operator delete(void*) throw();
extern "C" { static void __tcf_3(void*) __attribute__((used)); }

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
        __aeabi_atexit(0, __tcf_3, &__dso_handle);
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
static void _GLOBAL__I__ZN4AmmoC2EP7ASpritei() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN4AmmoC2EP7ASpritei;
static void _GLOBAL__I__ZN4AmmoC2EP7ASpritei()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}

extern "C" {
static void __tcf_3(void*)
{
    irr::scene::quake3::LocalStringStorage& value = irr::scene::quake3::irrEmptyStringc;
    if (!value.reference && value.array && value.array != WCH_LOCAL_INLINE_BUFFER(value))
        ::operator delete(value.array);
}
}
