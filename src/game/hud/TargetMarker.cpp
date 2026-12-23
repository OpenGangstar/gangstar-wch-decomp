/*
 * TargetMarker
 *
 * Original file: TargetMarker.cpp
 * Area:          hud
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of TargetMarker.cpp here, in the order they appear in the library.
 */

#include "../core/Sections.h"
#include "TargetMarker.h"

TargetMarker::~TargetMarker()
{
}

void TargetMarker::init(ASprite* value, int marker, int target)
{
    sprite = value;
    markerFrame = marker;
    targetFrame = target;
}

TargetMarker::TargetMarker()
    : sprite(0), depth(0.0f), offsetX(0), offsetY(0), enabled(true)
{
}

// Recovered translation-unit SDK startup callbacks.
#include "../core/LocalSdkStartupStorage.h"
#include "../core/LocalStartupText.h"

void operator delete(void*) throw();
extern "C" {
static void __tcf_3() __attribute__((used));
}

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

#include "../core/IPadSdkStartup.h"
static void __static_initialization_and_destruction_0(int initialize, int priority) __attribute__((used));
static void __static_initialization_and_destruction_0(int initialize, int priority)
{
#if defined(__APPLE__)
    WCH_IPAD_SDK_STARTUP(__tcf_3)
#else
    if (initialize == 1) if (priority == 65535) {
        irr::scene::quake3::LocalStringStorage& value = irr::scene::quake3::irrEmptyStringc;
        value.array = 0;
        value.allocated = 0;
        value.used = 0;
        value.reference = false;
        _ZN3irr4core6stringIcNS0_12irrAllocatorIcEEEaSIcEERS4_PKT_(&value, localStartupEmptyText);
        __aeabi_atexit(0, reinterpret_cast<void (*)(void*)>(__tcf_3), &__dso_handle);
        new (irr::ps::vHalf) irr::ps::LocalVector3(0.5f, 0.5f, 0.5f);
    }
#endif
}

extern "C" {
static void _GLOBAL__I__ZN12TargetMarkerC2Ev() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN12TargetMarkerC2Ev;
static void _GLOBAL__I__ZN12TargetMarkerC2Ev()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}

#include "../app/Application.h"
#include "../core/SceneNode.h"
#include "../core/IrrlichtDevice.h"
#include "../core/ASprite.h"
#include "../core/Matrix4.h"
#if defined(__APPLE__)
#include "../core/Matrix4Rotation.h"

namespace {
// The iPad reads sprite records unaligned: its ASprite structures are packed.
struct __attribute__((packed)) PackedFrame {
    unsigned char unknown0[20];
    short firstModule;
};
struct __attribute__((packed)) PackedFrameModule {
    unsigned short module;
};
struct __attribute__((packed)) PackedModule {
    unsigned char unknown0[6];
    short width;
    short height;
};
// A matrix element reached by address, allowed to alias the matrix.
typedef float AliasFloat __attribute__((__may_alias__));
}

// iPad (0x864b0).
void TargetMarker::draw() const
{
    if (enabled) {
        Application::GetInstance()->GetDevice()->getVideoDriver();
        const PackedFrame* targetRecord = reinterpret_cast<const PackedFrame*>(sprite->GetFrame(targetFrame));
        const PackedFrameModule* targetFrameModule =
            reinterpret_cast<const PackedFrameModule*>(sprite->GetFModule(targetRecord->firstModule));
        const PackedModule* targetModule =
            reinterpret_cast<const PackedModule*>(sprite->GetModule(targetFrameModule->module));
        int x = offsetX;
        int y = offsetY;
        irr::core::matrix4 targetTransform;
        targetTransform.setRotationRadians(irr::core::vector3d<float>(0, 0, depth));
        irr::core::vector3d<float> translation(-x, -y, 0);
        targetTransform.rotateVect(translation);
        {
            // No-code hint: the store after the two reads keeps them named, so
            // local loads move next to their sums and take s14 before the offsets.
            const float rotatedY = translation.Y;
            const float rotatedX = translation.X;
            targetTransform.mutableElement(14) = 0.0f;
            const float sumY = static_cast<float>(y) + rotatedY;
            // Dead store that only RTL sees (same address as element 13): the
            // second use computes sumY before offsetXf, as retail does.
            *reinterpret_cast<AliasFloat*>(reinterpret_cast<char*>(&targetTransform) + 13 * sizeof(float)) = sumY;
            const float offsetXf = static_cast<float>(x);
            targetTransform.mutableElement(12) = rotatedX + offsetXf;
            targetTransform.mutableElement(13) = sumY;
            targetTransform.mutableElement(14) = translation.Z + 0.0f;
        }
        ASprite::s_global_transform = targetTransform;
        sprite->PaintFrame(targetFrame, offsetX + 2 - (targetModule->width >> 1),
            offsetY + 2 - (targetModule->height >> 1), 0);
        const PackedFrame* markerRecord = reinterpret_cast<const PackedFrame*>(sprite->GetFrame(markerFrame));
        const PackedFrameModule* markerFrameModule =
            reinterpret_cast<const PackedFrameModule*>(sprite->GetFModule(markerRecord->firstModule));
        const PackedModule* markerModule =
            reinterpret_cast<const PackedModule*>(sprite->GetModule(markerFrameModule->module));
        x = offsetX;
        y = offsetY;
        irr::core::matrix4 markerTransform;
        markerTransform.setRotationRadians(irr::core::vector3d<float>(0, 0, depth));
        translation = irr::core::vector3d<float>(-x, -y, 0);
        markerTransform.rotateVect(translation);
        {
            const float rotatedY = translation.Y;
            const float rotatedX = translation.X;
            markerTransform.mutableElement(14) = 0.0f;
            const float sumY = static_cast<float>(y) + rotatedY;
            *reinterpret_cast<AliasFloat*>(reinterpret_cast<char*>(&markerTransform) + 13 * sizeof(float)) = sumY;
            const float offsetXf = static_cast<float>(x);
            markerTransform.mutableElement(12) = rotatedX + offsetXf;
            markerTransform.mutableElement(13) = sumY;
            markerTransform.mutableElement(14) = translation.Z + 0.0f;
        }
        ASprite::s_global_transform = markerTransform;
        sprite->PaintFrame(markerFrame, offsetX - (markerModule->width >> 1),
            offsetY - (markerModule->height >> 1), 0);
        ASprite::s_global_transform = irr::core::matrix4();
    }
}
#else
void TargetMarker::draw() const
{
    if (enabled) {
        Application::GetInstance()->GetDevice()->getVideoDriver();
        const SpriteFrame* targetSpriteFrame=sprite->GetFrame(targetFrame);
        const SpriteFrameModule* targetFrameModule=sprite->GetFModule(targetSpriteFrame->firstModule);
        const SpriteModule* targetModule=sprite->GetModule(targetFrameModule->module);
            int x=offsetX;
            int y=offsetY;
            irr::core::matrix4 transform;
            transform.setRotationRadians(irr::core::vector3d<float>(0,0,depth));
            irr::core::vector3d<float> translation(-x,-y,0);
            transform.rotateVect(translation);
            translation = translation + irr::core::vector3d<float>(x,y,0);
            transform.setTranslation(translation);
            ASprite::s_global_transform=transform;
        sprite->PaintFrame(targetFrame,offsetX+2-(targetModule->width>>1),offsetY+2-(targetModule->height>>1),0);
        const SpriteFrame* markerSpriteFrame=sprite->GetFrame(markerFrame);
        const SpriteFrameModule* markerFrameModule=sprite->GetFModule(markerSpriteFrame->firstModule);
        const SpriteModule* markerModule=sprite->GetModule(markerFrameModule->module);
            int y2;
            int x2;
            x2=offsetX;
            y2=offsetY;
            irr::core::matrix4 transform2;
            transform2.setRotationRadians(irr::core::vector3d<float>(0,0,depth));
            irr::core::vector3d<float> translation2(-x2,-y2,0);
            transform2.rotateVect(translation2);
            translation2 = translation2 + irr::core::vector3d<float>(x2,y2,0);
            transform2.setTranslation(translation2);
            ASprite::s_global_transform=transform2;
        sprite->PaintFrame(markerFrame,offsetX-(markerModule->width>>1),offsetY-(markerModule->height>>1),0);
        ASprite::s_global_transform=irr::core::matrix4();
    }
}
#endif
