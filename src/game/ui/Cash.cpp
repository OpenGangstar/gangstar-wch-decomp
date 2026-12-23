/*
 * Cash
 *
 * Original file: Cash.cpp
 * Area:          ui
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of Cash.cpp here, in the order they appear in the library.
 */

// Recovered translation-unit SDK and AI startup callbacks.
#include "../core/Sections.h"
#include "../core/LocalStartupStorage.h"
#include "../core/LocalStartupText.h"
#include "Cash.h"
#include "../app/Application.h"
#include "../characters/PlayerTest.h"
#include "../core/ASprite.h"
#include "../core/NativeStdio.h"
#include "../persistence/StringManager.h"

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
static void _GLOBAL__I__ZN4CashC2EP7ASpriteiiiii() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN4CashC2EP7ASpriteiiiii;
static void _GLOBAL__I__ZN4CashC2EP7ASpriteiiiii()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}


#if defined(__APPLE__)
// iPad Cash.cpp (0x83cb0..0x84270): no own position (HudElement::unknown32/36
// hold it as floats), a different function order, and no AlignRight.
#include "../core/IrrlichtDevice.h"
#include "../core/VideoDriver.h"
#include "../core/Matrix4.h"

void Cash::SetPosition(int x, int y)
{
    unknown32 = x;
    unknown36 = y;
}

void Cash::SetCash(int amount)
{
    cash = amount;
}

int Cash::GetCash()
{
    return cash;
}

void Cash::drawCash(int amount, const int*, int& x, int y) const
{
    const char* text = Application::GetInstance()->GetStringManager()->formatAmount(amount, false, true);
    int length = strlen(text);
    int frames[32];
    int extraWidth = 0;
    int frameCount = 0;

    for (int i = 0; i < length; ++i) {
        frames[frameCount] = -1;
        char character = text[i];
        if (static_cast<unsigned char>(character - '0') <= 9) {
            frames[frameCount++] = digitFrames[character - '0'];
        } else {
            switch (character) {
            case '$':
                frames[frameCount++] = dollarFrame;
                extraWidth += sprite->GetFrameWidth(dollarFrame);
                break;
            case '.':
                frames[frameCount++] = periodFrame;
                extraWidth += sprite->GetFrameWidth(periodFrame);
                break;
            case ',':
                frames[frameCount++] = commaFrame;
                extraWidth += sprite->GetFrameWidth(commaFrame);
                break;
            case ' ':
                frames[frameCount++] = -1;
                extraWidth += 8;
                break;
            }
        }
    }

    if (!alignedLeft)
        x -= extraWidth;
    for (int i = 0; i < frameCount; ++i) {
        int frame = frames[i];
        if (frame != -1) {
            sprite->PaintFrame(frame, x, y, 0);
            x += sprite->GetFrameWidth(frame);
        } else {
            x += 8;
        }
    }
}

void Cash::update(double)
{
    PlayerTest* player = PlayerTest::GetPlayer();
    if (player)
        cash = player->cash;
}

Cash::~Cash()
{
}

Cash::Cash(ASprite* image, int baseFrame, int frame104, int frame108, int frame112, int frame116)
    : HudElement(image, baseFrame, false)
{
    firstFrame = baseFrame;
    dollarFrame = frame104;
    commaFrame = frame108;
    periodFrame = frame112;
    unknown116 = frame116;
    alignedLeft = true;
    SetPosition(8, 72);
    digitFrames[2] = baseFrame + 1;
    digitFrames[3] = baseFrame + 2;
    digitFrames[4] = baseFrame + 3;
    digitFrames[5] = baseFrame + 4;
    digitFrames[6] = baseFrame + 5;
    digitFrames[7] = baseFrame + 6;
    digitFrames[8] = baseFrame + 7;
    digitFrames[1] = baseFrame;
    digitFrames[9] = baseFrame + 8;
    digitFrames[0] = baseFrame + 9;
}

void Cash::draw2d() const
{
    // The gotos keep the retail block order: both alignment branches come
    // before the transform setup.
    int x, y;
    if (!PlayerTest::GetPlayer() || !(flags & 1))
        return;
    goto draw;
left:
    {
        if (unknown116 != -1) {
            sprite->PaintFrame(unknown116, x, y, 0);
            x = sprite->GetFrameWidth(unknown116) + (x + 1);
            sprite->PaintFrame(unknown116, x, y, 0);
            x = sprite->GetFrameWidth(unknown116) + (x + 1);
        }
        drawCash(cash, digitFrames, x, y);
        return;
    }
right:
    {
        int width = sprite->GetFrameWidth(unknown116);
        x = x + 1 - width;
        sprite->PaintFrame(unknown116, x, y, 0);
        width = sprite->GetFrameWidth(unknown116);
        x = x + 1 - width;
        sprite->PaintFrame(unknown116, x, y, 0);
    }
    return;
draw:
    Application::GetInstance()->GetDevice()->getVideoDriver()->setTransform(
        irr::video::ETS_WORLD, irr::core::matrix4());
    x = unknown32;
    y = unknown36;
    if (alignedLeft)
        goto left;
    drawCash(cash, digitFrames, x, y);
    if (unknown116 != -1)
        goto right;
}

void Cash::AlignLeft()
{
    alignedLeft = true;
    int width, height;
    Application::GetInstance()->GetScreenDimensions(width, height);
    SetPosition(width - unknown32, unknown36);
}

#else


void Cash::SetPosition(int x, int y)
{
    positionX = x;
    positionY = y;
}

void Cash::SetCash(int amount)
{
    cash = amount;
}

int Cash::GetCash()
{
    return cash;
}

inline void Cash::align(bool left)
{
    alignedLeft = left;
    int width, height;
    Application::GetInstance()->GetScreenDimensions(width, height);
    positionX = width - positionX;
}

void Cash::AlignRight()
{
    align(false);
}

void Cash::AlignLeft()
{
    align(true);
}

void Cash::update(double)
{
    PlayerTest* player = PlayerTest::GetPlayer();
    if (player)
        cash = player->cash;
}

Cash::~Cash()
{
}

void Cash::drawCash(int amount, const int*, int& x, int y) const
{
    const char* text = Application::GetInstance()->GetStringManager()->formatAmount(amount, false, true);
    int length = strlen(text);
    int frames[32];
    int extraWidth = 0;
    int frameCount = 0;

    for (int i = 0; i < length; ++i) {
        frames[frameCount] = -1;
        unsigned char character = text[i];
        if (static_cast<unsigned char>(character - '0') <= 9) {
            frames[frameCount++] = digitFrames[character - '0'];
        } else {
            switch (character) {
            case '$':
                frames[frameCount++] = dollarFrame;
                extraWidth += sprite->GetFrameWidth(dollarFrame);
                break;
            case ',':
                frames[frameCount++] = commaFrame;
                extraWidth += sprite->GetFrameWidth(commaFrame);
                break;
            case '.':
                frames[frameCount++] = periodFrame;
                extraWidth += sprite->GetFrameWidth(periodFrame);
                break;
            case ' ':
                frames[frameCount++] = -1;
                extraWidth += 8;
                break;
            }
        }
    }

    if (!alignedLeft)
        x -= extraWidth;
    for (int i = 0; i < frameCount; ++i) {
        int frame = frames[i];
        if (frame != -1) {
            sprite->PaintFrame(frame, x, y, 0);
            x += sprite->GetFrameWidth(frame);
        } else {
            x += 8;
        }
    }
}

Cash::Cash(ASprite* image, int baseFrame, int frame104, int frame108, int frame112, int frame116)
    : HudElement(image, baseFrame, false)
{
    firstFrame = baseFrame;
    digitFrames[1] = baseFrame;
    dollarFrame = frame104;
    commaFrame = frame108;
    periodFrame = frame112;
    unknown116 = frame116;
    positionX = 6;
    positionY = 97;
    alignedLeft = true;
    digitFrames[2] = baseFrame + 1;
    digitFrames[3] = baseFrame + 2;
    digitFrames[4] = baseFrame + 3;
    digitFrames[5] = baseFrame + 4;
    digitFrames[6] = baseFrame + 5;
    digitFrames[7] = baseFrame + 6;
    digitFrames[8] = baseFrame + 7;
    digitFrames[9] = baseFrame + 8;
    digitFrames[0] = baseFrame + 9;
}
#include "../core/IrrlichtDevice.h"
#include "../core/VideoDriver.h"
#include "../core/Matrix4.h"
void Cash::draw2d() const
{
    if (PlayerTest::GetPlayer() && (flags & 1)) {
        Application::GetInstance()->GetDevice()->getVideoDriver()->setTransform(
            irr::video::ETS_WORLD, irr::core::matrix4());
        int x = positionX;
        const bool left = alignedLeft;
        if (left) {
            if (unknown116 != -1) {
                sprite->PaintFrame(unknown116, x, positionY, 0);
                x = sprite->GetFrameWidth(unknown116) + (x + 1);
                sprite->PaintFrame(unknown116, x, positionY, 0);
                x = sprite->GetFrameWidth(unknown116) + (x + 1);
            }
        } else {
            drawCash(cash, digitFrames, x, positionY);
        }
        if (left)
            drawCash(cash, digitFrames, x, positionY);
        if (!left && unknown116 != -1) {
            int frameWidth = sprite->GetFrameWidth(unknown116);
            x = x + 1 - frameWidth;
            sprite->PaintFrame(unknown116, x, positionY, 0);
            frameWidth = sprite->GetFrameWidth(unknown116);
            x = x + 1 - frameWidth;
            sprite->PaintFrame(unknown116, x, positionY, 0);
        }
    }
}
#endif
