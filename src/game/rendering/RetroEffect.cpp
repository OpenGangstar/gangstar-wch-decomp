/*
 * RetroEffect
 *
 * Original file: RetroEffect.cpp
 * Area:          rendering
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of RetroEffect.cpp here, in the order they appear in the library.
 */

// Recovered translation-unit SDK startup callbacks.
#include "../core/Sections.h"
#include "RetroEffect.h"
#include "../app/Application.h"
#include "../core/IrrlichtDevice.h"
#include "../core/VideoDriver.h"
#include "../core/LocalSdkStartupStorage.h"
#include "../core/LocalStartupText.h"

void operator delete(void*) throw();
extern "C" {
static void __tcf_2() __attribute__((used));
}

extern void* __dso_handle;
extern "C" {
int __aeabi_atexit(void*, void (*)(void*), void*);
void* _ZN3irr4core6stringIcNS0_12irrAllocatorIcEEEaSIcEERS4_PKT_(void*, const char*) __attribute__((weak));
}

extern "C" {
static void __tcf_2()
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
    WCH_IPAD_SDK_STARTUP(__tcf_2)
#else
    if (initialize == 1) if (priority == 65535) {
        irr::scene::quake3::LocalStringStorage& value = irr::scene::quake3::irrEmptyStringc;
        value.array = 0;
        value.allocated = 0;
        value.used = 0;
        value.reference = false;
        _ZN3irr4core6stringIcNS0_12irrAllocatorIcEEEaSIcEERS4_PKT_(&value, localStartupEmptyText);
        __aeabi_atexit(0, reinterpret_cast<void (*)(void*)>(__tcf_2), &__dso_handle);
        new (irr::ps::vHalf) irr::ps::LocalVector3(0.5f, 0.5f, 0.5f);
    }
#endif
}

extern "C" {
static void _GLOBAL__I__ZN11RetroEffectC2Ev() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN11RetroEffectC2Ev;
static void _GLOBAL__I__ZN11RetroEffectC2Ev()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}

static const char retroEffectTexture[] = "./effect.tga";

RetroEffect::RetroEffect()
    : HudElement(0, 0, true), texture(0)
{
    using namespace irr::video;
    texture = Application::GetInstance()->GetDevice()->getVideoDriver()->getTexture(retroEffectTexture);
    material.setType(MaterialType13);
    material.setTexture(0, texture);
    material.setFlag(static_cast<E_MATERIAL_FLAG>(4096), true);
    material.setFlag(MaterialFlag128, false);
    material.setFlag(MaterialFlag256, false);
    material.setFlag(MaterialFlag2, false);
    material.setFlag(MaterialFlag512, false);
}

RetroEffect::~RetroEffect()
{
    Application::GetInstance()->GetDevice()->getVideoDriver()->removeTexture(texture);
}
#include "../hud/MenuManager.h"
#include "../ui/WidgetDialog.h"
#if defined(__APPLE__)
#include "../core/Matrix4.h"
extern "C" int rand();
#else
extern "C" long lrand48();
#endif

void RetroEffect::draw2d() const
{
    MenuWidget* widget = MenuManager::getInstance()->getWidgetByIndex(29);
    if (flags & 1) {
        if (!widget->IsVisible())
            widget->Show();

        irr::video::IVideoDriver* driver = Application::GetInstance()->GetDevice()->getVideoDriver();
        driver->set2DMaterial(const_cast<irr::video::SMaterial&>(material));
#if defined(__APPLE__)
        // iPad: the noise texture is stretched over the viewport.
        const irr::core::rect<int>& viewPort = driver->getViewPort();
        const int width = viewPort.LowerRightCorner.X - viewPort.UpperLeftCorner.X;
        const int height = viewPort.LowerRightCorner.Y - viewPort.UpperLeftCorner.Y;
        const int offsetX = rand() % 4 - 2;
        const int offsetY = rand() % 4 - 2;
        const irr::core::position2d<int> position(offsetX, offsetY);
        irr::core::matrix4 transform;
        const float scaleX = static_cast<float>(height) / static_cast<float>(texture->getSize().Width);
        const float scaleY = static_cast<float>(width) / static_cast<float>(texture->getSize().Height);
        transform.mutableElement(0) = scaleX;
        transform.mutableElement(5) = scaleY;
        transform.mutableElement(10) = 1.0f;
        driver->setTransform(static_cast<irr::video::E_TRANSFORMATION_STATE>(1), transform);
        driver->draw2DImage(texture, position,
                            irr::core::rect<int>(0, 0, texture->getSize().Width, texture->getSize().Height), 0,
                            irr::video::SColor(255, 255, 255, 255), true);
        irr::video::SMaterial defaultMaterial;
        driver->set2DMaterial(defaultMaterial);
        driver->setTransform(static_cast<irr::video::E_TRANSFORMATION_STATE>(1), irr::core::matrix4());
#else
        driver->getViewPort();
        driver->draw2DImage(texture, irr::core::position2d<int>(lrand48() % 4 - 2, lrand48() % 4 - 2),
                            irr::core::rect<int>(0, 0, 854, 480), 0,
                            irr::video::SColor(255, 255, 255, 255), true);
        irr::video::SMaterial defaultMaterial;
        driver->set2DMaterial(defaultMaterial);
#endif
    } else {
        if (widget->IsVisible())
            widget->Hide(true);
    }
}
