/*
 * Message
 *
 * Original file: Message.cpp
 * Area:          ui
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of Message.cpp here, in the order they appear in the library.
 */

// Recovered translation-unit SDK and AI startup callbacks.
#include "../core/Sections.h"
#include "Message.h"
#include "../scripting/ScriptManager.h"
#include "../core/SafeDelete.h"
#include "../characters/AnimObject.h"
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
static void _GLOBAL__I__ZN7MessageC2EP7ASpriteN11MenuManager5eTextEii() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN7MessageC2EP7ASpriteN11MenuManager5eTextEii;
static void _GLOBAL__I__ZN7MessageC2EP7ASpriteN11MenuManager5eTextEii()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}

void Message::setTimer(int duration)
{
    if (duration == -1) {
        untimed = true;
    } else {
        timer = duration;
        untimed = false;
    }
}

#if defined(__APPLE__)
void Message::setAnim(int animation)
{
    animationId = animation;
    animationObject->SetAnim(animation, 0);
}
#else
void Message::setAnim(int animation)
{
    animationId = animation;
    animationObject->SetAnim(animation);
}
#endif

void Message::clearMessage(bool clearAnimation)
{
    setAnim(clearAnimation ? -1 : defaultAnimation);
    timedDisplay = false;
}

void Message::draw2d() const
{
    if (animationId != -1 && unknown80 != -1)
        animationObject->Draw();
}

extern "C" char* strcpy(char* destination, const char* source);

void Message::setMessage(const char* text, int duration)
{
    strcpy(messageText, text);
    unknown80 = -2;
    setTimer(duration);
    if (timedDisplay) {
        clearMessage(false);
        pendingMessage = true;
    } else if (unknown80 != -1) {
        setAnim(messageAnimation);
    }
}

template<> void SafeDelete<AnimObject>(AnimObject*& object) __attribute__((weak));

Message::~Message()
{
    SafeDelete(animationObject);
}

Message::Message(ASprite* sprite, MenuManager::eText text, int message, int fallback)
    : HudElement(sprite, -1, true),
      messageAnimation(message), defaultAnimation(fallback), textSlot(text),
      timer(-1), animationId(-1), unknown80(-1),
      timedDisplay(false), untimed(false), pendingMessage(false)
{
    animationObject = new AnimObject;
    animationObject->sprite = sprite;
    animationObject->SetAnim(animationId);
}

#if defined(__APPLE__)
void Message::update(double elapsed)
{
    if (ScriptManager::getInstance()->isInCinematic())
        clearMessage(true);

    if (timedDisplay) {
        if (!untimed) {
            timer = static_cast<int>(timer - elapsed);
            if (timer <= 0) {
                setAnim(defaultAnimation);
                timedDisplay = false;
            }
        }
    } else if (animationId != -1) {
        animationObject->Update(static_cast<int>(elapsed));
        if (animationId == messageAnimation) {
            if (animationObject->IsAnimOver(elapsed) || animationId == -2) {
                if (unknown80 == -2)
                    MenuManager::getInstance()->setText(textSlot, messageText, 0);
                else if (unknown80 != -1)
                    MenuManager::getInstance()->setText(textSlot, unknown80, 0);
                timedDisplay = true;
            }
        } else if (defaultAnimation != 0) {
            if (unknown80 == -2) {
                MenuManager::getInstance()->setText(textSlot, static_cast<const char*>(0), 0);
                unknown80 = -1;
            } else if (unknown80 != -1) {
                MenuManager::getInstance()->setText(textSlot, -1, 0);
            }
            if (animationObject->IsAnimOver(elapsed) || animationId == -3)
                setAnim(-1);
            if (pendingMessage) {
                pendingMessage = false;
                if (unknown80 != -1)
                    setAnim(messageAnimation);
                else
                    setAnim(-1);
            }
        }
    } else {
        MenuManager::getInstance()->setText(textSlot, -1, 0);
    }
}
#else
void Message::update(double elapsed)
{
    if (ScriptManager::getInstance()->isInCinematic())
        clearMessage(true);

    if (timedDisplay) {
        if (!untimed) {
            timer = static_cast<int>(timer - elapsed);
            if (timer <= 0) {
                setAnim(defaultAnimation);
                timedDisplay = false;
            }
        }
    } else if (animationId == -1) {
        MenuManager::getInstance()->setText(textSlot, -1, 0);
    } else {
        animationObject->Update(static_cast<int>(elapsed));
        if (animationId == messageAnimation) {
            if (animationObject->IsAnimOver() || animationId == -2) {
                if (unknown80 == -2)
                    MenuManager::getInstance()->setText(textSlot, messageText, 0);
                else if (unknown80 != -1)
                    MenuManager::getInstance()->setText(textSlot, unknown80, 0);
                timedDisplay = true;
            }
        } else if (defaultAnimation != 0) {
            if (unknown80 == -2) {
                MenuManager::getInstance()->setText(textSlot, static_cast<const char*>(0), 0);
                unknown80 = -1;
            } else if (unknown80 != -1) {
                MenuManager::getInstance()->setText(textSlot, -1, 0);
            }
            if (animationObject->IsAnimOver() || animationId == -3)
                setAnim(-1);
            if (pendingMessage) {
                pendingMessage = false;
                if (unknown80 != -1)
                    setAnim(messageAnimation);
                else
                    setAnim(-1);
            }
        }
    }
}
#endif

void Message::setMessage(int textId, int duration, MenuManager::eText slot)
{
    if (timedDisplay && unknown80 != textId) {
        unknown80 = textId;
        setTimer(duration);
        textSlot = slot;
        clearMessage(false);
        pendingMessage = true;
    } else {
        unknown80 = textId;
        setTimer(duration);
        textSlot = slot;
        if (unknown80 != -1)
            setAnim(messageAnimation);
        else
            setAnim(-1);
    }
}

bool Message::isDisplayed()
{
    return (timedDisplay && !untimed && timer > 0) || animationId != -1;
}
