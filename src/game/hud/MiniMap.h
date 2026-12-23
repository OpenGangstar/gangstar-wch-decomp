#ifndef WCH_HUD_MINI_MAP_H
#define WCH_HUD_MINI_MAP_H

#include "../ui/VirtualButton.h"
#include "../core/Rect.h"
#include "../core/Vector3.h"

class LevelObject;
class AnimObject;

#if defined(__APPLE__)
#define MINI_MAP_IPAD_BYTES 168
#endif

// Observed base and tracking calls. The remaining layout is unrecovered.
class MiniMap : public VirtualButton {
public:
#if defined(__APPLE__)
    // iPad: nine more frames, and an object of 364 bytes (unknown remainder).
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
    bool unknownb8() const { return *(reinterpret_cast<const bool*>(this) + 0xb8); }
#endif
    void setFollowedObject(LevelObject* object) { followedObject = object; }

private:
    irr::core::position2d<int> _calculateXYOffset(const irr::core::vector3d<float>&, const irr::core::rect<int>&, bool, bool) const;
    struct TrackingLink {
        TrackingLink() : next(this), previous(this) {}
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
        ~TrackableList() { _M_clear(); }
        TrackableIterator begin() { return TrackableIterator(node.next); }
        TrackableIterator end() { return TrackableIterator(&node); }
        void clear()
        {
            _M_clear();
            node.next = &node;
            node.previous = &node;
        }
    };
    TrackableList trackedObjects;
#else
    TrackingLink trackedObjects;
#endif
    LevelObject* followedObject;
    int inset;
    float scale;
    int unknown80[4];
    float minimumSpeed, maximumSpeed;
    float minimumScale, maximumScale;
    // Observed constructor allocation is 116 bytes.
    int unknown112;
#if defined(__APPLE__)
    unsigned char ipadUnknown[MINI_MAP_IPAD_BYTES];
#endif
};

#endif
