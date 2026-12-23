#ifndef WCH_UI_MENU_MANAGER_MAP_DRAW_H
#define WCH_UI_MENU_MANAGER_MAP_DRAW_H

// MenuManager::_drawMap.
// Retail keeps the map code in a unit of its own on the iPad (0x91630-0x92668,
// MenuManager_Map.cpp). Android built it inside MenuManager.cpp, which includes
// this file where the code stood.

#include "../missions/WantedLevelManager.h"
#include "../hud/CHudManager.h"
#include "../hud/MiniMap.h"
#include "../core/Vector3.h"
#include "../core/Rect.h"
#include "../characters/AnimObject.h"
#include "../meta/Item.h"
#include "Shop.h"

struct DrawMapBoundsView {
    unsigned char unknown0[44];
    float minX, minY, maxX, maxY;
};
struct DrawMapTrackingLink {
    DrawMapTrackingLink* next;
    DrawMapTrackingLink* previous;
};
struct DrawMapTrackingNode : DrawMapTrackingLink {
    LevelObject* object;
    AnimObject* marker;
};
struct DrawMapMiniMapView {
#if defined(__APPLE__)
    unsigned char unknown0[140];
#else
    unsigned char unknown0[60];
#endif
    DrawMapTrackingLink trackedObjects;
};
struct DrawMapItemView {
#if defined(__APPLE__)
    unsigned char unknown0[108];
#else
    unsigned char unknown0[88];
#endif
    int itemType;
};
struct MenuManagerViewportFields {
#if defined(__APPLE__)
    unsigned char unknown0[16];
#else
    unsigned char unknown0[12];
#endif
    int left;
    int top;
    int right;
    int bottom;
    int offsetX;
};

#if defined(__APPLE__)
extern "C" {
irr::core::position2d<int> unknowndb4e0(const irr::core::vector3d<float>&, const irr::core::rect<float>&, const irr::core::dimension2d<int>&);
bool _ZNK3irr4core4rectIiE13isPointInsideERKNS0_10position2dIiEE(const irr::core::rect<int>*, const irr::core::position2d<int>&);
}
struct DrawMapBounds {
    unsigned char unknown0[44];
    irr::core::rect<float> bounds;
};
struct DrawMapIterator {
    DrawMapTrackingLink* node;
    explicit DrawMapIterator(DrawMapTrackingLink* x) : node(x) {}
    DrawMapTrackingNode& operator*() const { return *static_cast<DrawMapTrackingNode*>(node); }
    DrawMapIterator& operator++() { node = node->next; return *this; }
    bool operator!=(const DrawMapIterator& y) const { return node != y.node; }
};
// iPad (0x919d8).
extern "C" void _ZNK11MenuManager8_drawMapEv(const MenuManager* self)
{
    const MenuManagerViewportFields& view = *reinterpret_cast<const MenuManagerViewportFields*>(self);
    const irr::core::rect<float> bounds = reinterpret_cast<const DrawMapBounds*>(Map::getInstance())->bounds;
    irr::core::dimension2d<int> size;
    Map::getInstance()->getScaledSize(size);
    DrawMapMiniMapView* minimap = reinterpret_cast<DrawMapMiniMapView*>(Application::GetInstance()->GetHudManager()->minimap);
    for (DrawMapIterator it(minimap->trackedObjects.next); static_cast<void*>(it.node) != &minimap->trackedObjects; ++it) {
        LevelObject* object = (*it).object;
        const int type = LevelObject::s_type[object->getObjectType()];
        if (type == 13) {
            if (!static_cast<Shop*>(object)->unlocked())
                continue;
        } else if (type == 15 && reinterpret_cast<const DrawMapItemView*>(object)->itemType == 3) {
            if (WantedLevelManager::getInstance()->unknown8 <= 0 || !static_cast<Item*>(object)->unlocked())
                continue;
        }
        const irr::core::position2d<int> point = unknowndb4e0(object->GetPosition(), bounds, size);
        if (_ZNK3irr4core4rectIiE13isPointInsideERKNS0_10position2dIiEE(reinterpret_cast<const irr::core::rect<int>*>(&view.left), point)) {
            AnimObject* marker = (*it).marker;
            int x = view.offsetX;
            x += point.X;
            marker->SetPosition(x - view.left, point.Y - view.top, 0);
            marker->Draw();
        }
    }
    TargetMarker::getInstance()->draw();
}
#else
extern "C" void _ZNK11MenuManager8_drawMapEv(const MenuManager* self)
{
    const MenuManagerViewportFields& view = *reinterpret_cast<const MenuManagerViewportFields*>(self);
    const DrawMapBoundsView* map=reinterpret_cast<const DrawMapBoundsView*>(Map::getInstance());
    const irr::core::rect<float> bounds(map->minX,map->minY,map->maxX,map->maxY);
    irr::core::dimension2d<int> size;
    Map::getInstance()->getScaledSize(size);
    const DrawMapMiniMapView* minimap=reinterpret_cast<const DrawMapMiniMapView*>(Application::GetInstance()->GetHudManager()->minimap);
    DrawMapTrackingLink* link=minimap->trackedObjects.next;
    while (link!=&minimap->trackedObjects) {
        DrawMapTrackingNode* node=static_cast<DrawMapTrackingNode*>(link);
        LevelObject* object=node->object;
        const int type=LevelObject::s_type[object->getObjectType()];
        if(type==13) {
            if(!static_cast<Shop*>(object)->unlocked()) { link=link->next; continue; }
        } else if(type==15 && reinterpret_cast<const DrawMapItemView*>(object)->itemType==3) {
            if(WantedLevelManager::getInstance()->unknown8<=0 || !static_cast<Item*>(object)->unlocked()) { link=link->next; continue; }
        }
        const irr::core::vector3d<float> position=object->GetPosition();
        const irr::core::position2d<int> point(static_cast<int>(size.Width*((position.X-bounds.UpperLeftCorner.X)/(bounds.LowerRightCorner.X-bounds.UpperLeftCorner.X))),
                                               static_cast<int>(size.Height*((-position.Y-bounds.UpperLeftCorner.Y)/(bounds.LowerRightCorner.Y-bounds.UpperLeftCorner.Y))));
        if (__builtin_expect(view.left <= point.X && view.top <= point.Y && view.right >= point.X && view.bottom >= point.Y, 1)) {
            AnimObject* marker=node->marker;
            marker->SetPosition(view.offsetX-view.left+point.X,point.Y-view.top,0);
            marker->Draw();
        }
        link=link->next;
    }
    TargetMarker::getInstance()->draw();
}
#endif

#endif
