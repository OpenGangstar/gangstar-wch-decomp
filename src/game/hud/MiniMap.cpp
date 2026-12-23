/*
 * MiniMap
 *
 * Original file: MiniMap.cpp
 * Area:          hud
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of MiniMap.cpp here, in the order they appear in the library.
 */

#include "../core/Sections.h"
#include "MiniMap.h"
#include "../core/NativeStdio.h"
#include "TargetMarkerSingleton.h"
#include "../world/MapSingleton.h"
#include "../missions/WantedLevelManagerSingleton.h"
#include "../characters/AnimObject.h"
#include "../world/LevelObject.h"

// Imported STLport list operation for the retail TrackableObject specialization.
extern "C" void clearTrackedObjects(void*)
    __asm__("_ZN9stlp_priv10_List_baseIN7MiniMap15TrackableObjectESaIS2_EE5clearEv")
    __attribute__((weak));

#if defined(__APPLE__)
void* operator new(unsigned long size);
extern "C" {
void _ZNSt15_List_node_base4hookEPS_(void* node, void* position);
void _ZNSt15_List_node_base6unhookEv(void* node);
void _ZSt17__throw_bad_allocv() __attribute__((noreturn));
}

inline MiniMap::TrackableNode* MiniMap::TrackableAllocator::allocate(unsigned long count, const void*)
{
    if (count > max_size())
        _ZSt17__throw_bad_allocv();
    return static_cast<TrackableNode*>(::operator new(count * sizeof(TrackableNode)));
}

inline MiniMap::TrackableNode* MiniMap::TrackableList::createNode(const TrackableObject& value)
{
    TrackableNode* node = allocate(1);
    // The library's placement new is throw(): it tests the address.
    TrackableObject* data = &node->value;
    if (data != 0)
        *data = value;
    return node;
}

inline void MiniMap::TrackableList::push_back(const TrackableObject& value)
{
    _ZNSt15_List_node_base4hookEPS_(createNode(value), &node);
}

inline MiniMap::TrackingLink* MiniMap::TrackableList::erase(TrackingLink* position)
{
    TrackingLink* next = position->next;
    _ZNSt15_List_node_base6unhookEv(position);
    ::operator delete(position);
    return next;
}

inline void MiniMap::TrackableList::_M_clear()
{
    TrackingLink* current = node.next;
    while (current != &node) {
        TrackingLink* removed = current;
        current = current->next;
        ::operator delete(removed);
    }
}

void MiniMap::deregisterAllForMapTracking()
{
    TrackingLink* const end = &trackedObjects.node;
    for (TrackingLink* link = trackedObjects.node.next; link != end; link = link->next)
        delete static_cast<TrackableNode*>(link)->value.marker;
    trackedObjects.clear();
}

void MiniMap::registerForMapTracking(LevelObject* object, bool flag)
{
    if (object->unknown44 == -1)
        return;
    for (TrackingLink* link = trackedObjects.node.next; link != &trackedObjects.node; link = link->next) {
        if (static_cast<TrackableNode*>(link)->value.object == object)
            return;
    }
    AnimObject* marker = new AnimObject;
    marker->sprite = sprite;
    marker->SetAnim(object->unknown44);
    trackedObjects.push_back(TrackableObject(object, marker, flag));
}

void MiniMap::deregisterForMapTracking(LevelObject* object)
{
    if (object->unknown44 == -1)
        return;
    for (TrackableIterator it = trackedObjects.begin(); it != trackedObjects.end(); ++it) {
        if (it->object == object) {
            delete it->marker;
            trackedObjects.erase(it.link);
            return;
        }
    }
}

MiniMap::~MiniMap()
{
    for (TrackableIterator it = trackedObjects.begin(), end = trackedObjects.end(); it != end; ++it)
        delete it->marker;
}
#else
void MiniMap::deregisterAllForMapTracking()
{
    TrackingLink* const end = &trackedObjects;
    TrackingLink* link = trackedObjects.next;
    if (end != link) {
        do {
            delete static_cast<TrackingNode*>(link)->marker;
            link = link->next;
        } while (end != link);
    }
    clearTrackedObjects(&trackedObjects);
}

// Imported STLport allocator for the retail tracking node specialization.
extern "C" void* allocateTrackingNode(void*, unsigned int, const void*)
    __asm__("_ZNSaIN9stlp_priv10_List_nodeIN7MiniMap15TrackableObjectEEEE8allocateEjPKv")
    __attribute__((weak));

void MiniMap::registerForMapTracking(LevelObject* object, bool flag)
{
    if (object->unknown44 == -1)
        return;

    TrackingLink* const end = &trackedObjects;
    for (TrackingLink* link = trackedObjects.next; end != link; link = link->next) {
        if (__builtin_expect(static_cast<TrackingNode*>(link)->object == object, 0))
            return;
    }

    AnimObject* marker = new AnimObject;
    marker->sprite = sprite;
    marker->SetAnim(object->unknown44);

    TrackingNode* node = static_cast<TrackingNode*>(allocateTrackingNode(end, 1, 0));
    node->flag = flag;
    node->marker = marker;
    node->object = object;
    TrackingLink* previous = trackedObjects.previous;
    node->next = end;
    node->previous = previous;
    previous->next = node;
    trackedObjects.previous = node;
}

void MiniMap::deregisterForMapTracking(LevelObject* object)
{
    if (object->unknown44 == -1)
        return;

    for (TrackingLink* link = trackedObjects.next; link != &trackedObjects; link = link->next) {
        TrackingNode* node = static_cast<TrackingNode*>(link);
        if (__builtin_expect(node->object == object, 0)) {
            delete node->marker;
            TrackingLink* next = node->next;
            TrackingLink* previous = node->previous;
            previous->next = next;
            next->previous = previous;
            delete node;
            return;
        }
    }
}

MiniMap::~MiniMap()
{
    TrackingLink* link = trackedObjects.next;
    TrackingLink* const end = &trackedObjects;
    if (link != end) {
        do {
            delete static_cast<TrackingNode*>(link)->marker;
            link = link->next;
        } while (link != end);
    }
    clearTrackedObjects(link);
}
#endif

#if !defined(__APPLE__)
void MiniMap::update(double)
{
    if (!followedObject || !(flags & 1))
        return;

    const float speed = followedObject->GetSpeed();
    if (speed <= minimumSpeed)
        scale = minimumScale;
    else if (speed < maximumSpeed)
        scale = minimumScale + (maximumScale - minimumScale)
            * ((speed - minimumSpeed) / (maximumSpeed - minimumSpeed));
    else
        scale = maximumScale;

    TrackingLink* const end = &trackedObjects;
    for (TrackingLink* link = trackedObjects.next; link != end; link = link->next) {
        TrackingNode* node = static_cast<TrackingNode*>(link);
        if (node->flag)
            node->marker->UpdateFrame();
    }
}
#endif

// Recovered translation-unit SDK startup callbacks.
#include "../core/LocalSdkStartupStorage.h"
#include "../core/LocalStartupText.h"

void operator delete(void*) throw();
extern "C" {
static void __tcf_5() __attribute__((used));
}

extern void* __dso_handle;
extern "C" {
int __aeabi_atexit(void*, void (*)(void*), void*);
void* _ZN3irr4core6stringIcNS0_12irrAllocatorIcEEEaSIcEERS4_PKT_(void*, const char*) __attribute__((weak));
}

#include "../core/IPadSdkStartup.h"
static void __static_initialization_and_destruction_0(int initialize, int priority) __attribute__((used));
static void __static_initialization_and_destruction_0(int initialize, int priority)
{
#if defined(__APPLE__)
    WCH_IPAD_SDK_STARTUP(__tcf_5)
#else
    if (initialize == 1) if (priority == 65535) {
        irr::scene::quake3::LocalStringStorage& value = irr::scene::quake3::irrEmptyStringc;
        value.array = 0;
        value.allocated = 0;
        value.used = 0;
        value.reference = false;
        _ZN3irr4core6stringIcNS0_12irrAllocatorIcEEEaSIcEERS4_PKT_(&value, localStartupEmptyText);
        __aeabi_atexit(0, reinterpret_cast<void (*)(void*)>(__tcf_5), &__dso_handle);
        new (irr::ps::vHalf) irr::ps::LocalVector3(0.5f, 0.5f, 0.5f);
    }
#endif
}

extern "C" {
static void _GLOBAL__I__ZN7MiniMapC2EP7ASpriteiiii() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN7MiniMapC2EP7ASpriteiiii;
static void _GLOBAL__I__ZN7MiniMapC2EP7ASpriteiiii()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}

extern "C" {
static void __tcf_5()
{
    irr::scene::quake3::LocalStringStorage& value = irr::scene::quake3::irrEmptyStringc;
    if (!value.reference && value.array && value.array != WCH_LOCAL_INLINE_BUFFER(value))
        ::operator delete(value.array);
}
}

#if defined(__APPLE__)
#include "../core/ASprite.h"
#include "../core/CameraManager.h"
#include "../core/Material.h"
#include "../app/Application.h"
#include "../input/TouchScreenBase.h"
#include "../meta/Item.h"

extern "C" double cos(double angle);
extern "C" double sin(double angle);
// 0xdb548: the signed angle between two directions.
extern "C" float unknowndb548(const irr::core::vector3d<float>& from, const irr::core::vector3d<float>& to);

// ASprite's two iPad-only scale factors (+0x34, +0x38), private in ASprite.h.
struct SpriteScaleView { unsigned char beforeScale[52]; float x, y; };
inline SpriteScaleView& spriteScale(ASprite* sprite) { return *reinterpret_cast<SpriteScaleView*>(sprite); }

template<class T> inline const T& mapMaximum(const T& a, const T& b) { return a < b ? b : a; }
template<class T> inline const T& mapMinimum(const T& a, const T& b) { return a < b ? a : b; }
template<class T> inline const T mapClamp(const T& value, const T& low, const T& high)
{
    return mapMinimum(mapMaximum(value, low), high);
}

// irr::core::vector2d<float>::operator/ (0x66278).
__attribute__((noinline)) static MiniMapVector2 unknown66278(
    const MiniMapVector2& value, float divisor)
{
    return MiniMapVector2(value.X / divisor, value.Y / divisor);
}

// irr::core::vector2d<float>::rotateBy (0x662c4).
__attribute__((noinline)) static MiniMapVector2& unknown662c4(
    MiniMapVector2& value, double degrees, const MiniMapVector2& centre)
{
    degrees *= 3.1415926535897932384626433832795 / 180.0;
    const float cs = static_cast<float>(cos(degrees));
    const float sn = static_cast<float>(sin(degrees));
    value.X -= centre.X;
    value.Y -= centre.Y;
    value = MiniMapVector2(value.X * cs - value.Y * sn, value.X * sn + value.Y * cs);
    value.X += centre.X;
    value.Y += centre.Y;
    return value;
}

MiniMap::MiniMap(ASprite* spriteValue, int frame, int markerFrame, int targetFrame, int centreFrameValue,
                 int border0, int border1, int border2, int border3, int border4, int border5, int border6,
                 int border7, int handleFrameValue)
    : VirtualButton(spriteValue, frame, static_cast<EvVButton::ButtonType::Type>(7), true),
      trackedObjects(), followedObject(0), margin(0, 0), size(), minimumSize(), maximumSize(),
      resizing(false), resizeTouch(-1), centreFrame(centreFrameValue), centrePosition(0, 0),
      borderFrame0(border0), borderFrame1(border1), borderFrame2(border2), borderFrame3(border3),
      borderFrame4(border4), borderFrame5(border5), borderFrame6(border6), borderFrame7(border7),
      moduleOffset(0, 0), moduleSize(), borderSize(), borderExtent(), scale(1.0f),
      minimumSpeed(30.0f), maximumSpeed(100.0f), minimumScale(1.5f), maximumScale(2.5f),
      mapOffset(), clip(0, 0, 0, 0), rotation(0.0f), direction(0.0f, 0.0f, 0.0f), followedAngle(0.0f),
      centre(0, 0), handleFrame(handleFrameValue), handlePosition(0, 0), handleSize(), borderInset(3)
{
    TargetMarker::getInstance()->init(spriteValue, markerFrame, targetFrame);
    margin.X = -6;
    margin.Y = -3;
    unknown65268();
    unknown651b0();
}

void MiniMap::unknown64ba0()
{
    size.X = mapClamp(size.X, minimumSize.X, maximumSize.X);
    size.Y = mapClamp(size.Y, minimumSize.Y, maximumSize.Y);
    const float left = static_cast<float>(margin.X) + static_cast<float>(moduleOffset.X);
    const float top = static_cast<float>(margin.Y) + static_cast<float>(moduleOffset.Y);
    touchRegion.coordinates[0] = left;
    touchRegion.coordinates[1] = top;
    touchRegion.coordinates[2] = touchRegion.coordinates[0] + static_cast<float>(moduleSize.Width) * size.X;
    touchRegion.coordinates[3] = touchRegion.coordinates[1] + static_cast<float>(moduleSize.Height) * size.Y;
}

extern "C" void unknown64c78(MiniMap* map, float horizontal, float vertical)
{
    map->size.X += horizontal;
    map->size.Y += vertical;
    map->unknown64ba0();
}

irr::core::position2d<int> MiniMap::unknown64c9c() const
{
    // Retail adds the module's horizontal offset to both coordinates.
    return irr::core::position2d<int>(
        static_cast<int>(static_cast<float>(moduleOffset.X + margin.X) + static_cast<float>(moduleSize.Width) * size.X),
        static_cast<int>(static_cast<float>(moduleOffset.X + margin.Y) + static_cast<float>(moduleSize.Height) * size.Y));
}

bool MiniMap::unknown64d08(const LevelObject* object) const
{
    for (TrackableIterator it = trackedObjects.begin(), end = trackedObjects.end(); it != end; ++it) {
        if (it->object == object)
            return true;
    }
    return false;
}

irr::core::rect<int> MiniMap::unknown64d38() const
{
    const irr::core::dimension2d<int>& mapSize = Map::getInstance()->texture->getSize();
    const int x = static_cast<int>(static_cast<float>(mapSize.Width) * mapOffset.X);
    const int y = static_cast<int>(static_cast<float>(mapSize.Height) * mapOffset.Y);
    const int halfWidth = static_cast<int>(static_cast<float>(moduleSize.Width) * size.X * 0.5f);
    const int halfHeight = static_cast<int>(static_cast<float>(moduleSize.Height) * size.Y * 0.5f);
    return irr::core::rect<int>(x - halfWidth, y - halfHeight, x + halfWidth, y + halfHeight);
}

MiniMapVector2 MiniMap::unknown64e00(const irr::core::vector3d<float>& position) const
{
    const Map* map = Map::getInstance();
    return MiniMapVector2((position.X - map->minX) / (map->maxX - map->minX),
                                      (map->maxY - position.Y) / (map->maxY - map->minY));
}

irr::core::vector3d<float> MiniMap::unknown64e54() const
{
    irr::core::vector3d<float> result = CameraManager::getInstance()->getLookAt();
    const irr::core::vector3d<float>& position = CameraManager::getInstance()->getPosition();
    result.X -= position.X;
    result.Y -= position.Y;
    result.Z = 0;
    result.normalize();
    return result;
}

float MiniMap::unknown64ec0() const
{
    return unknowndb548(direction, irr::core::vector3d<float>(0.0f, 1.0f, 0.0f));
}

void MiniMap::unknown64ef4() const
{
    if (size.X > 1.0f) {
        const float oldScale = spriteScale(sprite).x;
        const float half = static_cast<float>(borderSize.Width) * 0.5f;
        spriteScale(sprite).x = ((size.X - 1.0f) * static_cast<float>(moduleSize.Width) + half)
            / static_cast<float>(borderSize.Width);
        sprite->PaintFrame(borderFrame1,
            static_cast<int>((static_cast<float>(margin.X + borderSize.Width) + half * -0.5f) / spriteScale(sprite).x),
            margin.Y + borderInset, 0);
        sprite->PaintFrame(borderFrame5,
            static_cast<int>((half * -0.5f + static_cast<float>(margin.X + borderSize.Width)) / spriteScale(sprite).x),
            margin.Y + borderExtent.Height - borderInset, 0);
        spriteScale(sprite).x = oldScale;
    }
    if (size.Y > 1.0f) {
        const float oldScale = spriteScale(sprite).y;
        const float half = static_cast<float>(borderSize.Height) * 0.5f;
        spriteScale(sprite).y = ((size.Y - 1.0f) * static_cast<float>(moduleSize.Height) + half)
            / static_cast<float>(borderSize.Height);
        sprite->PaintFrame(borderFrame7, margin.X + borderInset,
            static_cast<int>((static_cast<float>(margin.Y + borderSize.Height) + half * -0.5f) / spriteScale(sprite).y), 0);
        sprite->PaintFrame(borderFrame3, margin.X + borderExtent.Width - borderInset,
            static_cast<int>((half * -0.5f + static_cast<float>(margin.Y + borderSize.Height)) / spriteScale(sprite).y), 0);
        spriteScale(sprite).y = oldScale;
    }
    sprite->PaintFrame(borderFrame0, margin.X + borderInset, margin.Y + borderInset, 0);
    sprite->PaintFrame(borderFrame2, margin.X + borderExtent.Width - borderInset, margin.Y + borderInset, 0);
    sprite->PaintFrame(borderFrame4, margin.X + borderExtent.Width - borderInset,
                       margin.Y + borderExtent.Height - borderInset, 0);
    sprite->PaintFrame(borderFrame6, margin.X + borderInset, margin.Y + borderExtent.Height - borderInset, 0);
}

void MiniMap::unknown651b0()
{
    minimumSize.X = 1.0f;
    minimumSize.Y = 1.0f;
    int width = 0;
    int height = 0;
    Application::GetInstance()->GetScreenDimensions(width, height);
    width -= (margin.X + moduleOffset.X) * 2;
    height -= (margin.Y + moduleOffset.Y) * 2;
    maximumSize.X = static_cast<float>(width) / static_cast<float>(moduleSize.Width);
    maximumSize.Y = static_cast<float>(height) / static_cast<float>(moduleSize.Height);
    size = minimumSize;
}

void MiniMap::unknown65268()
{
    const PackedSpriteModule* border = reinterpret_cast<const PackedSpriteModule*>(sprite->GetModule(28));
    sprite->GetModule(29);
    sprite->GetModule(30);
    const PackedSpriteModule* map = reinterpret_cast<const PackedSpriteModule*>(sprite->GetModule(164));
    borderSize.Width = border->width;
    borderSize.Height = border->height;
    borderExtent.Width = borderSize.Width;
    borderExtent.Height = borderSize.Height;
    moduleSize.Width = map->width;
    moduleSize.Height = map->height;
    const PackedSpriteModule* handle = reinterpret_cast<const PackedSpriteModule*>(sprite->GetModule(0));
    handleSize.Width = handle->width;
    handleSize.Height = handle->height;
    const PackedSpriteFrame* frameData = reinterpret_cast<const PackedSpriteFrame*>(sprite->GetFrame(frame));
    const PackedSpriteFrameModule* last = reinterpret_cast<const PackedSpriteFrameModule*>(
        sprite->GetFModule(frameData->firstModule + frameData->moduleCount - 1));
    moduleOffset.X = last->x;
    moduleOffset.Y = last->y;
    const float left = static_cast<float>(margin.X) + static_cast<float>(moduleOffset.X);
    const float top = static_cast<float>(margin.Y) + static_cast<float>(moduleOffset.Y);
    touchRegion.coordinates[0] = left;
    touchRegion.coordinates[1] = top;
    touchRegion.coordinates[2] = touchRegion.coordinates[0] + static_cast<float>(moduleSize.Width);
    touchRegion.coordinates[3] = touchRegion.coordinates[1] + static_cast<float>(moduleSize.Height);
}

void MiniMap::unknown65420(double elapsed)
{
    for (TrackableIterator it = trackedObjects.begin(), end = trackedObjects.end(); it != end; ++it) {
        if (it->flag)
            it->marker->UpdateFrame(static_cast<float>(elapsed));
    }
}

irr::core::position2d<int> MiniMap::unknown6595c(const irr::core::vector3d<float>& position, bool clamp) const
{
    const irr::core::dimension2d<int> mapSize = Map::getInstance()->texture->getSize();
    const MiniMapVector2 relative = unknown64e00(position);
    MiniMapVector2 point = unknown66278(
        MiniMapVector2(static_cast<float>(mapSize.Width) * relative.X - static_cast<float>(mapSize.Width) * mapOffset.X,
                                   static_cast<float>(mapSize.Height) * relative.Y - static_cast<float>(mapSize.Height) * mapOffset.Y),
        scale);
    MiniMapVector2 result(static_cast<float>(centre.X) + point.X, static_cast<float>(centre.Y) + point.Y);
    unknown662c4(result, -rotation * 57.295779513082320876798154814105,
                 MiniMapVector2(static_cast<float>(centre.X), static_cast<float>(centre.Y)));
    const irr::core::rect<float> bounds(
        static_cast<float>(margin.X) + static_cast<float>(moduleOffset.X) * 0.8f,
        static_cast<float>(margin.Y) + static_cast<float>(moduleOffset.Y),
        static_cast<float>(margin.X) + static_cast<float>(moduleOffset.X) * 1.1f + static_cast<float>(moduleSize.Width) * size.X,
        static_cast<float>(margin.Y) + static_cast<float>(moduleOffset.Y) * 1.2f + static_cast<float>(moduleSize.Height) * size.Y);
    if (!(bounds.UpperLeftCorner.X <= result.X && result.X <= bounds.LowerRightCorner.X
          && bounds.UpperLeftCorner.Y <= result.Y && result.Y <= bounds.LowerRightCorner.Y)) {
        if (!clamp) {
            result.X = -1.0f;
            result.Y = -1.0f;
        } else {
            result.X = mapClamp(result.X, bounds.UpperLeftCorner.X, bounds.LowerRightCorner.X);
            result.Y = mapClamp(result.Y, bounds.UpperLeftCorner.Y, bounds.LowerRightCorner.Y);
        }
    }
    return irr::core::position2d<int>(static_cast<int>(result.X), static_cast<int>(result.Y));
}

irr::core::position2d<int> MiniMap::unknown65bb8() const
{
    const Map* map = Map::getInstance();
    const float height = map->maxY - map->minY;
    const float width = map->maxX - map->minX;
    return unknown6595c(irr::core::vector3d<float>(map->minX + width * 0.5f, map->minY + height * -0.5f, 0.0f), true);
}

void MiniMap::unknown65c30(const TrackableObject& tracked) const
{
    LevelObject* const object = tracked.object;
    const int type = LevelObject::s_type[object->objectType];
    if (type == 13)
        return;
    bool clamp = false;
    if (type == 15) {
        const Item* const item = reinterpret_cast<const Item*>(object);
        if (*reinterpret_cast<const int*>(reinterpret_cast<const char*>(item) + 0x6c) == 3) {
            if (WantedLevelManager::getInstance()->unknown8 <= 0)
                return;
            if (!item->unlocked())
                return;
        }
    } else if (type == 6 || type == 17) {
        clamp = true;
    }
    const irr::core::position2d<int> position = unknown6595c(tracked.object->GetPosition(), clamp);
    if (position.X > 0 && position.Y > 0) {
        tracked.marker->SetPosition(static_cast<float>(position.X), static_cast<float>(position.Y), 0.0f);
        tracked.marker->Draw();
    }
}

void MiniMap::unknown65d30() const
{
    for (TrackableIterator it = trackedObjects.begin(), end = trackedObjects.end(); it != end; ++it)
        unknown65c30(*it.operator->());
}

void MiniMap::draw2d() const
{
    if (!followedObject || !(flags & 1))
        return;
    Map::getInstance()->rotation = rotation;
    Map* offsetMap = Map::getInstance();
    offsetMap->offset.X = mapOffset.X;
    offsetMap->offset.Y = mapOffset.Y;
    Map::getInstance()->scale = scale;
    Map* map = Map::getInstance();
    const irr::core::position2d<int> pixel(margin.X + moduleOffset.X, margin.Y + moduleOffset.Y);
    map->offsetPixelX = pixel.X;
    map->offsetPixelY = pixel.Y;
    Map* clipMap = Map::getInstance();
    clipMap->clip.UpperLeftCorner.X = clip.UpperLeftCorner.X;
    clipMap->clip.UpperLeftCorner.Y = clip.UpperLeftCorner.Y;
    clipMap->clip.LowerRightCorner.X = clip.LowerRightCorner.X;
    clipMap->clip.LowerRightCorner.Y = clip.LowerRightCorner.Y;
    Map::getInstance()->draw();
    unknown64ef4();
    sprite->PaintFrame(centreFrame, centrePosition.X, centrePosition.Y, 0);
    unknown65d30();
    TargetMarker::getInstance()->depth = followedAngle;
    TargetMarker* marker = TargetMarker::getInstance();
    marker->offsetX = centre.X;
    marker->offsetY = centre.Y;
    TargetMarker::getInstance()->draw();
    sprite->PaintFrame(handleFrame, handlePosition.X, handlePosition.Y, 0);
}

void MiniMap::unknown65e7c()
{
    resizing = true;
    const irr::core::position2d<int> handle = unknown64c9c();
    const irr::core::rect<float> region(
        static_cast<float>(handle.X - handleSize.Width / 2), static_cast<float>(handle.Y - handleSize.Height / 2),
        static_cast<float>(handle.X + handleSize.Width / 2), static_cast<float>(handle.Y + handleSize.Height / 2));
    TouchScreenBase* touchScreen = Application::GetInstance()->GetTouchScreen();
    if (resizeTouch == -1) {
        resizeTouch = touchScreen->getTouchIDInitiatedInRegion(region);
        if (resizeTouch == -1)
            resizing = false;
    } else {
        const Point2D<short>* point = touchScreen->getTouchPoint(resizeTouch);
        if (!point) {
            resizeTouch = -1;
        } else {
            // Built in raw storage: retail does not run the (empty) destructor here.
            union { long align; char bytes[sizeof(Point2D<short>)]; } storage;
            const Point2D<short>& displacement =
                *new (static_cast<void*>(storage.bytes)) Point2D<short>(touchScreen->getTouchDisplacement(resizeTouch));
            const int width = point->x + displacement.x - moduleOffset.X - margin.X;
            const int height = point->y + displacement.y - moduleOffset.Y - margin.Y;
            size.X = static_cast<float>(width) / static_cast<float>(moduleSize.Width);
            size.Y = static_cast<float>(height) / static_cast<float>(moduleSize.Height);
            unknown64ba0();
        }
    }
}

void MiniMap::update(double elapsed)
{
    if (!followedObject || !(flags & 1))
        return;
    unknown65e7c();
    const float speed = followedObject->GetSpeed();
    if (speed <= minimumSpeed)
        scale = minimumScale;
    else if (speed < maximumSpeed)
        scale = minimumScale + (maximumScale - minimumScale)
            * ((speed - minimumSpeed) / (maximumSpeed - minimumSpeed));
    else
        scale = maximumScale;
    unknown65420(elapsed);
    const irr::core::position2d<int> mapCentre = unknown65bb8();
    centrePosition.X = mapCentre.X;
    centrePosition.Y = mapCentre.Y;
    borderExtent.Width = static_cast<int>(static_cast<float>(borderSize.Width)
        + (size.X - 1.0f) * static_cast<float>(moduleSize.Width) - static_cast<float>(borderInset));
    borderExtent.Height = static_cast<int>(static_cast<float>(borderSize.Height)
        + (size.Y - 1.0f) * static_cast<float>(moduleSize.Height) - static_cast<float>(borderInset));
    mapOffset = unknown64e00(followedObject->GetPosition());
    const irr::core::rect<int> shown = unknown64d38();
    clip.UpperLeftCorner.X = shown.UpperLeftCorner.X;
    clip.UpperLeftCorner.Y = shown.UpperLeftCorner.Y;
    clip.LowerRightCorner.X = shown.LowerRightCorner.X;
    clip.LowerRightCorner.Y = shown.LowerRightCorner.Y;
    rotation = unknown64ec0();
    direction = unknown64e54();
    followedAngle = unknowndb548(followedObject->GetFront(), direction);
    centre.X = static_cast<int>(static_cast<float>(margin.X + moduleOffset.X)
        + static_cast<float>(moduleSize.Width) * size.X * 0.5f);
    centre.Y = static_cast<int>(static_cast<float>(margin.Y + moduleOffset.Y)
        + static_cast<float>(moduleSize.Height) * size.Y * 0.5f);
    const irr::core::position2d<int> handle = unknown64c9c();
    handlePosition.X = handle.X;
    handlePosition.Y = handle.Y;
}
#else
MiniMap::MiniMap(ASprite* spriteValue, int frame, int markerFrame, int targetFrame, int value112)
    : VirtualButton(spriteValue, frame, static_cast<EvVButton::ButtonType::Type>(7), true),
      followedObject(0), inset(18), scale(1.0f), minimumSpeed(30.0f), maximumSpeed(100.0f),
      minimumScale(1.5f), maximumScale(2.5f), unknown112(value112)
{
    memset(unknown80, 0, sizeof unknown80);
    TargetMarker::getInstance()->init(spriteValue, markerFrame, targetFrame);
    float amount = static_cast<float>(inset);
    float left = touchRegion.coordinates[0];
    float top = touchRegion.coordinates[1];
    float right = touchRegion.coordinates[2];
    float bottom = touchRegion.coordinates[3];
    left = amount + left;
    touchRegion.coordinates[0] = left;
    top = amount + top;
    touchRegion.coordinates[1] = top;
    right -= amount;
    touchRegion.coordinates[2] = right;
    bottom -= amount;
    touchRegion.coordinates[3] = bottom;
}

// --- candidate: MiniMap::_calculateXYOffset ---
#include "../core/CameraManager.h"
#include "../core/ASprite.h"
extern "C" float acosf(float);
template<class T> inline const T& miniMax(const T& a,const T& b) { return a<b?b:a; }
template<class T> inline const T& miniMin(const T& a,const T& b) { return a<b?a:b; }
template<class T> inline const T miniClamp(const T& x,const T& low,const T& high) { return miniMin(miniMax(x,low),high); }
extern "C" float sqrtf(float);
// Irrlicht vector2d<float>::rotateBy, imported weak (see clearTrackedObjects in MiniMap.cpp).
extern "C" void rotateVector2d(irr::core::vector2d<float>*, double, const irr::core::vector2d<float>&)
    __asm__("_ZN3irr4core8vector2dIfE8rotateByEdRKS2_")
    __attribute__((weak));

irr::core::position2d<int> MiniMap::_calculateXYOffset(const irr::core::vector3d<float>& position, const irr::core::rect<int>& clip, bool north, bool special) const
{
    int width, height;
    const float ratio = Map::getInstance()->pixelsPerUnit/scale;
    irr::core::position2d<int> result(0,0);
    const SpriteFrame* spriteFrame=sprite->GetFrame(frame);
    const SpriteFrameModule* frameModule=sprite->GetFModule(spriteFrame->firstModule);
    const SpriteModule* module=sprite->GetModule(frameModule->module);
    width=module->width;
    height=module->height;
    irr::core::vector3d<float> direction = CameraManager::getInstance()->getLookAt();
    const irr::core::vector3d<float> cameraPosition = CameraManager::getInstance()->getPosition();
    direction.X -= cameraPosition.X;
    direction.Y -= cameraPosition.Y;
    direction.Z = 0;
    direction.normalize();
    float angle;
    if (!north) {
        const irr::core::vector3d<float> offset(position.X-followedObject->GetPosition().X,position.Y-followedObject->GetPosition().Y,0);
        const float length=offset.getLength();
        const bool zero=length==0;
        if (zero) {
        zeroLength:
            result.X=static_cast<int>(ratio*followedObject->GetPosition().X);
            result.Y=static_cast<int>(ratio*followedObject->GetPosition().Y);
            return result;
        }
        angle = acosf(miniClamp(offset.dotProduct(direction)/(direction.getLength()*offset.getLength()),-1.0f,1.0f));
        irr::core::vector3d<float> rotated=direction;
        rotated.rotateXYBy(90,irr::core::vector3d<float>(0,0,0));
        if (offset.dotProduct(rotated)>0) {
            angle=-angle;
            // No-code hint: repeats the zero-length test (false here); predicted 21%
            // (opcode positive) at profile time it raises the zero-length arm's
            // estimated frequency, then DOM removes it (retail block order).
            if (({ struct L { int k; } u = { !zero }; L t = u; t.k<=0; })) goto zeroLength;
        }
        const float distance=ratio*length;
        // One half-extent variable reused for both axes: its redefinition keeps the
        // width square as its own statement ahead of the height (retail order).
        float half=(clip.LowerRightCorner.X-clip.UpperLeftCorner.X)*0.5f;
        float radiusSq=half*half;
        half=(clip.LowerRightCorner.Y-clip.UpperLeftCorner.Y)*0.5f;
        half*=half;
        radiusSq+=half;
        const int radius=static_cast<int>(sqrtf(radiusSq));
        if (distance<radius) {
            irr::core::vector2d<float> point(0,distance);
            rotateVector2d(&point,(angle+3.14159265f)*(180.0f/3.14159265f),irr::core::vector2d<float>(0,0));
            result.X=width/2+static_cast<int>(point.X);
            result.Y=height/2+static_cast<int>(point.Y);
            if (result.X>inset && result.X<width-inset && result.Y>inset && result.Y<height-inset) {
                result.X+=frameModule->x;
                result.Y+=frameModule->y;
                return result;
            }
        }
        if (special) {
            result.X=-1;
            result.Y=-1;
            goto placed;
        }
    } else {
        angle = acosf(miniClamp(direction.dotProduct(position)/(direction.getLength()*position.getLength()),-1.0f,1.0f));
        if (direction.X>0) angle=-angle;
    }
    {
    const float PI=3.14159265f;
    const float HALF_PI=1.57079633f;
    const float QUARTER_PI=0.785398163f;
    const float THREE_QUARTER_PI=2.35619449f;
    // No-code hint: the second, integer-typed spelling of the same zero test is
    // predicted 29% (opcode nonequal) at profile time and removed by DOM afterwards;
    // it only raises the zero arm's estimated frequency (retail block order).
    if (angle==0 || ({ struct Z { unsigned k; } u = { angle==0 }; Z t = u; t.k==1u; })) {
        // No-code hint: PRED_CALL lowers the zero-angle arm (retail block order).
        __builtin_prefetch(frameModule);
        result.X=width/2;
        result.Y=inset;
    } else if (angle==QUARTER_PI) {
        result.X=width-inset;
        result.Y=inset;
    } else {
    // No-code hint: PRED_CALL lowers the not-quarter edge (retail block order).
    __builtin_prefetch(frameModule);
    if (angle==HALF_PI) {
        result.X=width-inset;
        result.Y=height/2;
    } else if (angle==THREE_QUARTER_PI) {
        result.X=width-inset;
        result.Y=height-inset;
    } else {
    // No-code hint: PRED_CALL lowers the not-three-quarter edge (retail block order).
    __builtin_prefetch(frameModule);
    if (angle==PI || angle==-PI) {
        result.X=width/2;
        result.Y=height-inset;
    } else if (angle==-THREE_QUARTER_PI) {
        result.X=inset;
        result.Y=height-inset;
    } else if (angle==-HALF_PI) {
        result.X=inset;
        result.Y=height/2;
    } else if (angle==-QUARTER_PI) {
        result.X=inset;
        result.Y=inset;
    } else if (angle>-QUARTER_PI && angle<QUARTER_PI) {
        result.X=static_cast<int>((width-inset*2)*((angle+QUARTER_PI)/HALF_PI)+inset);
        result.Y=inset;
    } else if (angle>QUARTER_PI && angle<THREE_QUARTER_PI) {
        result.X=width-inset;
        result.Y=static_cast<int>((height-inset*2)*((angle-QUARTER_PI)/HALF_PI)+inset);
    } else if (angle>THREE_QUARTER_PI || angle<-THREE_QUARTER_PI) {
        if (angle<0) {
            // Separate negation: keeps fold from rewriting -a-c as -c-a.
            angle=-angle;
            angle-=THREE_QUARTER_PI;
        }
        else angle=-(angle-PI-QUARTER_PI);
        result.X=static_cast<int>((width-inset*2)*(angle/HALF_PI)+inset);
        result.Y=height-inset;
    } else {
        result.X=inset;
        // Negation as its own statement keeps fold from rewriting -a-c as -c-a.
        angle=-angle;
        result.Y=static_cast<int>((height-inset*2)*((angle-QUARTER_PI)/HALF_PI)+inset);
    }
    }
    }
    }
placed:
    result.X+=frameModule->x;
    result.Y+=frameModule->y;
    return result;
}
#endif
