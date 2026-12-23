#ifndef WCH_HUD_MINI_MAP_H
#define WCH_HUD_MINI_MAP_H

#include "../ui/VirtualButton.h"
#include "../core/Rect.h"
#include "../core/Vector3.h"
#if defined(__APPLE__)
#include "../core/Geometry.h"
#endif

class LevelObject;
class AnimObject;

#if defined(__APPLE__)
class MiniMap;
// 0x64c78, called by Application::OnEvent: resizes the map by the given amounts.
extern "C" void unknown64c78(MiniMap* map, float horizontal, float vertical);
#endif

#if defined(__APPLE__)
// irr::core::vector2d<float> with Irrlicht's own copy members, which make the
// iPad build return and assign it field by field.
struct MiniMapVector2 {
    MiniMapVector2() : X(0), Y(0) {}
    MiniMapVector2(float x, float y) : X(x), Y(y) {}
    MiniMapVector2(const MiniMapVector2& other) : X(other.X), Y(other.Y) {}
    MiniMapVector2& operator=(const MiniMapVector2& other) { X = other.X; Y = other.Y; return *this; }
    float X, Y;
};
#endif

// Observed base and tracking calls. The remaining layout is unrecovered.
class MiniMap : public VirtualButton {
public:
#if defined(__APPLE__)
    // iPad: nine more frames (centre, eight border pieces, resize handle).
    MiniMap(ASprite*, int, int, int, int, int, int, int, int, int, int, int, int, int);
#else
    MiniMap(ASprite*, int, int, int, int);
#endif
    virtual ~MiniMap();
    virtual void update(double elapsed);
    virtual void draw2d() const;
    void registerForMapTracking(LevelObject* object, bool flag);
    void deregisterForMapTracking(LevelObject* object);
    void deregisterAllForMapTracking();
#if defined(__APPLE__)
    // The iPad byte at +0xb8 that CHudManager::update copies while visible.
    bool unknownb8() const { return resizing; }
    // iPad-only methods, named by their retail addresses.
    void unknown65420(double elapsed);                    // advances the flagged markers
    bool unknown64d08(const LevelObject* object) const;   // whether the object is tracked
#endif
    void setFollowedObject(LevelObject* object) { followedObject = object; }

private:
#if defined(__APPLE__)
    friend void unknown64c78(MiniMap* map, float horizontal, float vertical);
    void unknown64ba0();                                           // clamps the size, sets the region
    irr::core::position2d<int> unknown64c9c() const;               // the resize handle's position
    irr::core::rect<int> unknown64d38() const;                     // the map pixels shown
    MiniMapVector2 unknown64e00(const irr::core::vector3d<float>& position) const; // 0..1 on the map
    irr::core::vector3d<float> unknown64e54() const;               // the camera's direction
    float unknown64ec0() const;                                    // the map's rotation
    void unknown64ef4() const;                                     // draws the border
    void unknown651b0();                                           // size limits from the screen
    void unknown65268();                                           // sizes from the sprite
    irr::core::position2d<int> unknown6595c(const irr::core::vector3d<float>& position, bool clamp) const;
    irr::core::position2d<int> unknown65bb8() const;               // the map's centre
    void unknown65d30() const;                                     // draws the markers
    void unknown65e7c();                                           // drags the resize handle
#else
    irr::core::position2d<int> _calculateXYOffset(const irr::core::vector3d<float>&, const irr::core::rect<int>&, bool, bool) const;
#endif
    struct TrackingLink {
#if !defined(__APPLE__)
        TrackingLink() : next(this), previous(this) {}
#endif
        TrackingLink* next;
        TrackingLink* previous;
    };
    struct TrackingNode : TrackingLink {
        LevelObject* object;
        AnimObject* marker;
        bool flag;
    };

#if defined(__APPLE__)
    // iPad 1.0.0 links Apple's libstdc++ (GCC 4.2): std::list<TrackableObject>,
    // adapted from stl_list.h/list.tcc (Copyright (C) 2001-2006 Free Software
    // Foundation, Inc., GPL with the runtime exception), as in Achievements.cpp.
    // The members the iPad keeps out of line are noinline.
    struct TrackableObject {
        LevelObject* object;
        AnimObject* marker;
        bool flag;
        TrackableObject(LevelObject* object, AnimObject* marker, bool flag)
            : object(object), marker(marker), flag(flag) {}
    };
    struct TrackableNode : TrackingLink {
        TrackableObject value;
    };
    // new_allocator<_List_node<TrackableObject> >::allocate (0x6640c).
    struct TrackableAllocator {
        __attribute__((noinline)) TrackableNode* allocate(unsigned long count, const void* = 0);
        unsigned long max_size() const { return static_cast<unsigned long>(-1) / sizeof(TrackableNode); }
    };
    struct TrackableIterator {
        TrackingLink* link;
        explicit TrackableIterator(TrackingLink* link) : link(link) {}
        bool operator!=(const TrackableIterator& other) const { return link != other.link; }
        TrackableIterator& operator++() { link = link->next; return *this; }
        TrackableObject* operator->() const { return &static_cast<TrackableNode*>(link)->value; }
    };
    struct TrackableList : TrackableAllocator {
        TrackingLink node;
        __attribute__((noinline)) TrackableNode* createNode(const TrackableObject& value); // 0x6643c
        __attribute__((noinline)) void push_back(const TrackableObject& value);            // 0x66474
        __attribute__((noinline)) TrackingLink* erase(TrackingLink* position);             // 0x663e4
        __attribute__((noinline)) void _M_clear();                                         // 0x66298
        TrackableList() : TrackableAllocator(), node()
        {
            node.next = &node;
            node.previous = &node;
        }
        ~TrackableList() { _M_clear(); }
        TrackableIterator begin() const { return TrackableIterator(node.next); }
        TrackableIterator end() const { return TrackableIterator(const_cast<TrackingLink*>(&node)); }
        void clear()
        {
            _M_clear();
            node.next = &node;
            node.previous = &node;
        }
    };
    void unknown65c30(const TrackableObject& object) const;        // draws one marker
    TrackableList trackedObjects;
    LevelObject* followedObject;                 // 0x94
    irr::core::position2d<int> margin;           // 0x98
    MiniMapVector2 size;             // 0xa0, in map module sizes
    MiniMapVector2 minimumSize;      // 0xa8
    MiniMapVector2 maximumSize;      // 0xb0
    bool resizing;                               // 0xb8
    int resizeTouch;                             // 0xbc, -1 when there is none
    int centreFrame;                             // 0xc0
    irr::core::position2d<int> centrePosition;   // 0xc4
    int borderFrame0, borderFrame1, borderFrame2, borderFrame3; // 0xcc, clockwise from the top left
    int borderFrame4, borderFrame5, borderFrame6, borderFrame7;
    irr::core::position2d<int> moduleOffset;     // 0xec
    irr::core::dimension2d<int> moduleSize;      // 0xf4
    irr::core::dimension2d<int> borderSize;      // 0xfc
    irr::core::dimension2d<int> borderExtent;    // 0x104
    float scale;                                 // 0x10c
    float minimumSpeed, maximumSpeed;
    float minimumScale, maximumScale;
    MiniMapVector2 mapOffset;        // 0x120
    irr::core::rect<int> clip;                   // 0x128
    float rotation;                              // 0x138
    irr::core::vector3d<float> direction;        // 0x13c
    float followedAngle;                         // 0x148
    irr::core::position2d<int> centre;           // 0x14c
    int handleFrame;                             // 0x154
    irr::core::position2d<int> handlePosition;   // 0x158
    irr::core::dimension2d<int> handleSize;      // 0x160
    int borderInset;                             // 0x168
#else
    TrackingLink trackedObjects;
    LevelObject* followedObject;
    int inset;
    float scale;
    int unknown80[4];
    float minimumSpeed, maximumSpeed;
    float minimumScale, maximumScale;
    // Observed constructor allocation is 116 bytes.
    int unknown112;
#endif
};

#endif
