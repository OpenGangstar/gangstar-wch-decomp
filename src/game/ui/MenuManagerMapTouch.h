#ifndef WCH_UI_MENU_MANAGER_MAP_TOUCH_H
#define WCH_UI_MENU_MANAGER_MAP_TOUCH_H

// The map's markers, scrolling, zooming and placement.
// Retail keeps the map code in a unit of its own on the iPad (0x91630-0x92668,
// MenuManager_Map.cpp). Android built it inside MenuManager.cpp, which includes
// this file where the code stood.

#include "../app/ApplicationStorage.h"
#include "../app/ApplicationListIterator.h"
#include "../core/PointerVector.h"
#include "../core/Point2D.h"
#include "../input/TouchIDListSupport.h"
#include "../input/TouchScreenBase.h"
namespace stlp_priv {
template<> struct _List_node<Point2D<short>*> : _List_node_base {
    Point2D<short>* value;
};
}
namespace std {
template<> stlp_priv::_List_node<Point2D<short>*>*
allocator<stlp_priv::_List_node<Point2D<short>*> >::allocate(unsigned int, const void*) __attribute__((weak));
}
namespace map_point_list_detail {
typedef stlp_priv::_List_node_base NodeBase;
struct _List_iterator_base {
    NodeBase* _M_node;
    _List_iterator_base(NodeBase* x) : _M_node(x) {}
    void _M_incr() { _M_node = _M_node->_M_next; }
    void _M_decr() { _M_node = _M_node->_M_prev; }
};
template<class T, class Traits> struct _List_iterator : public _List_iterator_base {
    typedef typename Traits::reference reference;
    typedef _List_iterator<T, Traits> _Self;
    typedef _List_iterator<T, typename Traits::_NonConstTraits> iterator;
    typedef _List_iterator<T, typename Traits::_ConstTraits> const_iterator;
    typedef stlp_priv::_List_node<T> _Node;
    explicit _List_iterator(NodeBase* x) : _List_iterator_base(x) {}
    _List_iterator() : _List_iterator_base(0) {}
    _List_iterator(const iterator& x) : _List_iterator_base(x._M_node) {}
    reference operator*() const { return static_cast<_Node*>(this->_M_node)->value; }
    _Self& operator++() { this->_M_incr(); return *this; }
    bool operator==(const_iterator y) const { return this->_M_node == y._M_node; }
    bool operator!=(const_iterator y) const { return this->_M_node != y._M_node; }
};
}
namespace stlp_priv {
template<> class _List_base<Point2D<short>*, std::allocator<Point2D<short>*> > {
protected:
    typedef std::allocator<Point2D<short>*> Allocator;
    typedef _List_node<Point2D<short>*> Node;
    typedef std::allocator<Node> NodeAllocator;
    typedef _STLP_alloc_proxy<_List_node_base, Node, NodeAllocator> AllocProxy;
    AllocProxy _M_node;
    explicit _List_base(const Allocator& allocator)
        : _M_node(NodeAllocator(allocator), _List_node_base()) { _M_empty_initialize(); }
    ~_List_base() { clear(); }
    void clear() __attribute__((weak));
    void _M_empty_initialize() {
        _M_node._M_data._M_next = &_M_node._M_data;
        _M_node._M_data._M_prev = _M_node._M_data._M_next;
    }
};
}
namespace std {
template<class T, class Alloc> class list;
template<> class list<Point2D<short>*, allocator<Point2D<short>*> >
    : public stlp_priv::_List_base<Point2D<short>*, allocator<Point2D<short>*> > {
    typedef stlp_priv::_List_base<Point2D<short>*, allocator<Point2D<short>*> > Base;
public:
    typedef Point2D<short>* value_type;
    typedef allocator<value_type> allocator_type;
    typedef value_type& reference;
    typedef const value_type& const_reference;
    typedef unsigned int size_type;
    typedef map_point_list_detail::_List_iterator<value_type, _Nonconst_traits<value_type> > iterator;
    typedef map_point_list_detail::_List_iterator<value_type, _Const_traits<value_type> > const_iterator;
    list() : Base(allocator_type()) {}
    iterator begin() { return iterator(this->_M_node._M_data._M_next); }
    const_iterator begin() const { return const_iterator(this->_M_node._M_data._M_next); }
    iterator end() { return iterator(&this->_M_node._M_data); }
    const_iterator end() const { return const_iterator(const_cast<stlp_priv::_List_node_base*>(&this->_M_node._M_data)); }
    reference front() { return *begin(); }
    reference back() { iterator last = end(); last._M_decr(); return *last; }
    size_type size() const {
        int count = 0;
        const_iterator current(begin());
        const_iterator last(end());
        while (current != last) {
            ++current;
            ++count;
        }
        return count;
    }
    iterator insert(iterator position, const_reference value) {
        stlp_priv::_List_node_base* inserted = _M_create_node(value);
        stlp_priv::_List_node_base* next = position._M_node;
        stlp_priv::_List_node_base* previous = next->_M_prev;
        inserted->_M_next = next;
        inserted->_M_prev = previous;
        previous->_M_next = inserted;
        next->_M_prev = inserted;
        return iterator(inserted);
    }
    void push_back(const_reference value) { insert(end(), value); }
private:
    stlp_priv::_List_node_base* _M_create_node(const_reference value) {
        Node* node = this->_M_node.allocate(1, 0);
        std::_Copy_Construct(&node->value, value);
        return node;
    }
};
}
typedef std::list<Point2D<short>*, std::allocator<Point2D<short>*> > MapPointList;
extern "C" {
void _ZN11MenuManager10_scrollMapERKSt4listIP7Point2DIsESaIS3_EE(MenuManager*, const MapPointList&);
void _ZN11MenuManager8_zoomMapERKSt4listIP7Point2DIsESaIS3_EE(MenuManager*, const MapPointList&);
float sqrtf(float);
}
struct MenuManagerMapFields {
    void* vtable;
    int width;
    int height;
    unsigned char unknown12[16];
    int offsetX;
    unsigned char unknown32[16];
    int previousX;
    int previousY;
    int previousDistance;
    int mapMode;
};
#if !defined(__APPLE__)
void MenuManager::updateMap()
{
    MenuManagerMapFields& fields = *reinterpret_cast<MenuManagerMapFields*>(this);
    TouchScreenBase* touch = Application::GetInstance()->GetTouchScreen();
    const TouchIDList ids = touch->getTouchIDList();
    MapPointList points;
    for (TouchIDList::const_iterator i = ids.begin(); i != ids.end(); ++i) {
        Point2D<short>* first = touch->getFirstTouchPoint(*i);
        if (first->x > fields.offsetX && first->x < fields.offsetX + fields.width
            && first->y > 0 && first->y < fields.height)
            points.push_back(touch->getTouchPoint(*i));
    }
    if (static_cast<int>(points.size()) != fields.mapMode) {
        fields.mapMode = points.size();
        if (fields.mapMode == 1) {
            Point2D<short>* point = points.front();
            int x = point->x;
            int y = point->y;
            fields.previousX = x;
            fields.previousY = y;
        } else if (fields.mapMode == 2) {
            Point2D<short>* first = points.front();
            Point2D<short>* last = points.back();
            float y = first->y - last->y;
            float x = first->x - last->x;
            fields.previousDistance = static_cast<int>(sqrtf(x * x + y * y));
        }
    } else {
        if (fields.mapMode == 1)
            _ZN11MenuManager10_scrollMapERKSt4listIP7Point2DIsESaIS3_EE(this, points);
        else if (fields.mapMode == 2)
            _ZN11MenuManager8_zoomMapERKSt4listIP7Point2DIsESaIS3_EE(this, points);
    }
}
#endif

#include "../characters/PlayerTest.h"
#include "../vehicles/Vehicle.h"
#include "../hud/CHudManager.h"
#include "../hud/MiniMap.h"
#include "../characters/AnimObject.h"

struct MarkerMapFields {
    unsigned char unknown0[44];
    irr::core::rect<float> bounds;
};
struct MarkerTargetFields {
    unsigned char unknown0[16];
    int offsetX, offsetY;
    bool enabled;
};
struct MarkerManagerFields {
    void* vtable;
    int unknown4, unknown8;
    int left, top, right, bottom;
    int mapScreenX;
};
struct MarkerLink { MarkerLink* next; MarkerLink* previous; };
struct MarkerTracking { LevelObject* object; AnimObject* marker; bool flag; };
struct MarkerNode : MarkerLink { MarkerTracking data; };
struct MarkerIterator {
    MarkerLink* node;
    explicit MarkerIterator(MarkerLink* x) : node(x) {}
    MarkerIterator(const MarkerIterator& x) : node(x.node) {}
    MarkerTracking& operator*() const { return static_cast<MarkerNode*>(node)->data; }
    MarkerIterator& operator++() { node = node->next; return *this; }
    bool operator!=(MarkerIterator y) const { return node != y.node; }
};
struct MarkerList {
    MarkerLink head;
    MarkerIterator begin() { return MarkerIterator(head.next); }
    MarkerIterator end() { return MarkerIterator(&head); }
};
struct MarkerMiniMapFields { unsigned char unknown0[60]; MarkerList trackedObjects; };

#if defined(__APPLE__)
extern "C" {
// Placeholders: 0xdb4e0 turns a world position into a point on the scaled map,
// 0x65420 advances the map markers, 0x4ee034 is the elapsed time they take.
irr::core::position2d<int> unknowndb4e0(const irr::core::vector3d<float>&, const irr::core::rect<float>&, const irr::core::dimension2d<int>&);
bool _ZNK3irr4core4rectIiE13isPointInsideERKNS0_10position2dIiEE(const irr::core::rect<int>*, const irr::core::position2d<int>&);
void _ZN7MiniMap12unknown65420Ed(MiniMap*, double);
extern int unknown4ee034;
}
// iPad (0x91888).
void MenuManager::updateMarkers()
{
    PlayerTest* player = PlayerTest::GetPlayer();
    irr::core::vector3d<float> position = player->GetPosition();
    Vehicle* vehicle = player->getVehicle();
    if (vehicle)
        position = vehicle->GetPosition();
    const irr::core::rect<float> bounds = reinterpret_cast<MarkerMapFields*>(Map::getInstance())->bounds;
    irr::core::dimension2d<int> size;
    Map::getInstance()->getScaledSize(size);
    const irr::core::position2d<int> pos = unknowndb4e0(position, bounds, size);
    if (_ZNK3irr4core4rectIiE13isPointInsideERKNS0_10position2dIiEE(reinterpret_cast<const irr::core::rect<int>*>(&unknown12), pos)) {
        const int y = pos.Y - unknown16;
        // The unsigned operand keeps the sum ahead of the difference.
        const int x = static_cast<int>(static_cast<unsigned>(*reinterpret_cast<const int*>(unknown28)) + pos.X) - unknown12;
        MarkerTargetFields* marker = reinterpret_cast<MarkerTargetFields*>(TargetMarker::getInstance());
        marker->offsetX = x;
        marker->offsetY = y;
        TargetMarker::getInstance()->setEnabled(true);
    } else {
        TargetMarker::getInstance()->setEnabled(false);
    }
    CHudManager* hud = Application::GetInstance()->GetHudManager();
    const int elapsed = unknown4ee034;
    if (hud->minimap)
        _ZN7MiniMap12unknown65420Ed(hud->minimap, elapsed);
}
#else
void MenuManager::updateMarkers()
{
    MarkerManagerFields& fields = *reinterpret_cast<MarkerManagerFields*>(this);
    PlayerTest* player = PlayerTest::GetPlayer();
    const irr::core::vector3d<float> position = player->GetPosition();
    float playerX = position.X;
    float playerY = position.Y;
    Vehicle* vehicle = player->getVehicle();
    if (vehicle) {
        const irr::core::vector3d<float> vehiclePosition = vehicle->GetPosition();
        playerX = vehiclePosition.X;
        playerY = vehiclePosition.Y;
    }
    MarkerMapFields* map = reinterpret_cast<MarkerMapFields*>(Map::getInstance());
    const irr::core::rect<float> bounds = map->bounds;
    const float relativeX = (playerX - bounds.UpperLeftCorner.X) / (bounds.LowerRightCorner.X - bounds.UpperLeftCorner.X);
    const float relativeY = (-playerY - bounds.UpperLeftCorner.Y) / (bounds.LowerRightCorner.Y - bounds.UpperLeftCorner.Y);
    irr::core::dimension2d<int> size;
    Map::getInstance()->getScaledSize(size);
    const irr::core::position2d<int> pos(static_cast<int>(static_cast<float>(size.Width) * relativeX),
                                         static_cast<int>(static_cast<float>(size.Height) * relativeY));
    if (pos.X >= fields.left && pos.Y >= fields.top && pos.X <= fields.right && pos.Y <= fields.bottom) {
        const int offset = fields.mapScreenX - fields.left;
        const int top = fields.top;
        MarkerTargetFields* marker = reinterpret_cast<MarkerTargetFields*>(TargetMarker::getInstance());
        marker->offsetX = offset;
        marker->offsetY = pos.Y - top;
        marker->offsetX += pos.X;
        TargetMarker::getInstance()->setEnabled(true);
    } else {
        TargetMarker::getInstance()->setEnabled(false);
    }
    MarkerMiniMapFields* minimap = reinterpret_cast<MarkerMiniMapFields*>(Application::GetInstance()->GetHudManager()->minimap);
    for (MarkerIterator it = minimap->trackedObjects.begin(); it != minimap->trackedObjects.end(); ++it) {
        if ((*it).flag)
            (*it).marker->UpdateFrame();
    }
}
#endif

struct ZoomFields {
    void* vtable;
#if defined(__APPLE__)
    void* menuFX;
#endif
    int width, height, left, top, right, bottom, panel;
    float zoom, maximum, minimum;
#if defined(__APPLE__)
    // The iPad also keeps where a touch started and how far it moved (squared).
    int unknown30, startX, startY, previousX, previousY, movedSquared, previousDistance, mode;
#else
    int unknown44, previousX, previousY, previousDistance, mode;
#endif
    float step;
};
struct ScrollMapFields {
    void* vtable;
    int width;
    int height;
    int left;
    int top;
    int right;
    int bottom;
    unsigned char unknown28[20];
    int previousX;
    int previousY;
};
struct ScrollMapClip {
    unsigned char unknown0[28];
    irr::core::rect<int> clip;
};
#if defined(__APPLE__)
// The iPad's std::list<Point2D<short> > (libstdc++), which keeps the points by
// value. The members retail has out of line are noinline (0x9256c-0x92668).
struct MapPointNode : std::_List_node_base {
    Point2D<short> value;
};
struct MapPointAllocator {
    __attribute__((noinline)) MapPointNode* allocate(unsigned long count, const void* = 0)
    {
        if (count > static_cast<unsigned long>(-1) / sizeof(MapPointNode))
            std::__throw_bad_alloc();
        return static_cast<MapPointNode*>(::operator new(count * sizeof(MapPointNode)));
    }
    void destroy(Point2D<short>* value) { value->~Point2D(); }
};
struct MapPointImpl : MapPointAllocator {
    std::_List_node_base node;
    MapPointImpl() : MapPointAllocator(), node() {}
};
__attribute__((noinline)) inline unsigned int mapPointDistance(const std::_List_node_base* first, const std::_List_node_base* last)
{
    unsigned int count = 0;
    for (; last != first; first = first->_M_next)
        ++count;
    return count;
}
struct MapPoints {
    MapPointImpl impl;

    MapPoints() : impl()
    {
        impl.node._M_next = &impl.node;
        impl.node._M_prev = &impl.node;
    }
    ~MapPoints() { clear(); }
    __attribute__((noinline)) void clear()
    {
        MapPointNode* current = static_cast<MapPointNode*>(impl.node._M_next);
        while (current != &impl.node) {
            MapPointNode* node = current;
            current = static_cast<MapPointNode*>(current->_M_next);
            impl.destroy(&node->value);
            ::operator delete(node);
        }
    }
    __attribute__((noinline)) unsigned int size() const { return mapPointDistance(impl.node._M_next, &impl.node); }
    __attribute__((noinline)) MapPointNode* createNode(const Point2D<short>& value)
    {
        MapPointNode* node = impl.allocate(1);
        // The library's placement new is throw(): it tests the address.
        Point2D<short>* data = &node->value;
        if (data != 0)
            new (data) Point2D<short>(value);
        return node;
    }
    __attribute__((noinline)) void push_back(const Point2D<short>& value) { createNode(value)->hook(&impl.node); }
    const Point2D<short>& front() const { return static_cast<const MapPointNode*>(impl.node._M_next)->value; }
    const Point2D<short>& back() const { return static_cast<const MapPointNode*>(impl.node._M_prev)->value; }
};
// iPad (0x91b48).
extern "C" void _ZN11MenuManager10_scrollMapERKSt4listI7Point2DIsESaIS2_EE(MenuManager* self, const MapPoints& points)
{
    ZoomFields& f = *reinterpret_cast<ZoomFields*>(self);
    const Point2D<short>& point = points.front();
    int y, x;
    x = point.x;
    y = point.y;
    int dx = f.previousX - x;
    int dy = f.previousY - y;
    irr::core::dimension2d<int> size;
    Map::getInstance()->getScaledSize(size);
    f.left += dx;
    f.right += dx;
    f.top += dy;
    f.bottom += dy;
    if (f.left + dx <= 0) {
        f.left = 0;
        f.right = f.width;
    } else if (f.right + dx >= size.Width) {
        f.left = size.Width - f.width;
        f.right = size.Width;
    }
    if (f.top + dy <= 0) {
        f.top = 0;
        f.bottom = f.height;
    } else if (f.bottom + dy >= size.Height) {
        f.bottom = size.Height;
        f.top = size.Height - f.height;
    }
    ScrollMapClip* map = reinterpret_cast<ScrollMapClip*>(Map::getInstance());
    map->clip.UpperLeftCorner.X = f.left;
    map->clip.UpperLeftCorner.Y = f.top;
    map->clip.LowerRightCorner.X = f.right;
    map->clip.LowerRightCorner.Y = f.bottom;
    f.previousX = x;
    f.previousY = y;
}
#else
extern "C" void _ZN11MenuManager10_scrollMapERKSt4listIP7Point2DIsESaIS3_EE(MenuManager* self, const MapPointList& points)
{
    ScrollMapFields& f = *reinterpret_cast<ScrollMapFields*>(self);
    const Point2D<short>* point = *points.begin();
    int y, x;
    x = point->x;
    y = point->y;
    int dx = f.previousX - x;
    int dy = f.previousY - y;
    irr::core::dimension2d<int> size;
    Map::getInstance()->getScaledSize(size);
    f.left += dx;
    f.right += dx;
    f.top += dy;
    f.bottom += dy;
    if (f.left + dx <= 0) {
        f.left = 0;
        f.right = f.width;
    } else if (f.right + dx >= size.Width) {
        f.left = size.Width - f.width;
        f.right = size.Width;
    }
    if (f.top + dy <= 0) {
        f.top = 0;
        f.bottom = f.height;
    } else if (f.bottom + dy >= size.Height) {
        f.bottom = size.Height;
        f.top = size.Height - f.height;
    }
    ScrollMapClip* map = reinterpret_cast<ScrollMapClip*>(Map::getInstance());
    map->clip.UpperLeftCorner.X = f.left;
    map->clip.UpperLeftCorner.Y = f.top;
    map->clip.LowerRightCorner.X = f.right;
    map->clip.LowerRightCorner.Y = f.bottom;
    f.previousX = x;
    f.previousY = y;
}
#endif

#include "../core/Material.h"
struct ZoomMapFields {
    irr::video::ITexture* texture;
    float rotation, scale, offsetX, offsetY;
    int screenX, screenY, left, top, right, bottom;
};
#if defined(__APPLE__)
// iPad (0x91c68).
extern "C" void _ZN11MenuManager8_zoomMapERKSt4listI7Point2DIsESaIS2_EE(MenuManager* manager, const MapPoints& points)
{
    ZoomFields& m = *reinterpret_cast<ZoomFields*>(manager);
    const Point2D<short>& first = points.front();
    const Point2D<short>& last = points.back();
    const double x = first.x - last.x;
    const double y = first.y - last.y;
    int distance = static_cast<int>(__builtin_sqrt(x * x + y * y));
    int delta = distance - m.previousDistance;
    if (delta < 0) delta = -delta;
    float old = m.zoom;
    if (distance < m.previousDistance) {
        m.zoom += delta * m.step;
        if (m.zoom >= m.maximum) m.zoom = m.maximum;
    } else if (distance > m.previousDistance) {
        m.zoom -= delta * m.step;
        if (m.zoom <= m.minimum) m.zoom = m.minimum;
    }
    m.previousDistance = distance;
    if (m.zoom != old) {
        const irr::core::dimension2d<int>& size = reinterpret_cast<ZoomMapFields*>(Map::getInstance())->texture->getSize();
        int halfWidth = m.width / 2;
        float textureWidth = size.Width;
        float oldInverse = 1.0f / old;
        float textureHeight = size.Height;
        float inverse = 1.0f / m.zoom;
        int scaledWidth = textureWidth * inverse;
        int scaledHeight = textureHeight * inverse;
        int centerY = static_cast<int>(static_cast<float>(scaledHeight) * (static_cast<float>(m.height / 2 + m.top) / (oldInverse * textureHeight)));
        int centerX = static_cast<int>(static_cast<float>(scaledWidth) * (static_cast<float>(halfWidth + m.left) / (textureWidth * oldInverse)));
        m.left = centerX - halfWidth;
        m.top = centerY - m.height / 2;
        m.right = m.left + m.width;
        m.bottom = m.top + m.height;
        if (m.left <= 0) { m.left = 0; m.right = m.width; }
        else if (static_cast<int>(textureWidth * (1.0f / m.zoom)) <= m.right) { m.left = scaledWidth - m.width; m.right = scaledWidth; }
        if (m.top <= 0) { m.top = 0; m.bottom = m.height; }
        else if (m.bottom >= scaledHeight) { m.top = scaledHeight - m.height; m.bottom = scaledHeight; }
        ZoomMapFields* map = reinterpret_cast<ZoomMapFields*>(Map::getInstance());
        map->left = m.left; map->top = m.top; map->right = m.right; map->bottom = m.bottom;
    }
    reinterpret_cast<ZoomMapFields*>(Map::getInstance())->scale = m.zoom;
}
#else
extern "C" void _ZN11MenuManager8_zoomMapERKSt4listIP7Point2DIsESaIS3_EE(MenuManager* manager, const MapPointList& points)
{
    ZoomFields& m = *reinterpret_cast<ZoomFields*>(manager);
    Point2D<short>* first = *points.begin();
    MapPointList::const_iterator tail = points.end();
    tail._M_decr();
    Point2D<short>* last = *tail;
    float y = first->y - last->y;
    float x = first->x - last->x;
    int distance = static_cast<int>(sqrtf(x * x + y * y));
    int delta = distance - m.previousDistance;
    if (delta < 0) delta = -delta;
    float old = m.zoom;
    if (distance < m.previousDistance) {
        m.zoom += delta * m.step;
        if (m.zoom >= m.maximum) m.zoom = m.maximum;
    } else if (distance > m.previousDistance) {
        m.zoom -= delta * m.step;
        if (m.zoom <= m.minimum) m.zoom = m.minimum;
    }
    m.previousDistance = distance;
    if (m.zoom != old) {
        const irr::core::dimension2d<int>& size = reinterpret_cast<ZoomMapFields*>(Map::getInstance())->texture->getSize();
        int halfWidth = m.width / 2;
        float textureWidth = size.Width;
        float oldInverse = 1.0f / old;
        float textureHeight = size.Height;
        float inverse = 1.0f / m.zoom;
        int scaledWidth = textureWidth * inverse;
        int scaledHeight = textureHeight * inverse;
        int centerY = static_cast<int>(static_cast<float>(scaledHeight) * (static_cast<float>(m.height / 2 + m.top) / (oldInverse * textureHeight)));
        int centerX = static_cast<int>(static_cast<float>(scaledWidth) * (static_cast<float>(halfWidth + m.left) / (textureWidth * oldInverse)));
        m.left = centerX - halfWidth;
        m.top = centerY - m.height / 2;
        m.right = m.left + m.width;
        m.bottom = m.top + m.height;
        if (m.left <= 0) { m.left = 0; m.right = m.width; }
        else if (static_cast<int>(textureWidth * (1.0f / m.zoom)) <= m.right) { m.left = scaledWidth - m.width; m.right = scaledWidth; }
        if (m.top <= 0) { m.top = 0; m.bottom = m.height; }
        else if (m.bottom >= scaledHeight) { m.top = scaledHeight - m.height; m.bottom = scaledHeight; }
        ZoomMapFields* map = reinterpret_cast<ZoomMapFields*>(Map::getInstance());
        map->left = m.left; map->top = m.top; map->right = m.right; map->bottom = m.bottom;
    }
    reinterpret_cast<ZoomMapFields*>(Map::getInstance())->scale = m.zoom;
}
#endif

#if defined(__APPLE__)
#include "../core/Geometry.h"
#include "../core/Vector3.h"
extern "C" {
// Placeholders: the screen size over 1024x768 (0x1f11c), and whether an object
// is on the map's tracking list (0x64d08).
void _ZNK11Application12unknown1f11cERfS0_(const Application*, float&, float&);
bool _ZNK7MiniMap12unknown64d08EPK11LevelObject(const MiniMap*, const LevelObject*);
bool _ZNK3irr4core4rectIiE13isPointInsideERKNS0_10position2dIiEE(const irr::core::rect<int>*, const irr::core::position2d<int>&);
}

namespace {
// Fields of the two on-screen widgets the tap areas follow.
struct MapButtonWidget {
    unsigned char unknown0[18];
    bool unknown12;
    int unknown14;
};
// The object the map marks where it was tapped (+0x1e8): its position.
struct MapTapTarget {
    unsigned char unknown0[72];
    irr::core::vector3d<float> position;
};
}

irr::core::rect<int> MenuManager::unknown8f27c() const
{
    const MapButtonWidget* widget = reinterpret_cast<const MapButtonWidget*>(widgets.elements[2]);
    if (widget->unknown12 || reinterpret_cast<const int*>(Application::GetInstance())[28] - 10 < reinterpret_cast<const MapButtonWidget*>(widgets.elements[2])->unknown14)
        return irr::core::rect<int>(567, 17, 1004, 153);
    return irr::core::rect<int>(777, 23, 996, 76);
}

irr::core::rect<int> MenuManager::unknown8f308() const
{
    const MapButtonWidget* widget = reinterpret_cast<const MapButtonWidget*>(widgets.elements[4]);
    if (widget->unknown12 || reinterpret_cast<const int*>(Application::GetInstance())[28] - 10 < reinterpret_cast<const MapButtonWidget*>(widgets.elements[4])->unknown14)
        return irr::core::rect<int>(769, 240, 1007, 617);
    return irr::core::rect<int>(780, 567, 999, 620);
}

irr::core::vector3d<float> MenuManager::unknown91630(int x, int y) const
{
    irr::core::dimension2d<int> size;
    Map::getInstance()->getScaledSize(size);
    const irr::core::rect<float>& bounds = reinterpret_cast<const MarkerMapFields*>(Map::getInstance())->bounds;
    const float centerY = (bounds.UpperLeftCorner.Y + bounds.LowerRightCorner.Y) * 0.5f;
    const float worldX = bounds.UpperLeftCorner.X + (bounds.LowerRightCorner.X - bounds.UpperLeftCorner.X) * (static_cast<float>(x + unknown12) / size.Width);
    const float worldY = bounds.UpperLeftCorner.Y + (bounds.LowerRightCorner.Y - bounds.UpperLeftCorner.Y) * (static_cast<float>(y + unknown16) / size.Height);
    return irr::core::vector3d<float>(worldX, 2.0f * centerY - worldY, 0.0f);
}

// iPad (0x920c8): a short tap marks a place on the map, one finger scrolls and
// two fingers zoom.
namespace {
inline bool mapAreaContains(const irr::core::rect<int>& area, const irr::core::position2d<int>& point)
{
    return _ZNK3irr4core4rectIiE13isPointInsideERKNS0_10position2dIiEE(&area, point);
}

inline float mapTapDistance(const irr::core::vector3d<float>& a, const irr::core::vector3d<float>& b)
{
    return (a - b).getLength();
}
}

void MenuManager::updateMap(int elapsed)
{
    ZoomFields& m = *reinterpret_cast<ZoomFields*>(this);
    TouchScreenBase* touch = Application::GetInstance()->GetTouchScreen();
    const TouchIDList ids = touch->getTouchIDList();
    MapPoints points;
    for (TouchIDList::const_iterator i = ids.begin(); i != ids.end(); ++i) {
        float scaleX, scaleY;
        _ZNK11Application12unknown1f11cERfS0_(Application::GetInstance(), scaleX, scaleY);
        const Point2D<short>* first = touch->getFirstTouchPoint(*i);
        if (first->x > m.panel && first->x < m.width * scaleX + m.panel
            && first->y > 0 && first->y < m.height * scaleY)
        {
            const Point2D<short> point(static_cast<short>(touch->getTouchPoint(*i)->x / scaleX),
                                       static_cast<short>(touch->getTouchPoint(*i)->y / scaleY));
            points.push_back(point);
        }
    }
    const int count = points.size();
    const int previousMode = m.mode;
    if (count != previousMode) {
        m.mode = points.size();
        if (m.mode == 1 && previousMode == 0) {
            const int x = points.front().x;
            const int y = points.front().y;
            m.startX = x;
            m.startY = y;
            m.movedSquared = 0;
        }
        if (m.mode == 0 && previousMode == 1 && m.movedSquared <= 255 && elapsed < -500) {
            const irr::core::vector3d<float> world = unknown91630(m.startX, m.startY);
            if (!mapAreaContains(MenuManager::getInstance()->unknown8f308(), irr::core::position2d<int>(m.startX, m.startY))) {
                if (!mapAreaContains(MenuManager::getInstance()->unknown8f27c(), irr::core::position2d<int>(m.startX, m.startY))) {
                    if (!(!_ZNK7MiniMap12unknown64d08EPK11LevelObject(Application::GetInstance()->GetHudManager()->minimap, reinterpret_cast<LevelObject*>(ipadUnknown1e8)) || !(mapTapDistance(world, reinterpret_cast<MapTapTarget*>(ipadUnknown1e8)->position) < 2000.0f))) {
                        CHudManager* hud = Application::GetInstance()->GetHudManager();
                        LevelObject* target = reinterpret_cast<LevelObject*>(ipadUnknown1e8);
                        if (hud->minimap)
                            hud->minimap->deregisterForMapTracking(target);
                    } else {
                        CHudManager* hud = Application::GetInstance()->GetHudManager();
                        LevelObject* target = reinterpret_cast<LevelObject*>(ipadUnknown1e8);
                        if (hud->minimap)
                            hud->minimap->registerForMapTracking(target, true);
                        reinterpret_cast<MapTapTarget*>(ipadUnknown1e8)->position = world;
                    }
                }
            }
        }
        if (m.mode == 1) {
            const int x = points.front().x;
            const int y = points.front().y;
            m.previousX = x;
            m.previousY = y;
        } else if (m.mode == 2) {
            const double x = points.front().x - points.back().x;
            const double y = points.front().y - points.back().y;
            m.previousDistance = static_cast<int>(__builtin_sqrt(x * x + y * y));
        }
    } else if (previousMode == 1) {
        _ZN11MenuManager10_scrollMapERKSt4listI7Point2DIsESaIS2_EE(this, points);
        const int x = m.previousX - m.startX;
        const int y = m.previousY - m.startY;
        m.movedSquared = x * x + y * y;
    } else if (previousMode == 2) {
        _ZN11MenuManager8_zoomMapERKSt4listI7Point2DIsESaIS2_EE(this, points);
    }
}
#endif

#include "../core/Geometry.h"
extern "C" float acosf(float);
extern "C" double sqrt(double) __attribute__((const));
struct InitMapPoint { float X, Y; };
extern "C" void _ZN11MenuManager19_positionMapOnPointERN3irr4core8vector2dIfEE(MenuManager*, InitMapPoint&);
struct InitMapMarker { unsigned char unknown0[12]; float angle; };
#if defined(__APPLE__)
// iPad (0x91eb4): the map fills the 1024x768 screen.
void MenuManager::initMap()
{
    ZoomFields& m = *reinterpret_cast<ZoomFields*>(this);
    int height, width;
    Application::GetInstance()->GetScreenDimensions(width, height);
    m.width = 1024;
    m.height = 768;
    m.panel = 0;
    m.maximum = static_cast<float>(reinterpret_cast<ZoomMapFields*>(Map::getInstance())->texture->getSize().Width) / m.width;
    reinterpret_cast<ZoomMapFields*>(Map::getInstance())->rotation = 0.0f;
    int panel = m.panel;
    ZoomMapFields* map = reinterpret_cast<ZoomMapFields*>(Map::getInstance());
    map->screenX = panel;
    map->screenY = 0;
    PlayerTest* player = PlayerTest::GetPlayer();
    irr::core::vector3d<float> position = player->GetPosition();
    Vehicle* vehicle = player->getVehicle();
    if (vehicle)
        position = vehicle->GetPosition();
    InitMapPoint point;
    point.X = position.X;
    point.Y = position.Y;
    _ZN11MenuManager19_positionMapOnPointERN3irr4core8vector2dIfEE(this, point);
    irr::core::vector3d<float> front = player->GetFront();
    if (vehicle)
        front = vehicle->GetFront();
    float angle = acosf(irr::core::clamp(front.dotProduct(irr::core::vector3d<float>(0.0f, 1.0f, 0.0f)) / front.getLength(), -1.0f, 1.0f));
    if (!(front.X > 0.0f))
        angle = -angle;
    reinterpret_cast<InitMapMarker*>(TargetMarker::getInstance())->angle = angle;
}
#else
void MenuManager::initMap()
{
    ZoomFields& m = *reinterpret_cast<ZoomFields*>(this);
    int height, width;
    Application::GetInstance()->GetScreenDimensions(width, height);
    m.width = height;
    m.height = height;
    m.panel = width - height;
    m.maximum = static_cast<float>(reinterpret_cast<ZoomMapFields*>(Map::getInstance())->texture->getSize().Width) / m.width;
    reinterpret_cast<ZoomMapFields*>(Map::getInstance())->rotation = 0.0f;
    int panel = m.panel;
    ZoomMapFields* map = reinterpret_cast<ZoomMapFields*>(Map::getInstance());
    map->screenX = panel;
    map->screenY = 0;
    PlayerTest* player = PlayerTest::GetPlayer();
    irr::core::vector3d<float> position = player->GetPosition();
    Vehicle* vehicle = player->getVehicle();
    if (vehicle)
        position = vehicle->GetPosition();
    InitMapPoint point = { position.X, position.Y };
    _ZN11MenuManager19_positionMapOnPointERN3irr4core8vector2dIfEE(this, point);
    irr::core::vector3d<float> front;
    const irr::core::vector3d<float> playerFront = player->GetFront();
    front.X = playerFront.X;
    front.Z = playerFront.Z;
    front.Y = playerFront.Y;
    if (vehicle)
        front = vehicle->GetFront();
    float dot = front.dotProduct(irr::core::vector3d<float>(0.0f, 1.0f, 0.0f));
    float length = front.getLength();
    float cosine = dot / length;
    float angle = acosf(irr::core::clamp(cosine, -1.0f, 1.0f));
    if (!(front.X > 0.0f))
        angle = -angle;
    reinterpret_cast<InitMapMarker*>(TargetMarker::getInstance())->angle = angle;
}
#endif

namespace {
struct PositionMapFields {
    irr::video::ITexture* texture;
    float rotation, scale, offsetX, offsetY;
    int screenX, screenY, left, top, right, bottom;
    float minX, minY, maxX, maxY;
};
struct PositionMapSize { int width, height; };
}

#if defined(__APPLE__)
// iPad (0x91708).
extern "C" void _ZN11MenuManager19_positionMapOnPointERN3irr4core8vector2dIfEE(MenuManager* manager, InitMapPoint& point)
{
    ZoomFields& m = *reinterpret_cast<ZoomFields*>(manager);
    const irr::core::rect<float> bounds = *reinterpret_cast<const irr::core::rect<float>*>(&reinterpret_cast<PositionMapFields*>(Map::getInstance())->minX);
    const irr::core::position2d<float> n((point.X - bounds.UpperLeftCorner.X) / (bounds.LowerRightCorner.X - bounds.UpperLeftCorner.X), (-point.Y - bounds.UpperLeftCorner.Y) / (bounds.LowerRightCorner.Y - bounds.UpperLeftCorner.Y));
    const irr::core::dimension2d<int> size = reinterpret_cast<PositionMapFields*>(Map::getInstance())->texture->getSize();
    int left = static_cast<int>(n.X * size.Width) - m.width / 2;
    int top = static_cast<int>(n.Y * size.Height) - m.height / 2;
    if (left < 0) left = 0;
    else if (left + m.width > size.Width) left = size.Width - m.width;
    if (top < 0) top = 0;
    else if (top + m.height > size.Height) top = size.Height - m.height;
    m.left = left;
    m.top = top;
    m.right = left + m.width;
    m.bottom = top + m.height;
    m.zoom = 1.0f;
    if (reinterpret_cast<const int*>(Map::getInstance())[19] == 1)
        m.zoom = 0.5f; // the double-size map
    reinterpret_cast<PositionMapFields*>(Map::getInstance())->scale = m.zoom;
    PositionMapFields* offsets = reinterpret_cast<PositionMapFields*>(Map::getInstance());
    offsets->offsetX = 0.0f;
    offsets->offsetY = 0.0f;
    PositionMapFields* viewport = reinterpret_cast<PositionMapFields*>(Map::getInstance());
    viewport->left = m.left;
    viewport->top = m.top;
    viewport->right = m.right;
    viewport->bottom = m.bottom;
}
#else
extern "C" void _ZN11MenuManager19_positionMapOnPointERN3irr4core8vector2dIfEE(MenuManager* manager, InitMapPoint& point)
{
    ZoomFields& m = *reinterpret_cast<ZoomFields*>(manager);
    PositionMapFields* map = reinterpret_cast<PositionMapFields*>(Map::getInstance());
    float minX = map->minX;
    float minY = map->minY;
    float normalizedX = map->maxX;
    float maxY = map->maxY;
    normalizedX -= minX;
    normalizedX = (point.X - minX) / normalizedX;
    float yDifference = -point.Y - minY;
    const irr::core::dimension2d<int>& sizeRef = reinterpret_cast<PositionMapFields*>(Map::getInstance())->texture->getSize();
    const irr::core::dimension2d<int> size = sizeRef;
    float width = size.Width;
    int left = static_cast<int>(normalizedX * width);
    int top = reinterpret_cast<const PositionMapSize*>(&sizeRef)->height;
    float scaledY = (yDifference / (maxY - minY)) * top;
    const int viewWidth = m.width;
    const int viewHeight = m.height;
    left -= viewWidth / 2;
    top = static_cast<int>(scaledY);
    int y = top - viewHeight / 2;
    if (left < 0) left = 0;
    else if (left + m.width > size.Width) left = size.Width - m.width;
    if (y < 0) y = 0;
    else if (y + m.height > size.Height) y = size.Height - m.width;
    m.left = left;
    m.top = y;
    m.right = left + m.width;
    m.bottom = y + m.height;
    m.zoom = 1.0f;
    reinterpret_cast<PositionMapFields*>(Map::getInstance())->scale = m.zoom;
    PositionMapFields* offsets = reinterpret_cast<PositionMapFields*>(Map::getInstance());
    offsets->offsetX = 0.0f;
    offsets->offsetY = 0.0f;
    PositionMapFields* viewport = reinterpret_cast<PositionMapFields*>(Map::getInstance());
    viewport->left = m.left;
    viewport->top = m.top;
    viewport->right = m.right;
    viewport->bottom = m.bottom;
}
#endif

#endif
