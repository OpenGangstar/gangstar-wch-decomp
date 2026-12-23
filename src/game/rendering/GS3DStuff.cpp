/*
 * GS3DStuff
 *
 * Original file: GS3DStuff.cpp
 * Area:          rendering
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of GS3DStuff.cpp here, in the order they appear in the library.
 */

#if defined(__APPLE__)
// Unused: keeps the iPad compiler's declaration numbers, which decide operand order.
class StartupDeclarationPad0;
class StartupDeclarationPad1;
class StartupDeclarationPad2;
class StartupDeclarationPad3;
#endif

#if defined(__APPLE__)
#include "../core/IPadBox2D.h" // operand order of array<b2Body*>::reallocate (0x2fbd4)
#endif
#include "../core/Sections.h"
#include "GS3DStuff.h"
#include "../scripting/ScriptManager.h"
#include "../meta/Race.h"
#include "../input/CControlManager.h"
#include "../characters/Character.h"
#include "../world/SceneNodeManager.h"
#include "../hud/MiniMap.h"
#include "../core/CameraManager.h"
#include "../characters/PhysicAttributes.h"
#include "../world/TrailMgr.h"
#include "../combat/WeaponManager.h"
#include "../app/GSLoading.h"
#include "../meta/Item.h"
#include "../ui/Shop.h"
#include "../vehicles/Vehicle.h"
#include "LODSceneNode.h"
#include "../core/IrrlichtDevice.h"
#include "../core/MeshBufferInterfaces.h"
#include "../core/MeshSceneInterfaces.h"
#include "../core/LocalStartupStorage.h"
#include "../core/LocalStartupText.h"
#include "../app/CGameFactory.h"
#include "../world/MapSingleton.h"
#include "../missions/WantedLevelManagerSingleton.h"
#include "CustomBillboardSceneNode.h"
#include "CustomSkyBoxSceneNode.h"
#include "../core/NativeStdio.h"
#include "../core/NativeStrings.h"
#include "../core/PlacementNew.h"
#include "../core/PointerVector.h"
#include "../core/IPadPointerVector.h"
#include "../core/Lock.h"
#include "../app/Application.h"
#include "../persistence/DataStream.h"
#include "../input/TouchScreenBase.h"
#include "../audio/SoundManager.h"
#include "../characters/PlayerTest.h"
#include "../hud/CHudManager.h"
#include "../core/EventManager.h"
#include "../ai/AIManagerSingleton.h"
#include "../core/SafeDelete.h"
#include "../core/PhysicsBodyDef.h"
#include "../core/Geometry.h"
#include "../core/FactoryProducts.h"
#include "../core/VideoDriver.h"
#include "../world/SpawnPoint.h"
#include "../world/GameObjectManager.h"
#include "../world/LevelObject.h"
#include "../world/ResStream.h"
#include "../world/World.h"
#include "../world/WorldDescriptor.h"

// Altered Box2D 2.0.1 b2ShapeDef/b2PolygonDef inline definition excerpt
// (Copyright (c) 2006-2007 Erin Catto, zlib licence), corroborated by retail stores.
enum b2ShapeType { e_unknownShape = -1, e_circleShape, e_polygonShape, e_shapeTypeCount };
class b2ShapeDef {
public:
    b2ShapeDef()
    {
        type = e_unknownShape;
        userData = 0;
        friction = 0.2f;
        restitution = 0.0f;
        density = 0.0f;
        filter.categoryBits = 0x0001;
        filter.maskBits = 0xFFFF;
        filter.groupIndex = 0;
        isSensor = false;
    }
    virtual ~b2ShapeDef() {}
    b2ShapeType type;
    void* userData;
    float friction;
    float restitution;
    float density;
    bool isSensor;
    b2FilterData filter;
};

class b2PolygonDef : public b2ShapeDef {
public:
    b2PolygonDef() { type = e_polygonShape; vertexCount = 0; }
    virtual ~b2PolygonDef() __attribute__((used)) {}
    b2Vec2 vertices[8];
    int vertexCount;
};

#if defined(__APPLE__)
// iPad emits only the inline members it calls, and always expands the small ones.
#define WCH_OCT_USED
#define WCH_OCT_INLINE __attribute__((always_inline))
#else
#define WCH_OCT_USED __attribute__((used))
#define WCH_OCT_INLINE
#endif

class CollisionBodyDef {
public:
    inline CollisionBodyDef() __attribute__((used));
    inline ~CollisionBodyDef();

private:
    friend class OctTreeAABB;
#if defined(__APPLE__)
public:
#endif
    irr::core::array<b2Body*>* bodies;
    irr::core::array<b2BodyDef*>* bodyDefinitions;
    irr::core::array<b2PolygonDef*>* polygonDefinitions;
    bool inQueryResults;
    bool unknown13;
    int references;
};

class OctTreeAABB {
public:
    struct RootNode {
        WCH_OCT_INLINE RootNode() : sceneNode(0), collision(0), spawn(0),
            bounds(irr::core::vector3d<float>(-1.0f, -1.0f, -1.0f))
        {
            bounds.MaxEdge = irr::core::vector3d<float>(1.0f, 1.0f, 1.0f);
        }
        inline ~RootNode();
        irr::scene::ISceneNode* sceneNode;
        CollisionBodyDef* collision;
        SpawnPoint* spawn;
        irr::core::aabbox3d<float> bounds;
    };

    struct OctTreeAABBNode {
        inline OctTreeAABBNode(int& nodeId, int depth, irr::core::array<RootNode*>* roots,
            unsigned int maxDepth, irr::core::aabbox3d<float> bounds) WCH_OCT_USED;
        inline ~OctTreeAABBNode();
        void getPolysIter(const irr::core::aabbox3d<float>& box,
            irr::core::array<CollisionBodyDef*>* collisions, irr::core::array<SpawnPoint*>* spawns,
            irr::core::array<irr::scene::ISceneNode*>* nodes) const __attribute__((weak));
        irr::core::aabbox3d<float> bounds;
        irr::core::array<RootNode*>* roots;
        OctTreeAABBNode* children[8];
        int depth;
    };

#if defined(__APPLE__)
    inline
#endif
    OctTreeAABB(irr::scene::ISceneNode* node, unsigned int maxDepth);
    inline ~OctTreeAABB();
    inline void BuildSpawnPointNodes(irr::core::array<RootNode*>* roots) WCH_OCT_USED;
    inline int CountRenderableNodes(irr::scene::ISceneNode* node) WCH_OCT_USED;
    inline void BuildRootNodes(irr::scene::ISceneNode* node,
        irr::core::array<RootNode*>* roots) WCH_OCT_USED;
    inline void calculatePolys(const irr::core::aabbox3d<float>& box,
        irr::core::array<CollisionBodyDef*>* collisions, irr::core::array<SpawnPoint*>* spawns,
        irr::core::array<irr::scene::ISceneNode*>* nodes) WCH_OCT_USED;
private:
    OctTreeAABBNode* root;
    irr::core::array<RootNode*>* roots;
    int nodeId;
    int nodeCount;
};

#if defined(__APPLE__)
#include "../core/IPadArray.h"
#endif

namespace {
template<class T>
inline __attribute__((always_inline)) void safeDeletePointerArray(irr::core::array<T*>*& array)
{
#if defined(__APPLE__)
    // iPad calls the weak array destructor.
    irr::core::array<T*>* storage = array;
    if (storage) {
        irr::core::arrayDestroy(*storage);
        ::operator delete(storage);
    }
    array = 0;
#else
    irr::core::array<T*>* storage = array;
    if (storage) {
        if (storage->free_when_destroyed)
            ::operator delete(storage->data);
        delete storage;
    }
    array = 0;
#endif
}

template<class T>
inline __attribute__((always_inline)) irr::core::array<T*>* newPointerArray()
{
    irr::core::array<T*>* array = new irr::core::array<T*>;
    array->data = 0;
    array->allocated = 0;
    array->used = 0;
    array->free_when_destroyed = true;
    array->is_sorted = true;
    array->unknown16 = 1;
    return array;
}

template<class T>
inline void clearPointerArray(irr::core::array<T*>& array)
{
#if defined(__APPLE__)
    array.clear();
#else
    ::operator delete(array.data);
    array.data = 0;
    array.used = 0;
    array.allocated = 0;
    array.is_sorted = true;
#endif
}
}

template<> void SafeDelete(irr::core::array<irr::scene::ISceneNode*>*& array) __attribute__((weak));
template<> void SafeDelete(irr::core::array<irr::scene::ISceneNode*>*& array)
{
    safeDeletePointerArray(array);
}

template<> void SafeDelete(irr::core::array<b2PolygonDef*>*& array) __attribute__((weak));
template<> void SafeDelete(irr::core::array<b2PolygonDef*>*& array)
{
    safeDeletePointerArray(array);
}

template<> void SafeDelete(irr::core::array<b2BodyDef*>*& array) __attribute__((weak));
template<> void SafeDelete(irr::core::array<b2BodyDef*>*& array)
{
    safeDeletePointerArray(array);
}

template<> void SafeDelete(irr::core::array<b2Body*>*& array) __attribute__((weak));
template<> void SafeDelete(irr::core::array<b2Body*>*& array)
{
    safeDeletePointerArray(array);
}

template<> void SafeDelete(irr::core::array<CollisionBodyDef*>*& array) __attribute__((weak));
template<> void SafeDelete(irr::core::array<CollisionBodyDef*>*& array)
{
    safeDeletePointerArray(array);
}

namespace {
struct OctTreeQueryFrame {
    const OctTreeAABB::OctTreeAABBNode* node;
    int child;
    int mode;
};

#if defined(__APPLE__)
inline WCH_OCT_INLINE bool nextOctTreeQueryNode(OctTreeQueryFrame (&frames)[10], int& depth,
#else
inline bool nextOctTreeQueryNode(OctTreeQueryFrame* frames, int& depth,
#endif
    const OctTreeAABB::OctTreeAABBNode*& node, int& mode)
{
#if defined(__APPLE__)
    while (depth > 0) {
        --depth;
        if (frames[depth].child <= 6) {
            ++frames[depth].child;
            mode = frames[depth].mode;
            node = frames[depth].node->children[frames[depth].child];
            ++depth;
            if (node)
                return true;
        }
    }
    return false;
#else
    while (depth > 0) {
        OctTreeQueryFrame& frame = frames[--depth];
        if (frame.child <= 6) {
            ++frame.child;
            mode = frame.mode;
            node = frame.node->children[frame.child];
            ++depth;
            if (node)
                return true;
        }
    }
    return false;
#endif
}

// Copy of nextOctTreeQueryNode used at one call site only (keeps the
// aliased-vop count below alias grouping, which would block the store sink).
inline bool nextOctTreeQueryNodeHinted(OctTreeQueryFrame* frames, int& depth,
    const OctTreeAABB::OctTreeAABBNode*& node, int& mode)
{
    while (depth > 0) {
        OctTreeQueryFrame& frame = frames[--depth];
        // No-code hint: two in-bounds byte loads from this frame (first byte of
        // .node and of .mode; unsigned char may alias any object) that are live
        // across the child test and only feed the identical-arm test below. They take r1/r0 in greg, so the
        // shared frames-base pseudo conflicts with r0 and gets retail's r6
        // (depth*2 then gets r0). Crossjump deletes the test; the loads die.
        const int x = reinterpret_cast<const unsigned char*>(&frame)[0];
        const int y = reinterpret_cast<const unsigned char*>(&frame)[8];
        if (frame.child <= 6) {
            int c;
            // Identical arms: merged after reload, so the test emits no code.
            if (x == y) c = ++frame.child; else c = ++frame.child;
            mode = frame.mode;
            node = frame.node->children[c];
            ++depth;
            if (node)
                return true;
        }
    }
    return false;
}
}

// Shift indexing keeps retail's index-first address operand order.
inline OctTreeAABB::RootNode* rootAt(OctTreeAABB::RootNode* const* data, int i)
{
    return *reinterpret_cast<OctTreeAABB::RootNode* const*>(
        (i << 2) + reinterpret_cast<int>(data));
}


// Byte-pointer form for the null-collision branch: reassoc leaves pointer
// arithmetic alone, so PRE's base-first insertion survives at the spawn reload.
inline OctTreeAABB::RootNode* rootAtF1(OctTreeAABB::RootNode* const* data, int i)
{ return *reinterpret_cast<OctTreeAABB::RootNode* const*>(reinterpret_cast<const char*>(data) + (i << 2)); }


namespace {
// Inlined box predicates; inlining remaps their temporaries (spill-slot order).
inline bool boxesTouch(const irr::core::aabbox3d<float>& a, const irr::core::aabbox3d<float>& b)
{
    return a.MinEdge.X <= b.MaxEdge.X && a.MinEdge.Y <= b.MaxEdge.Y && a.MinEdge.Z <= b.MaxEdge.Z &&
           a.MaxEdge.X >= b.MinEdge.X && a.MaxEdge.Y >= b.MinEdge.Y && a.MaxEdge.Z >= b.MinEdge.Z;
}
inline bool boxContains(const irr::core::aabbox3d<float>& box, const irr::core::aabbox3d<float>& b)
{
    return box.MinEdge.X <= b.MinEdge.X && box.MinEdge.Y <= b.MinEdge.Y && box.MinEdge.Z <= b.MinEdge.Z &&
           box.MaxEdge.X >= b.MaxEdge.X && box.MaxEdge.Y >= b.MaxEdge.Y && box.MaxEdge.Z >= b.MaxEdge.Z;
}
}

#if defined(__APPLE__)
// iPad keeps Irrlicht's box, vector and array members below weak and out of line.
#define WCH_IPAD_WEAK __attribute__((weak, noinline))
extern "C" {
// aabbox3d<float>::intersectsWithBox (0x2f8a0)
WCH_IPAD_WEAK bool _ZNK3irr4core8aabbox3dIfE17intersectsWithBoxERKS2_(
    const irr::core::aabbox3d<float>* self, const irr::core::aabbox3d<float>& other)
{
    return self->MinEdge.X <= other.MaxEdge.X && self->MinEdge.Y <= other.MaxEdge.Y && self->MinEdge.Z <= other.MaxEdge.Z &&
           self->MaxEdge.X >= other.MinEdge.X && self->MaxEdge.Y >= other.MinEdge.Y && self->MaxEdge.Z >= other.MinEdge.Z;
}
// aabbox3d<float>::isFullInside (0x31a6c)
WCH_IPAD_WEAK bool _ZNK3irr4core8aabbox3dIfE12isFullInsideERKS2_(
    const irr::core::aabbox3d<float>* self, const irr::core::aabbox3d<float>& other)
{
    return self->MinEdge.X >= other.MinEdge.X && self->MinEdge.Y >= other.MinEdge.Y && self->MinEdge.Z >= other.MinEdge.Z &&
           self->MaxEdge.X <= other.MaxEdge.X && self->MaxEdge.Y <= other.MaxEdge.Y && self->MaxEdge.Z <= other.MaxEdge.Z;
}
// aabbox3d<float>::addInternalPoint(x, y, z) (0x2f830)
WCH_IPAD_WEAK void _ZN3irr4core8aabbox3dIfE16addInternalPointEfff(irr::core::aabbox3d<float>* self, float x, float y, float z)
{
    if (x > self->MaxEdge.X) self->MaxEdge.X = x;
    if (y > self->MaxEdge.Y) self->MaxEdge.Y = y;
    if (z > self->MaxEdge.Z) self->MaxEdge.Z = z;
    if (x < self->MinEdge.X) self->MinEdge.X = x;
    if (y < self->MinEdge.Y) self->MinEdge.Y = y;
    if (z < self->MinEdge.Z) self->MinEdge.Z = z;
}
// aabbox3d<float>::getCenter (0x31e20)
WCH_IPAD_WEAK irr::core::vector3d<float> _ZNK3irr4core8aabbox3dIfE9getCenterEv(const irr::core::aabbox3d<float>* self)
{
    return (self->MinEdge + self->MaxEdge) / 2;
}
// aabbox3d<float>::getEdges (0x324bc)
WCH_IPAD_WEAK void _ZNK3irr4core8aabbox3dIfE8getEdgesEPNS0_8vector3dIfEE(
    const irr::core::aabbox3d<float>* self, irr::core::vector3d<float>* edges)
{
    const irr::core::vector3d<float> middle = _ZNK3irr4core8aabbox3dIfE9getCenterEv(self);
    const irr::core::vector3d<float> diag = middle - self->MaxEdge;
    edges[0] = irr::core::vector3d<float>(middle.X + diag.X, middle.Y + diag.Y, middle.Z + diag.Z);
    edges[1] = irr::core::vector3d<float>(middle.X + diag.X, middle.Y - diag.Y, middle.Z + diag.Z);
    edges[2] = irr::core::vector3d<float>(middle.X + diag.X, middle.Y + diag.Y, middle.Z - diag.Z);
    edges[3] = irr::core::vector3d<float>(middle.X + diag.X, middle.Y - diag.Y, middle.Z - diag.Z);
    edges[4] = irr::core::vector3d<float>(middle.X - diag.X, middle.Y + diag.Y, middle.Z + diag.Z);
    edges[5] = irr::core::vector3d<float>(middle.X - diag.X, middle.Y - diag.Y, middle.Z + diag.Z);
    edges[6] = irr::core::vector3d<float>(middle.X - diag.X, middle.Y + diag.Y, middle.Z - diag.Z);
    edges[7] = irr::core::vector3d<float>(middle.X - diag.X, middle.Y - diag.Y, middle.Z - diag.Z);
}
// irrMath.h equals
static inline bool floatEquals(const float a, const float b, const float tolerance)
{
    return (a + tolerance >= b) && (a - tolerance <= b);
}
// vector3d<float>::equals (0x31d94)
WCH_IPAD_WEAK bool _ZNK3irr4core8vector3dIfE6equalsERKS2_f(
    const irr::core::vector3d<float>* self, const irr::core::vector3d<float>& other, const float tolerance)
{
    return floatEquals(self->X, other.X, tolerance) && floatEquals(self->Y, other.Y, tolerance) &&
           floatEquals(self->Z, other.Z, tolerance);
}
}

namespace {
// aabbox3d::reset(const vector3d&)
inline void resetBox(irr::core::aabbox3d<float>& box, const irr::core::vector3d<float>& point)
{
    box.MaxEdge = point;
    box.MinEdge = box.MaxEdge;
}
}

// array<RootNode*>::array(u32) (0x30788)
extern "C" WCH_IPAD_WEAK void _ZN3irr4core5arrayIPN11OctTreeAABB8RootNodeENS0_12irrAllocatorIS4_EEEC1Ej(
    irr::core::array<OctTreeAABB::RootNode*>* self, unsigned int startCount)
{
    self->data = 0;
    self->allocated = 0;
    self->used = 0;
    self->free_when_destroyed = true;
    self->is_sorted = true;
    self->unknown16 = 1;
    self->reallocate(startCount);
}
#endif

#if defined(__APPLE__)
void OctTreeAABB::OctTreeAABBNode::getPolysIter(
    const irr::core::aabbox3d<float>& box,
    irr::core::array<CollisionBodyDef*>* collisions,
    irr::core::array<SpawnPoint*>* spawns,
    irr::core::array<irr::scene::ISceneNode*>* nodes) const
{
    OctTreeQueryFrame frames[10];
    int depth = 0;
    const OctTreeAABBNode* node = this;
    int mode = 0;
    int child;
    int saved;
    // The explicit jumps give retail's block order: the store of the child
    // reached comes before the loop it goes back to.
    goto top;
store:
    frames[saved].child = child;
    {
    top:
        if (mode != 2) {
            if (!_ZNK3irr4core8aabbox3dIfE17intersectsWithBoxERKS2_(&node->bounds, box)) {
                if (nextOctTreeQueryNode(frames, depth, node, mode))
                    goto top;
                return;
            }
            mode = _ZNK3irr4core8aabbox3dIfE12isFullInsideERKS2_(&bounds, box) ? 2 : 1;
        }
        if (node->roots) {
            const irr::core::array<RootNode*>* roots = node->roots;
            const int count = static_cast<int>(roots->used);
            for (int i = 0; i < count; ++i) {
                CollisionBodyDef* collision = roots->data[i]->collision;
                if (collision) {
                    if (collision->inQueryResults)
                        continue;
                    collisions->push_back(collision);
                    if (roots->data[i]->sceneNode)
                        nodes->push_back(roots->data[i]->sceneNode);
                    collision->inQueryResults = true;
                } else {
                    if (roots->data[i]->sceneNode)
                        nodes->push_back(roots->data[i]->sceneNode);
                    if (roots->data[i]->spawn)
                        spawns->push_back(roots->data[i]->spawn);
                }
            }
            if (nextOctTreeQueryNode(frames, depth, node, mode))
                goto top;
            return;
        } else {
            frames[depth].node = node;
            frames[depth].mode = mode;
            const OctTreeAABBNode* const parent = node;
            child = 0;
            do {
                node = parent->children[child];
                if (node)
                    break;
                ++child;
            } while (child < 8);
            if (node)
                goto found;
            if (nextOctTreeQueryNode(frames, depth, node, mode))
                goto top;
            return;
        found:
            saved = depth;
            ++depth;
            if (depth > 0)
                goto store;
            return;
        }
    }
}
#else
void OctTreeAABB::OctTreeAABBNode::getPolysIter(
    const irr::core::aabbox3d<float>& box,
    irr::core::array<CollisionBodyDef*>* collisions,
    irr::core::array<SpawnPoint*>* spawns,
    irr::core::array<irr::scene::ISceneNode*>* nodes) const
{
    OctTreeQueryFrame frames[10];
    int depth = 0;
    const OctTreeAABBNode* node = this;
    int mode = 0;
    do {
    top:
        if (mode != 2) {
            if (!(boxesTouch(node->bounds, box))) {
                if (nextOctTreeQueryNodeHinted(frames, depth, node, mode))
                    goto top;
                return;
            }
            mode = box.MinEdge.X <= bounds.MinEdge.X &&
                   box.MinEdge.Y <= bounds.MinEdge.Y &&
                   box.MinEdge.Z <= bounds.MinEdge.Z &&
                   box.MaxEdge.X >= bounds.MaxEdge.X &&
                   box.MaxEdge.Y >= bounds.MaxEdge.Y &&
                   box.MaxEdge.Z >= bounds.MaxEdge.Z ? 2 : 1;
        }
        if (node->roots) {
            const irr::core::array<RootNode*>* roots = node->roots;
            const int count = static_cast<int>(roots->used);
            for (int i = 0; i < count; ++i) {
                CollisionBodyDef* collision = rootAt(roots->data, i)->collision;
                if (collision) {
                    if (collision->inQueryResults)
                        continue;
                    collisions->push_back(collision);
                    if (rootAt(roots->data, i)->sceneNode)
                        nodes->push_back(rootAt(roots->data, i)->sceneNode);
                    collision->inQueryResults = true;
                } else {
                    if (rootAtF1(roots->data, i)->sceneNode)
                        nodes->push_back(rootAtF1(roots->data, i)->sceneNode);
            /* no-code: always-false object-size test, folded by objsz and removed by
               store_ccp before PRE; shifts SSA-name recycling so PRE builds the
               spawn reload base-first like retail. */
            if (__builtin_object_size(&frames[depth], 0) == 0) { mode = 1; }
                    if (rootAtF1(roots->data, i)->spawn)
                        spawns->push_back(rootAtF1(roots->data, i)->spawn);
                }
            }
            if (nextOctTreeQueryNode(frames, depth, node, mode))
                goto top;
            return;
        } else {
            frames[depth].node = node;
            frames[depth].mode = mode;
            // Re-read of the value just stored: RTL CSE turns it into a separate
            // parent copy, so the loaded child keeps node's register and ivopts
            // picks retail's child counter plus &children[1] pointer IV.
            const OctTreeAABBNode* const parent = frames[depth].node;
            int child = 0;
            node = parent->children[0];
            while (!node) {
                ++child;
                if (child == 8)
                    break;
                node = parent->children[child];
            }
            if (node) {
                frames[depth++].child = child;
            } else if (nextOctTreeQueryNode(frames, depth, node, mode)) {
                goto top;
            } else {
                return;
            }
        }
    } while (depth > 0);
}
#endif


template<> void SafeDelete(irr::core::array<SpawnPoint*>*& array) __attribute__((weak));
template<> void SafeDelete(irr::core::array<SpawnPoint*>*& array)
{
    safeDeletePointerArray(array);
}

template<> void SafeDelete(irr::core::array<OctTreeAABB::RootNode*>*& array) __attribute__((weak));
template<> void SafeDelete(irr::core::array<OctTreeAABB::RootNode*>*& array)
{
    safeDeletePointerArray(array);
}

CollisionBodyDef::CollisionBodyDef()
    : bodies(newPointerArray<b2Body>()), bodyDefinitions(newPointerArray<b2BodyDef>()),
      polygonDefinitions(newPointerArray<b2PolygonDef>()), inQueryResults(false), unknown13(false),
      references(1)
{
}

CollisionBodyDef::~CollisionBodyDef()
{
    if (--references == 0) {
        for (int i = 0; static_cast<unsigned int>(i) < bodyDefinitions->used; ++i) {
            b2BodyDef* definition = bodyDefinitions->data[i];
            if (definition->userData) {
                ::operator delete(definition->userData);
                definition->userData = 0;
            }
            b2BodyDef*& entry = bodyDefinitions->data[i];
            if (entry)
                delete entry;
            entry = 0;
        }
#if defined(__APPLE__)
        for (int i = 0; static_cast<unsigned int>(i) < polygonDefinitions->used; ++i)
            SafeDelete(polygonDefinitions->data[i]);
#else
        for (int i = 0; static_cast<unsigned int>(i) < polygonDefinitions->used; ++i) {
            b2PolygonDef*& entry = polygonDefinitions->data[i];
            delete entry;
            entry = 0;
        }
#endif

        SafeDelete(bodies);
        SafeDelete(bodyDefinitions);
        SafeDelete(polygonDefinitions);
    }
}

template void SafeDelete<CollisionBodyDef>(CollisionBodyDef*&);

void GS3DStuff::freeGameData(irr::scene::ISceneNode* node)
{
    CollisionBodyDef* data = static_cast<CollisionBodyDef*>(node->getGameData());
    if (data) {
        SafeDelete(data);
        node->setGameData(0);
    }
    for (irr::scene::SceneNodeList::Node* child = node->getChildren().begin();
         child != node->getChildren().end(); child = child->next) {
        freeGameData(child->value);
    }
}

OctTreeAABB::RootNode::~RootNode()
{
#if defined(__APPLE__)
    if (collision && collision->references > 0)
        SafeDelete(collision);
    SafeDelete(spawn);
#else
    SafeDelete(collision);
    delete spawn;
    spawn = 0;
#endif
}

OctTreeAABB::OctTreeAABBNode::~OctTreeAABBNode()
{
    for (unsigned int i = 0; i < 8; ++i)
        delete children[i];
    SafeDelete(roots);
}

template void SafeDelete<OctTreeAABB::RootNode>(OctTreeAABB::RootNode*&);
template void SafeDelete<OctTreeAABB::OctTreeAABBNode>(OctTreeAABB::OctTreeAABBNode*&);

OctTreeAABB::~OctTreeAABB()
{
    SafeDelete(root);
    for (int i = 0; static_cast<unsigned int>(i) < roots->used; ++i)
        SafeDelete(roots->data[i]);
    clearPointerArray(*roots);
    SafeDelete(roots);
}

template void SafeDelete<OctTreeAABB>(OctTreeAABB*&);

namespace {
template<class Value>
inline __attribute__((always_inline)) void applyToChildren(irr::scene::ISceneNode* node,
    void (*apply)(irr::scene::ISceneNode*, Value), Value value)
{
    for (irr::scene::SceneNodeList::Node* child = node->getChildren().begin();
         child != node->getChildren().end(); child = child->next) {
        apply(child->value, value);
    }
}

template<class First, class Second>
inline __attribute__((always_inline)) void applyToChildren(irr::scene::ISceneNode* node,
    void (*apply)(irr::scene::ISceneNode*, First, Second), First first, Second second)
{
    for (irr::scene::SceneNodeList::Node* child = node->getChildren().begin();
         child != node->getChildren().end(); child = child->next) {
        apply(child->value, first, second);
    }
}
}

void GS3DStuff::SetVisibility(irr::scene::ISceneNode* node, bool visible)
{
    if (node->getMaterialCount())
        node->setVisible(visible);

    applyToChildren(node, SetVisibility, visible);
}

void GS3DStuff::SetCulling(irr::scene::ISceneNode* node, irr::scene::E_CULLING_TYPE type)
{
    node->setAutomaticCulling(type);

    applyToChildren(node, SetCulling, type);
}

void GS3DStuff::SetMaterialType(irr::scene::ISceneNode* node, irr::video::E_MATERIAL_TYPE type)
{
    if (node->getMaterialCount()) {
        node->setMaterialType(type);
        node->notifyMaterialChanged();
    }

    applyToChildren(node, SetMaterialType, type);
}

void GS3DStuff::SetMaterialFlag(irr::scene::ISceneNode* node, irr::video::E_MATERIAL_FLAG flag, bool enabled)
{
    if (node->getMaterialCount())
        node->setMaterialFlag(flag, enabled);

    applyToChildren(node, SetMaterialFlag, flag, enabled);
}

void GS3DStuff::SetMaterialTexture(irr::scene::ISceneNode* node, irr::video::ITexture* texture)
{
    if (node->getMaterialCount())
        node->setMaterialTexture(0, texture);

    applyToChildren(node, SetMaterialTexture, texture);
}

namespace {
const int colladaMeshNode = 0x6d656164;
const int colladaSkinnedNode = 0x73656164;
const int lodNode = 0x6e646f6c;
const char planeNodeMarker[] = "Plane";
const char jumpNodeMarker[] = "Jump";
const char pivotNodeMarker[] = "_PIVOT";
}

void OctTreeAABB::BuildSpawnPointNodes(irr::core::array<RootNode*>* roots)
{
    for (SpawnPointList::Node* entry = SpawnPoint::s_spawnPoints.head; entry; entry = entry->next) {
        SpawnPoint* spawn = entry->value;
        roots->push_back(new RootNode);
        RootNode* root = roots->data[roots->used - 1];
        root->spawn = spawn;
        root->bounds.MaxEdge = spawn->getPosition();
        root->bounds.MinEdge = spawn->getPosition();
    }
}

int OctTreeAABB::CountRenderableNodes(irr::scene::ISceneNode* node)
{
    const int type = node->getType();
#if defined(__APPLE__)
    int count = (type == colladaMeshNode || type == colladaSkinnedNode || type == lodNode) ? 1 : 0;
#else
    int count = type == colladaMeshNode || type == colladaSkinnedNode || type == lodNode;
#endif
    if (node->getType() != lodNode) {
        for (irr::scene::SceneNodeList::Node* child = node->getChildren().begin();
             child != node->getChildren().end(); child = child->next) {
            count += CountRenderableNodes(child->value);
        }
    }
    return count;
}

void OctTreeAABB::BuildRootNodes(irr::scene::ISceneNode* node, irr::core::array<RootNode*>* roots)
{
    node->updateAbsolutePosition(false);
    irr::scene::SceneNodeList::Node* child = node->getChildren().begin();

    char value[256];
    if (GS3DStuff::getProperty(node->getUserProperty(), GameFactoryProperties::billboard, value) &&
        atoi(value) == 1) {
        roots->push_back(new RootNode);
        RootNode* root = roots->data[roots->used - 1];
        CollisionBodyDef* collision = static_cast<CollisionBodyDef*>(node->getGameData());
        root->sceneNode = node;
        root->collision = collision;
        node->setVisible(false);
        root->bounds = node->getTransformedBoundingBox();
        irr::scene::ISceneNode* parent = node->getParent();
        Application::GetInstance()->GetDevice()->getSceneManager()->getRootSceneNode()->addChild(node);
        if (parent)
            CCustomSceneManager::CleanParents(parent);
        return;
    }

    if (node->getType() == colladaMeshNode || node->getType() == colladaSkinnedNode ||
        node->getType() == lodNode) {
        roots->push_back(new RootNode);
        RootNode* root = roots->data[roots->used - 1];
        root->collision = static_cast<CollisionBodyDef*>(node->getGameData());
        node->setVisible(false);
        root->bounds = node->getTransformedBoundingBox();
        node->SetOption(irr::scene::SceneOption1, node->getAnimators().getSize() == 0);
    }

    while (child != node->getChildren().end()) {
        irr::scene::ISceneNode* current = child->value;
        child = child->next;
        BuildRootNodes(current, roots);
    }
}

void OctTreeAABB::calculatePolys(const irr::core::aabbox3d<float>& box,
    irr::core::array<CollisionBodyDef*>* collisions, irr::core::array<SpawnPoint*>* spawns,
    irr::core::array<irr::scene::ISceneNode*>* nodes)
{
    if (collisions) {
        for (int i = 0; static_cast<unsigned int>(i) < collisions->used; ++i) {
            CollisionBodyDef* collision = collisions->data[i];
            if (collision)
                collision->inQueryResults = false;
        }
        collisions->used = 0;
    }
    if (spawns)
        spawns->used = 0;
    if (nodes)
        nodes->used = 0;
    root->getPolysIter(box, collisions, spawns, nodes);
}

irr::scene::ISceneNode* GS3DStuff::FindAMesh(irr::scene::ISceneNode* node)
{
    node->updateAbsolutePosition(false);
    if ((node->getType() == colladaMeshNode || node->getType() == colladaSkinnedNode) &&
        !strstr(node->getUID(), planeNodeMarker) && !strstr(node->getUID(), jumpNodeMarker)) {
        return node;
    }

    for (irr::scene::SceneNodeList::Node* child = node->getChildren().begin();
         child != node->getChildren().end(); child = child->next) {
        irr::scene::ISceneNode* mesh = FindAMesh(child->value);
        if (mesh)
            return mesh;
    }
    return 0;
}

void GS3DStuff::CleanNode(irr::scene::ISceneNode* node)
{
    if (!node)
        return;

    const irr::scene::SceneNodeList::Node* child = node->getChildren().begin();
    while (child != node->getChildren().end()) {
        irr::scene::ISceneNode* childNode = child->value;
        child = child->next;
        CleanNode(childNode);
    }

    if (strstr(node->getName(), pivotNodeMarker)) {
        const irr::scene::SceneNodeList::Node* first = node->getChildren().begin();
#if defined(__APPLE__)
        // iPad: the empty-node removal is gone; only the two child-list reads remain.
        if (first == node->getChildren().end()) {
        }
#else
        if (first == node->getChildren().end())
            node->remove();
#endif
    }
}

void GS3DStuff::AddRenderables(irr::scene::ISceneNode* node,
    irr::core::array<irr::scene::ISceneNode*>& renderables, irr::scene::ESCENE_NODE_TYPE type)
{
    if (!node)
        return;

    if (node->getType() == type)
        renderables.push_back(node);
    if (type == irr::scene::ESNT_ANY) {
        node->setVisible(true);
        renderables.push_back(node);
    }

    for (irr::scene::SceneNodeList::Node* child = node->getChildren().begin();
         child != node->getChildren().end(); child = child->next) {
        AddRenderables(child->value, renderables, type);
    }
}

namespace {
const char nodeTypeFormat[] WCH_SECTION(".rodata.gs_node_type_format") = "Node->getType(): %c%c%c%c\n";
const char leafTypeFormat[] WCH_SECTION(".rodata.gs_leaf_type_format") = "LEAF: %c%c%c%c\n";
const char indentation[] WCH_SECTION(".rodata.gs_indent") = "  ";

}

/* STLport-derived inline structure, adapted to observed ARM32 char policy.
 * Copyright (c) 1994 Hewlett-Packard Company
 * Copyright (c) 1996,1997 Silicon Graphics Computer Systems, Inc.
 * Copyright (c) 1997 Moscow Center for SPARC Technology
 * Copyright (c) 1999 Boris Fomitchev
 * This material is provided "as is", with absolutely no warranty expressed
 * or implied. Any use is at your own risk.
 * Permission to use or copy this software for any purpose is hereby granted
 * without fee, provided the above notices are retained on all copies.
 * Permission to modify the code and to distribute modified code is granted,
 * provided the above notices are retained, and a notice that the code was
 * modified is included with the above copyright notice.
 * Modified: char-only private view; retain native allocation/append bindings
 * and observed operator-delete policy, without reconstructing allocators.
 */
#include "../core/NativeAllocator.h"
namespace {
class NativeIndentBase;
class NativeIndent;
}
extern "C" {
void _ZN9stlp_priv12_String_baseIcSaIcEE17_M_allocate_blockEj(NativeIndentBase*, unsigned int)
    __attribute__((weak));
void _ZNSs6appendEPKc(NativeIndent*, const char*) __attribute__((weak));
}
namespace {
class NativeIndentProxy : public std::allocator<char> {
public:
    char* _M_data;
    NativeIndentProxy(const std::allocator<char>& allocator, char* end)
        : std::allocator<char>(allocator), _M_data(end) {}
};
class NativeIndentBase {
    union Buffers { char* _M_dynamic_buf; char _M_static_buf[16]; } _M_buffers;
protected:
    char* _M_finish;
    NativeIndentProxy _M_end_of_storage;
    bool _M_using_static_buf() const {
        return _M_end_of_storage._M_data == _M_buffers._M_static_buf + 16;
    }
    void _M_deallocate_block() {
        if (!_M_using_static_buf() && _M_buffers._M_dynamic_buf != 0)
            ::operator delete(_M_buffers._M_dynamic_buf);
    }
    NativeIndentBase(const std::allocator<char>& allocator, unsigned int n)
        : _M_finish(_M_buffers._M_static_buf),
          _M_end_of_storage(allocator, _M_buffers._M_static_buf + 16) {
        _ZN9stlp_priv12_String_baseIcSaIcEE17_M_allocate_blockEj(this, n);
    }
    ~NativeIndentBase() { _M_deallocate_block(); }
    void _M_destroy_range() { /* char has trivial destruction */ }
public:
    static void verifyLayout() {
        typedef char Size[sizeof(NativeIndentBase)==24?1:-1];
        typedef char Alignment[__alignof__(NativeIndentBase)==4?1:-1];
        typedef char Finish[__builtin_offsetof(NativeIndentBase,_M_finish)==16?1:-1];
        typedef char End[__builtin_offsetof(NativeIndentBase,_M_end_of_storage)==20?1:-1];
        typedef char UnionSize[sizeof(Buffers)==16?1:-1];
        typedef char ProxySize[sizeof(NativeIndentProxy)==4?1:-1];
    }
};
class NativeIndent : protected NativeIndentBase {
    void _M_terminate_string() { *_M_finish = 0; }
public:
    explicit NativeIndent(const std::allocator<char>& allocator = std::allocator<char>())
        : NativeIndentBase(allocator, 16) { _M_terminate_string(); }
    ~NativeIndent() { _M_destroy_range(); }
};
typedef char DerivedSize[sizeof(NativeIndent)==24?1:-1];
typedef char DerivedAlignment[__alignof__(NativeIndent)==4?1:-1];
}

int GS3DStuff::PrintNodeProperties(irr::scene::ISceneNode* node, bool recursive, int depth)
{
    int count = 0;
    if (node->getType() == 0x79746d65 || node->getType() == 0x796d6d64 ||
        node->getType() == 0x6e656164 || node->getType() == 0x72676d73) {
        count = 1;
    } else {
        printf(nodeTypeFormat, static_cast<unsigned char>(node->getType()),
            (static_cast<unsigned int>(node->getType()) << 16 >> 24),
            (static_cast<unsigned int>(node->getType()) << 8 >> 24),
            (static_cast<unsigned int>(node->getType()) >> 24));
        count = 0;
    }

    irr::scene::SceneNodeList::Node* first = node->getChildren().begin();
    if (first == node->getChildren().end() &&
        node->getType() != 0x6d656164 && node->getType() != 0x73656164) {
        printf(leafTypeFormat, static_cast<unsigned char>(node->getType()),
            (static_cast<unsigned int>(node->getType()) << 16 >> 24),
            (static_cast<unsigned int>(node->getType()) << 8 >> 24),
            (static_cast<unsigned int>(node->getType()) >> 24));
    }

    NativeIndent indent;
    for (int index = 0; index < depth; ++index)
        _ZNSs6appendEPKc(&indent, indentation);

    if (recursive) {
        for (irr::scene::SceneNodeList::Node* child = node->getChildren().begin();
             child != node->getChildren().end(); child = child->next)
            count += PrintNodeProperties(child->value, true, depth + 1);
    }
    return count;
}

void GS3DStuff::setSkyColor(bool enabled)
{
    static_cast<CustomSkyBoxSceneNode*>(skyBox)->setSkyColor(enabled);
}

void GS3DStuff::SetMaterialTypeCondition(irr::scene::ISceneNode* node,
    irr::video::E_MATERIAL_TYPE type, irr::video::ITexture* texture)
{
    for (unsigned int i = 0; i < node->getMaterialCount(); ++i) {
        if (node->getMaterial(i).layers[0].texture == texture) {
            node->getMaterial(i).setType(type);
            node->notifyMaterialChanged();
        }
    }

    applyToChildren(node, SetMaterialTypeCondition, type, texture);
}

void GS3DStuff::SetMaterial(irr::scene::ISceneNode* node, irr::video::SMaterial* material)
{
    for (int i = 0; static_cast<unsigned int>(i) < node->getMaterialCount(); ++i)
        node->getMaterial(i) = *material;

    applyToChildren(node, SetMaterial, material);
}
#include "../combat/Explosion.h"
#include "../combat/BulletTraceManager.h"

class b2BodyDef;
extern "C" {
extern irr::scene::ISceneNode* _ZN9Character13m_bloodSplashE;
void _ZN7b2World11DestroyBodyEP6b2Body(b2World* world, b2Body* body);
b2Body* _ZN7b2World10CreateBodyEPK9b2BodyDef(b2World* world, const b2BodyDef* definition);
void* _ZN6b2Body11CreateShapeEP10b2ShapeDef(b2Body* body, b2ShapeDef* definition);
}

namespace {
const irr::scene::ESCENE_NODE_TYPE visibilityColladaMesh = static_cast<irr::scene::ESCENE_NODE_TYPE>(0x6d656164);
const irr::scene::ESCENE_NODE_TYPE visibilityColladaSkin = static_cast<irr::scene::ESCENE_NODE_TYPE>(0x73656164);
const irr::scene::ESCENE_NODE_TYPE visibilitySkyBox = static_cast<irr::scene::ESCENE_NODE_TYPE>(0x5f796b73);
const irr::scene::ESCENE_NODE_TYPE visibilityUnknown = static_cast<irr::scene::ESCENE_NODE_TYPE>(0x6e6b6e75);

struct VisibilityFrustumView {
    unsigned char planes[108];
    irr::core::aabbox3d<float> boundingBox;
};

struct VisibilityCollisionView {
    irr::core::array<b2Body*>* bodies;
    irr::core::array<b2BodyDef*>* bodyDefinitions;
    irr::core::array<b2ShapeDef*>* shapeDefinitions;
    bool inQueryResults;
    bool active;
};

struct VisibilityWeaponView {
    unsigned char unknown0[68];
    irr::scene::ISceneNode* node;
};

struct VisibilityObjectView {
    unsigned char unknown0[16];
    irr::scene::ISceneNode* sceneNode;
    irr::scene::ISceneNode* shadowNode;
    unsigned char unknown24[60];
    CustomBillboardSceneNode* itemBillboard;
    unsigned char unknown88[88];
    irr::scene::ISceneNode* vehicleNode;
    unsigned char unknown180[492];
    irr::scene::ISceneNode* characterNode;
    unsigned char unknown676[120];
    VisibilityWeaponView* weapons[4];
    unsigned char unknown812[4];
    irr::scene::ISceneNode* characterNode816;
    unsigned char unknown820[76];
    irr::scene::ISceneNode* characterNode896;
};

inline irr::scene::ISceneNode* visibilityNodeAt(const void* object, int offset)
{
    return *reinterpret_cast<irr::scene::ISceneNode* const*>(static_cast<const char*>(object) + offset);
}

inline irr::scene::ISceneNode* visibilityBillboardAt(const void* object, int offset)
{
    CustomBillboardSceneNode* billboard =
        *reinterpret_cast<CustomBillboardSceneNode* const*>(static_cast<const char*>(object) + offset);
    return billboard;
}

inline irr::core::array<irr::scene::ISceneNode*>& visibilityRenderables(CCustomSceneManager* manager)
{
    // The named locals are inlined into every call; the extra declarations keep
    // checkVehicleProximity's retail stack-slot order later in this file.
    CCustomSceneManager* sceneManager = manager;
    void* list = sceneManager->getRenderableNodeList();
    irr::core::array<irr::scene::ISceneNode*>* nodes = static_cast<irr::core::array<irr::scene::ISceneNode*>*>(list);
    return *nodes;
}

template<class T>
inline int visibilityFind(const irr::core::array<T*>& array, T* const& element)
{
    for (unsigned int i = 0; i < array.used; ++i)
        if (element == array.data[i])
            return i;
    return -1;
}
}

#if defined(__APPLE__)
// Sorted copies of the visible lists, searched instead of scanned on iPad.
irr::core::array<irr::scene::ISceneNode*> sortedSceneNodes;
irr::core::array<CollisionBodyDef*> sortedNodes;

namespace {
struct VisibilityCharacterView {
    unsigned char unknown0[820];
    VisibilityWeaponView* weapons[4];
};
struct VisibilityBodyView {
    unsigned char unknown0[16];
    const unsigned char* userData;
};
struct VisibilityShapeView {
    unsigned char unknown0[28];
    unsigned short categoryBits;
};
}
// Current performance profile (0x4f1a2c, 16 bytes).
struct PerformanceProfile {
    int level;
    unsigned char unknown4[8];
    bool lensFlare;
    bool unknown13;
    bool collide;
    bool unknown15;
};
extern "C" PerformanceProfile unknown4f1a2c;

void GS3DStuff::updateVisibility(unsigned int elapsed)
{
    b2World* world = PhysicAttributes::s_world;
    CCustomSceneManager* manager =
        reinterpret_cast<CCustomSceneManager*>(Application::GetInstance()->GetDevice()->getSceneManager());
    visibilityRenderables(manager).used = 0;
    irr::core::aabbox3d<float> box;
    irr::scene::ICameraSceneNode* camera = CameraManager::getInstance()->getCamera();
    box = reinterpret_cast<const VisibilityFrustumView*>(camera->getViewFrustum())->boundingBox;
    irr::core::vector3d<float> direction = camera->getTarget() - camera->getPosition();
    direction.normalize();

    LastVisibleNodes->used = 0;
    LastVisibleSceneNodes->used = 0;
    const int nodeCount = VisibleNodes->used;
    for (int i = 0; i < nodeCount; ++i)
        LastVisibleNodes->push_back(VisibleNodes->data[i]);
    const int sceneNodeCount = VisibleSceneNodes->used;
    for (int i = 0; i < sceneNodeCount; ++i)
        LastVisibleSceneNodes->push_back(VisibleSceneNodes->data[i]);
    sceneOcttree->calculatePolys(box, VisibleNodes, VisibleSpawnPoint, VisibleSceneNodes);

    arrayAssign(sortedSceneNodes, *VisibleSceneNodes);
    arraySort(sortedSceneNodes);
    for (unsigned int i = 0; i < LastVisibleSceneNodes->used; ++i) {
        if (LastVisibleSceneNodes->data[i]->isVisible()
            && arrayBinarySearch(sortedSceneNodes, LastVisibleSceneNodes->data[i]) == -1)
            LastVisibleSceneNodes->data[i]->setVisible(false);
    }
    for (unsigned int i = 0; i < VisibleSceneNodes->used; ++i) {
        if (!VisibleSceneNodes->data[i]->isVisible())
            VisibleSceneNodes->data[i]->setVisible(true);
        AddRenderables(VisibleSceneNodes->data[i], visibilityRenderables(manager), irr::scene::ESNT_ANY);
    }
    for (unsigned int i = 0; i < VisibleSpawnPoint->used; ++i)
        VisibleSpawnPoint->data[i]->Update(elapsed);

    arrayAssign(sortedNodes, *VisibleNodes);
    arraySort(sortedNodes);
    for (unsigned int i = 0; i < LastVisibleNodes->used; ++i) {
        if (reinterpret_cast<VisibilityCollisionView*>(LastVisibleNodes->data[i])->active
            && arrayBinarySearch(sortedNodes, LastVisibleNodes->data[i]) == -1) {
            VisibilityCollisionView* collision = reinterpret_cast<VisibilityCollisionView*>(LastVisibleNodes->data[i]);
            if (collision) {
                for (int j = 0; static_cast<unsigned int>(j) < collision->bodies->used; ++j)
                    _ZN7b2World11DestroyBodyEP6b2Body(world, collision->bodies->data[j]);
                collision->bodies->used = 0;
            }
            reinterpret_cast<VisibilityCollisionView*>(LastVisibleNodes->data[i])->active = false;
        }
    }

    if (Explosion::s_explosion && Explosion::s_explosion->isVisible())
        AddRenderables(Explosion::s_explosion, visibilityRenderables(manager), irr::scene::ESNT_ANY);
    if (_ZN9Character13m_bloodSplashE && _ZN9Character13m_bloodSplashE->isVisible())
        AddRenderables(_ZN9Character13m_bloodSplashE, visibilityRenderables(manager), irr::scene::ESNT_ANY);

    for (LevelObject* object = gom->GetFirst(0); object; object = object->next) {
        if (!isObjectVisible(object))
            continue;
        const VisibilityObjectView* view = reinterpret_cast<const VisibilityObjectView*>(object);
        if (LevelObject::s_type[object->getObjectType()] == 15)
            AddRenderables(visibilityBillboardAt(object, 104), visibilityRenderables(manager), visibilityColladaMesh);
        if (LevelObject::s_type[object->getObjectType()] == 5) {
            AddRenderables(visibilityNodeAt(object, 200), visibilityRenderables(manager), visibilityColladaMesh);
            AddRenderables(view->sceneNode, visibilityRenderables(manager), visibilityColladaSkin);
            AddRenderables(view->sceneNode, visibilityRenderables(manager), visibilityColladaMesh);
        } else if (LevelObject::s_type[object->getObjectType()] == 3) {
            AddRenderables(view->sceneNode, visibilityRenderables(manager), visibilityColladaSkin);
            AddRenderables(view->sceneNode, visibilityRenderables(manager), visibilityColladaMesh);
            AddRenderables(visibilityNodeAt(object, 696), visibilityRenderables(manager), visibilityColladaMesh);
            if (visibilityNodeAt(object, 840) && visibilityNodeAt(object, 840)->isVisible())
                AddRenderables(visibilityNodeAt(object, 840), visibilityRenderables(manager), irr::scene::ESNT_ANY);
            if (visibilityNodeAt(object, 920) && visibilityNodeAt(object, 920)->isVisible())
                AddRenderables(visibilityNodeAt(object, 920), visibilityRenderables(manager), irr::scene::ESNT_ANY);
            const VisibilityCharacterView* character = reinterpret_cast<const VisibilityCharacterView*>(object);
            for (int k = 0; k < 4; ++k) {
                if (character->weapons[k] && character->weapons[k]->node && character->weapons[k]->node->isVisible())
                    AddRenderables(character->weapons[k]->node, visibilityRenderables(manager), irr::scene::ESNT_ANY);
            }
        } else if (LevelObject::s_type[object->getObjectType()] == 12) {
            AddRenderables(view->sceneNode, visibilityRenderables(manager), visibilityColladaMesh);
            if (visibilityNodeAt(object, 72))
                AddRenderables(visibilityNodeAt(object, 72), visibilityRenderables(manager), irr::scene::ESNT_ANY);
        } else {
            AddRenderables(view->sceneNode, visibilityRenderables(manager), visibilityColladaMesh);
        }
        if (view->shadowNode)
            AddRenderables(view->shadowNode, visibilityRenderables(manager), visibilityColladaMesh);
    }

    visibilityRenderables(manager).push_back(sunGlow ? reinterpret_cast<irr::scene::ISceneNode*>(reinterpret_cast<unsigned char*>(sunGlow) + 4) : 0);
    AddRenderables(skyBox, visibilityRenderables(manager), visibilitySkyBox);
    AddRenderables(s_bulletManager, visibilityRenderables(manager), visibilityUnknown);
    AddRenderables(visibilityNodeAt(playerTest, 20), visibilityRenderables(manager), visibilityColladaSkin);
    AddRenderables(visibilityNodeAt(playerTest, 20), visibilityRenderables(manager), visibilityColladaMesh);
    AddRenderables(visibilityNodeAt(playerTest, 204), visibilityRenderables(manager), visibilityColladaMesh);
    AddRenderables(Lock::getInstance()->billboard, visibilityRenderables(manager), visibilityColladaMesh);
    if (Explosion::getExplosionNode() && Explosion::getExplosionNode()->isVisible())
        AddRenderables(Explosion::getExplosionNode(), visibilityRenderables(manager), visibilityColladaMesh);
    if (_ZN9Character13m_bloodSplashE && _ZN9Character13m_bloodSplashE->isVisible())
        AddRenderables(_ZN9Character13m_bloodSplashE, visibilityRenderables(manager), visibilityColladaMesh);
    for (int i = 0; i < 8; ++i)
        AddRenderables(s_bulletManager->getImpacts()[i], visibilityRenderables(manager), visibilityColladaMesh);
    for (unsigned int i = 0; i < lightsNodes.used; ++i)
        visibilityRenderables(manager).push_back(lightsNodes.data[i]);

    // The pointer round trip keeps the build's address operand order below.
    for (unsigned int i = 0; i < VisibleNodes->used; i = reinterpret_cast<unsigned int>(reinterpret_cast<char*>(i) + 1)) {
        VisibilityCollisionView* collision = reinterpret_cast<VisibilityCollisionView*>(VisibleNodes->data[i]);
        if (!collision->active) {
            for (int j = 0; static_cast<unsigned int>(j) < collision->bodyDefinitions->used; ++j) {
                b2Body* body = _ZN7b2World10CreateBodyEPK9b2BodyDef(world, collision->bodyDefinitions->data[j]);
                if (reinterpret_cast<const VisibilityBodyView*>(collision->bodyDefinitions->data[j])->userData[26])
                    reinterpret_cast<VisibilityShapeView*>(collision->shapeDefinitions->data[j])->categoryBits =
                        unknown4f1a2c.collide ? 0xffff : 0;
                _ZN6b2Body11CreateShapeEP10b2ShapeDef(body, collision->shapeDefinitions->data[j]);
                collision->bodies->push_back(body);
            }
            reinterpret_cast<VisibilityCollisionView*>(VisibleNodes->data[i])->active = true;
        }
    }
}
#else
void GS3DStuff::updateVisibility(unsigned int elapsed)
{
    b2World* world = PhysicAttributes::s_world;
    CCustomSceneManager* manager =
        reinterpret_cast<CCustomSceneManager*>(Application::GetInstance()->GetDevice()->getSceneManager());
    visibilityRenderables(manager).used = 0;
    // The default box (-1, -1, -1)-(1, 1, 1) keeps the insn count that gives
    // gcse retail's hash-table size, and so retail's spill-slot order.
    irr::core::aabbox3d<float> box;
    irr::scene::ICameraSceneNode* camera = CameraManager::getInstance()->getCamera();
    box = reinterpret_cast<const VisibilityFrustumView*>(camera->getViewFrustum())->boundingBox;
    irr::core::vector3d<float> direction = camera->getTarget() - camera->getPosition();
    direction.normalize();

    LastVisibleNodes->used = 0;
    LastVisibleSceneNodes->used = 0;
    const int nodeCount = VisibleNodes->used;
    for (int i = 0; i < nodeCount; ++i)
        LastVisibleNodes->push_back(VisibleNodes->data[i]);
    const int sceneNodeCount = VisibleSceneNodes->used;
    for (int i = 0; i < sceneNodeCount; ++i)
        LastVisibleSceneNodes->push_back(VisibleSceneNodes->data[i]);
    sceneOcttree->calculatePolys(box, VisibleNodes, VisibleSpawnPoint, VisibleSceneNodes);

    // The pointer round trip keeps this counter out of loop canonicalisation, which
    // leaves retail's SSA name recycling for the later loops.
    for (unsigned int i = 0; i < LastVisibleSceneNodes->used; i = reinterpret_cast<unsigned int>(reinterpret_cast<char*>(i) + 1)) {
        if (LastVisibleSceneNodes->data[i]->isVisible()
            && visibilityFind(*VisibleSceneNodes, LastVisibleSceneNodes->data[i]) == -1)
            LastVisibleSceneNodes->data[i]->setVisible(false);
    }
    for (unsigned int i = 0; i < VisibleSceneNodes->used; ++i) {
        if (!VisibleSceneNodes->data[i]->isVisible())
            VisibleSceneNodes->data[i]->setVisible(true);
        AddRenderables(VisibleSceneNodes->data[i], visibilityRenderables(manager), irr::scene::ESNT_ANY);
    }
    // Pointer round trip: see above.
    for (unsigned int i = 0; i < VisibleSpawnPoint->used; i = reinterpret_cast<unsigned int>(reinterpret_cast<char*>(i) + 1))
        VisibleSpawnPoint->data[i]->Update(elapsed);
    // Pointer round trip: see above.
    for (unsigned int i = 0; i < LastVisibleNodes->used; i = reinterpret_cast<unsigned int>(reinterpret_cast<char*>(i) + 1)) {
        VisibilityCollisionView* collision = reinterpret_cast<VisibilityCollisionView*>(LastVisibleNodes->data[i]);
        if (collision->active && visibilityFind(*VisibleNodes, LastVisibleNodes->data[i]) == -1) {
            // The two counters give retail's "x = j + 1; j = x" latch.
            for (unsigned int j = 0, x = 0; x < collision->bodies->used; j = x) {
                _ZN7b2World11DestroyBodyEP6b2Body(world, collision->bodies->data[x]);
                x = j + 1;
            }
            collision->bodies->used = 0;
            reinterpret_cast<VisibilityCollisionView*>(LastVisibleNodes->data[i])->active = false;
        }
    }

    if (Explosion::s_explosion && Explosion::s_explosion->isVisible())
        AddRenderables(Explosion::s_explosion, visibilityRenderables(manager), irr::scene::ESNT_ANY);
    if (_ZN9Character13m_bloodSplashE && _ZN9Character13m_bloodSplashE->isVisible())
        AddRenderables(_ZN9Character13m_bloodSplashE, visibilityRenderables(manager), irr::scene::ESNT_ANY);

    for (LevelObject* object = gom->GetFirst(0); object; object = object->next) {
        const VisibilityObjectView* view = reinterpret_cast<const VisibilityObjectView*>(object);
        // A guarded body rather than an early continue gives retail's block layout.
        if (view->sceneNode && view->sceneNode->isVisible()) {
        if (LevelObject::s_type[object->getObjectType()] == 15)
            AddRenderables(view->itemBillboard, visibilityRenderables(manager), visibilityColladaMesh);
        if (LevelObject::s_type[object->getObjectType()] == 5) {
            AddRenderables(view->vehicleNode, visibilityRenderables(manager), visibilityColladaMesh);
            AddRenderables(view->sceneNode, visibilityRenderables(manager), visibilityColladaSkin);
            AddRenderables(view->sceneNode, visibilityRenderables(manager), visibilityColladaMesh);
        } else if (LevelObject::s_type[object->getObjectType()] == 3) {
            AddRenderables(view->sceneNode, visibilityRenderables(manager), visibilityColladaSkin);
            AddRenderables(view->sceneNode, visibilityRenderables(manager), visibilityColladaMesh);
            AddRenderables(view->characterNode, visibilityRenderables(manager), visibilityColladaMesh);
            if (view->characterNode816 && view->characterNode816->isVisible())
                AddRenderables(view->characterNode816, visibilityRenderables(manager), irr::scene::ESNT_ANY);
            if (view->characterNode896 && view->characterNode896->isVisible())
                AddRenderables(view->characterNode896, visibilityRenderables(manager), irr::scene::ESNT_ANY);
            for (int k = 0; k < 4; ++k) {
                if (view->weapons[k] && view->weapons[k]->node && view->weapons[k]->node->isVisible())
                    AddRenderables(view->weapons[k]->node, visibilityRenderables(manager), irr::scene::ESNT_ANY);
            }
        } else {
            AddRenderables(view->sceneNode, visibilityRenderables(manager), visibilityColladaMesh);
        }
        if (view->shadowNode)
            AddRenderables(view->shadowNode, visibilityRenderables(manager), visibilityColladaMesh);
        }
    }

    visibilityRenderables(manager).push_back(sunGlow ? reinterpret_cast<irr::scene::ISceneNode*>(reinterpret_cast<unsigned char*>(sunGlow) + 4) : 0);
    AddRenderables(skyBox, visibilityRenderables(manager), visibilitySkyBox);
    AddRenderables(s_bulletManager, visibilityRenderables(manager), visibilityUnknown);
    AddRenderables(visibilityNodeAt(playerTest, 20), visibilityRenderables(manager), visibilityColladaSkin);
    AddRenderables(visibilityNodeAt(playerTest, 20), visibilityRenderables(manager), visibilityColladaMesh);
    AddRenderables(visibilityNodeAt(playerTest, 180), visibilityRenderables(manager), visibilityColladaMesh);
    {
        CustomBillboardSceneNode* billboard = Lock::getInstance()->billboard;
        irr::scene::ISceneNode* lockNode = billboard;
        AddRenderables(lockNode, visibilityRenderables(manager), visibilityColladaMesh);
    }
    if (Explosion::getExplosionNode() && Explosion::getExplosionNode()->isVisible())
        AddRenderables(Explosion::getExplosionNode(), visibilityRenderables(manager), visibilityColladaMesh);
    if (_ZN9Character13m_bloodSplashE && _ZN9Character13m_bloodSplashE->isVisible())
        AddRenderables(_ZN9Character13m_bloodSplashE, visibilityRenderables(manager), visibilityColladaMesh);
    // An unsigned counter gives retail's ivtmp-first impact address.
    for (unsigned int i = 0; i < 8; ++i)
        AddRenderables(s_bulletManager->getImpacts()[i], visibilityRenderables(manager), visibilityColladaMesh);
    // Pointer round trip: see above.
    for (unsigned int i = 0; i < lightsNodes.used; i = reinterpret_cast<unsigned int>(reinterpret_cast<char*>(i) + 1))
        visibilityRenderables(manager).push_back(lightsNodes.data[i]);

    for (unsigned int i = 0; i < VisibleNodes->used; ++i) {
        VisibilityCollisionView* collision = reinterpret_cast<VisibilityCollisionView*>(VisibleNodes->data[i]);
        if (!collision->active) {
            // The two counters give retail's "x = j + 1; j = x" latch.
            for (unsigned int j = 0, x = 0; x < collision->bodyDefinitions->used; j = x) {
                b2Body* body = _ZN7b2World10CreateBodyEPK9b2BodyDef(world, collision->bodyDefinitions->data[x]);
                _ZN6b2Body11CreateShapeEP10b2ShapeDef(body, collision->shapeDefinitions->data[x]);
                collision->bodies->push_back(body);
                x = j + 1;
            }
            reinterpret_cast<VisibilityCollisionView*>(VisibleNodes->data[i])->active = true;
        }
    }
}
#endif


#if defined(__APPLE__)
namespace {
// Device slot 9 and the slots of the objects below that only this body uses.
class CursorControlView {
public:
    virtual void unknown0(); virtual void unknown1(); virtual void unknown2();
    virtual void unknown3(); virtual void unknown4(); virtual void unknown5();
    virtual irr::core::position2d<int> getPosition();
};
class DeviceView {
public:
    virtual void unknown0(); virtual void unknown1(); virtual void unknown2();
    virtual void unknown3(); virtual void unknown4(); virtual void unknown5();
    virtual void unknown6(); virtual void unknown7(); virtual void unknown8();
    virtual CursorControlView* getCursorControl();
};
class CollisionManagerView {
public:
    virtual void unknown0(); virtual void unknown1(); virtual void unknown2();
    virtual void unknown3();
    virtual irr::core::line3d<float> getRayFromScreenCoordinates(
        irr::core::position2d<int> point, irr::scene::ICameraSceneNode* camera);
    virtual irr::core::position2d<int> getScreenCoordinatesFrom3DPosition(
        irr::core::vector3d<float> position, irr::scene::ICameraSceneNode* camera);
};
class DriverView {
public:
#define WCH_SLOTS7(n) virtual void unknown##n##0(); virtual void unknown##n##1(); virtual void unknown##n##2(); \
    virtual void unknown##n##3(); virtual void unknown##n##4(); virtual void unknown##n##5(); virtual void unknown##n##6();
    WCH_SLOTS7(0) WCH_SLOTS7(1) WCH_SLOTS7(2) WCH_SLOTS7(3) WCH_SLOTS7(4) WCH_SLOTS7(5) WCH_SLOTS7(6)
#undef WCH_SLOTS7
    virtual void draw2DImage(const irr::video::ITexture* texture, const irr::core::rect<int>& destination,
        const irr::core::rect<int>& source, const irr::core::rect<int>* clip,
        const irr::video::SColor* colors, bool useAlpha);
};

// Distance along the line from the sun to the screen centre, and half size, of each flare.
const float flarePositions[6] = { 0.35f, 0.25f, 0.15f, 0.1f, 0.0f, -0.1f };
const float flareSizes[6] = { 0.25f, 0.4f, 0.5f, 0.7f, 1.0f, 1.4f };

inline int fadeMin(int a, int b) { return a < b ? a : b; }
inline irr::video::SColor flareColor(unsigned int a, unsigned int r, unsigned int g, unsigned int b)
{
    irr::video::SColor color;
    color.a = a;
    color.r = r;
    color.g = g;
    color.b = b;
    return color;
}
}

// rect<int>::isPointInside (0x2f66c)
extern "C" WCH_IPAD_WEAK bool _ZNK3irr4core4rectIiE13isPointInsideERKNS0_10position2dIiEE(
    const irr::core::rect<int>* self, const irr::core::position2d<int>& point)
{
    return self->UpperLeftCorner.X <= point.X && self->UpperLeftCorner.Y <= point.Y &&
           self->LowerRightCorner.X >= point.X && self->LowerRightCorner.Y >= point.Y;
}

void GS3DStuff::unknown2edb8()
{
    if (!unknown4f1a2c.lensFlare)
        return;
    if (*reinterpret_cast<const int*>(reinterpret_cast<const char*>(PlayerTest::GetPlayer()) + 456) == 1)
        return;
    if (!lensFlare1)
        lensFlare1 = Application::GetInstance()->GetDevice()->getVideoDriver()->getTexture("./lensflare1.tga");
    if (!lensFlare2)
        lensFlare2 = Application::GetInstance()->GetDevice()->getVideoDriver()->getTexture("./lensflare2.tga");
    if (!sunNode)
        return;

    CollisionManagerView* collision = reinterpret_cast<CollisionManagerView*>(
        Application::GetInstance()->GetDevice()->getSceneManager()->getSceneCollisionManager());
    irr::scene::ICameraSceneNode* camera = CameraManager::getInstance()->getCamera();
    const irr::core::vector3d<float> eye = camera->getAbsolutePosition();
    const irr::core::vector3d<float> view = camera->getTarget() - eye;
    const irr::core::vector3d<float> sunPosition = sunNode->getAbsolutePosition();
    irr::core::vector3d<float> sun;
    // Copied last component first, which gives the build's load order.
    sun.Z = sunPosition.Z;
    sun.Y = sunPosition.Y;
    sun.X = sunPosition.X;
    irr::video::IVideoDriver* driver = Application::GetInstance()->GetDevice()->getVideoDriver();
    if (view.dotProduct(sun - eye) <= 0.0f)
        return;

    const irr::core::position2d<int> sunOnScreen = collision->getScreenCoordinatesFrom3DPosition(sun, camera);
    const irr::core::position2d<int> cursor =
        reinterpret_cast<DeviceView*>(Application::GetInstance()->GetDevice())->getCursorControl()->getPosition();
    collision->getRayFromScreenCoordinates(cursor, camera);

    LevelObject* hit = 0;
    irr::core::vector3d<float> point;
    irr::core::vector3d<float> normal;
    if (!PlayerTest::GetPlayer()->CastRay(eye, sun - eye, point, normal, hit, false))
        return;

    int height;
    int width;
    Application::GetInstance()->GetScreenDimensions(width, height);
    const irr::core::rect<int> screen(0, 0, width, height);
    if (!_ZNK3irr4core4rectIiE13isPointInsideERKNS0_10position2dIiEE(&screen, sunOnScreen))
        return;

    const irr::core::position2d<int> center(width / 2, height / 2);
    // The flares fade out over the last 40 pixels before each screen edge.
    int alpha = 255;
    if (sunOnScreen.X < 40) {
        alpha = sunOnScreen.X * 255 / 40;
        if (alpha >= 255)
            alpha = 255;
    }
    if (sunOnScreen.X > width - 40)
        alpha = fadeMin(alpha, (width - sunOnScreen.X) * 255 / 40);
    if (sunOnScreen.Y < 40)
        alpha = fadeMin(alpha, sunOnScreen.Y * 255 / 40);
    if (sunOnScreen.Y > height - 40)
        alpha = fadeMin(alpha, (height - sunOnScreen.Y) * 255 / 40);

    const irr::video::SColor colors[4] = {
        flareColor(alpha, 255, 255, 255), flareColor(alpha, 255, 255, 255),
        flareColor(alpha, 255, 255, 255), flareColor(alpha, 255, 255, 255)
    };
    for (int i = 0; i < 6; ++i) {
        const float t = flarePositions[i];
        const float size = flareSizes[i];
        const irr::core::position2d<int> position(
            static_cast<int>(center.X * (1.0f - t) + sunOnScreen.X * t), static_cast<int>(center.Y * (1.0f - t) + sunOnScreen.Y * t));
        irr::video::ITexture* const texture = (i & 1) ? lensFlare1 : lensFlare2;
        const irr::core::rect<int> destination(
            static_cast<int>(position.X + size * -128.0f), static_cast<int>(position.Y + size * -128.0f),
            static_cast<int>(position.X + size * 128.0f), static_cast<int>(position.Y + size * 128.0f));
        reinterpret_cast<DriverView*>(driver)->draw2DImage(texture,
            destination, irr::core::rect<int>(0, 0, 128, 128), 0, colors, true);
    }
}

void GS3DStuff::draw2d(const StateMachine*)
{
    unknown2edb8();
}
#endif

void irr::video::ITexture::setMinFilter(unsigned char filter)
{
    if (minFilter != filter) {
        minFilter = filter;
        filterDirtyFlags |= 1;
    }
}

void irr::video::ITexture::setMagFilter(unsigned char filter)
{
    if (magFilter != filter) {
        magFilter = filter;
        filterDirtyFlags |= 2;
    }
}

void irr::video::ITexture::setLodBias(float bias)
{
    if (lodBias != bias) {
        lodBias = bias;
        filterDirtyFlags |= 32;
    }
}

#if defined(__APPLE__)
namespace {
// ITexture's filter fields: the flag word (bit 8 marks mipmaps) is private in core/Material.h,
// and one type for all of them lets the compiler carry the flags from setter to setter.
struct TextureFilterView {
    unsigned char unknown0[36];
    unsigned char minFilter;
    unsigned char magFilter;
    unsigned char unknown38[6];
    float lodBias;
    unsigned char unknown48[8];
    unsigned int flags;

    void setMinFilter(unsigned char filter)
    {
        if (minFilter != filter) {
            minFilter = filter;
            flags |= 1;
        }
    }
    void setMagFilter(unsigned char filter)
    {
        if (magFilter != filter) {
            magFilter = filter;
            flags |= 2;
        }
    }
    void setLodBias(float bias)
    {
        if (lodBias != bias) {
            lodBias = bias;
            flags |= 32;
        }
    }
};
}
#endif

void GS3DStuff::SetMaterialFiltering(irr::scene::ISceneNode* node, bool enabled, bool force)
{
    for (int i = 0; static_cast<unsigned int>(i) < node->getMaterialCount(); ++i) {
#if defined(__APPLE__)
        TextureFilterView* texture = reinterpret_cast<TextureFilterView*>(node->getMaterial(i).layers[0].texture);
#else
        irr::video::ITexture* texture = node->getMaterial(i).layers[0].texture;
#endif
        if (texture) {
#if defined(__APPLE__)
            // iPad keeps mipmapped textures on the mipmap filters.
            if (enabled) {
                texture->setMagFilter(1);
                if (texture->flags & 256)
                    texture->setMinFilter(3);
                else
                    texture->setMinFilter(1);
            } else if (force) {
                texture->setLodBias(-3.0f);
                texture->setMagFilter(1);
                if (texture->flags & 256)
                    texture->setMinFilter(5);
                else
                    texture->setMinFilter(1);
            } else {
                texture->setMagFilter(0);
                texture->setMinFilter(0);
            }
#else
            if (enabled) {
                texture->setMagFilter(1);
                texture->setMinFilter(1);
            } else if (force) {
                texture->setLodBias(-3.0f);
                texture->setMagFilter(1);
                texture->setMinFilter(1);
            } else {
                texture->setMagFilter(force);
                texture->setMinFilter(force);
            }
#endif
        }
    }

    applyToChildren(node, SetMaterialFiltering, enabled, force);
}

bool GS3DStuff::getProperty(const void* properties, const char* name, char* output)
{
    if (!properties) return false;
    const char* text = *static_cast<const char* const*>(properties);
    const char* found = strstr(text, name);
    if (!found) return false;
    const char* end = strchr(found, ';');
    if (!end) {
        end = strchr(found, '\n');
        if (!end) end = text + strlen(text);
    }
    const char* value = strchr(found, '=') + 1;
    int length = end - value;
    memcpy(output, value, length);
    output[length + 1] = 0;
    return true;
}

namespace GameFactoryProperties {
const char billboard[] WCH_SECTION(".rodata.game_factory_billboard") = "billboard";
}


#if defined(__APPLE__)
// The iPad defines it zero-initialised: retail keeps it in __data.
BulletTraceManager* GS3DStuff::s_bulletManager = 0;
#else
BulletTraceManager* GS3DStuff::s_bulletManager;
#endif
#if defined(__APPLE__)
// The iPad defines it zero-initialised: retail keeps it in __data.
TrailMgr* GS3DStuff::s_TrailMgr = 0;
#else
TrailMgr* GS3DStuff::s_TrailMgr;
#endif
irr::scene::ISceneNode* GS3DStuff::skyBox;
irr::scene::ISceneNode* GS3DStuff::city;
GameObjectManager* GS3DStuff::gom;
irr::video::ITexture* GS3DStuff::skyBoxTexture;
OctTreeAABB* GS3DStuff::sceneOcttree;
irr::scene::ISceneNode* GS3DStuff::sunNode;
irr::core::array<CollisionBodyDef*>* GS3DStuff::VisibleNodes;
irr::core::array<CollisionBodyDef*>* GS3DStuff::LastVisibleNodes;
irr::core::array<irr::scene::ISceneNode*>* GS3DStuff::VisibleSceneNodes;
irr::core::array<irr::scene::ISceneNode*>* GS3DStuff::LastVisibleSceneNodes;
irr::core::array<SpawnPoint*>* GS3DStuff::VisibleSpawnPoint;
#if defined(__APPLE__)
// The iPad defines it zero-initialised: retail keeps it in __data.
int GS3DStuff::s_perfConfig = 0;
#else
int GS3DStuff::s_perfConfig;
#endif
Structs::PhonePerformanceProfile GS3DStuff::s_phonePerformanceProfile;
unsigned int GS3DStuff::lastTime;
PlayerTest* GS3DStuff::playerTest;
irr::scene::IBillboardSceneNode* GS3DStuff::sunGlow;
char** GS3DStuff::s_cityParts;
int GS3DStuff::s_curCityPart;
int GS3DStuff::s_cityPartsNum;
int GS3DStuff::s_curCityStep;
#if defined(__APPLE__)
// The iPad defines it zero-initialised: retail keeps it in __data.
Vehicle* GS3DStuff::s_vehicle = 0;
#else
Vehicle* GS3DStuff::s_vehicle;
#endif

// Only the touch-screen and event-manager words at 44 and 56 are observed here.
struct ApplicationEventView {
    unsigned char unknown0[44];
    TouchScreenBase* touchScreen;
    unsigned char unknown48[8];
    EventManager* eventManager;
};

#if defined(__APPLE__)
GS3DStuff::GS3DStuff() : unknownFlag20(false), drawable(false), unknown24(0), lensFlare1(0), lensFlare2(0)
{
    unknown28 = false;
}
#else
GS3DStuff::GS3DStuff() : unknownFlag20(false), drawable(false), unknown24(0) {}
#endif
GS3DStuff::~GS3DStuff()
{
    reinterpret_cast<ApplicationEventView*>(Application::GetInstance())->eventManager->detach(4, this);
}

void GS3DStuff::draw(const StateMachine*)
{
    Lock::getInstance()->render();
}

void GS3DStuff::ctor(const StateMachine*)
{
#if defined(__APPLE__)
    SoundManager* sound = SoundManager::getInstance();
    sound->unknown316fc(PlayerTest::GetPlayer()->getAmbientSound(), true, 0, true);
#else
    SoundManager* sound = SoundManager::getInstance();
    int ambientSound = PlayerTest::GetPlayer()->getAmbientSound();
    sound->unknown140 = true;
    sound->playEx(ambientSound, 0, true, 1.0f, 0, true, 1.0f, 0);
    sound->unknown140 = false;
#endif
    Application::GetInstance()->GetHudManager()->show();
    reinterpret_cast<ApplicationEventView*>(Application::GetInstance())->touchScreen->clear();
}

void GS3DStuff::wakeup(const StateMachine*)
{
    lastTime = Application::GetInstance()->GetDevice()->getTimer()->getRealTime();
    reinterpret_cast<ApplicationEventView*>(Application::GetInstance())->touchScreen->clear();
}

void GS3DStuff::resume(const StateMachine*)
{
    lastTime = Application::GetInstance()->GetDevice()->getTimer()->getRealTime();
    reinterpret_cast<ApplicationEventView*>(Application::GetInstance())->touchScreen->clear();
}

static const char eventFormat[] WCH_SECTION(".rodata.gs_event_format") = "%i\n";
static const char touchEventText[] WCH_SECTION(".rodata.gs_touch_event") = "TOUCHSCREEN_PRESS";

void GS3DStuff::onEvent(const IEvent* event, const EventManager*)
{
    printf(eventFormat, event->getEventID());
    switch (event->getEventID()) {
    case 4: puts(touchEventText); break;
    }
}

void Structs::PhonePerformanceProfile::Read(DataStream& stream)
{
    unknown0 = stream.ReadInt();
    unknown4 = stream.ReadInt();
    textureNameSuffix = stream.ReadAndAllocateString();
}


BulletTraceManager* GS3DStuff::GetBulletManager() { return s_bulletManager; }
TrailMgr* GS3DStuff::GetTrailMgr() { return s_TrailMgr; }
irr::scene::ISceneNode* GS3DStuff::OptimizeHierarchy(irr::scene::ISceneNode*) { return 0; }
void GS3DStuff::dtor(const StateMachine*) {}
irr::scene::ISceneNode* GS3DStuff::getSkyBox() { return skyBox; }
irr::video::ITexture* GS3DStuff::getSkyBoxTexture() { return skyBoxTexture; }
char* GS3DStuff::getTextureNameSuffix() { return s_phonePerformanceProfile.textureNameSuffix; }
OctTreeAABB* GS3DStuff::getSceneOctTree() { return sceneOcttree; }
#if !defined(__APPLE__)
void GS3DStuff::draw2d(const StateMachine*) {}
#endif

namespace {
const char cityPartsFile[] = "./cityparts.array";
}

int GS3DStuff::loadCityDesc(const char*, char**& parts)
{
    World::GetInstance();
    ResStream resource(cityPartsFile, 1);
    DataStream stream(resource, DataStream::BigEndian);
    int count = stream.ReadInt();
    parts = new char*[count];
    for (int i = 0; i < count; ++i)
        parts[i] = stream.ReadAndAllocateString();
    stream.Close();
    resource.Close();
    return count;
}

void GS3DStuff::loadCityGameObjects(const WorldDescriptor& descriptor, bool spawnPointsOnly)
{
    World::GetInstance()->AddFromDescriptor(descriptor, spawnPointsOnly);
}

void GS3DStuff::forceDespawn(LevelObject* object)
{
    gom->despawn(object);
}

void GS3DStuff::forceDespawn(int type)
{
    LevelObject* object = gom->GetFirst(0);
    PlayerTest* player = PlayerTest::GetPlayer();
#if defined(__APPLE__)
    while (object) {
        // The nested test keeps the "next object" block in place (retail order).
        if (object->unknown4 & 0x490) {
            if (LevelObject::s_type[object->getObjectType()] == type
                && player->unknown368 != object && player->unknown312 != object && player->unknown316 != object) {
                object = gom->despawn(object);
                continue;
            }
        }
        object = object->next;
    }
#else
    while (object) {
        if ((object->unknown4 & 0x490) && LevelObject::s_type[object->getObjectType()] == type
            && player->unknown368 != object && player->unknown312 != object && player->unknown316 != object)
            object = gom->despawn(object);
        else
            object = object->next;
    }
#endif
}

namespace {
const char cityPropsAlpha[] = "props_alpha.tga";
const char cityPropsAlphaAlt[] = "props_alpha_01.tga";
}

#if defined(__APPLE__)
// iPad 0x9d458: CCustomSceneManager::getLowResCitySceneManager, which lazily creates the
// scene node kept at manager+0x3e0 (its ISceneNode base lies at +4).
extern "C" char* unknown9d458(irr::scene::ISceneManager* manager) __asm__("__ZN19CCustomSceneManager25getLowResCitySceneManagerEv");

void GS3DStuff::loadCityPart(const WorldDescriptor& descriptor, irr::scene::ISceneNode*& parent)
{
    irr::IrrlichtDevice* device = Application::GetInstance()->GetDevice();
    irr::scene::ISceneManager* manager = device->getSceneManager();
    irr::video::IVideoDriver* driver = device->getVideoDriver();
    irr::scene::ISceneNode* node = irr::collada::CColladaDatabase::constructScene(
        descriptor.scenePath, &irr::collada::CColladaDatabase::DefaultFactory);
    if (node) {
        SetMaterialTypeCondition(node, irr::video::MaterialType15, driver->getTexture(cityPropsAlpha));
        SetMaterialTypeCondition(node, irr::video::MaterialType15, driver->getTexture(cityPropsAlphaAlt));
        AddXRef(node);
        SetMaterialFlag(node, irr::video::MaterialFlag2, false);
        SetMaterialFlag(node, irr::video::MaterialFlag4, true);
        SetMaterialFlag(node, irr::video::MaterialFlag16, true);
        SetMaterialFiltering(node, false, true);
        SetCulling(node, irr::scene::EAC_FRUSTUM_BOX);
        if (!parent)
            parent = manager->addEmptySceneNode(0, -1);
        parent->addChild(node);
        node->drop();
    }

    irr::scene::ISceneNode* overlay = irr::collada::CColladaDatabase::constructScene(
        descriptor.unknown12, CGameFactory::getInstance());
    if (!overlay)
        return;
    SetMaterialFlag(overlay, irr::video::MaterialFlag2, false);
    SetMaterialFlag(overlay, irr::video::MaterialFlag4, true);
    SetMaterialFlag(overlay, irr::video::MaterialFlag16, true);
    unknown9d458(manager);
    reinterpret_cast<irr::scene::ISceneNode*>(unknown9d458(manager) + 4)->addChild(overlay);
    overlay->drop();
}
#else
void GS3DStuff::loadCityPart(const WorldDescriptor& descriptor, irr::scene::ISceneNode*& parent)
{
    irr::IrrlichtDevice* device = Application::GetInstance()->GetDevice();
    irr::scene::ISceneManager* manager = device->getSceneManager();
    irr::video::IVideoDriver* driver = device->getVideoDriver();
    irr::scene::ISceneNode* node = irr::collada::CColladaDatabase::constructScene(
        descriptor.scenePath, &irr::collada::CColladaDatabase::DefaultFactory);
    if (!node)
        return;

    SetMaterialTypeCondition(node, irr::video::MaterialType15, driver->getTexture(cityPropsAlpha));
    SetMaterialTypeCondition(node, irr::video::MaterialType15, driver->getTexture(cityPropsAlphaAlt));
    AddXRef(node);
    SetMaterialFlag(node, irr::video::MaterialFlag2, true);
    SetMaterialFlag(node, irr::video::MaterialFlag4, true);
    SetMaterialFlag(node, irr::video::MaterialFlag16, true);
    SetMaterialFiltering(node, false, true);
    SetCulling(node, irr::scene::EAC_FRUSTUM_BOX);
    if (!parent)
        parent = manager->addEmptySceneNode(0, -1);
    parent->addChild(node);
    node->drop();
}
#endif

void GS3DStuff::loadCityVisual(const WorldDescriptor& descriptor)
{
    loadCityPart(descriptor, city);
}

irr::scene::ISceneNode* GS3DStuff::loadCityPart(const char* path)
{
    World* world = World::GetInstance();
    WorldDescriptor descriptor(path);
    world->AddFromDescriptor(descriptor, false);
    loadCityPart(descriptor, city);
    return city;
}


GS3DLightNodes GS3DStuff::lightsNodes;

void operator delete(void*) throw();
extern "C" {
static void __tcf_9() __attribute__((used));
#if !defined(__APPLE__)
static void __tcf_10() __attribute__((used));
#endif
static void __tcf_9()
{
    irr::scene::quake3::LocalStringStorage& value = irr::scene::quake3::irrEmptyStringc;
    if (!value.reference && value.array && value.array != WCH_LOCAL_INLINE_BUFFER(value))
        ::operator delete(value.array);
}
}

#include "../ai/AITransitionTables.h"

extern void* __dso_handle;
extern "C" {
int __aeabi_atexit(void*, void (*)(void*), void*);
void* _ZN3irr4core6stringIcNS0_12irrAllocatorIcEEEaSIcEERS4_PKT_(void*, const char*) __attribute__((weak));
}

#if defined(__APPLE__)
#include "../core/IPadSdkStartup.h"
// iPad: the two sorted copies are static objects as well.
// Unused constants: they keep the declaration numbers that decide the operand order of
// the array<T>::reallocate copies below (0x2fbd4, 0x300fc, 0x2fe84).
enum {
    startupPad0, startupPad1, startupPad2, startupPad3, startupPad4, startupPad5, startupPad6,
    startupPad7, startupPad8, startupPad9, startupPad10, startupPad11, startupPad12,
    startupPad13, startupPad14, startupPad15, startupPad16, startupPad17, startupPad18,
    startupPad19, startupPad20, startupPad21, startupPad22, startupPad23, startupPad24,
    startupPad25, startupPad26, startupPad27, startupPad28, startupPad29, startupPad30,
    startupPad31, startupPad32, startupPad33, startupPad34, startupPad35, startupPad36,
    startupPad37, startupPad38, startupPad39
};
extern "C" {
static void __tcf_10() __attribute__((used));
static void __tcf_10() { irr::core::arrayDestroy(GS3DStuff::lightsNodes); }
static void __tcf_11() __attribute__((used));
static void __tcf_11() { irr::core::arrayDestroy(sortedNodes); }
static void __tcf_12() __attribute__((used));
static void __tcf_12() { irr::core::arrayDestroy(sortedSceneNodes); }
}
template<class T> static inline void startupArray(irr::core::array<T>& nodes)
{
    nodes.data = 0;
    nodes.allocated = 0;
    nodes.used = 0;
    nodes.free_when_destroyed = true;
    nodes.is_sorted = true;
    nodes.unknown16 = 1;
}
#endif

static void __static_initialization_and_destruction_0(int initialize, int priority) __attribute__((used));
static void __static_initialization_and_destruction_0(int initialize, int priority)
{
#if defined(__APPLE__)
    WCH_IPAD_SDK_STARTUP(__tcf_9,
        startupArray(GS3DStuff::lightsNodes);
        __cxa_atexit(reinterpret_cast<void (*)(void*)>(__tcf_10), 0, &__dso_handle);
        startupArray(sortedNodes);
        __cxa_atexit(reinterpret_cast<void (*)(void*)>(__tcf_11), 0, &__dso_handle);
        startupArray(sortedSceneNodes);
        __cxa_atexit(reinterpret_cast<void (*)(void*)>(__tcf_12), 0, &__dso_handle);)
#else
    if (initialize == 1) if (priority == 65535) {
        irr::scene::quake3::LocalStringStorage& value = irr::scene::quake3::irrEmptyStringc;
        value.array = 0;
        value.allocated = 0;
        value.used = 0;
        value.reference = false;
        _ZN3irr4core6stringIcNS0_12irrAllocatorIcEEEaSIcEERS4_PKT_(&value, localStartupEmptyText);
        __aeabi_atexit(0, reinterpret_cast<void (*)(void*)>(__tcf_9), &__dso_handle);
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
        new (irr::ps::vHalf) irr::ps::LocalVector3(0.5f, 0.5f, 0.5f);
        GS3DLightNodes& nodes = GS3DStuff::lightsNodes;
        nodes.data = 0;
        nodes.allocated = 0;
        nodes.used = 0;
        nodes.free_when_destroyed = true;
        nodes.is_sorted = true;
        nodes.unknown16 = 1;
        __aeabi_atexit(0, reinterpret_cast<void (*)(void*)>(__tcf_10), &__dso_handle);
    }
#endif
}

extern "C" {
static void _GLOBAL__I__ZN9GS3DStuff15s_bulletManagerE() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN9GS3DStuff15s_bulletManagerE;
static void _GLOBAL__I__ZN9GS3DStuff15s_bulletManagerE()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}

#if !defined(__APPLE__)
extern "C" {
static void __tcf_10()
{
    GS3DLightNodes& nodes = GS3DStuff::lightsNodes;
    if (nodes.free_when_destroyed)
        ::operator delete(nodes.data);
}
}
#endif

int GS3DStuff::s_orientation = 3;
bool GS3DStuff::b_isAutoOri = true;

void GS3DStuff::SetCurrentOrientation(irr::video::E_ORTHO_ORIENTATION orientation)
{
    s_orientation = orientation;
    irr::video::IVideoDriver* driver = Application::GetInstance()->GetDevice()->getVideoDriver();
    driver->setOrthoOrientation(static_cast<irr::video::E_ORTHO_ORIENTATION>(s_orientation));
    driver->setOrientation3D(static_cast<irr::video::E_ORTHO_ORIENTATION>(s_orientation));
}

static const char lodDistanceProperty[] WCH_SECTION(".rodata.gs_lod_distance") = "lod";
static const char lodMaximumProperty[] WCH_SECTION(".rodata.gs_lod_maximum") = "lodmax";

LODSceneNode* GS3DStuff::parseSceneNodeForLOD(irr::scene::ISceneNode* node, LODSceneNode* lod)
{
    char value[16];
    if (getProperty(node->getUserProperty(), lodDistanceProperty, value)) {
        if (!lod) {
            lod = new LODSceneNode(-1, irr::core::vector3d<float>(),
                irr::core::quaternion(), irr::core::vector3d<float>(1.0f, 1.0f, 1.0f));
        }
        lod->addLOD(node, static_cast<float>(atoi(value) * 100));
    }

    if (getProperty(node->getUserProperty(), lodMaximumProperty, value)) {
        if (!lod) {
            lod = new LODSceneNode(-1, irr::core::vector3d<float>(),
                irr::core::quaternion(), irr::core::vector3d<float>(1.0f, 1.0f, 1.0f));
            lod->addLOD(node, 0.0f);
        }
        lod->setMaxDistance(atoi(value) * 100);
    }

    irr::scene::SceneNodeList::Node* child = node->getChildren().begin();
    while (child != node->getChildren().end()) {
        irr::scene::ISceneNode* current = child->value;
        child = child->next;
        lod = parseSceneNodeForLOD(current, lod);
    }
    return lod;
}

namespace {
// Observed 28-byte static-body payload. No original runtime type name is asserted.
struct StaticBodyData {
    LevelObject* owner;
    irr::scene::ISceneNode* node;
    float lowerHeight;
    float upperHeight;
    float height2;
    float height3;
    bool jump;
    unsigned char identifier;
    // Non-jump overload (tag argument unused): same stores, heights stored right after
    // owner. The order only changes which reload registers the identifier byte gets.
    StaticBodyData(int, float a, float b, float c, float d, bool special, unsigned char id)
    {
        owner = 0;
        lowerHeight = a;
        upperHeight = b;
        node = 0;
        jump = special;
        height2 = c;
        height3 = d;
        identifier = id;
    }
    StaticBodyData(float a, float b, float c, float d, bool special, unsigned char id)
    {
        owner = 0;
        node = 0;
        jump = special;
        lowerHeight = a;
        upperHeight = b;
        height2 = c;
        height3 = d;
        identifier = id;
    }
};

// File-local view of Box2D 2.0.1 b2BodyDef with the upstream constructor
// store order (same layout as the shared PhysicsBodyDef.h view).
struct StaticBodyDef {
    StaticBodyDef()
    {
        massData.center.x = 0.0f;
        massData.center.y = 0.0f;
        massData.mass = 0.0f;
        massData.I = 0.0f;
        userData = 0;
        position.x = 0.0f;
        position.y = 0.0f;
        angle = 0.0f;
        linearDamping = 0.0f;
        angularDamping = 0.0f;
        allowSleep = true;
        isSleeping = false;
        fixedRotation = false;
        isBullet = false;
    }
    b2MassData massData;
    void* userData;
    b2Vec2 position;
    float angle, linearDamping, angularDamping;
    bool allowSleep, isSleeping, fixedRotation, isBullet;
};

// File-local view of the retail IMeshBuffer vtable: slot 9 is getVertexCount.
class StaticMeshBufferView {
public:
    virtual void unknown0(); virtual void unknown1(); virtual void unknown2();
    virtual void unknown3(); virtual void unknown4(); virtual void unknown5();
    virtual void unknown6(); virtual void unknown7(); virtual void unknown8();
    virtual unsigned int getVertexCount() const;
};

// File-local view of the CollisionBodyDef definition arrays.
struct CollisionBodyDefView {
    irr::core::array<b2Body*>* bodies;
    irr::core::array<b2BodyDef*>* bodyDefinitions;
    irr::core::array<b2PolygonDef*>* polygonDefinitions;
};

// Irrlicht 1.4.2 matrix4::rotateVect(out, in).
inline void rotateVectInto(const irr::core::CMatrix4<float>& m,
    irr::core::vector3d<float>& out, const irr::core::vector3d<float>& in)
{
    out.X = in.X*m[0] + in.Y*m[4] + in.Z*m[8];
    out.Y = in.X*m[1] + in.Y*m[5] + in.Z*m[9];
    out.Z = in.X*m[2] + in.Y*m[6] + in.Z*m[10];
}
}

// irr::core::CMatrix4<float>::getRotationDegrees() const, weak engine definition.
extern "C" irr::core::vector3d<float> _ZNK3irr4core8CMatrix4IfE18getRotationDegreesEv(
    const irr::core::CMatrix4<float>*) __attribute__((weak));

// CreateStaticBodies()::ID, the jump-body identifier counter. The function is
// defined through its mangled extern "C" name, so the function-local static is
// spelled at file scope under its retail mangled name (local binding, .bss).
static unsigned char _ZZN9GS3DStuff18CreateStaticBodiesEPN3irr5scene10ISceneNodeES3_S3_S3_E2ID = 0;

#if defined(__APPLE__)
// PhysicsBodyData(object, node, lower, upper, value16, value20, flag24, identifier); the last
// argument is passed as a byte here, not as a truth value.
extern "C" void _ZN15PhysicsBodyDataC1EP11LevelObjectPN3irr5scene10ISceneNodeEffffbb(PhysicsBodyData* self,
    LevelObject* object, irr::scene::ISceneNode* node, float lower, float upper, float value16, float value20,
    bool flag24, unsigned char identifier);

extern "C" void _ZN9GS3DStuff18CreateStaticBodiesEPN3irr5scene10ISceneNodeES3_S3_S3_(
    irr::scene::ISceneNode* node, irr::scene::ISceneNode* owner,
    irr::scene::ISceneNode* transform, irr::scene::ISceneNode* context)
{
    using irr::core::vector3d;
    node->updateAbsolutePosition(false);
    const bool jump = strstr(node->getUID(), jumpNodeMarker) != 0;
    if ((node->getType() == colladaMeshNode || node->getType() == colladaSkinnedNode) &&
        (strstr(node->getUID(), planeNodeMarker) || jump)) {
        node->setVisible(false);
        if (reinterpret_cast<StaticMeshBufferView*>(static_cast<irr::scene::IMeshSceneNode*>(node)->getMesh()->getMeshBuffer(0))->getVertexCount() != 4)
            return;
        b2BodyDef* body = new b2BodyDef;
        const vector3d<float> position = node->getAbsolutePosition();
        const vector3d<float> angles = _ZNK3irr4core8CMatrix4IfE18getRotationDegreesEv(&node->getAbsoluteTransformation());
        b2BodyDef* const placed = body;
        b2Vec2 origin;
        origin.y = position.Y / 100.0f;
        origin.x = position.X / 100.0f;
        placed->position = origin;
        const float angle = angles.Z * 0.01745329238474369f;
        body->angle = angle;
        transform->updateAbsolutePosition(false);
        irr::scene::IMeshBuffer* mesh = static_cast<irr::scene::IMeshSceneNode*>(node)->getMesh()->getMeshBuffer(0);
        int start = 0;
        // Frequency hints only (no code), here and on the last vertex loop:
        // they put the mesh before the owner in the register allocation.
        if (__builtin_expect(jump, 1)) {
            for (; start < 4; ++start) {
                if (mesh->getPosition(start).X < 0.0f && mesh->getPosition(start).Y < 50.0f)
                    break;
            }
        }
        vector3d<float> vertices[4];
        float lower;
        float upper;
        if (jump) {
            for (unsigned int i = start; i < static_cast<unsigned int>(start + 4); ++i)
                transform->getAbsoluteTransformation().rotateVect(vertices[i - start], mesh->getPosition(i & 3));
            const float height = transform->getAbsoluteTransformation()[14];
            b2BodyDef* const target = body;
            const unsigned char identifier = _ZZN9GS3DStuff18CreateStaticBodiesEPN3irr5scene10ISceneNodeES3_S3_S3_E2ID++;
            PhysicsBodyData* const data = static_cast<PhysicsBodyData*>(::operator new(sizeof(PhysicsBodyData)));
            _ZN15PhysicsBodyDataC1EP11LevelObjectPN3irr5scene10ISceneNodeEffffbb(data, 0, 0, height + vertices[0].Z,
                height + vertices[1].Z, height + vertices[2].Z, height + vertices[3].Z, true, identifier);
            target->userData = data;
        } else {
            const irr::core::aabbox3d<float>& bounds = transform->getTransformedBoundingBox();
            lower = bounds.MinEdge.Z;
            upper = bounds.MaxEdge.Z;
            b2BodyDef* const target = body;
            PhysicsBodyData* const data = static_cast<PhysicsBodyData*>(::operator new(sizeof(PhysicsBodyData)));
            _ZN15PhysicsBodyDataC1EP11LevelObjectPN3irr5scene10ISceneNodeEffffbb(data, 0, 0, lower, upper, 0.0f, 0.0f, false, 0);
            target->userData = data;
        }
        b2PolygonDef* polygon = new b2PolygonDef;
        if (strstr(owner->getUID(), "palmtree"))
            static_cast<PhysicsBodyData*>(body->userData)->unknown26 = true;
        if (jump) {
            // Both virtual queries are made although their results are unused.
            transform->getAbsoluteTransformation();
            transform->getAbsoluteTransformation();
            const irr::core::quaternion rotation(0.0f, 0.0f, angle);
            for (unsigned int i = 0; i < 4; ++i) {
                polygon->vertices[i].x = (rotation * vertices[i]).X / 100.0f;
                polygon->vertices[i].y = (rotation * vertices[i]).Y / 100.0f;
            }
        } else if (!mesh->getIndices()[3] || !mesh->getIndices()[4] || !mesh->getIndices()[5]) {
            for (unsigned int i = start; i < static_cast<unsigned int>(start + 4); ++i) {
                const vector3d<float>& vertex = mesh->getPosition(i & 3);
                const float y = vertex.Y;
                polygon->vertices[i - start].x = vertex.X / 100.0f;
                polygon->vertices[i - start].y = y / 100.0f;
            }
        } else {
            for (unsigned int i = start; __builtin_expect(i < static_cast<unsigned int>(start + 4), 1); ++i) {
                const unsigned int index = i & 3;
                vector3d<float> vertex;
                if (index == 2)
                    vertex = mesh->getPosition(3);
                else if (index == 3)
                    vertex = mesh->getPosition(2);
                else
                    vertex = mesh->getPosition(index);
                polygon->vertices[i - start].x = vertex.X / 100.0f;
                polygon->vertices[i - start].y = vertex.Y / 100.0f;
            }
        }
        polygon->vertexCount = 4;
        polygon->density = 1.0f;
        polygon->restitution = 0.0f;
        polygon->filter.categoryBits = 1;
        polygon->filter.maskBits = 0xFFFF;
        CollisionBodyDef* data = static_cast<CollisionBodyDef*>(owner->getGameData());
        if (!data) {
            data = new CollisionBodyDef;
            owner->setGameData(data);
        }
        data->bodyDefinitions->push_back(body);
        data->polygonDefinitions->push_back(polygon);
        irr::scene::ISceneNode* parent = node->getParent();
        node->remove();
        if (parent)
            CCustomSceneManager::CleanParents(parent);
        return;
    }
    for (irr::scene::SceneNodeList::Node* child = node->getChildren().begin();
         child != node->getChildren().end();) {
        irr::scene::ISceneNode* entry = child->value;
        child = child->next;
        _ZN9GS3DStuff18CreateStaticBodiesEPN3irr5scene10ISceneNodeES3_S3_S3_(entry, owner, transform, context);
    }
}
#else
extern "C" void _ZN9GS3DStuff18CreateStaticBodiesEPN3irr5scene10ISceneNodeES3_S3_S3_(
    irr::scene::ISceneNode* node, irr::scene::ISceneNode* owner,
    irr::scene::ISceneNode* transform, irr::scene::ISceneNode* context)
{
    using irr::core::vector3d;
    node->updateAbsolutePosition(false);
    const bool jump = strstr(node->getUID(), jumpNodeMarker) != 0;
    if (node->getType() == colladaMeshNode || node->getType() == colladaSkinnedNode) {
        // Branch-prediction hints only (no code): the no-code prefetches mark guarded
        // calls and the one-field aggregate tests are known false after SRA, so the
        // jump-marker test block gets retail's frequency and trace position.
        if (strstr(node->getUID(), planeNodeMarker)) {
            __builtin_prefetch(node);
            if (({ struct L { int k; } u = { 0 }; L t = u; t.k == 1; })) {
                __builtin_prefetch(node);
                goto planeFail;
            }
            goto marker;
        }
        planeFail:
        if (jump)
            goto marker;
    } else if (({ struct L { int k; } u = { 0 }; L t = u; t.k == 1; })) {
        __builtin_prefetch(node);
        goto planeFail;
    }
    goto children;
    marker: {
        node->setVisible(false);
        // Branch-likelihood hint (documented): marker meshes are quads.
        if (__builtin_expect(reinterpret_cast<StaticMeshBufferView*>(static_cast<irr::scene::IMeshSceneNode*>(node)->getMesh()->getMeshBuffer(0))->getVertexCount() != 4, 0))
            return;
        StaticBodyDef* body = new StaticBodyDef;
        const vector3d<float> position = node->getAbsolutePosition();
        const vector3d<float> angles = _ZNK3irr4core8CMatrix4IfE18getRotationDegreesEv(&node->getAbsoluteTransformation());
        StaticBodyDef* const target = body;
        b2Vec2 p;
        p.y = position.Y / 100.0f;
        p.x = position.X / 100.0f;
        target->position = p;
        const float angle = angles.Z * 0.01745329238474369f;
        body->angle = angle;
        transform->updateAbsolutePosition(false);
        irr::scene::IMeshBuffer* mesh = static_cast<irr::scene::IMeshSceneNode*>(node)->getMesh()->getMeshBuffer(0);
        int start = 0;
        if (__builtin_expect(({ struct L { int k; } u = { 0 }; L t = u; t.k != 0; }), 0)) goto scanStart;
        if (jump) {
            scanStart:
            // Prediction hints only (no code): the aggregate-hidden 4, the expected-false
            // continue and the no-code prefetch give the scan loop the iteration estimate
            // that rotates it into retail's block order.
            for (; start < ({ struct L { int k; } u = { 4 }; L t = u; t.k; }); ++start) {
                if (mesh->getPosition(start).X < 0.0f && mesh->getPosition(start).Y < 50.0f) {
                    if (__builtin_expect(({ struct L { int k; } u = { 0 }; L t = u; t.k != 0; }), 0))
                        continue;
                    break;
                } else
                    __builtin_prefetch(node);
            }
        }
        vector3d<float> vertices[4];
        if (jump) { unsigned char identifier; unsigned int end;
            // Exit as a separate XOR test (no early iteration count, retail i != end order);
            // the known-false aggregate break and the no-code prefetch on the guard's skip
            // path only restore this loop's estimated frequencies.
            unsigned int i = start; end = i + 4; if (i < end) for (;;) {
                if (({ struct L { int k; } u = { 0 }; L t = u; t.k != 0; })) break; rotateVectInto(transform->getAbsoluteTransformation(), vertices[i - start], mesh->getPosition(i & 3)); const unsigned int left = ++i ^ end; if (left == 0) break; } else __builtin_prefetch(node);
            const float height = transform->getAbsoluteTransformation()[14]; StaticBodyDef* const target = body; identifier = _ZZN9GS3DStuff18CreateStaticBodiesEPN3irr5scene10ISceneNodeES3_S3_S3_E2ID++;
            target->userData = new StaticBodyData(height + vertices[0].Z, height + vertices[1].Z,
                height + vertices[2].Z, height + vertices[3].Z, true,
                identifier);
        } else
            goto elseData;
        b2PolygonDef* polygon;
        polyStart:
        polygon = new b2PolygonDef;
        {
        if (jump) {
            // Both native virtual queries are retained although their results are unused.
            transform->getAbsoluteTransformation();
            transform->getAbsoluteTransformation();
            const irr::core::quaternion rotation(0.0f, 0.0f, angle);
            for (unsigned int i = 0; i < 4; ++i) {
                polygon->vertices[i].x = (rotation * vertices[i]).X / 100.0f;
                polygon->vertices[i].y = (rotation * vertices[i]).Y / 100.0f;
            }
        } else if (!mesh->getIndices()[3] || !mesh->getIndices()[4] || !mesh->getIndices()[5]) {
            // No-code hint: k's final value (4) is only known after the loop optimisers, so
            // endx == end is copy-propagated into the exit XOR after reassociation and the
            // compare keeps retail's operand order.
            { const unsigned int end = start + 4; unsigned int i = start; unsigned int k = 0; do ++k; while (k < 4); const unsigned int endx = end + (k - 4); if (i < end) for (;;) {
                // Known false after SRA; only lowers this loop's estimated frequency.
                if (__builtin_expect(({ struct L { int k; } u = { 0 }; L t = u; t.k != 0; }), 1)) break;
                const vector3d<float>& vertex = mesh->getPosition(i & 3);
                const float y = vertex.Y;
                polygon->vertices[i - start].x = vertex.X / 100.0f;
                polygon->vertices[i - start].y = y / 100.0f;
                const unsigned int left = ++i ^ endx;
                if (left == 0) break;
            } }
        } else {
            // No-code hint: k's final value (4) is only known after the loop optimisers, so
            // endx == end is copy-propagated into the exit XOR after reassociation and the
            // compare keeps retail's operand order.
            { const unsigned int end = start + 4; unsigned int i = start; unsigned int k = 0; do ++k; while (k < 4); const unsigned int endx = end + (k - 4); if (i < end) for (;;) {
                const unsigned int index = i & 3;
                vector3d<float> vertex;
                if (index == 2)
                    vertex = mesh->getPosition(3);
                else if (index == 3)
                    vertex = mesh->getPosition(2);
                else
                    vertex = mesh->getPosition(index);
                polygon->vertices[i - start].x = vertex.X / 100.0f;
                polygon->vertices[i - start].y = vertex.Y / 100.0f;
                const unsigned int left = ++i ^ endx;
                if (left == 0) break;
            } }
        }
        polygon->vertexCount = 4;
        polygon->density = 1.0f;
        polygon->restitution = 0.0f;
        polygon->filter.categoryBits = 1;
        polygon->filter.maskBits = 0xFFFF;
        CollisionBodyDef* data = static_cast<CollisionBodyDef*>(owner->getGameData());
        if (!data) {
            data = new CollisionBodyDef;
            owner->setGameData(data);
        }
        CollisionBodyDefView* view = reinterpret_cast<CollisionBodyDefView*>(data);
        view->bodyDefinitions->push_back(reinterpret_cast<b2BodyDef*&>(body));
        view->polygonDefinitions->push_back(polygon);
        irr::scene::ISceneNode* parent = node->getParent();
        node->remove();
        if (parent)
            CCustomSceneManager::CleanParents(parent);
        return;
        }
        elseData: {
            const irr::core::aabbox3d<float>& bounds = transform->getTransformedBoundingBox();
            const float upper = bounds.MaxEdge.Z;
            const float lower = bounds.MinEdge.Z;
            body->userData = new StaticBodyData(0, lower, upper, 0.0f, 0.0f, false, 0);
        }
        goto polyStart;
    }
    children:
    for (irr::scene::SceneNodeList::Node* child = node->getChildren().begin();
         child != node->getChildren().end();) {
        irr::scene::ISceneNode* entry = child->value;
        child = child->next;
        _ZN9GS3DStuff18CreateStaticBodiesEPN3irr5scene10ISceneNodeES3_S3_S3_(entry, owner, transform, context);
    }
}
#endif

// No-code DECL_UID pad (12 enumerators): keeps the following functions' temporaries ordered as in retail.
enum { WCH_CSB_PAD0, WCH_CSB_PAD1, WCH_CSB_PAD2, WCH_CSB_PAD3, WCH_CSB_PAD4, WCH_CSB_PAD5, WCH_CSB_PAD6, WCH_CSB_PAD7, WCH_CSB_PAD8, WCH_CSB_PAD9, WCH_CSB_PAD10, WCH_CSB_PAD11 };

void GS3DStuff::AddToSceneMgr(irr::scene::ISceneNode* node, irr::scene::ISceneNode* parent)
{
    node->updateAbsolutePosition(false);
    irr::scene::SceneNodeList::Node* child = node->getChildren().begin();
    while (child != node->getChildren().end()) {
        irr::scene::ISceneNode* current = child->value;
        child = child->next;
        AddToSceneMgr(current, parent);
    }

    const int type = node->getType();
    const int octTreeNode = 0x7474636f;
    if (type == octTreeNode || type == colladaMeshNode || type == colladaSkinnedNode) {
        node->updateAbsolutePosition(false);
        node->setPosition(node->getAbsolutePosition());
        node->setRotation(irr::core::quaternion(node->getAbsoluteTransformation()));
        node->SetOption(irr::scene::SceneOption1, node->getAnimators().getSize() == 0);

        if (type == colladaMeshNode || type == colladaSkinnedNode) {
            irr::scene::IMeshSceneNode* meshNode = static_cast<irr::scene::IMeshSceneNode*>(node);
            for (unsigned int i = 0; i < meshNode->getMesh()->getMeshBufferCount(); ++i) {
                meshNode->getMesh()->getMeshBuffer(i)->setHardwareMappingHint(
                    irr::scene::EHM_STATIC, irr::scene::EBT_VERTEX_AND_INDEX);
            }
        }

        parent->addChild(node);
        node->removeAll();
    }
}

extern "C" void _ZN10DataStreamD1Ev(void*) __attribute__((weak));

void GS3DStuff::loadPerformanceProfile(const char* name)
{
    ResStream resource(name, 1);
#if defined(__APPLE__)
    // iPad: a plain local whose inline destructor leaves no code.
    DataStream stream(resource, DataStream::BigEndian);
#else
    unsigned int streamStorage[sizeof(DataStream) / sizeof(unsigned int)];
    DataStream& stream = *new (streamStorage) DataStream(resource, DataStream::BigEndian);
#endif
    stream.ReadInt();
    for (int index = 0; index < s_perfConfig; ++index) {
        stream.Skip(stream.ReadInt());
    }
    stream.ReadInt();
    s_phonePerformanceProfile.Read(stream);
    if (!s_phonePerformanceProfile.textureNameSuffix[0]) {
        delete[] s_phonePerformanceProfile.textureNameSuffix;
        s_phonePerformanceProfile.textureNameSuffix = 0;
    }
    stream.Stream::Close();
    resource.BufferStream::Close();
#if !defined(__APPLE__)
    // iPad does not call the DataStream destructor here.
    _ZN10DataStreamD1Ev(&stream);
#endif
}

namespace {
const char selectorPath[] WCH_SECTION(".rodata.perf_selector") = "./PhonePerformanceSelector.array";
}

void GS3DStuff::setPerformanceType(const char* name)
{
    ResStream resource(selectorPath, 1);
    DataStream stream(resource, DataStream::BigEndian);
    const int configs = stream.ReadInt();
    s_perfConfig = 0;
    for (int index = 0; index < configs; ++index) {
        const int names = stream.ReadInt();
        for (int i = 0; i < names; ++i) {
            char* profile = stream.ReadAndAllocateString();
            if (strcmp(name, profile) == 0) {
                s_perfConfig = index;
                delete[] profile;
                goto finish;
            }
            delete[] profile;
        }
    }
finish:
    stream.Close();
    resource.Close();
}

#if defined(__APPLE__)
#include "../missions/SideMissionManager.h"
void GS3DStuff::unload()
{
    Application* application = Application::GetInstance();
    application->GetControlManager()->lock();
    static_cast<Race*>(ScriptManager::getInstance()->getRace())->reset();
    AIManager::getInstance()->clean();
    ScriptManager::getInstance()->unload();
    GameObjectManager::s_gom->Clear();
    Character::freeBloodObjects();
    SceneNodeManager::getInstance()->tearDown();

    if (application->GetHudManager()->minimap)
        static_cast<MiniMap*>(application->GetHudManager()->minimap)->deregisterAllForMapTracking();
    application->GetHudManager()->init();

    for (int index = 0; static_cast<unsigned int>(index) < lightsNodes.used; ++index)
        lightsNodes.data[index]->remove();
    lightsNodes.clear();

    freeGameData(Application::GetInstance()->GetDevice()->getSceneManager()->getRootSceneNode());
    if (sunNode)
        sunNode->drop();
    sunNode = 0;
    CameraManager::getInstance()->clean();
    PhysicAttributes::Clean();
    PhysicAttributes::s_heightmap = 0;
    Character::cleanTimelineController();
    Lock::clean();
    SideMissionManager::clean();
    SafeDelete(sceneOcttree);
    playerTest = 0;
    SpawnPoint::ClearAllSpawnInstances();
    PhysicAttributes::CleanWorld();
    if (s_TrailMgr) {
        s_TrailMgr->CleanUp();
        SafeDelete(s_TrailMgr);
    }
    LevelObject::freeHighlights();
    Map::getInstance()->clean();

    SafeDelete(VisibleNodes);
    SafeDelete(LastVisibleNodes);
    SafeDelete(VisibleSceneNodes);
    SafeDelete(LastVisibleSceneNodes);
    SafeDelete(VisibleSpawnPoint);

    irr::scene::ISceneManager* manager = application->GetDevice()->getSceneManager();
    manager->removeAll();
    reinterpret_cast<CCustomSceneManager*>(manager)->clean();
    Application::GetInstance()->GetWeaponManager()->clean();
    GSLoading::setGameLoaded(false);
    Item::resetAchievementCounters();
    Shop::resetAchievementCounters();

    const float musicVolume = SoundManager::getInstance()->playbackVolume;
    const float effectsVolume = SoundManager::getInstance()->effectsPlaybackVolume;
    Vehicle::UnRegisterCarSoundsCallbacks();
    Application::GetInstance()->UnRegisterForUpdate(SoundManager::getInstance());
    SoundManager::getInstance()->clear();
    SoundManager::getInstance()->init();
    Application::GetInstance()->RegisterForUpdate(SoundManager::getInstance());
    SoundManager::getInstance()->allocBuffers();
    SoundManager::getInstance()->setMusicVolume(musicVolume);
    SoundManager::getInstance()->setSfxVolume(effectsVolume);
    Vehicle::RegisterCarSoundsCallbacks();
}
#else
void GS3DStuff::unload()
{
    Application* application = Application::GetInstance();
    application->GetControlManager()->lock();
    static_cast<Race*>(ScriptManager::getInstance()->getRace())->reset();
    AIManager::getInstance()->clean();
    ScriptManager::getInstance()->unload();
    GameObjectManager::s_gom->Clear();
    Character::freeBloodObjects();
    SceneNodeManager::getInstance()->tearDown();

    if (application->GetHudManager()->minimap)
        static_cast<MiniMap*>(application->GetHudManager()->minimap)->deregisterAllForMapTracking();
    application->GetHudManager()->init();

    for (int index = 0; static_cast<unsigned int>(index) < lightsNodes.used; ++index)
        lightsNodes.data[index]->remove();
    ::operator delete(lightsNodes.data);
    lightsNodes.data = 0;
    lightsNodes.used = 0;
    lightsNodes.allocated = 0;
    lightsNodes.is_sorted = true;

    freeGameData(Application::GetInstance()->GetDevice()->getSceneManager()->getRootSceneNode());
    if (sunNode)
        sunNode->drop();
    sunNode = 0;
    CameraManager::getInstance()->clean();
    PhysicAttributes::Clean();
    PhysicAttributes::s_heightmap = 0;
    Character::cleanTimelineController();
    Lock::clean();
    SafeDelete(sceneOcttree);
    playerTest = 0;
    SpawnPoint::ClearAllSpawnInstances();
    PhysicAttributes::CleanWorld();
    if (s_TrailMgr) {
        s_TrailMgr->CleanUp();
        delete s_TrailMgr;
        s_TrailMgr = 0;
    }
    LevelObject::freeHighlights();
    Map::getInstance()->clean();

    SafeDelete(VisibleNodes);
    SafeDelete(LastVisibleNodes);
    SafeDelete(VisibleSceneNodes);
    SafeDelete(LastVisibleSceneNodes);
    SafeDelete(VisibleSpawnPoint);

    irr::scene::ISceneManager* manager = application->GetDevice()->getSceneManager();
    manager->removeAll();
    reinterpret_cast<CCustomSceneManager*>(manager)->clean();
    Application::GetInstance()->GetWeaponManager()->clean();
    GSLoading::setGameLoaded(false);

    while (SoundManager::getInstance()->isSoundPlaying(218))
        SoundManager::getInstance()->update(0.0);

    Item::resetAchievementCounters();
    Shop::resetAchievementCounters();

    const float musicVolume = SoundManager::getInstance()->playbackVolume;
    const float effectsVolume = SoundManager::getInstance()->effectsPlaybackVolume;
    Vehicle::UnRegisterCarSoundsCallbacks();
    Application::GetInstance()->UnRegisterForUpdate(SoundManager::getInstance());
    SoundManager::getInstance()->clear();
    SoundManager::getInstance()->init();
    Application::GetInstance()->RegisterForUpdate(SoundManager::getInstance());
    SoundManager::getInstance()->allocBuffers();
    SoundManager::getInstance()->setMusicVolume(musicVolume);
    SoundManager::getInstance()->setSfxVolume(effectsVolume);
    Vehicle::RegisterCarSoundsCallbacks();
}
#endif

/* basic_string<char>::_M_append follows STLport 5.x _string.c.
 * Copyright (c) 1994 Hewlett-Packard Company
 * Copyright (c) 1996,1997 Silicon Graphics Computer Systems, Inc.
 * Copyright (c) 1997 Moscow Center for SPARC Technology
 * Copyright (c) 1999 Boris Fomitchev
 * Distributed under the notice reproduced above in this file.
 * Modified: char-only private view with the allocator and length-error calls
 * bound to their native symbols; helper bodies written inline.
 */
extern "C" {
char* _ZNSaIcE8allocateEjRj(std::allocator<char>*, unsigned int, unsigned int&) __attribute__((weak));
void _ZNK9stlp_priv12_String_baseIcSaIcEE21_M_throw_length_errorEv(const void*) __attribute__((weak, noreturn));
}
namespace std {
template<class T> struct char_traits;
template<class T, class Traits = char_traits<T>, class Alloc = allocator<T> >
class basic_string {
public:
    typedef unsigned int size_type;
    basic_string& append(const T* text);
private:
    struct Proxy : public Alloc { T* _M_data; };
    union Buffers { T* _M_dynamic_buf; T _M_static_buf[16]; } _M_buffers;
    T* _M_finish;
    Proxy _M_end_of_storage;
    bool _M_using_static_buf() const
    { return _M_end_of_storage._M_data == _M_buffers._M_static_buf + 16; }
    const T* _M_Start() const
    { return _M_using_static_buf() ? _M_buffers._M_static_buf : _M_buffers._M_dynamic_buf; }
    T* _M_Finish() { return _M_finish; }
    size_type size() const { return _M_finish - _M_Start(); }
    size_type max_size() const { return size_type(-1) / sizeof(T) - 1; }
    size_type capacity() const { return (_M_end_of_storage._M_data - _M_Start()) - 1; }
    void _M_throw_length_error() const __attribute__((noreturn))
    { _ZNK9stlp_priv12_String_baseIcSaIcEE21_M_throw_length_errorEv(this); }
    void _M_reset(T* start, T* finish, T* end)
    {
        _M_buffers._M_dynamic_buf = start;
        _M_finish = finish;
        _M_end_of_storage._M_data = end;
    }
    static void _M_construct_null(T* p) { *p = 0; }
    static T* __ucopy(const T* first, const T* last, T* result)
    {
        T* cur = result;
        for (int n = last - first; n > 0; --n) {
            *cur = *first;
            ++first;
            ++cur;
        }
        return cur;
    }
    static const size_type& max_ref(const size_type& a, const size_type& b) { return a < b ? b : a; }
    basic_string& _M_append(const T* first, const T* last) __attribute__((weak));
};
template<>
basic_string<char>& basic_string<char>::_M_append(const char* first, const char* last)
{
    if (first != last) {
        const size_type old_size = size();
        int n = last - first;
        if (n > max_size() || old_size > max_size() - n)
            _M_throw_length_error();
        if (old_size + n > capacity()) {
            size_type len = old_size + max_ref(old_size, static_cast<size_type>(n)) + 1;
            char* new_start = _ZNSaIcE8allocateEjRj(&_M_end_of_storage, len, len);
            char* new_finish = new_start;
            new_finish = __ucopy(_M_Start(), _M_Finish(), new_start);
            new_finish = __ucopy(first, last, new_finish);
            _M_construct_null(new_finish);
            if (_M_buffers._M_static_buf + 16 != _M_end_of_storage._M_data &&
                _M_buffers._M_dynamic_buf != 0)
                ::operator delete(_M_buffers._M_dynamic_buf);
            _M_reset(new_start, new_finish, new_start + len);
        } else {
            const char* f1 = first;
            ++f1;
            if (_M_using_static_buf()) {
                char* res = _M_Finish() + 1;
                int count = last - f1;
                if (count != 0)
                    memcpy(res, f1, count);
            } else
                __ucopy(f1, last, _M_Finish() + 1);
            _M_construct_null(_M_Finish() + n);
            *_M_finish = *first;
            _M_finish += n;
        }
    }
    return *this;
}
template<>
basic_string<char>& basic_string<char>::append(const char* text)
{
    return _M_append(text, text + strlen(text));
}
}


#include "../combat/Weapon.h"
#include "../combat/BulletTraceManager.h"
#include "../combat/WeaponManager.h"
#include "../hud/MenuManager.h"
#include "../ui/MainMenu.h"
#include "../core/Rect.h"

namespace irr { namespace scene {
// Observed call-only primary interface. The scene-node receiver is at +4.
class IBillboardSceneNode {
public:
    virtual void setSize(const core::dimension2d<float>&) = 0;
};
class CSceneManager { public: void collectAllNodes(); };
} }
extern "C" void _ZN11OctTreeAABBC1EPN3irr5scene10ISceneNodeEj(OctTreeAABB*, irr::scene::ISceneNode*, unsigned int) __attribute__((weak));
extern "C" int _ZNK11MenuManager11getPlaylistEv(const MenuManager*);
extern "C" bool _ZN13ScriptManager7debugOnE;

extern "C" {
static const int LoadingPercents[14] = {1,1,2,4,2,3,3,2,2,5,3,2,2,1};
}
// Loader-local definition of the SDK lifetime adapter; no shared-header body.
inline irr::core::quaternion::quaternion(irr::core::quaternion::uninitialized_t) {}

namespace {
static const char loadingProfile[] WCH_SECTION(".rodata.gs_load_profile") = "./PhonePerformanceProfiles.gmap";
static const char loadingSun[] WCH_SECTION(".rodata.gs_load_sun") = "sun_dummy-node";
static const char loadingHeightmap[] WCH_SECTION(".rodata.gs_load_heightmap") = "./santa_monica_heightmap.bdae";
static const char loadingNavigation[] WCH_SECTION(".rodata.gs_load_navigation") = "./nav_mesh_arrays.bin";
static const char loadingBackground[] WCH_SECTION(".rodata.gs_load_background") = "./backgroundTex.tga";
static const char loadingGlow[] WCH_SECTION(".rodata.gs_load_glow") = "./add-glow.tga";
static const char loadingMainMenu[] WCH_SECTION(".rodata.gs_load_main_menu") = "MainMenu";
static const char loadingMissions[] WCH_SECTION(".rodata.gs_load_missions") = "./Missions.gmap";
static const char loadingScripts[] WCH_SECTION(".rodata.gs_load_scripts") = "./allscripts.gmap";
static const char loadingHighlights[] WCH_SECTION(".rodata.gs_load_highlights") = "./Highlights.array";
static const char loadingBloodPuddle[] WCH_SECTION(".rodata.gs_load_blood_puddle") = "./blood_puddle.bdae";
static const char loadingBloodParticle[] WCH_SECTION(".rodata.gs_load_blood_particle") = "./p_blood_00.bdae";
struct LoadingApplicationFields { unsigned char prefix[88]; int targetFrameRate; };
struct LoadingObjectFields { unsigned char prefix[16]; irr::scene::ISceneNode* sceneNode; };
#if defined(__APPLE__)
struct LoadingType15Fields { unsigned char prefix[108]; int value; };
#else
struct LoadingType15Fields { unsigned char prefix[88]; int value; };
#endif
struct LoadingRenderableFields { unsigned char prefix[8]; unsigned int count; };
inline __attribute__((always_inline)) irr::core::quaternion makeLoadingQuaternion(float x, float y, float z)
{
    irr::core::quaternion result((irr::core::quaternion::uninitialized_t()));
    result.set(x, y, z);
    return result;
}

inline irr::scene::ISceneNode& loadingBillboardNode(irr::scene::IBillboardSceneNode& billboard)
{
    return *reinterpret_cast<irr::scene::ISceneNode*>(reinterpret_cast<unsigned char*>(&billboard) + 4);
}
}

#include "../vehicles/CarSoundCallbacks.h"
extern "C" void _ZN11MenuManager8tearDownEv(MenuManager*);

namespace {
template<class T>
inline __attribute__((always_inline)) void deletePointerArray(irr::core::array<T*>* storage)
{
    if (storage) {
        if (storage->free_when_destroyed)
            ::operator delete(storage->data);
        delete storage;
    }
}
template<class T>
inline __attribute__((always_inline)) void deletePointerArraySplit(irr::core::array<T*>* storage)
{
    if (storage) {
        if (!storage->free_when_destroyed) {
            ::operator delete(storage);
        } else {
            ::operator delete(storage->data);
            ::operator delete(storage);
        }
    }
}
}

#if defined(__APPLE__)
namespace {
// iPad deletes the arrays here without clearing the pointers.
template<class T>
inline __attribute__((always_inline)) void deleteArray(irr::core::array<T*>* storage)
{
    if (storage) {
        irr::core::arrayDestroy(*storage);
        ::operator delete(storage);
    }
}
}

void GS3DStuff::tearDown()
{
    AIManager::getInstance()->clean();
    GameObjectManager::s_gom->Clear();
    SceneNodeManager::getInstance()->tearDown();
    ScriptManager::getInstance()->tearDown();
    _ZN11MenuManager8tearDownEv(MenuManager::getInstance());

    for (int index = 0; static_cast<unsigned int>(index) < lightsNodes.used; ++index)
        lightsNodes.data[index]->remove();
    lightsNodes.clear();

    freeGameData(Application::GetInstance()->GetDevice()->getSceneManager()->getRootSceneNode());
    if (sunNode)
        sunNode->drop();
    CameraManager::getInstance()->clean();
    PhysicAttributes::Clean();
    Character::cleanTimelineController();
    Lock::clean();
    SideMissionManager::clean();
    SafeDelete(sceneOcttree);
    SpawnPoint::ClearAllSpawnInstances();
    SafeDelete(playerTest);
    PhysicAttributes::CleanWorld();
    if (s_TrailMgr) {
        s_TrailMgr->CleanUp();
        delete s_TrailMgr;
        s_TrailMgr = 0;
    }
    LevelObject::freeHighlights();
    Map::getInstance()->clean();
    CarSounds::Clean();
    SoundManager::getInstance()->clear();

    deleteArray(VisibleNodes);
    deleteArray(LastVisibleNodes);
    deleteArray(VisibleSceneNodes);
    deleteArray(LastVisibleSceneNodes);
    deleteArray(VisibleSpawnPoint);
}
#else
void GS3DStuff::tearDown()
{
    AIManager::getInstance()->clean();
    GameObjectManager::s_gom->Clear();
    SceneNodeManager::getInstance()->tearDown();
    ScriptManager::getInstance()->tearDown();
    _ZN11MenuManager8tearDownEv(MenuManager::getInstance());

    for (int index = 0; static_cast<unsigned int>(index) < lightsNodes.used; ++index)
        lightsNodes.data[index]->remove();
    ::operator delete(lightsNodes.data);
    lightsNodes.data = 0;
    lightsNodes.used = 0;
    lightsNodes.allocated = 0;
    lightsNodes.is_sorted = true;

    freeGameData(Application::GetInstance()->GetDevice()->getSceneManager()->getRootSceneNode());
    if (sunNode)
        sunNode->drop();
    CameraManager::getInstance()->clean();
    PhysicAttributes::Clean();
    Character::cleanTimelineController();
    Lock::clean();
    SafeDelete(sceneOcttree);
    SpawnPoint::ClearAllSpawnInstances();
    delete playerTest;
    playerTest = 0;
    PhysicAttributes::CleanWorld();
    if (s_TrailMgr) {
        s_TrailMgr->CleanUp();
        delete s_TrailMgr;
        s_TrailMgr = 0;
    }
    LevelObject::freeHighlights();
    Map::getInstance()->clean();
    CarSounds::Clean();
    SoundManager::getInstance()->clear();

    deletePointerArraySplit(VisibleNodes);
    deletePointerArray(LastVisibleNodes);
    deletePointerArray(VisibleSceneNodes);
    deletePointerArraySplit(LastVisibleSceneNodes);
    deletePointerArraySplit(VisibleSpawnPoint);
}
#endif

extern "C" void _ZNK3irr4core8aabbox3dIfE8getEdgesEPNS0_8vector3dIfEE(const irr::core::aabbox3d<float>*,
    irr::core::vector3d<float>*) __attribute__((weak));
extern "C" bool _ZNK3irr4core8vector3dIfE6equalsERKS2_f(const irr::core::vector3d<float>*,
    const irr::core::vector3d<float>&, float) __attribute__((weak));

static inline void octAddInternalPoint(irr::core::aabbox3d<float>& box, float x, float y, float z)
{
    if (x>box.MaxEdge.X) box.MaxEdge.X=x;
    if (y>box.MaxEdge.Y) box.MaxEdge.Y=y;
    if (z>box.MaxEdge.Z) box.MaxEdge.Z=z;
    if (x<box.MinEdge.X) box.MinEdge.X=x;
    if (y<box.MinEdge.Y) box.MinEdge.Y=y;
    if (z<box.MinEdge.Z) box.MinEdge.Z=z;
}
static inline void octAddInternalPoint(irr::core::aabbox3d<float>& box, const irr::core::vector3d<float>& p)
{
    octAddInternalPoint(box, p.X, p.Y, p.Z);
}
// Evaluating the corner as arguments puts its loads in the loop header block,
// so ivopts meets the corners use before the children store (retail IV order).
static inline irr::core::aabbox3d<float> octChildBox(const irr::core::vector3d<float>& c, float x, float y, float z)
{
    irr::core::aabbox3d<float> b(c);
    octAddInternalPoint(b, x, y, z);
    return b;
}
static inline bool octLE(const irr::core::vector3d<float>& a, const irr::core::vector3d<float>& b)
{ return a.X<=b.X && a.Y<=b.Y && a.Z<=b.Z; }
static inline bool octGE(const irr::core::vector3d<float>& a, const irr::core::vector3d<float>& b)
{ return a.X>=b.X && a.Y>=b.Y && a.Z>=b.Z; }

#if defined(__APPLE__)
OctTreeAABB::OctTreeAABBNode::OctTreeAABBNode(
    int& count, int parentDepth, irr::core::array<RootNode*>* incoming,
    unsigned int limit, irr::core::aabbox3d<float> inputBounds)
    : bounds(), roots(0)
{
    using namespace irr::core;
    depth = parentDepth + 1;
    ++count;
    children[0] = 0;
    for (unsigned int i = 0; i < 8; ++i)
        children[i] = 0;

    if (!incoming->used) {
        SafeDelete(incoming);
        return;
    }

    bounds = inputBounds;
    vector3d<float> center;
    const vector3d<float> middle = _ZNK3irr4core8aabbox3dIfE9getCenterEv(&bounds);
    // Copied last component first, which gives the build's load order.
    center.Z = middle.Z;
    center.Y = middle.Y;
    center.X = middle.X;
    vector3d<float> corners[8];
    _ZNK3irr4core8aabbox3dIfE8getEdgesEPNS0_8vector3dIfEE(&bounds, corners);
    aabbox3d<float> childBounds;
    if (incoming->used > limit && !_ZNK3irr4core8vector3dIfE6equalsERKS2_f(&bounds.MinEdge, bounds.MaxEdge, 0.000001f)) {

    for (unsigned int i = 0; i < 8; ++i) {
        resetBox(childBounds, center);
        _ZN3irr4core8aabbox3dIfE16addInternalPointEfff(&childBounds, corners[i].X, corners[i].Y, corners[i].Z);
        // new array<RootNode*>(incoming->used): argument first, pointer kept after the constructor
        const unsigned int capacity = incoming->used;
        array<RootNode*>* const created = static_cast<array<RootNode*>*>(::operator new(sizeof(array<RootNode*>)));
        _ZN3irr4core5arrayIPN11OctTreeAABB8RootNodeENS0_12irrAllocatorIS4_EEEC1Ej(created, capacity);
        array<RootNode*>* childRoots = created;
        unsigned int intersections = 0;
        for (unsigned int j = 0; j < incoming->used; ++j) {
            if (_ZNK3irr4core8aabbox3dIfE17intersectsWithBoxERKS2_(&childBounds, incoming->data[j]->bounds)) {
                childRoots->push_back(incoming->data[j]);
                ++intersections;
            }
        }
        if (intersections) {
            childRoots->reallocate(intersections);
            children[i] = new OctTreeAABBNode(count, depth, childRoots, limit, childBounds);
        } else {
            SafeDelete(childRoots);
        }
    }

    if (depth != 1)
        SafeDelete(incoming);
    } else {
        roots = incoming;
    }
}
#else
OctTreeAABB::OctTreeAABBNode::OctTreeAABBNode(
    int& count, int parentDepth, irr::core::array<RootNode*>* incoming,
    unsigned int limit, irr::core::aabbox3d<float> inputBounds)
    : bounds(), roots(0)
{
    using namespace irr::core;
    depth = parentDepth + 1;
    ++count;
    children[0] = 0;
    for (unsigned int i = 0; i < 8; ++i)
        children[i] = 0;

    if (!incoming->used) {
        SafeDelete(incoming);
        return;
    }

    bounds = inputBounds;
    const vector3d<float> center = (bounds.MinEdge + bounds.MaxEdge) * 0.5f;
    vector3d<float> corners[8];
    _ZNK3irr4core8aabbox3dIfE8getEdgesEPNS0_8vector3dIfEE(&bounds, corners);
    if (incoming->used <= limit || ({
            const bool flat = _ZNK3irr4core8vector3dIfE6equalsERKS2_f(&bounds.MinEdge, bounds.MaxEdge, 0.000001f);
            // Identical arms (crossjumped after reload, no code; the selecting test is then
            // deleted).  The first four compares (this in r9, the spilled count and limit, the
            // &incoming equivalence) each take one reload, so reload's spill-register rotation
            // ends on r6 and the roots store and the loop preheader reload into r1/r2/r3 as in
            // retail.  The remaining compares inherit those reloads; they only add RTL insns so
            // gcse1's hash table has 77 buckets (PRE gives the reallocate literal the lower
            // stack slot, as in retail).
            if (__builtin_expect(reinterpret_cast<unsigned long>(this) > 1 && reinterpret_cast<unsigned long>(&count) > 1
                                 && limit > 1 && reinterpret_cast<unsigned long>(&incoming) > 1
                                 && limit > 2 && &incoming != reinterpret_cast<array<RootNode*>**>(2)
                                 && limit > 3 && &incoming != reinterpret_cast<array<RootNode*>**>(3)
                                 && limit > 4 && &incoming != reinterpret_cast<array<RootNode*>**>(4)
                                 && limit > 5 && &incoming != reinterpret_cast<array<RootNode*>**>(5)
                                 && limit > 6 && &incoming != reinterpret_cast<array<RootNode*>**>(6)
                                 && limit > 7 && &incoming != reinterpret_cast<array<RootNode*>**>(7)
                                 && limit > 8 && &incoming != reinterpret_cast<array<RootNode*>**>(8)
                                 && limit > 9 && &incoming != reinterpret_cast<array<RootNode*>**>(9)
                                 && limit > 10 && &incoming != reinterpret_cast<array<RootNode*>**>(10)
                                 && limit > 11 && &incoming != reinterpret_cast<array<RootNode*>**>(11), 0)) {
                if (flat)
                    goto leafRoots;
            } else {
                if (flat)
                    goto leafRoots;
            }
            false;
        })) {
    leafRoots:
        roots = incoming;
        return;
    }

    for (unsigned int i = 0; i < 8; ++i) {
        aabbox3d<float> childBounds = octChildBox(center, corners[i].X, corners[i].Y, corners[i].Z);
        const unsigned int capacity = incoming->used;
        array<RootNode*>* const created = newPointerArray<RootNode>();
        created->reallocate(capacity);
        array<RootNode*>* childRoots = created;
        unsigned int intersections = 0;
        for (unsigned int j = 0; j < incoming->used; ++j) {
            RootNode*& root = incoming->data[j];
            const aabbox3d<float>& box = root->bounds;
            if ((octLE(childBounds.MinEdge, box.MaxEdge) && octGE(childBounds.MaxEdge, box.MinEdge))) {
                childRoots->push_back(root);
                ++intersections;
            }
        }

        if (intersections) {
            // Two dead corner loads plus the grown and child copies emit no code;
            // DCE releases their SSA names, which SRA later recycles, so the
            // childBounds MinEdge PHIs outrank the box loads and the intersection
            // compares keep retail's box-first (fcmpge) orientation.
            { float dead0_ = corners[i].Y; (void)dead0_; }
            { float dead1_ = corners[i].Y; (void)dead1_; }
            const unsigned int grown = intersections;
            childRoots->reallocate(grown);
            OctTreeAABBNode* const child = new OctTreeAABBNode(count, depth, childRoots, limit, childBounds);
            children[i] = child;
        } else {
            SafeDelete(childRoots);
        }
    }

    if (depth != 1)
        SafeDelete(incoming);
}
#endif
#if defined(__APPLE__)
// No-code DECL_UID pad (58 enumerators): gives every array<T>::reallocate below retail's compare order.
enum {
    WCH_OCT_IPAD0, WCH_OCT_IPAD1, WCH_OCT_IPAD2, WCH_OCT_IPAD3, WCH_OCT_IPAD4, WCH_OCT_IPAD5, WCH_OCT_IPAD6, WCH_OCT_IPAD7,
    WCH_OCT_IPAD8, WCH_OCT_IPAD9, WCH_OCT_IPAD10, WCH_OCT_IPAD11, WCH_OCT_IPAD12, WCH_OCT_IPAD13, WCH_OCT_IPAD14, WCH_OCT_IPAD15,
    WCH_OCT_IPAD16, WCH_OCT_IPAD17, WCH_OCT_IPAD18, WCH_OCT_IPAD19, WCH_OCT_IPAD20, WCH_OCT_IPAD21, WCH_OCT_IPAD22, WCH_OCT_IPAD23,
    WCH_OCT_IPAD24, WCH_OCT_IPAD25, WCH_OCT_IPAD26, WCH_OCT_IPAD27, WCH_OCT_IPAD28, WCH_OCT_IPAD29, WCH_OCT_IPAD30, WCH_OCT_IPAD31,
    WCH_OCT_IPAD32, WCH_OCT_IPAD33, WCH_OCT_IPAD34, WCH_OCT_IPAD35, WCH_OCT_IPAD36, WCH_OCT_IPAD37, WCH_OCT_IPAD38, WCH_OCT_IPAD39,
    WCH_OCT_IPAD40, WCH_OCT_IPAD41, WCH_OCT_IPAD42, WCH_OCT_IPAD43, WCH_OCT_IPAD44, WCH_OCT_IPAD45, WCH_OCT_IPAD46, WCH_OCT_IPAD47,
    WCH_OCT_IPAD48, WCH_OCT_IPAD49, WCH_OCT_IPAD50, WCH_OCT_IPAD51, WCH_OCT_IPAD52, WCH_OCT_IPAD53, WCH_OCT_IPAD54, WCH_OCT_IPAD55,
    WCH_OCT_IPAD56, WCH_OCT_IPAD57
};
#endif
// No-code DECL_UID pad (5 enumerators): keeps later functions' temporaries ordered as in retail.
enum { WCH_OCT_PAD0, WCH_OCT_PAD1, WCH_OCT_PAD2, WCH_OCT_PAD3, WCH_OCT_PAD4 };

#if defined(__APPLE__)
#include "../missions/SideMissionManager.h"
#include "../persistence/SaveGame.h"
extern "C" {
void unknown9ce28(irr::scene::ISceneManager* self, float distance) __asm__("__ZN23CLowResCitySceneManager12setNearPlaneEf");
}
irr::video::E_ORTHO_ORIENTATION unknown4ee22c = irr::video::OrthoOrientation3; // screen orientation
#define WCH_LOAD_TYPE_OFFSET 72
// The second scene manager, made on first use.
#define WCH_SECOND_MANAGER(custom) reinterpret_cast<irr::scene::ISceneManager*>(unknown9d458(reinterpret_cast<irr::scene::ISceneManager*>(custom)))
#define WCH_LOAD_GAME_LOADED false
#define WCH_LOAD_DRAW_ALL false
#define WCH_LOAD_ORIENTATION unknown4ee22c
#else
#define WCH_LOAD_TYPE_OFFSET 40
#define WCH_LOAD_GAME_LOADED true
#define WCH_LOAD_DRAW_ALL true
#define WCH_LOAD_ORIENTATION irr::video::OrthoOrientation0
#endif

int GS3DStuff::load(int step, int& percent)
{
    Application* application = Application::GetInstance();
    irr::IrrlichtDevice* device = application->GetDevice();
    irr::video::IVideoDriver* driver = device->getVideoDriver();
    irr::scene::ISceneManager* manager = device->getSceneManager();
    percent += LoadingPercents[step];
    switch (step) {
    case 0:
        loadPerformanceProfile(loadingProfile);
        SceneNodeManager::getInstance()->setup();
        driver->addMaterialRenderer(reinterpret_cast<irr::video::IMaterialRenderer*>(Application::GetInstance()->GetMaterialRenderer()), 0);
        return 1;
    case 1:
        driver->setOption(128, true);
        lastTime = device->getTimer()->getRealTime();
#if !defined(__APPLE__)
        reinterpret_cast<LoadingApplicationFields*>(application)->targetFrameRate = 100;
#endif
        return 2;
    case 2:
        GameObjectManager::Setup();
        LevelObject::setup();
#if defined(__APPLE__)
        MenuManager::getInstance()->unknown8ee7c();
#endif
        s_cityPartsNum = loadCityDesc(cityPartsFile, s_cityParts);
        s_curCityPart = 0;
        s_curCityStep = 0;
        city = 0;
        return 3;
    case 3: {
        WorldDescriptor descriptor(s_cityParts[s_curCityPart]);
        if (s_curCityStep == 0) {
            loadCityVisual(descriptor);
            ++s_curCityPart;
        } else {
            loadCityGameObjects(descriptor, true);
            ++s_curCityPart;
        }
        if (s_curCityPart >= s_cityPartsNum) {
            s_curCityPart = 0;
            ++s_curCityStep;
        }
        if (s_curCityPart < s_cityPartsNum && s_curCityStep <= 1)
            return 3;
        return 4;
    }
    case 4: {
        sunNode = city->getSceneNodeFromUID(loadingSun);
        ++sunNode->references;
        city->getSceneNodesFromType(irr::scene::ESNT_LIGHT, lightsNodes);
        for (int i = 0; i < lightsNodes.used; ++i) {
            irr::scene::ISceneNode* parent = lightsNodes.data[i]->getParent();
            manager->getRootSceneNode()->addChild(lightsNodes.data[i]);
            if (parent)
                CCustomSceneManager::CleanParents(parent);
            lightsNodes.data[i]->setRelativeTransformation(const_cast<irr::core::matrix4&>(lightsNodes.data[i]->getAbsoluteTransformation()));
        }
        irr::video::IVideoDriver* currentDriver = Application::GetInstance()->GetDevice()->getVideoDriver();
        SetMaterialTypeCondition(city, irr::video::MaterialType15, currentDriver->getTexture(cityPropsAlpha));
        SetMaterialTypeCondition(city, irr::video::MaterialType15, currentDriver->getTexture(cityPropsAlphaAlt));
#if defined(__APPLE__)
        sceneOcttree = new OctTreeAABB(city, 20);
#else
        OctTreeAABB* createdTree = static_cast<OctTreeAABB*>(::operator new(sizeof(OctTreeAABB)));
        _ZN11OctTreeAABBC1EPN3irr5scene10ISceneNodeEj(createdTree, city, 20);
        sceneOcttree = createdTree;
#endif
        SetVisibility(city, true);
        CCustomSceneManager* custom = reinterpret_cast<CCustomSceneManager*>(manager);
        custom->setBatchRoot(city);
        manager->disableCulling();
        reinterpret_cast<irr::scene::CSceneManager*>(manager)->collectAllNodes();
        manager->enableCulling();
        custom->compileBatch();
        custom->toggleCullBatch();
        reinterpret_cast<LoadingRenderableFields*>(custom->getRenderableNodeList())->count = 0;
#if defined(__APPLE__)
        // iPad: the far copy of the city lives in a second scene manager.
        manager->getRootSceneNode()->removeChild(city);
        SetMaterialTypeCondition(WCH_SECOND_MANAGER(custom)->getRootSceneNode(), irr::video::MaterialType15, currentDriver->getTexture(cityPropsAlpha));
        SetMaterialTypeCondition(WCH_SECOND_MANAGER(custom)->getRootSceneNode(), irr::video::MaterialType15, currentDriver->getTexture(cityPropsAlphaAlt));
        WCH_SECOND_MANAGER(custom)->disableCulling();
        reinterpret_cast<irr::scene::CSceneManager*>(WCH_SECOND_MANAGER(custom))->collectAllNodes();
        WCH_SECOND_MANAGER(custom)->enableCulling();
        reinterpret_cast<CCustomSceneManager*>(WCH_SECOND_MANAGER(custom))->compileBatch();
        reinterpret_cast<CCustomSceneManager*>(WCH_SECOND_MANAGER(custom))->toggleCullBatch();
        reinterpret_cast<LoadingRenderableFields*>(reinterpret_cast<CCustomSceneManager*>(WCH_SECOND_MANAGER(custom))->getRenderableNodeList())->count = 0;
        unknown9ce28(WCH_SECOND_MANAGER(custom), static_cast<float>(s_phonePerformanceProfile.unknown4));
        irr::scene::SceneNodeList::Node* child = WCH_SECOND_MANAGER(custom)->getRootSceneNode()->getChildren().begin();
        while (child != WCH_SECOND_MANAGER(custom)->getRootSceneNode()->getChildren().end()) {
            irr::scene::ISceneNode* current = child->value;
            const unsigned int next = reinterpret_cast<unsigned int>(child->next);
            child = reinterpret_cast<irr::scene::SceneNodeList::Node*>(next);
            // The integer copy hides from the loop test that the child is known to exist after this point.
            if (next == reinterpret_cast<unsigned int>(WCH_SECOND_MANAGER(custom)->getRootSceneNode()->getChildren().end()))
                break;
            // The manager's scene node base sits four bytes in.
            reinterpret_cast<irr::scene::ISceneNode*>(reinterpret_cast<char*>(WCH_SECOND_MANAGER(custom)) + 4)->removeChild(current);
        }
#endif
        return 5;
    }
    case 5:
        gom = GameObjectManager::s_gom;
        for (int i = 0; i < s_cityPartsNum; ++i) {
            WorldDescriptor descriptor(s_cityParts[i]);
            loadCityGameObjects(descriptor, false);
            delete[] s_cityParts[i];
        }
        delete[] s_cityParts;
        SpawnPoint::CreateAllSpawnInstances();
        CameraManager::getInstance();
#if defined(__APPLE__)
        CameraManager::getInstance()->getCamera()->setFarValue(static_cast<float>(s_phonePerformanceProfile.unknown0));
        SideMissionManager::init();
#else
        CameraManager::getInstance()->getCamera()->setFarValue(9000.0f);
#endif
        return 6;
    case 6: {
        irr::scene::ISceneNode* heightmap = irr::collada::CColladaDatabase::constructScene(loadingHeightmap, &irr::collada::CColladaDatabase::DefaultFactory);
        PhysicAttributes::CreateNeighborTris(heightmap, 0);
        heightmap->drop();
        PhysicAttributes::LoadArrays(const_cast<char*>(loadingNavigation));
        PhysicAttributes::InitWorld();
        LastVisibleNodes = newPointerArray<CollisionBodyDef>();
        VisibleNodes = newPointerArray<CollisionBodyDef>();
        LastVisibleSceneNodes = newPointerArray<irr::scene::ISceneNode>();
        VisibleSceneNodes = newPointerArray<irr::scene::ISceneNode>();
        VisibleSpawnPoint = newPointerArray<SpawnPoint>();
        return 7;
    }
    case 7: {
        driver->setOption(16, false);
        skyBox = new CustomSkyBoxSceneNode(driver->getTexture(loadingBackground), sunNode, 0);
        skyBoxTexture = skyBox->getMaterial(0).layers[0].texture;
        driver->setOption(16, true);
        manager->getRootSceneNode()->addChild(skyBox);
        skyBox->setRotation(makeLoadingQuaternion(-1.5707963705062866f, 0, 0));
        skyBox->drop();
        return 8;
    }
    case 8: {
        sunGlow = manager->addBillboardSceneNode(0, irr::core::dimension2d<float>(10,10),
            irr::core::vector3d<float>(0,0,0), -1,
            irr::video::SColor(255,255,255,255), irr::video::SColor(255,255,255,255));
        loadingBillboardNode(*sunGlow).setMaterialTexture(0, driver->getTexture(loadingGlow));
        loadingBillboardNode(*sunGlow).setMaterialType(irr::video::MaterialType13);
        loadingBillboardNode(*sunGlow).setMaterialFlag(irr::video::MaterialFlag2, false);
        loadingBillboardNode(*sunGlow).setMaterialFlag(static_cast<irr::video::E_MATERIAL_FLAG>(128), false);
        loadingBillboardNode(*sunGlow).setMaterialFlag(irr::video::MaterialFlag256, false);
        loadingBillboardNode(*sunGlow).setMaterialFlag(irr::video::MaterialFlag512, false);
        sunGlow->setSize(irr::core::dimension2d<float>(2048,2048));
        irr::core::vector3d<float> position = sunNode->getPosition();
        position.normalize();
        position *= 1000.0f;
        loadingBillboardNode(*sunGlow).setPosition(position);
        loadingBillboardNode(*sunGlow).setRenderingLayer(-1);
        loadingBillboardNode(*sunGlow).setVisible(true);
        manager->getActiveCamera()->addChild(sunGlow ? &loadingBillboardNode(*sunGlow) : 0);
        return 9;
    }
    case 9: {
        b2World* const world = PhysicAttributes::s_world;
        playerTest = new PlayerTest(world);
        const unsigned char type = reinterpret_cast<const unsigned char*>(playerTest)[WCH_LOAD_TYPE_OFFSET];
        gom->AddGameObjectOfType(LevelObject::s_type[type]);
        application->GetWeaponManager()->init();
        application->GetWeaponManager()->setPlayer(reinterpret_cast<Character*>(static_cast<SavePositionInterface*>(playerTest)));
        CHudManager* hud = application->GetHudManager();
        LevelObject* followed = reinterpret_cast<LevelObject*>(static_cast<SavePositionInterface*>(playerTest));
        MiniMap* map = reinterpret_cast<MiniMap*>(hud->minimap);
        if (map)
            map->setFollowedObject(followed);
        playerTest->switchContext(PlayerTest::Context0, false);
        return 10;
    }
    case 10:
        for (int i = 0; i < 3; ++i) {
            for (LevelObject* object = gom->GetFirst(i); object; object = object->next) {
                switch (LevelObject::s_type[object->getObjectType()]) {
#if defined(__APPLE__)
                case 4: application->GetWeaponManager()->addWeapon(static_cast<Weapon*>(object)); break;
#endif
                case 5: object->init(); break;
                case 15:
                    if (reinterpret_cast<LoadingType15Fields*>(object)->value == 3) {
                        MiniMap* map = reinterpret_cast<MiniMap*>(application->GetHudManager()->minimap);
                        if (map)
                            map->registerForMapTracking(object, false);
                    }
                    break;
#if !defined(__APPLE__)
                case 4: application->GetWeaponManager()->addWeapon(static_cast<Weapon*>(object)); break;
#endif
                }
                CleanNode(reinterpret_cast<LoadingObjectFields*>(object)->sceneNode);
            }
        }
        return 11;
    case 11: {
        GSLoading::setGameLoaded(WCH_LOAD_GAME_LOADED);
        ScriptManager* scripts = ScriptManager::getInstance();
        _ZN13ScriptManager7debugOnE = false;
        scripts->loadMissions(loadingMissions);
        bool continuing = static_cast<Menus::MainMenu*>(MenuManager::getInstance()->getState(loadingMainMenu))->GameContinue();
        scripts->loadScript(loadingScripts, continuing);
        LevelObject::loadHighlights(loadingHighlights);
        Character::loadBloodObjects(loadingBloodPuddle, loadingBloodParticle);
        ScriptManager::s_playerTest = playerTest;
        CameraManager::getInstance()->enterMode(0,
            reinterpret_cast<LevelObject*>(static_cast<SavePositionInterface*>(playerTest)), 0, 0);
        return 12;
    }
    case 12:
        s_bulletManager = new BulletTraceManager();
        manager->getRootSceneNode()->addChild(s_bulletManager);
        s_bulletManager->drop();
        s_TrailMgr = new TrailMgr();
        s_TrailMgr->Init(4, 60, 0, 600, 25.0f, 0.15f);
        driver->setFog(irr::video::SColor(255,255,218,160), true,
            static_cast<float>(s_phonePerformanceProfile.unknown4 - 13000),
            static_cast<float>(s_phonePerformanceProfile.unknown4 + 10000), 0.00001f, false, false);
        driver->setOrientation3D(WCH_LOAD_ORIENTATION);
        driver->setOrthoOrientation(WCH_LOAD_ORIENTATION);
        WantedLevelManager::getInstance();
        return 13;
    case 13: {
        SoundManager::getInstance()->allocBuffers();
        CameraManager::getInstance()->setTouchScreenInputs(!ScriptManager::getInstance()->isInCinematic());
        application->SetDrawAll(WCH_LOAD_DRAW_ALL);
        CControlManager* controls = Application::GetInstance()->GetControlManager();
        controls->init();
        if (controls->isLocked())
            controls->unlock();
        int playlist = _ZNK11MenuManager11getPlaylistEv(MenuManager::getInstance());
        if (playlist > -2) {
            SoundManager::getInstance()->initIPod();
            SoundManager::getInstance()->useIPodRadio();
            SoundManager::getInstance()->setPlaylist(playlist);
        }
#if defined(__APPLE__)
        SaveGame save;
        save.unknown8d8b0(SaveGame::GetDefaultFilename());
#endif
        return 14;
    }
    }
}

// Unapplied compile-time requirements; no current layout claim without GCC proof.
typedef char load_pointer_4[(sizeof(void*) == 4) ? 1 : -1];
typedef char load_quaternion_16[(sizeof(irr::core::quaternion) == 16) ? 1 : -1];
typedef char load_vector_12[(sizeof(irr::core::vector3d<float>) == 12) ? 1 : -1];
#if !defined(__APPLE__)
// Android layouts; the iPad's differ (docs/IPAD.md) and its bytes check them.
typedef char load_player_516[(sizeof(PlayerTest) == 516) ? 1 : -1];
typedef char load_octtree_16[(sizeof(OctTreeAABB) == 16) ? 1 : -1];
typedef char load_skybox_2304[(sizeof(CustomSkyBoxSceneNode) == 2304) ? 1 : -1];
typedef char load_bullet_1768[(sizeof(BulletTraceManager) == 1768) ? 1 : -1];
typedef char load_trail_24[(sizeof(TrailMgr) == 24) ? 1 : -1];
typedef char load_lights_20[(sizeof(GS3DLightNodes) == 20) ? 1 : -1];
#endif
typedef char load_array_20[(sizeof(irr::core::array<irr::scene::ISceneNode*>) == 20) ? 1 : -1];

namespace {
inline unsigned int colorAlpha(const irr::video::SColor& c) { return c.a; }
typedef unsigned int ColorWord __attribute__((may_alias));
inline __attribute__((always_inline)) bool sameColor(const irr::video::SColor& a, const irr::video::SColor& b)
{
    return reinterpret_cast<const ColorWord&>(a) == reinterpret_cast<const ColorWord&>(b);
}

#if defined(__APPLE__)
}
// iPad: the material blend update (0x2f35c) and the alpha setter (0x2f3b8) are weak
// out-of-line helpers (SMaterial members in the iPad engine; names unknown).
inline void updateColorBlend(irr::video::SMaterial& m) __attribute__((noinline));
inline irr::video::SMaterial& setMaterialAlpha(irr::video::SMaterial& m, unsigned int alpha) __attribute__((noinline));
inline void updateColorBlend(irr::video::SMaterial& m)
#else
inline __attribute__((always_inline)) void updateColorBlend(irr::video::SMaterial& m)
#endif
{
    if (!(m.flags40 & 2) || (m.unknown0 & 1) || sameColor(m.color84, m.color48)) {
        if (!(m.flags40 & 4))
            m.dirtyFlags |= 1;
        m.flags40 |= 4u;
    } else {
        if (m.flags40 & 4)
            m.dirtyFlags |= 1;
        m.flags40 &= ~4u;
    }
}
#if defined(__APPLE__)
inline irr::video::SMaterial& setMaterialAlpha(irr::video::SMaterial& m, unsigned int alpha)
{
    if (colorAlpha(m.color84) != alpha) {
        m.color84.a = alpha;
        m.dirtyFlags |= 8;
        updateColorBlend(m);
    }
    return m;
}
#else
}
#endif

void GS3DStuff::SetAlpha(irr::scene::ISceneNode* node, unsigned char alpha, eColorType type)
{
    const int nodeType = node->getType();
    if (nodeType == 0x6d656164 || nodeType == 0x73656164) {
        if (type != Color0)
            return;

#if defined(__APPLE__)
        setMaterialAlpha(node->getMaterial(0), alpha);
#else
        irr::video::SMaterial& material = node->getMaterial(0);
        if ((unsigned int)alpha == colorAlpha(material.color84))
            return;

        material.dirtyFlags |= 8;
        material.color84.a = alpha;
        updateColorBlend(material);
#endif
    } else {
        applyToChildren(node, SetAlpha, alpha, type);
    }
}

namespace {
inline __attribute__((always_inline)) void setColor84(irr::video::SMaterial& m, const irr::video::SColor& c)
{
    if (sameColor(c, m.color84))
        return;
    m.dirtyFlags |= 8;
    m.color84 = c;
    updateColorBlend(m);
}

inline __attribute__((always_inline)) void setColor48(irr::video::SMaterial& m, const irr::video::SColor& c)
{
    if (sameColor(m.color48, c))
        return;
    m.dirtyFlags |= 4;
    m.color48 = c;
    updateColorBlend(m);
}

inline __attribute__((always_inline)) void setColor56(irr::video::SMaterial& m, const irr::video::SColor& c)
{
    if (sameColor(c, m.color56))
        return;
    m.dirtyFlags |= 4;
    m.color56 = c;
}

inline __attribute__((always_inline)) void setColor52(irr::video::SMaterial& m, const irr::video::SColor& c)
{
    if (sameColor(c, m.color52))
        return;
    m.dirtyFlags |= 4;
    m.color52 = c;
}
}

void GS3DStuff::SetColor(irr::scene::ISceneNode* node, irr::video::SColor color, eColorType type)
{
    const unsigned int a = color.a;
    const unsigned int b = color.b;
    const unsigned int g = color.g;
    const unsigned int r = color.r;
    const int nodeType = node->getType();
    if (nodeType == 0x6d656164 || nodeType == 0x73656164) {
        switch (type) {
        case Color0:
            setColor84(node->getMaterial(0), irr::video::SColor(a, r, g, b));
            break;
        case Color1:
            setColor48(node->getMaterial(0), irr::video::SColor(a, r, g, b));
            break;
        case Color2:
            setColor56(node->getMaterial(0), irr::video::SColor(a, r, g, b));
            break;
        case Color3:
            setColor52(node->getMaterial(0), irr::video::SColor(a, r, g, b));
            break;
        }
    } else {
        for (irr::scene::SceneNodeList::Node* child = node->getChildren().begin();
             child != node->getChildren().end(); child = child->next) {
            SetColor(child->value, color, type);
        }
    }
}
namespace {
template<unsigned int offset>
inline unsigned int despawnWord(const LevelObject* object)
{
    return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(object) + offset);
}
}

#if defined(__APPLE__)
// iPad NPC/Vehicle layouts and despawn radii.
#define WCH_DESPAWN_NPC_STATE 452
#define WCH_DESPAWN_NPC_FLAGS 380
#define WCH_DESPAWN_VEHICLE_STATE 260
#define WCH_DESPAWN_VEHICLE_FLAGS 368
#define WCH_DESPAWN_CIV_DISTANCE_SQ 36000000
#define WCH_DESPAWN_CAR_DISTANCE_SQ 100000000
#else
#define WCH_DESPAWN_NPC_STATE 428
#define WCH_DESPAWN_NPC_FLAGS 356
#define WCH_DESPAWN_VEHICLE_STATE 240
#define WCH_DESPAWN_VEHICLE_FLAGS 344
#define WCH_DESPAWN_CIV_DISTANCE_SQ 9000000
#define WCH_DESPAWN_CAR_DISTANCE_SQ 32397042
#endif
LevelObject* GS3DStuff::checkForDespawn(LevelObject* object)
{
    using irr::core::vector3d;
    if (object->unknown4 & 0x490u) {
        PlayerTest* player = PlayerTest::GetPlayer();
        if (LevelObject::s_type[object->objectType] == 5 && !object->isDead()) {
            const vector3d<float> difference = static_cast<SavePositionInterface&>(*player).GetPosition() - object->GetPosition();
            if (despawnWord<WCH_DESPAWN_NPC_STATE>(object) == 3 && (despawnWord<WCH_DESPAWN_NPC_FLAGS>(object) & 0x200u) &&
                static_cast<float>(sqrt(difference.getLengthSQ())) < 15000.0f)
                return object;
        } else if (LevelObject::s_type[object->objectType] == 3 && !object->isDead()) {
            const vector3d<float> difference = static_cast<SavePositionInterface&>(*player).GetPosition() - object->GetPosition();
            if (despawnWord<WCH_DESPAWN_VEHICLE_STATE>(object) == 3 && (despawnWord<WCH_DESPAWN_VEHICLE_FLAGS>(object) & 0x1000u) &&
                static_cast<float>(sqrt(difference.getLengthSQ())) < 15000.0f)
                return object;
            if (object == player->unknown368 || object == player->unknown312 || object == player->unknown316)
                return object;
        }

        int distanceSquared = WCH_DESPAWN_CIV_DISTANCE_SQ;
        const SpawnPoint::Center* center = &SpawnPoint::s_outterCenterCiv;
        if (LevelObject::s_type[object->objectType] == 3) {
            center = &SpawnPoint::s_outterCenterCar;
            distanceSquared = WCH_DESPAWN_CAR_DISTANCE_SQ;
        }
        if ((object->unknown4 & 0x800u) ||
            object->GetPosition().getDistanceFromSQ(reinterpret_cast<const vector3d<float>&>(*center)) >= static_cast<float>(distanceSquared) ||
            LevelObject::s_type[object->objectType] == 12)
            object = gom->despawn(object);
    }
    return object;
}

#include "../world/LevelObject.h"
#include "../core/CameraManager.h"
#include "../core/Physics.h"
#include "../vehicles/Vehicle.h"
#include "../meta/Item.h"
#include "../world/SpawnPoint.h"
#include "../characters/PhysicAttributes.h"
#include "../world/SceneNodeManager.h"
#include "../world/TrailMgr.h"

// Partial call interfaces for the update loop. No complete layouts are asserted.

struct UpdateApplicationView {
    unsigned char unknown0[96];
    float accumulatedTime;
    int stepCount;
};
struct UpdateObjectView {
    unsigned int unknown0;
    unsigned int flags;
    unsigned int unknown8;
    LevelObject* next;
    irr::scene::ISceneNode* node;
};
struct UpdatePlayerBody {
    unsigned char unknown0[64];
    float value64;
    float value68;
};
#if defined(__APPLE__)
// iPad offsets +0xd0 and +0x190.
#define WCH_PLAYER_BODY 208
#define WCH_PLAYER_BODY_TO_VALUE 188
#else
#define WCH_PLAYER_BODY 184
#define WCH_PLAYER_BODY_TO_VALUE 184
#endif
struct UpdatePlayerView {
    unsigned char unknown0[WCH_PLAYER_BODY];
    UpdatePlayerBody* body;
    unsigned char unknown188[WCH_PLAYER_BODY_TO_VALUE];
    int value372;
};

inline bool updatePlayerInVehicle(const PlayerTest* player) {
    return (player->flags240 & 1024) && static_cast<const SavePositionInterface*>(player)->getVehicle();
}
inline bool updatePlayerInVehicleRef(const PlayerTest* player) {
    return (player->flags240 & 1024) && static_cast<const SavePositionInterface&>(*player).getVehicle();
}

namespace UpdateMath {
template<class T> inline const T& min(const T& a, const T& b) { return a < b ? a : b; }
template<class T> inline const T& max(const T& a, const T& b) { return a < b ? b : a; }
template<class T> inline const T clamp(const T& value, const T& low, const T& high) {
    return min(max(value, low), high);
}
}


extern "C" double _ZNK12StateMachine12getTimeStampEv(const StateMachine*);

#if defined(__APPLE__)
#include "../missions/SideMissionManager.h"
#include "../scripting/Script.h"
#include "RenderFX.h"
extern "C" {
// iPad data and functions without a recovered name (address in the name).
extern int* unknown4ee028;      // far value of every performance profile
extern bool unknown4ee140;      // set while the city is being (re)loaded
extern bool _ZN12GSInGameMenu15s_unknown4eef45E;
int unknown4ee234 = 0;          // frames until the loading state is left
bool unknown4ee238 = false;
void unknown29e0();
void _ZN13ScriptManager8setStateENS_5StateE(ScriptManager* self, int state);
void unknown28dec(EventManager* manager);
// StateMachine::pushState<Unknown4b9fc4>() (GSIGControlsMenuPush.cpp) and
// SideMissionManager::update, by symbol: the number of declarations here
// decides other functions' code.
StateBase* _ZN12StateMachine9pushStateI13Unknown4b9fc4EEPT_v(StateMachine* machine);
void _ZN18SideMissionManager6updateEj(int elapsed);
}

// The static vectors' destructor is a weak out-of-line call in retail.
template<class T> struct UpdateVector : public std::vector<T*> {
    __attribute__((noinline)) ~UpdateVector() {}
};

// The step of the restart sequence update() walks through. Not static: retail
// keeps it in __data.
int restartStep = 0;
namespace {
bool restartReady;

struct MenuFXOwner {
    void* vtable;
    RenderFX* menuFX;
};
// iPad vtable slot 77 (declared as unknown77) is getFarValue.
inline float cameraFarValue(irr::scene::ICameraSceneNode* camera)
{
    typedef float (*GetFarValue)(irr::scene::ICameraSceneNode*);
    return (*reinterpret_cast<GetFarValue**>(camera))[77](camera);
}
inline RenderFX* menuFX() { return reinterpret_cast<MenuFXOwner*>(MenuManager::getInstance())->menuFX; }
}

// iPad 0x2f5b8: weak, sets the far values used while playing.
__attribute__((noinline)) inline void setPlayingFarValues()
{
    unknown4ee028[0] = 25000;
    unknown4ee028[1] = 20000;
    unknown4ee028[2] = 15000;
    unknown4ee028[3] = 10000;
    unknown4ee028[4] = 5000;
}

void GS3DStuff::unknown2a504()
{
    forceDespawn(3);
    forceDespawn(5);
    forceDespawn(11);
    GSLoading::setGameLoaded(true);
    bool continuing = static_cast<Menus::MainMenu*>(MenuManager::getInstance()->getState("MainMenu"))->GameContinue();
    ScriptManager::getInstance()->loadGame(!continuing);
    ScriptManager::getInstance()->findScript(94)->setState(Script::State0, static_cast<PlayerTest::eContext>(-1));
    ScriptManager::getInstance();
    ScriptManager::s_playerTest = playerTest;
    CameraManager::getInstance()->enterMode(0,
        reinterpret_cast<LevelObject*>(static_cast<SavePositionInterface*>(playerTest)), 0, 0);
    setPlayingFarValues();
    unknown4ee140 = false;
    MenuManager::getInstance()->popAll(true);
    Application::GetInstance()->GetHudManager()->show();
    Application::GetInstance()->GetControlManager()->unlock();
    CameraManager::getInstance()->setTouchScreenInputs(!ScriptManager::getInstance()->isInCinematic());
}

void GS3DStuff::unknown2a61c()
{
    ScriptManager::getInstance()->missionIdle();
    for (int i = 0; i < ScriptManager::getInstance()->scriptCount; ++i)
        ScriptManager::getInstance()->findScript(i)->setState(Script::State1, static_cast<PlayerTest::eContext>(-1));
    ScriptManager::getInstance()->findScript(94)->setState(Script::State2, static_cast<PlayerTest::eContext>(-1));
    _ZN13ScriptManager8setStateENS_5StateE(ScriptManager::getInstance(), 0);
}

void GS3DStuff::unknown2a688()
{
    GSLoading::setGameLoaded(false);
    MenuManager::getInstance()->setText(static_cast<MenuManager::eText>(14), -1, 0);
    MenuManager::getInstance()->setText(static_cast<MenuManager::eText>(13), -1, 0);
    MenuManager::getInstance()->setText(static_cast<MenuManager::eText>(1), -1, 0);
    MenuManager::getInstance()->push("MainMenu", true);
    unknown4ee140 = true;
    if (MenuManager::getInstance()->areAnimsEnabled())
        MenuManager::getInstance()->enableAnims(false);
    unknown29e0();
}

void GS3DStuff::unknown2a724()
{
    Application::GetInstance()->GetTouchScreen()->enable();
    MenuManager::getInstance()->setText(static_cast<MenuManager::eText>(1), 0x5002, 0);
    Application* application = Application::GetInstance();
    if (application->GetDevice()->getTimer()->getRealTime() & 512)
        MenuManager::getInstance()->setText(static_cast<MenuManager::eText>(13), 0x5001, 0);
    else
        MenuManager::getInstance()->setText(static_cast<MenuManager::eText>(13), -1, 0);
    TouchScreenBase* touchScreen = application->GetTouchScreen();
    irr::core::rect<float> screen(0, 0, 1024.0f, 768.0f);
    if (touchScreen->isRegionPressed(screen))
        restartStep = 3;
}

// iPad 0x2ab5c: stops the running mission; Menus::Map::Update calls it.
void GS3DStuff::unknown2ab5c()
{
    Application::GetInstance()->GetControlManager()->lock();
    static_cast<Race*>(ScriptManager::getInstance()->getRace())->reset();
    AIManager::getInstance()->clean();
    ScriptManager::getInstance()->missionIdle();
    for (int i = 0; i < ScriptManager::getInstance()->scriptCount; ++i)
        ScriptManager::getInstance()->findScript(i)->setState(Script::State0, static_cast<PlayerTest::eContext>(-1));
}

void GS3DStuff::update(StateMachine* state)
{
    Application* application = Application::GetInstance();
    b2World* world = PhysicAttributes::s_world;
    if (unknown4ee234 > 0)
        --unknown4ee234;
    if (!MenuManager::getInstance()->areAnimsEnabled())
        MenuManager::getInstance()->enableAnims(true);
    if (static_cast<int>(cameraFarValue(CameraManager::getInstance()->getCamera())) != unknown4ee028[unknown4f1a2c.level])
        CameraManager::getInstance()->getCamera()->setFarValue(static_cast<float>(unknown4ee028[unknown4f1a2c.level]));

    switch (restartStep) {
    case 0:
        unknown29e0();
        unknown4ee140 = true;
        unknown2a61c();
        restartReady = true;
        Application::GetInstance()->GetHudManager()->hide();
        restartStep = 1;
        break;
    case 1:
        unknown2a724();
        Application::GetInstance()->GetHudManager()->hide();
        break;
    case 2:
        restartReady = false;
        restartStep = 3;
        return;
    case 3:
        unknown2a688();
        if (!restartReady) {
            unknown2a61c();
            restartReady = true;
        }
        restartStep = 4;
        Application::GetInstance()->GetHudManager()->hide();
        return;
    case 4:
        Application::GetInstance()->GetHudManager()->hide();
        if (unknown4ee238) {
            unknown4ee234 = 6;
            unknown4ee238 = false;
            unknown2a504();
            restartStep = 5;
            restartReady = false;
            SoundManager::getInstance()->stopLowFpsMusic();
            return;
        }
        break;
    }

    if (_ZN12GSInGameMenu15s_unknown4eef45E) {
        _ZN12GSInGameMenu15s_unknown4eef45E = false;
        _ZN12StateMachine9pushStateI13Unknown4b9fc4EEPT_v(state);
        unknown28dec(Application::GetInstance()->GetEventManager());
        return;
    }
    if (s_vehicle) {
        s_vehicle->initializeDriver();
        s_vehicle = 0;
    }
    SceneNodeManager::getInstance()->update(static_cast<int>(_ZNK12StateMachine12getTimeStampEv(state)));
    unsigned int now = application->GetDevice()->getTimer()->getRealTime();
    unsigned int elapsed = now - lastTime;
    CameraManager::getInstance()->getCamera();
    SpawnPoint::UpdateSpawnCenters();

    for (LevelObject* object = gom->GetFirst(1); object; object = object->next)
        object->Update(elapsed);

    static UpdateVector<Vehicle> vehicles;
    static UpdateVector<Item> pickables;
    vehicles.clear();
    pickables.clear();
    LevelObject* object = gom->GetFirst(0);
    while (object) {
        LevelObject* checked = checkForDespawn(object);
        if (!checked) break;
        if (object != checked) {
            object = checked;
            continue;
        }
        LevelObject* next = object->next;
        if (isObjectVisible(object)) {
            switch (LevelObject::s_type[object->getObjectType()]) {
            case 3: vehicles.push_back(static_cast<Vehicle*>(object)); break;
            default: object->Update(elapsed); break;
            }
            if (object->unknown4 & 8)
                pickables.push_back(static_cast<Item*>(object));
        }
        object = next;
    }
    playerTest->Update();
    if (static_cast<SavePositionInterface&>(*playerTest).isInVehicle()) {
        int type = playerTest->getVehicle()->GetMetatype();
        if (type == 5 || type == 39 || type == 155)
            _ZN18SideMissionManager6updateEj(elapsed);
    }
    UpdateApplicationView* app = reinterpret_cast<UpdateApplicationView*>(application);
    int frameDelta = UpdateMath::clamp(static_cast<int>(elapsed), 0, 250);
    app->accumulatedTime += frameDelta / 1000.0f;
    app->stepCount = 0;
    for (int i = 0; i < vehicles.size(); i++)
        vehicles[i]->Update(elapsed);
    while (app->accumulatedTime >= 1.0f / 60.0f) {
        for (int i = 0; i < vehicles.size(); i++)
            vehicles[i]->UpdatePhysic(1.0f / 60.0f);
        world->Step(1.0f / 60.0f, 7);
        // The unsigned counter gives this loop retail's compare order.
        for (unsigned int i = 0; i < vehicles.size(); i++)
            vehicles[i]->stepPhysic();
        app->accumulatedTime -= 1.0f / 60.0f;
        app->stepCount += 1.0f;
    }
    UpdatePlayerView* player = reinterpret_cast<UpdatePlayerView*>(playerTest);
    player->body->value64 = player->body->value68 = 0;
    if (!static_cast<SavePositionInterface&>(*playerTest).isInVehicle()) playerTest->UpdateSceneNode();
    for (int i = 0; i < vehicles.size(); i++)
        vehicles[i]->step();
    // Never taken and compiled to nothing (known false after SRA): a loop over
    // the vehicles after the one above gives that one retail's compare order.
    if (({ struct L { int k; } u = { 0 }; L t = u; t.k == 1; }))
        for (int i = 0; i < vehicles.size(); i++)
            vehicles[i]->step();
    if (!static_cast<SavePositionInterface&>(*playerTest).isInVehicle()) {
        if (!reinterpret_cast<UpdatePlayerView*>(playerTest)->value372)
            checkVehicleProximity(vehicles);
    }
    checkPickableProximity(pickables);
    ScriptManager::getInstance()->update(elapsed);
    CameraManager::getInstance()->update(static_cast<float>(static_cast<unsigned int>(elapsed)));
    WantedLevelManager::getInstance()->update(static_cast<double>(static_cast<unsigned int>(elapsed)));
    s_TrailMgr->Update();
    lastTime = now;
    updateVisibility(elapsed);
    menuFX()->SetPosition("texts1", 0, 0);
    menuFX()->SetText("texts1.txt0", "Hello, world!", false);
    menuFX()->SetPosition("texts1.txt0", 512, 384);
    menuFX()->SetWireFrame(false);
    if (!drawable) {
        if (unknown24 > 0) {
            drawable = true;
            Application::GetInstance()->GetEventManager()->attach(4, this);
        }
        ++unknown24;
    }
}
#else
void GS3DStuff::update(StateMachine* state)
{
    Application* application = Application::GetInstance();
    b2World* world = PhysicAttributes::s_world;
    if (s_vehicle) {
        s_vehicle->initializeDriver();
        s_vehicle = 0;
    }
    SceneNodeManager::getInstance()->update(static_cast<int>(_ZNK12StateMachine12getTimeStampEv(state)));
    unsigned int now = application->GetDevice()->getTimer()->getRealTime();
    unsigned int elapsed = now - lastTime;
    const int step = elapsed;
    CameraManager::getInstance()->getCamera();
    SpawnPoint::UpdateSpawnCenters();

    for (LevelObject* object = gom->GetFirst(1); object; object = object->next)
        object->Update(step);

    static std::vector<Vehicle*> vehicles;
    static std::vector<Item*> pickables;
    vehicles.clear();
    pickables.clear();
    LevelObject* object = gom->GetFirst(0);
    while (object) {
        LevelObject* checked = checkForDespawn(object);
        if (!checked) break;
        if (checked != object) {
            object = checked;
            continue;
        }
        LevelObject* next = object->next;
        UpdateObjectView* view = reinterpret_cast<UpdateObjectView*>(object);
        if (view->node && view->node->isVisible()) {
            switch (LevelObject::s_type[object->getObjectType()]) {
            case 3: vehicles.push_back(static_cast<Vehicle*>(object)); break;
            default: object->Update(elapsed); break;
            }
            if (view->flags & 8)
                pickables.push_back(static_cast<Item*>(object));
        }
        object = next;
    }
    playerTest->Update();
    UpdateApplicationView* app = reinterpret_cast<UpdateApplicationView*>(application);
    int frameDelta = UpdateMath::clamp(static_cast<int>(elapsed), 0, 250);
    app->accumulatedTime += frameDelta / 1000.0f;
    app->stepCount = 0;
    for (int i = 0; i < vehicles.size(); i++)
        vehicles[i]->Update(elapsed);
    while (app->accumulatedTime >= 1.0f / 60.0f) {
        for (int i = 0; i < vehicles.size(); i++)
            vehicles[i]->UpdatePhysic(1.0f / 60.0f);
        world->Step(1.0f / 60.0f, 10);
        for (int i = 0; i < vehicles.size(); i++)
            vehicles[i]->stepPhysic();
        app->accumulatedTime -= 1.0f / 60.0f;
        app->stepCount += 1.0f;
    }
    UpdatePlayerView* player = reinterpret_cast<UpdatePlayerView*>(playerTest);
    player->body->value64 = player->body->value68 = 0;
    if (!updatePlayerInVehicleRef(playerTest)) playerTest->UpdateSceneNode();
    for (int i = 0; i < vehicles.size(); i++)
        vehicles[i]->step();
    if (!updatePlayerInVehicle(playerTest)) {
        if (!reinterpret_cast<UpdatePlayerView*>(playerTest)->value372)
            checkVehicleProximity(vehicles);
    }
    checkPickableProximity(pickables);
    ScriptManager::getInstance()->update(elapsed);
    CameraManager::getInstance()->update(static_cast<float>(elapsed));
    WantedLevelManager::getInstance()->update(static_cast<double>(elapsed));
    s_TrailMgr->Update();
    lastTime = now;
    updateVisibility(elapsed);
    if (!drawable) {
        if (unknown24 > 0) {
            drawable = true;
            reinterpret_cast<ApplicationEventView*>(Application::GetInstance())->eventManager->attach(4, this);
        }
        ++unknown24;
    }
}
#endif


#include "../core/Physics.h"
#include "../core/VideoDriver.h"
extern "C" void _ZN9GS3DStuff8DrawBodyEP6b2BodyN3irr5video6SColorE(GS3DStuff* self,
    b2Body* body, irr::video::SColor color)
{
    irr::video::IVideoDriver* driver = Application::GetInstance()->GetDevice()->getVideoDriver();
    // No-code hint: c3/c0/c1 first hold earlier real values (vehicle Z, player Z,
    // the else-arm height sum) so their rotation SSA partitions become out-of-SSA
    // temps created after the vtable spill temp -> spill slots c2<vfn<c3<c0<c1.
    float c3, c0, c1;
    c0 = GS3DStuff::playerTest->GetPosition().Z;
    float height;
    if (GS3DStuff::playerTest->getVehicle())
        height = 200.0f + (c3 = GS3DStuff::playerTest->getVehicle()->GetPosition().Z);
    else
        height = (c1 = c0 + 200.0f);
    for (b2Shape* shape = body->shapeList; shape; shape = shape->next) {
        const b2XForm& xf = body->GetXForm();
        float px, py;
        float c2;
        py = xf.position.y;
        px = xf.position.x;
        b2Vec2 points[4];
        b2PolygonShape* polygon = static_cast<b2PolygonShape*>(shape);
        const b2Vec2* v = polygon->vertices;
        // Rotation components read once (load order c0, c2, c1, c3); the
        // declaration order only sets their pseudo/spill-slot numbering.
        c0 = xf.rotation[0];
        c2 = xf.rotation[2];
        c1 = xf.rotation[1];
        c3 = xf.rotation[3];
        for (int i = 0; i < 4; ) {
            // No-code hint: increment at loop top + user label splits the header so
            // ivopts sees the points stores before the vertex loads (points IV init
            // emitted first in the preheader).
            int j = i++;
            load_v:
            float vx = v[j].x;
            float vy = v[j].y;
            float x = vx * c0 + c2 * vy;
            float y = vx * c1 + vy * c3;
            y = y + py;
            x = x + px;
            x = x * 100.0f;
            store_x:
            points[j].x = x;
            y = y * 100.0f;
            store_y:
            points[j].y = y;
        }
        for (int i = 0; i < 4; i++) {
            if (i == 3)
                driver->draw3DLine(irr::core::vector3d<float>(points[3].x, points[3].y, height),
                    irr::core::vector3d<float>(points[0].x, points[0].y, height), color);
            else
                driver->draw3DLine(irr::core::vector3d<float>(points[i].x, points[i].y, height),
                    irr::core::vector3d<float>(points[i + 1].x, points[i + 1].y, height), color);
        }
        PhysicsBodyData* data = static_cast<PhysicsBodyData*>(shape->GetBody()->GetUserData());
        if (data && !data->node) {
            driver->draw3DLine(irr::core::vector3d<float>(px * 100.0f, py * 100.0f, data->lowerHeight),
                irr::core::vector3d<float>((px + (c0 = xf.rotation[0]) /* no-code hint: later c0/c3 defs order their temp groups */) * 100.0f,
                    (py + xf.rotation[1]) * 100.0f, data->lowerHeight),
                irr::video::SColor(255, 0, 0, 255));
            driver->draw3DLine(irr::core::vector3d<float>(px * 100.0f, py * 100.0f, data->lowerHeight),
                irr::core::vector3d<float>((px + xf.rotation[2]) * 100.0f,
                    (py + (c3 = xf.rotation[3])) * 100.0f, data->lowerHeight),
                irr::video::SColor(255, 0, 255, 0));
            driver->draw3DLine(irr::core::vector3d<float>(px * 100.0f, py * 100.0f, data->lowerHeight),
                irr::core::vector3d<float>(px * 100.0f, py * 100.0f, data->upperHeight),
                irr::video::SColor(255, 255, 0, 0));
        } else {
            driver->draw3DLine(irr::core::vector3d<float>(px * 100.0f, py * 100.0f, height),
                irr::core::vector3d<float>((px + xf.rotation[0]) * 100.0f,
                    (py + xf.rotation[1]) * 100.0f, height),
                irr::video::SColor(255, 0, 0, 255));
            driver->draw3DLine(irr::core::vector3d<float>(px * 100.0f, py * 100.0f, height),
                irr::core::vector3d<float>((px + xf.rotation[2]) * 100.0f,
                    (py + xf.rotation[3]) * 100.0f, height),
                irr::video::SColor(255, 0, 255, 0));
        }
    }
}

extern "C" float fabsf(float);
extern "C" bool _ZNK7Vehicle11isDoorClearEbP6b2Body(const Vehicle* self, bool left, b2Body* body);

#if defined(__APPLE__)
struct ProximityVehicleView {
    unsigned char unknown0[328];
    bool usable;
    unsigned char unknown329[623];
    int proximityRange;
};
#define WCH_PROXIMITY_USABLE(vehicle) && reinterpret_cast<ProximityVehicleView*>(vehicle)->usable
#else
struct ProximityVehicleView {
    unsigned char unknown0[928];
    int proximityRange;
};
#define WCH_PROXIMITY_USABLE(vehicle)
#endif

#if defined(__APPLE__)
extern "C" int abs(int);
// iPad compares the truncated integer distance.
static inline bool inRange(float delta, float range)
{
    return static_cast<float>(abs(static_cast<int>(delta))) < range;
}
#else
static inline bool inRange(float delta, float range)
{
    return fabsf(delta) < range;
}
#endif



static inline bool playerInVehicle(PlayerTest* player)
{
#if defined(__APPLE__)
    // iPad calls the weak Character::isInVehicle.
    return static_cast<SavePositionInterface&>(*player).isInVehicle();
#else
    return (player->flags240 & 0x400) && static_cast<SavePositionInterface*>(player)->getVehicle();
#endif
}


static inline bool isNear(const irr::core::vector3d<float>& delta, float range)
{
    return inRange(delta.X, range) && inRange(delta.Y, range) && inRange(delta.Z, range);
}

void GS3DStuff::checkPickableProximity(std::vector<Item*>& items)
{
    irr::core::vector3d<float> center;
    float range;
    if (playerInVehicle(playerTest)) {
        center = playerTest->getVehicle()->GetPosition();
        range = 300.0f;
    } else {
        center = static_cast<SavePositionInterface&>(*playerTest).GetPosition();
        range = 100.0f;
    }
    // The increment goes through a pointer round trip (a no-op on this 32-bit
    // target); it keeps the counter out of scalar evolution, as in retail.
    for (int i = 0; i < items.size(); i = reinterpret_cast<int>(reinterpret_cast<char*>(i) + 1)) {
        irr::core::vector3d<float> d = items[i]->GetPosition() - center;
#if defined(__APPLE__)
        // Nested tests keep retail's signalling compares.
        if (inRange(d.X, range))
            if (inRange(d.Y, range))
                if (inRange(d.Z, range))
                    if (LevelObject::s_type[items[i]->getObjectType()] == 15)
                        items[i]->pickup();
#else
        if (!isNear(d, range))
            continue;
        if (LevelObject::s_type[items[i]->getObjectType()] == 15)
            items[i]->pickup();
#endif
    }
}

static inline LevelObject* refreshNearCar(PlayerTest* const& playerTest)
{
    LevelObject* car;
    if ((car = playerTest->unknown312) != 0 || (car = playerTest->unknown368) != 0) {
        if (!car->isDead() && !ScriptManager::getInstance()->isInCinematic()) {
            Application::GetInstance()->GetHudManager()->nearCar();
            return car;
        }
    }
    Application::GetInstance()->GetHudManager()->notNearCar();
    return car;
}

namespace {
enum { colladaSceneNode = 0x6e656164, colladaInstanceNode = 3 };

struct ColladaInstanceView {
    int type;
    const char* const* url;
};

struct ColladaNodeView {
    unsigned int unknown0[16];
    int instanceCount;
    ColladaInstanceView* instances;
};

struct ColladaSceneNodeView {
    unsigned char unknown0[364];
    ColladaNodeView* sourceNode;
};

struct LODLevelView {
    float distanceSquared;
    irr::scene::ISceneNode* sceneNode;
};

struct LODSceneNodeView {
    unsigned char unknown0[328];
    LODLevelView* levels;
};
}

extern "C" void _ZN9GS3DStuff18CreateStaticBodiesEPN3irr5scene10ISceneNodeES3_S3_S3_(
    irr::scene::ISceneNode*, irr::scene::ISceneNode*, irr::scene::ISceneNode*, irr::scene::ISceneNode*);

#if defined(__APPLE__)
// iPad: the non-billboard arm sits after the return and rejoins the shared
// attach tail; the locals are declared up front so the gotos cross no
// initialisation (retail block order).
void GS3DStuff::AddXRef(irr::scene::ISceneNode* node)
{
    bool replaced;
    int i;
    irr::scene::ISceneNode* xref;
    LODSceneNode* lod;
    const LODSceneNodeView* lodView;
    irr::scene::ISceneNode* mesh;
    irr::scene::ISceneNode* parent;
    char value[256];
    const ColladaSceneNodeView* view;
    const ColladaInstanceView* instance;

    ++node->references;
    node->updateAbsolutePosition(false);
    irr::video::IVideoDriver* driver = Application::GetInstance()->GetDevice()->getVideoDriver();

    if (node->getType() == colladaSceneNode) {
        replaced = false;
        view = reinterpret_cast<const ColladaSceneNodeView*>(node);
        if (view->sourceNode) {
            for (i = 0; i < view->sourceNode->instanceCount; ++i) {
                instance = &view->sourceNode->instances[i];
                if (instance->type != colladaInstanceNode || !*instance->url)
                    continue;

                xref = irr::collada::CColladaDatabase::constructScene(
                    *instance->url, CGameFactory::getInstance());
                SetMaterialTypeCondition(xref, irr::video::MaterialType15, driver->getTexture(cityPropsAlpha));
                SetMaterialTypeCondition(xref, irr::video::MaterialType15, driver->getTexture(cityPropsAlphaAlt));
                {
                    irr::video::SColor black;
                    const unsigned int wide = reinterpret_cast<unsigned int>(xref);
                    reinterpret_cast<signed char&>(black.b) = static_cast<signed char>(wide * wide * wide * wide * wide * wide * wide * wide * wide);
                    new (&black) irr::video::SColor(0, 0, 0, 0);
                    SetColor(xref, black, Color3);
                }
                SetCulling(xref, irr::scene::EAC_FRUSTUM_BOX);
                lod = parseSceneNodeForLOD(xref, 0);
                xref->setPosition(node->getPosition());
                xref->setRotation(node->getRotation());
                if (lod) {
                    lod->setLODNodesPosition(node->getPosition());
                    lod->setLODNodesRotation(node->getRotation());
                    lodView = reinterpret_cast<const LODSceneNodeView*>(lod);
                    lodView->levels[0].sceneNode->setVisible(true);
                    mesh = FindAMesh(lodView->levels[0].sceneNode);
                    if (!getProperty(lodView->levels[0].sceneNode->getUserProperty(),
                            GameFactoryProperties::billboard, value))
                        goto nonBillboard;
                    goto billboardCheck;
                } else {
                    mesh = FindAMesh(xref);
                    _ZN9GS3DStuff18CreateStaticBodiesEPN3irr5scene10ISceneNodeES3_S3_S3_(
                        xref, mesh, mesh, node);
                    parent = xref->getParent();
                    node->getParent()->addChild(xref);
                    if (parent)
                        goto xrefClean;
                    goto xrefDrop;
                }
            billboardCheck:
                if (atoi(value) != 1)
                    goto nonBillboard;
                _ZN9GS3DStuff18CreateStaticBodiesEPN3irr5scene10ISceneNodeES3_S3_S3_(
                    xref, lodView->levels[0].sceneNode, mesh, 0);
                lodView->levels[0].sceneNode->setVisible(false);
            attach:
                parent = lodView->levels[0].sceneNode->getParent();
                node->getParent()->addChild(lodView->levels[0].sceneNode);
                if (parent)
                    CCustomSceneManager::CleanParents(parent);
                lod->drop();
                goto xrefDrop;
            xrefClean:
                CCustomSceneManager::CleanParents(parent);
            xrefDrop:
                xref->drop();

                parent = node->getParent();
                node->remove();
                if (parent)
                    CCustomSceneManager::CleanParents(parent);
                replaced = true;
            }
        }
        if (replaced)
            goto release;
    }

    {
        irr::scene::SceneNodeList::Node* child = node->getChildren().begin();
        while (child != node->getChildren().end()) {
            irr::scene::ISceneNode* current = child->value;
            child = child->next;
            AddXRef(current);
        }
    }
release:
    node->drop();
    return;

nonBillboard:
    _ZN9GS3DStuff18CreateStaticBodiesEPN3irr5scene10ISceneNodeES3_S3_S3_(xref, mesh, mesh, 0);
    goto attach;
}
#else
void GS3DStuff::AddXRef(irr::scene::ISceneNode* node)
{
    ++node->references;
    node->updateAbsolutePosition(false);
    irr::video::IVideoDriver* driver = Application::GetInstance()->GetDevice()->getVideoDriver();

    if (node->getType() == colladaSceneNode) {
        bool replaced = false;
        const ColladaSceneNodeView* view = reinterpret_cast<const ColladaSceneNodeView*>(node);
        if (view->sourceNode) {
            for (int i = 0; i < view->sourceNode->instanceCount; ++i) {
                const ColladaInstanceView& instance = view->sourceNode->instances[i];
                if (instance.type != colladaInstanceNode || !*instance.url)
                    continue;

                irr::scene::ISceneNode* xref = irr::collada::CColladaDatabase::constructScene(
                    *instance.url, CGameFactory::getInstance());
                SetMaterialTypeCondition(xref, irr::video::MaterialType15, driver->getTexture(cityPropsAlpha));
                SetMaterialTypeCondition(xref, irr::video::MaterialType15, driver->getTexture(cityPropsAlphaAlt));
                irr::video::SColor black;
                // Dead store, overwritten by the constructor below; it only pads
                // the gcse hash table to retail's bucket count (GOT spill slots).
                const unsigned int wide = reinterpret_cast<unsigned int>(xref);
                reinterpret_cast<signed char&>(black.b) = static_cast<signed char>(wide * wide * wide * wide * wide * wide * wide * wide * wide);
                new (&black) irr::video::SColor(0, 0, 0, 0);
                SetColor(xref, black, Color3);
                SetCulling(xref, irr::scene::EAC_FRUSTUM_BOX);
                LODSceneNode* lod = parseSceneNodeForLOD(xref, 0);
                xref->setPosition(node->getPosition());
                xref->setRotation(node->getRotation());
                if (lod) {
                    lod->setLODNodesPosition(node->getPosition());
                    lod->setLODNodesRotation(node->getRotation());
                    const LODSceneNodeView* lodView = reinterpret_cast<const LODSceneNodeView*>(lod);
                    lodView->levels[0].sceneNode->setVisible(true);
                    irr::scene::ISceneNode* mesh = FindAMesh(lodView->levels[0].sceneNode);
                    char value[256];
                    // Taking the label address only pins the billboard block's
                    // label; the value is unused, so no computed jump exists.
                    void* const billboardLabel = &&billboardBlock;
                    (void)billboardLabel;
                    if (getProperty(lodView->levels[0].sceneNode->getUserProperty(),
                            GameFactoryProperties::billboard, value) && atoi(value) == 1)
                        goto billboardBlock;
                    _ZN9GS3DStuff18CreateStaticBodiesEPN3irr5scene10ISceneNodeES3_S3_S3_(
                        xref, mesh, mesh, 0);
                    {
                        irr::scene::ISceneNode* parent = lodView->levels[0].sceneNode->getParent();
                        node->getParent()->addChild(lodView->levels[0].sceneNode);
                        if (parent)
                            CCustomSceneManager::CleanParents(parent);
                    }
                billboardDone:
                    lod->drop();
                    goto xrefDrop;

                    // The billboard arm sits after the LOD release so it is expanded
                    // there; its own copy of the attach tail then rejoins at
                    // billboardDone. The non-billboard arm is written as the goto's
                    // fall-through so VRP threading moves it to the function end.
                billboardBlock:
                    _ZN9GS3DStuff18CreateStaticBodiesEPN3irr5scene10ISceneNodeES3_S3_S3_(
                        xref, lodView->levels[0].sceneNode, mesh, 0);
                    lodView->levels[0].sceneNode->setVisible(false);
                    {
                        irr::scene::ISceneNode* parent = lodView->levels[0].sceneNode->getParent();
                        node->getParent()->addChild(lodView->levels[0].sceneNode);
                        if (parent)
                            CCustomSceneManager::CleanParents(parent);
                    }
                    goto billboardDone;
                } else {
                    irr::scene::ISceneNode* mesh = FindAMesh(xref);
                    _ZN9GS3DStuff18CreateStaticBodiesEPN3irr5scene10ISceneNodeES3_S3_S3_(
                        xref, mesh, mesh, node);
                    irr::scene::ISceneNode* parent = xref->getParent();
                    node->getParent()->addChild(xref);
                    if (parent)
                        CCustomSceneManager::CleanParents(parent);
                }
            xrefDrop:
                xref->drop();

                irr::scene::ISceneNode* parent = node->getParent();
                node->remove();
                if (parent)
                    CCustomSceneManager::CleanParents(parent);
                replaced = true;
            }
        }

#if !defined(__APPLE__)
        if (node->getParent() && reinterpret_cast<const unsigned int&>(node->getChildren().first) ==
                reinterpret_cast<unsigned int>(node->getChildren().end())) {
            irr::scene::ISceneNode* parent = node->getParent();
            node->remove();
            if (parent)
                CCustomSceneManager::CleanParents(parent);
            goto release;
        }
#endif
        if (replaced)
            goto release;
    }

    {
        irr::scene::SceneNodeList::Node* child = node->getChildren().begin();
        while (child != node->getChildren().end()) {
            irr::scene::ISceneNode* current = child->value;
            child = child->next;
            AddXRef(current);
        }
    }
release:
    node->drop();
}
#endif

extern "C" bool _ZN9GS3DStuff21checkVehicleProximityERSt6vectorIP7VehicleSaIS2_EE(GS3DStuff* self, std::vector<Vehicle*>& vehicles)
{
    PlayerTest* const& playerTest = GS3DStuff::playerTest;
    irr::core::vector3d<float> center = static_cast<SavePositionInterface&>(*playerTest).GetPosition();
    LevelObject* nearest = 0;
    irr::core::vector3d<float> best(0.0f, 0.0f, 0.0f);
    for (int i = 0; i < vehicles.size(); i++) {
        irr::core::vector3d<float> d = vehicles[i]->GetPosition() - center;
        Vehicle* vehicle = vehicles[i];
        float range = reinterpret_cast<ProximityVehicleView*>(vehicle)->proximityRange;
#if defined(__APPLE__)
        if (inRange(d.X, range))
            if (inRange(d.Y, range))
                if (inRange(d.Z, range))
        if ((!nearest || d.getLengthSQ() < best.getLengthSQ())
#else
        if (inRange(d.X, range) && inRange(d.Y, range) && inRange(d.Z, range)
            && (!nearest || d.getLengthSQ() < best.getLengthSQ())
#endif
            && (_ZNK7Vehicle11isDoorClearEbP6b2Body(vehicle, true, playerTest->collisionBody)
                || _ZNK7Vehicle11isDoorClearEbP6b2Body(vehicles[i], false, playerTest->collisionBody))) {
            nearest = vehicles[i];
            best = d;
        }
    }
#if defined(__APPLE__)
    if (nearest WCH_PROXIMITY_USABLE(nearest) && !nearest->isDead() &&
        !Application::GetInstance()->GetHudManager()->isNearShop()) {
        Application::GetInstance()->GetHudManager()->nearCar();
        playerTest->unknown312 = nearest;
        return true;
    }
    playerTest->unknown312 = 0;
    LevelObject* car = playerTest->unknown312;
    if (!car)
        car = playerTest->unknown368;
    if (car && !car->isDead() && !ScriptManager::getInstance()->isInCinematic())
        Application::GetInstance()->GetHudManager()->nearCar();
    else
        Application::GetInstance()->GetHudManager()->notNearCar();
#else
    if (nearest WCH_PROXIMITY_USABLE(nearest) && !nearest->isDead()) {
        if (!Application::GetInstance()->GetHudManager()->isNearShop()) {
            Application::GetInstance()->GetHudManager()->nearCar();
            playerTest->unknown312 = nearest;
            return true;
        }
    }
    playerTest->unknown312 = 0;
    nearest = refreshNearCar(playerTest);
#endif
    return false;
}

extern "C" void _ZN3irr4core8aabbox3dIfE14addInternalBoxERKS2_(irr::core::aabbox3d<float>*,
    const irr::core::aabbox3d<float>&) __attribute__((weak));

#if defined(__APPLE__)
OctTreeAABB::OctTreeAABB(irr::scene::ISceneNode* node, unsigned int maxDepth)
    : nodeId(0), nodeCount(0)
{
    roots = newPointerArray<RootNode>();
    int count = CountRenderableNodes(node);
    roots->reallocate(count);
    BuildRootNodes(node, roots);
    BuildSpawnPointNodes(roots);
    irr::core::aabbox3d<float> box;
    irr::core::array<RootNode*>* storage;
    unsigned int i;
    // The explicit jumps give retail's block order: the release of an empty
    // array comes before the loop body, whose test is at the bottom. Reading
    // the count through a byte offset keeps the later null test.
    if (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(roots) + 8) == 0)
        goto empty;
    resetBox(box, _ZNK3irr4core8aabbox3dIfE9getCenterEv(&roots->data[0]->bounds));
    i = 0;
    goto test;
release:
    irr::core::arrayDestroy(*storage);
    ::operator delete(storage);
    return;
body: {
        RootNode* entry = roots->data[i];
        _ZN3irr4core8aabbox3dIfE16addInternalPointEfff(&box, entry->bounds.MaxEdge.X, entry->bounds.MaxEdge.Y, entry->bounds.MaxEdge.Z);
        _ZN3irr4core8aabbox3dIfE16addInternalPointEfff(&box, entry->bounds.MinEdge.X, entry->bounds.MinEdge.Y, entry->bounds.MinEdge.Z);
        ++i;
    }
test:
    if (i < roots->used)
        goto body;
    nodeCount = count;
    root = new OctTreeAABBNode(nodeId, 0, roots, maxDepth, box);
    return;
empty:
    storage = roots;
    if (storage)
        goto release;
}
#else
OctTreeAABB::OctTreeAABB(irr::scene::ISceneNode* node, unsigned int maxDepth)
    : nodeId(0), nodeCount(0)
{
    roots = newPointerArray<RootNode>();
    int count = CountRenderableNodes(node);
    roots->reallocate(count);
    BuildRootNodes(node, roots);
    BuildSpawnPointNodes(roots);
    irr::core::aabbox3d<float> box(irr::core::vector3d<float>(-1.0f, -1.0f, -1.0f));
    box.MaxEdge = irr::core::vector3d<float>(1.0f, 1.0f, 1.0f);
    irr::core::array<RootNode*>* storage = roots;
    // Reading the count through a byte offset keeps the later null test, as in retail.
    if (*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(storage) + 8) != 0) {
        irr::core::vector3d<float> center = (roots->data[0]->bounds.MinEdge + roots->data[0]->bounds.MaxEdge) * 0.5f;
        box.MaxEdge = center;
        box.MinEdge = center;
        for (unsigned int i = 0; i < roots->used; ++i)
            _ZN3irr4core8aabbox3dIfE14addInternalBoxERKS2_(&box, roots->data[i]->bounds);
        nodeCount = count;
        root = new OctTreeAABBNode(nodeId, 0, roots, maxDepth, box);
    } else if (storage) {
        // Retail lays the data delete out as the fall-through path.
        if (__builtin_expect(storage->free_when_destroyed, 1))
            ::operator delete(storage->data);
        ::operator delete(storage);
    }
}
#endif

#if defined(__APPLE__)
// Declarations without code of their own: this order of instantiation and the
// 21 enumerators number the temporaries of the array templates so that every
// loop compare keeps retail's operand order.
template void irr::core::array<b2PolygonDef*>::reallocate(unsigned int);
template void irr::core::array<CollisionBodyDef*>::reallocate(unsigned int);
#define WCH_PAD6(n) WCH_EOF_PAD##n##0, WCH_EOF_PAD##n##1, WCH_EOF_PAD##n##2, \
    WCH_EOF_PAD##n##3, WCH_EOF_PAD##n##4, WCH_EOF_PAD##n##5
enum {
    WCH_PAD6(0), WCH_PAD6(1), WCH_PAD6(2), WCH_EOF_PAD90, WCH_EOF_PAD91, WCH_EOF_PAD92
};
#undef WCH_PAD6
#endif

#if defined(__APPLE__)
// iPad 1.0.0: assigns a counted texture reference (0x2f30c). Only the engine's
// weak SMaterialLayer::operator= (0x318c4) and SMaterial::setTexture (0x4b19c)
// call it; its name is not recovered.
extern "C" void func_I_0002f30c(irr::video::ITexture** reference, irr::video::ITexture* texture)
{
    if (texture)
        ++texture->references;
    if (*reference)
        (*reference)->drop();
    *reference = texture;
}
#endif
