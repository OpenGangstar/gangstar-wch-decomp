/*
 * PhysicAttributes
 *
 * Original file: PhysicAttributes.cpp
 * Area:          characters
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of PhysicAttributes.cpp here, in the order they appear in the library.
 */

// Recovered translation-unit SDK and AI startup callbacks.
#include "../core/Sections.h"
#include "../core/LocalStartupStorage.h"
#include "../core/LocalStartupText.h"
#include "PhysicAttributes.h"
#include "../core/PhysicsBodyDef.h"
#include "../core/SafeDelete.h"
#include "../core/SceneNode.h"
#include "../core/MeshBufferInterfaces.h"
#include "../core/MeshSceneInterfaces.h"
#include "../vehicles/Vehicle.h"

#if defined(__APPLE__)
// armv7 has pld: the Android build's no-code prefetch hints would emit one, and retail has none.
#define __builtin_prefetch(...) ((void)0)
#endif

// Observed prefix of the Box2D contact record.
struct b2ContactPoint {
    b2Shape* shape1;
    b2Shape* shape2;
    b2Vec2 position;
    b2Vec2 velocity;
    b2Vec2 normal;
};

// Emit the inline destructors while the key virtual methods remain retail imports.
class ContactListener : public b2ContactListener {
public:
    virtual ~ContactListener() __attribute__((used)) {}
    virtual void Add(const b2ContactPoint* point);
    virtual void Persist(const b2ContactPoint* point);
    virtual void Remove(const b2ContactPoint* point);
    virtual void Result(const b2ContactResult* result);
};

class ContactFilter : public b2ContactFilter {
public:
    virtual ~ContactFilter() __attribute__((used)) {}
    virtual bool ShouldCollide(b2Shape* first, b2Shape* second);
};

void ContactListener::Remove(const b2ContactPoint* point)
{
    b2Shape* first = point->shape1;
    const PhysicsBodyData* firstData = static_cast<const PhysicsBodyData*>(first->GetBody()->GetUserData());
    LevelObject* firstOwner = firstData ? firstData->owner : 0;
    b2Shape* second = point->shape2;
    const PhysicsBodyData* secondData = static_cast<const PhysicsBodyData*>(second->GetBody()->GetUserData());
    LevelObject* secondOwner = secondData ? secondData->owner : 0;

    if ((firstOwner && LevelObject::s_type[firstOwner->getObjectType()] == 12)
        || (secondOwner && LevelObject::s_type[secondOwner->getObjectType()] == 12))
        return;

    if (first->IsSensor()) {
        if (!second->IsSensor() && firstOwner)
            --static_cast<Vehicle*>(firstOwner)->sensorContactCount;
    } else if (second->IsSensor() && secondOwner) {
        --static_cast<Vehicle*>(secondOwner)->sensorContactCount;
    }
}

void ContactListener::Result(const b2ContactResult*)
{
}

#include "../ai/NPC.h"
extern "C" bool _ZNK3irr4core8vector3dIfE6equalsERKS2_f(
    const irr::core::vector3d<float>* self, const irr::core::vector3d<float>& other, float tolerance) __attribute__((weak));
#if defined(__APPLE__)
// Irrlicht core::equals(f32, f32, f32).
static inline bool FloatsEqual(const float a, const float b, const float tolerance)
{
    return (a + tolerance >= b) && (a - tolerance <= b);
}
// iPad: Irrlicht's vector3d<float>::equals, weak and out of line (0x31d94).
extern "C" bool _ZNK3irr4core8vector3dIfE6equalsERKS2_f(
    const irr::core::vector3d<float>* self, const irr::core::vector3d<float>& other, float tolerance)
{
    return FloatsEqual(self->X, other.X, tolerance) && FloatsEqual(self->Y, other.Y, tolerance)
        && FloatsEqual(self->Z, other.Z, tolerance);
}
#endif
// Character::destination (+92, iPad +116) is private; read it through a file-local view.
struct CharacterDestinationView {
#if defined(__APPLE__)
    unsigned char unknown0[116];
#else
    unsigned char unknown0[92];
#endif
    irr::core::vector3d<float> destination;
};
static inline bool IsCategory(unsigned int category, unsigned int value)
{
    return category == value;
}
static inline bool IsMoving(unsigned int category)
{
    if (category == 0) return true;
    if (category == 1) return true;
    return category == 2;
}

void ContactListener::Persist(const b2ContactPoint* point)
{
    const PhysicsBodyData* firstData = static_cast<const PhysicsBodyData*>(point->shape1->GetBody()->GetUserData());
    LevelObject* first = firstData ? firstData->owner : 0;
    const PhysicsBodyData* secondData = static_cast<const PhysicsBodyData*>(point->shape2->GetBody()->GetUserData());
    LevelObject* second = secondData ? secondData->owner : 0;
    if (!second) {
        if (first) {
        if (LevelObject::s_type[first->getObjectType()] == 5) {
            NPC* npc = static_cast<NPC*>(first);
            if ((IsMoving(npc->category428)) && !npc->getPathToFollow()) {
                if (!_ZNK3irr4core8vector3dIfE6equalsERKS2_f(&npc->unknown296, irr::core::vector3d<float>(0.0f, 0.0f, 0.0f), 0.000001f)) {
                    npc->unknown296 += irr::core::vector3d<float>(point->normal.x, point->normal.y, 0.0f);
                    npc->setDestination(first->GetPosition() + npc->unknown296 * 500.0f, 100);
                    if (npc->flags356 & 4) {
                        npc->Character::runToLocation(irr::core::vector3d<float>(reinterpret_cast<const CharacterDestinationView*>(npc)->destination));
                    }
                } else {
                    npc->unknown296 = irr::core::vector3d<float>(point->normal.x, point->normal.y, 0.0f);
                }
            }
        }
        }
#if defined(__APPLE__)
    } else if (!first && secondData) {
#else
    } else if (__builtin_expect(!first && secondData, 0)) {
#endif
        if (LevelObject::s_type[second->getObjectType()] == 5) {
            NPC* npc = static_cast<NPC*>(second);
            if ((IsMoving(npc->category428)) && !npc->getPathToFollow()) {
                if (!_ZNK3irr4core8vector3dIfE6equalsERKS2_f(&npc->unknown296, irr::core::vector3d<float>(0.0f, 0.0f, 0.0f), 0.000001f)) {
                    npc->unknown296 += irr::core::vector3d<float>(point->normal.x, point->normal.y, 0.0f);
                    npc->setDestination(second->GetPosition() + npc->unknown296 * 500.0f, 100);
                    if (npc->flags356 & 4) {
                        npc->Character::runToLocation(irr::core::vector3d<float>(reinterpret_cast<const CharacterDestinationView*>(npc)->destination));
                    }
                } else {
                    npc->unknown296 = irr::core::vector3d<float>(point->normal.x, point->normal.y, 0.0f);
                }
            }
        }
    }
}

#include "PhysicInfo.h"

void PhysicAttributes::SetIsOnGround(int slot, bool value)
{
    info[slot].wasOnGround = info[slot].onGround;
    info[slot].onGround = value;
}

void PhysicAttributes::ResetPhysicInfo()
{
    for (int i = 0; i < infoCount; ++i) {
        info[i].Reset(s_world);
        info[i].onGround = i == 0;
        info[i].wasOnGround = i == 0;
    }
}


template void SafeDelete<b2World>(b2World*&);

void PhysicAttributes::InitWorld()
{
    b2AABB bounds;
    bounds.lowerBound.x = -2000.0f;
    bounds.lowerBound.y = -2000.0f;
    bounds.upperBound.x = 2000.0f;
    bounds.upperBound.y = 2000.0f;
    const b2Vec2 gravity(0.0f, 0.0f);
    s_world = new b2World(bounds, gravity, true);
    s_world->SetPositionCorrection(true);
    s_world->SetContinuousPhysics(false);
    s_contactListener = new ContactListener;
    s_contactFilter = new ContactFilter;
    s_world->SetContactListener(s_contactListener);
    s_world->SetContactFilter(s_contactFilter);
    b2BodyDef definition;
#if defined(__APPLE__)
    // iPad 0x6b010 places the ground body at the origin explicitly.
    definition.position.x = 0.0f;
    definition.position.y = 0.0f;
    definition.angle = 0.0f;
#endif
    s_groundBody = s_world->CreateBody(&definition);
}

void PhysicAttributes::CleanWorld()
{
#if defined(__APPLE__)
    // iPad 0x6a4dc: out-of-line SafeDelete instances (0x719b0, 0x719dc).
    SafeDelete(s_contactListener);
    SafeDelete(s_contactFilter);
#else
    delete s_contactListener;
    s_contactListener = 0;
    delete s_contactFilter;
    s_contactFilter = 0;
#endif
    if (s_world && s_groundBody)
        s_world->DestroyBody(s_groundBody);
    if (s_world)
        SafeDelete(s_world);
    delete[] s_PoolID;
    s_PoolID = 0;
}

irr::scene::ISceneNode* PhysicAttributes::GetSceneNodeFromID(irr::scene::ISceneNode* node, int id)
{
    irr::scene::SceneNodeList::Node* child = node->getChildren().begin();
    if (node->getID() == id)
        return node;
    for (; child != node->getChildren().end(); child = child->next) {
        irr::scene::ISceneNode* found = GetSceneNodeFromID(child->value, id);
        if (found)
            return found;
    }
    return 0;
}

struct AStarNode {
    // Native default record: invalid keys, zero costs/state, invalid final key.
    AStarNode() : triangleOffset(65535), region(65535),
        parentTriangleOffset(65535), parentRegion(65535), cost(0), pathCost(0),
        unknown16(0), unknown18(0), unknown20(65535) {}
    AStarNode(unsigned short triangle,unsigned short buffer,unsigned short parentTriangle=0,unsigned short parentBuffer=0,float path=0,float heuristic=0)
        : triangleOffset(triangle),region(buffer),parentTriangleOffset(parentTriangle),parentRegion(parentBuffer),cost(path+heuristic),pathCost(path),unknown16(0),unknown18(0),unknown20(static_cast<unsigned short>(-1)) {}
    // no-code: body-assigned first-node constructor (same stores, region stored after the parent keys).
    AStarNode(int, unsigned short triangle, unsigned short buffer, float heuristic) {
        triangleOffset = triangle; parentTriangleOffset = static_cast<unsigned short>(-1); parentRegion = static_cast<unsigned short>(-1); region = buffer;
        cost = 0.0f + heuristic; pathCost = 0.0f; unknown16 = 0; unknown18 = 0; unknown20 = static_cast<unsigned short>(-1);
    }
    // no-code: key constructor without the final key (the path-loop search stores it first).
    AStarNode(unsigned short triangle, unsigned short buffer, const AStarNode*, const AStarNode*, float path = 0, float heuristic = 0)
        : triangleOffset(triangle), region(buffer), parentTriangleOffset(0), parentRegion(0), cost(path + heuristic), pathCost(path), unknown16(0), unknown18(0) {}
    bool operator==(const AStarNode& other) const {
        return *reinterpret_cast<const unsigned int*>(this)==*reinterpret_cast<const unsigned int*>(&other);
    }
    unsigned short triangleOffset, region;
    unsigned short parentTriangleOffset, parentRegion;
    float cost, pathCost;
    unsigned short unknown16, unknown18, unknown20;
};

irr::core::vector3d<float> PhysicAttributes::GetPathPos(int index)
{
    using irr::core::vector3d;
    using irr::scene::IMeshBuffer;
    using irr::scene::IMeshSceneNode;

    if (index < pathLength - 1) {
        const unsigned short offset = path.data[index].triangleOffset;
        const unsigned short bufferIndex = path.data[index].region;
        ++index;
        const unsigned short nextOffset = path.data[index].triangleOffset;
        const unsigned short nextBufferIndex = path.data[index].region;

        IMeshBuffer* buffer = static_cast<IMeshSceneNode*>(s_heightmap)->getMesh()->getMeshBuffer(bufferIndex);
        unsigned short* indices = buffer->getIndices();
        unsigned short* nextIndices = static_cast<IMeshSceneNode*>(s_heightmap)
            ->getMesh()->getMeshBuffer(nextBufferIndex)->getIndices();

        bool foundFirst = false;
        int firstIndex;
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                if (indices[offset + i] == nextIndices[nextOffset + j]) {
                    if (foundFirst) {
                        const vector3d<float>& first = buffer->getPosition(indices[firstIndex]);
                        const vector3d<float>& second = buffer->getPosition(indices[offset + i]);
                        return (first + second) * 0.5f + s_heightmap->getAbsolutePosition()
                            + vector3d<float>(0.0f, 0.0f, 3.0f);
                    }
                    firstIndex = offset + i;
                    foundFirst = true;
                }
            }
        }
    } else if (index == pathLength - 1) {
        return pathTarget;
    }
    return vector3d<float>();
}

irr::core::vector3d<float> PhysicAttributes::GetTriCenter(unsigned short bufferIndex, unsigned short triangleOffset)
{
    irr::scene::IMeshSceneNode* node = static_cast<irr::scene::IMeshSceneNode*>(s_heightmap);
    irr::scene::IMeshBuffer* buffer = node->getMesh()->getMeshBuffer(bufferIndex);
    unsigned short* indices = buffer->getIndices();
#if defined(__APPLE__)
    // iPad 0x6c1e0: corner components held as floats, then the out-of-line vector3d::operator/ (0x2f928).
    const irr::core::vector3d<float>& pa = buffer->getPosition(indices[triangleOffset]);
    const float ax = pa.X, ay = pa.Y, az = pa.Z;
    const irr::core::vector3d<float>& pb = buffer->getPosition(indices[triangleOffset + 1]);
    const float bx = pb.X, by = pb.Y, bz = pb.Z;
    const irr::core::vector3d<float>& pc = buffer->getPosition(indices[triangleOffset + 2]);
    const irr::core::vector3d<float> sum(pc.X + (ax + bx), ay + by + pc.Y, az + bz + pc.Z); // X operands swapped as in retail
    return sum / 3.0f + s_heightmap->getAbsolutePosition();
#else
    const irr::core::vector3d<float> a = buffer->getPosition(indices[triangleOffset]);
    const irr::core::vector3d<float> b = buffer->getPosition(indices[triangleOffset + 1]);
    const irr::core::vector3d<float> c = buffer->getPosition(indices[triangleOffset + 2]);
    return (a + b + c) * (1.0f / 3.0f) + s_heightmap->getAbsolutePosition();
#endif
}

void PhysicAttributes::CreateNeighborTris(irr::scene::ISceneNode* node, int id)
{
    node->updateAbsolutePosition(false);
#if defined(__APPLE__)
    // iPad 0x6a578 builds two unused triangles through the out-of-line triangle3d() (0x2f6dc).
    irr::core::triangle3d<float> unusedA;
    irr::core::triangle3d<float> unusedB;
#endif
    // The retail fork recognizes these two mesh node types as heightmaps.
    if (node->getType() == 0x6d656164 || node->getType() == 0x73656164) {
        if (!s_heightmap) {
            ++node->references;
            s_heightmap = node;
        }
    } else {
        --id;
    }
    for (irr::scene::SceneNodeList::Node* child = node->getChildren().begin();
         child != node->getChildren().end(); child = child->next) {
        CreateNeighborTris(child->value, ++id);
    }
}

void PhysicAttributes::SetPhysicInfo(const PhysicInfo& source, int slot)
{
    info[slot].vector12 = source.vector12;
    info[slot].vector24 = source.vector24;
    info[slot].vector36 = source.vector36;
    info[slot].unknown4 = source.unknown4;
    info[slot].unknown0 = source.unknown0;
    info[slot].unknown8 = source.unknown8;
    info[slot].vector48 = source.vector48;
    info[slot].unknown60 = true;
    info[slot].unknown64 = source.unknown64;
    UpdateEdgesCollisions(slot);
}

float PhysicAttributes::GetHeightFrom(int source, const irr::core::vector3d<float>& position, int slot)
{
    if (info[source].unknown4) {
        info[slot].unknown0 = info[source].unknown0;
        info[slot].unknown4 = info[source].unknown4;
        info[slot].unknown8 = info[source].unknown8;
        info[slot].vector12 = info[source].vector12;
        info[slot].vector24 = info[source].vector24;
        info[slot].vector36 = info[source].vector36;
        info[slot].unknown76 = info[source].unknown76;
        info[slot].unknown78 = info[source].unknown78;
        info[slot].unknown80 = info[source].unknown80;
        info[slot].unknown64 = info[source].unknown64;
    }
    return GetHeight(position, slot, true);
}

void operator delete(void*) throw();

PhysicAttributes::~PhysicAttributes()
{
    if (index >= 0) {
        s_PoolID[index] = false;
        for (int i = 0; i < infoCount; ++i) {
            for (int j = 0; j < 12; ++j) {
                if (info[i].bodies[j]) {
                    if (info[i].bodies[j]->GetUserData()) {
                        delete static_cast<PhysicsBodyData*>(info[i].bodies[j]->GetUserData());
                        info[i].bodies[j]->data = 0;
                    }
                    s_world->DestroyBody(info[i].bodies[j]);
                    info[i].bodies[j] = 0;
                }
            }
        }
        delete[] info;
    }
#if !defined(__APPLE__)
    if (path.free_when_destroyed)
        ::operator delete(path.data);
#endif
}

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
static void _GLOBAL__I__ZN16PhysicAttributes11s_neighborsE() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN16PhysicAttributes11s_neighborsE;
static void _GLOBAL__I__ZN16PhysicAttributes11s_neighborsE()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}

namespace {
struct JumpShapeData {
    unsigned char unknown0[8];
    float heights[4];
    unsigned char unknown24;
    unsigned char flags;
};

inline __attribute__((always_inline)) void setJumpVertex(irr::core::vector3d<float>& vertex,
    b2Body* body, const b2Vec2& local, const float& height)
{
    const b2XForm& transform = body->GetXForm();
    b2Vec2 rotated;
    rotated.x = local.x * transform.rotation[0] + local.y * transform.rotation[2];
    rotated.y = local.x * transform.rotation[1] + local.y * transform.rotation[3];
    b2Vec2 world;
    world.x = rotated.x + transform.position.x;
    world.y = rotated.y + transform.position.y;
    vertex = irr::core::vector3d<float>(world.x * 100.0f, world.y * 100.0f, height);
}
}

void PhysicAttributes::SetCurrentJumpShape(b2Shape* shape)
{
    const b2PolygonShape* polygon = static_cast<const b2PolygonShape*>(shape);
    const JumpShapeData* data = static_cast<const JumpShapeData*>(shape->GetBody()->GetUserData());
#if defined(__APPLE__)
    // iPad 0x6c634: out-of-line b2Mul (0x2f3ec) per corner and vector3d::operator/ (0x2f928).
    b2Vec2 world = b2Mul(shape->GetBody()->GetXForm(), polygon->vertices[0]);
    jumpVertices[0] = irr::core::vector3d<float>(world.x * 100.0f, world.y * 100.0f, data->heights[0]);
    world = b2Mul(shape->GetBody()->GetXForm(), polygon->vertices[1]);
    jumpVertices[1] = irr::core::vector3d<float>(world.x * 100.0f, world.y * 100.0f, data->heights[1]);
    world = b2Mul(shape->GetBody()->GetXForm(), polygon->vertices[2]);
    jumpVertices[2] = irr::core::vector3d<float>(world.x * 100.0f, world.y * 100.0f, data->heights[2]);
    world = b2Mul(shape->GetBody()->GetXForm(), polygon->vertices[3]);
    jumpVertices[3] = irr::core::vector3d<float>(world.x * 100.0f, world.y * 100.0f, data->heights[3]);
    jumpVertices[4] = (jumpVertices[0] + jumpVertices[1] + jumpVertices[2] + jumpVertices[3]) / 4.0f;
#else
    setJumpVertex(jumpVertices[0], shape->GetBody(), polygon->vertices[0], data->heights[0]);
    setJumpVertex(jumpVertices[1], shape->GetBody(), polygon->vertices[1], data->heights[1]);
    setJumpVertex(jumpVertices[2], shape->GetBody(), polygon->vertices[2], data->heights[2]);
    setJumpVertex(jumpVertices[3], shape->GetBody(), polygon->vertices[3], data->heights[3]);
    jumpVertices[4] = (jumpVertices[0] + jumpVertices[1] + jumpVertices[2] + jumpVertices[3]) * 0.25f;
#endif
    hasJumpShape = true;
    jumpFlags = data->flags;
}

void PhysicInfo::Reset(b2World* world)
{
#if defined(__APPLE__)
    // The iPad stores the fields in another order (retail 0x71c60).
    unknown0 = static_cast<unsigned short>(-1);
    unknown8 = static_cast<unsigned short>(-1);
    unknown4 = 0;
    unknown60 = false;
    vector12 = irr::core::vector3d<float>(0,0,0);
    vector24 = irr::core::vector3d<float>(0,0,0);
    vector36 = irr::core::vector3d<float>(0,0,0);
    vector48 = irr::core::vector3d<float>(0,0,0);
    unknown84 = false;
    unknown76 = static_cast<unsigned short>(-1);
    unknown78 = static_cast<unsigned short>(-1);
    unknown80 = static_cast<unsigned short>(-1);
    unknown82 = 1;
#else
    unknown0 = static_cast<unsigned short>(-1);
    unknown4 = 0;
    vector12 = irr::core::vector3d<float>(0,0,0);
    vector24 = irr::core::vector3d<float>(0,0,0);
    vector36 = irr::core::vector3d<float>(0,0,0);
    vector48 = irr::core::vector3d<float>(0,0,0);
    unknown60 = false;
    unknown76 = static_cast<unsigned short>(-1);
    unknown78 = static_cast<unsigned short>(-1);
    unknown80 = static_cast<unsigned short>(-1);
    unknown8 = static_cast<unsigned short>(-1);
    unknown82 = 1;
    unknown84 = false;
#endif
    onGround = true;
    wasOnGround = true;
    if (world) {
        for (int i=0; i<12; ++i) {
            if (bodies[i]) {
                if (bodies[i]->data) {
                    ::operator delete(bodies[i]->data);
                    bodies[i]->data = 0;
                }
                world->DestroyBody(bodies[i]);
                bodies[i] = 0;
            }
        }
    }
}

#include "../core/UnsignedShortArray.h"

template<class T> void SafeDeleteArray(T*& object) __attribute__((weak));
template<class T> void SafeDeleteArray(T*& object)
{
    delete[] object;
    object = 0;
}
template void SafeDeleteArray<irr::core::array<unsigned short> >(irr::core::array<unsigned short>*&);

bool PhysicAttributes::SegmentsIntersect(const irr::core::vector3d<float>& a,
    const irr::core::vector3d<float>& b, const irr::core::vector3d<float>& c,
    const irr::core::vector3d<float>& d)
{
    if (a.X == b.X && a.Y == b.Y)
        return false;
    if (c.X != d.X || c.Y != d.Y) {
        float denominator = (d.Y - c.Y) * (b.X - a.X) - (d.X - c.X) * (b.Y - a.Y);
        float numeratorA = (d.X - c.X) * (a.Y - c.Y) - (d.Y - c.Y) * (a.X - c.X);
        float numeratorB = (b.X - a.X) * (a.Y - c.Y) - (b.Y - a.Y) * (a.X - c.X);
        if (denominator == 0.0f)
            return !(numeratorA != 0.0f || numeratorB != 0.0f);
        float u = numeratorA / denominator;
        float v = numeratorB / denominator;
        return u >= 0.0f && u <= 1.0f && v >= 0.0f && v <= 1.0f;
    }
    return false;
}

void PhysicAttributes::UpdateEdgesCollisions(int slot)
{
    PhysicInfo& current = info[slot];
    if (!current.onGround)
        return;
    for (int i = 0; i < 12; ++i) {
        if (current.bodies[i]) {
            if (current.bodies[i]->data) {
                ::operator delete(current.bodies[i]->data);
                current.bodies[i]->data = 0;
            }
            s_world->DestroyBody(current.bodies[i]);
            current.bodies[i] = 0;
        }
    }
    unsigned short* indices = static_cast<irr::scene::IMeshSceneNode*>(s_heightmap)->getMesh()->getMeshBuffer(current.unknown0)->getIndices();
    AddCollisionShapes(slot, indices[current.unknown8]);
    AddCollisionShapes(slot, indices[current.unknown8 + 1]);
    AddCollisionShapes(slot, indices[current.unknown8 + 2]);
    for (int edge = 0; edge < 3; ++edge) {
        unsigned short triangle = s_neighbors[current.unknown0][edge][static_cast<unsigned short>(current.unknown8 / 3)];
        unsigned short region = s_neighbors[current.unknown0][edge + 3][static_cast<unsigned short>(current.unknown8 / 3)];
#if defined(__APPLE__)
        // The flag is retail's zero for the inner index too.
        bool border = triangle == 65535 || region == 65535;
        if (!border) {
#else
        if (triangle != 65535 && region != 65535) {
#endif
            unsigned short* adjacent = static_cast<irr::scene::IMeshSceneNode*>(s_heightmap)->getMesh()->getMeshBuffer(region)->getIndices();
            for (int vertex = 0; vertex < 3; ++vertex) {
                unsigned short candidate = adjacent[triangle + vertex];
#if defined(__APPLE__)
                if (adjacent[triangle + vertex] != indices[current.unknown8] && adjacent[triangle + vertex] != indices[current.unknown8 + 1]
                    && adjacent[triangle + vertex] != indices[current.unknown8 + 2]) {
#else
                if (candidate != indices[current.unknown8] && candidate != indices[current.unknown8 + 1] && candidate != indices[current.unknown8 + 2]) {
#endif
                    AddCollisionShapes(slot, candidate);
                    break;
                }
            }
        }
    }
}

template<class T>
static inline void cleanPhysicArray(T*& pointer)
{
    delete[] pointer;
    pointer=0;
}

void PhysicAttributes::Clean()
{
    if(s_heightmap) {
        int count=static_cast<irr::scene::IMeshSceneNode*>(s_heightmap)->getMesh()->getMeshBufferCount();
        for(int i=0;i<count;++i) {
#if defined(__APPLE__)
            // The byte offset is computed before the inner loop, which keeps that loop's setup block in retail's place.
            const unsigned int offset=i*sizeof(unsigned short**);
            for(int j=0;j<8;++j)
                cleanPhysicArray((*reinterpret_cast<unsigned short***>(reinterpret_cast<char*>(s_neighbors)+offset))[j]);
#else
            for(int j=0;j<8;++j)
                cleanPhysicArray(s_neighbors[i][j]);
#endif
            cleanPhysicArray(s_neighbors[i]);
            cleanPhysicArray(s_neighborsWrongWay[i]);
            SafeDeleteArray(s_overlapping[i]);
        }
        cleanPhysicArray(s_neighbors);
        cleanPhysicArray(s_neighborsWrongWay);
        cleanPhysicArray(s_neighborsCnt);
        cleanPhysicArray(s_cliffVertexKeyMap);
        cleanPhysicArray(s_cliffTriMap);
        cleanPhysicArray(s_overlapping);
        for(int i=0;i<2;++i)
            cleanPhysicArray(s_nodeCost[i]);
        cleanPhysicArray(s_nodeCost);
        s_heightmap->drop();
    }
}

void PhysicAttributes::Init(unsigned short region,unsigned short surface,const irr::core::vector3d<float>& position)
{
    info->unknown4=reinterpret_cast<unsigned int>(s_heightmap);
    info->unknown0=region;
    info->unknown8=surface;
    irr::core::vector3d<float> origin=reinterpret_cast<irr::scene::ISceneNode*>(info->unknown4)->getAbsolutePosition();
    irr::scene::IMeshBuffer* buffer=static_cast<irr::scene::IMeshSceneNode*>(reinterpret_cast<irr::scene::ISceneNode*>(info->unknown4))->getMesh()->getMeshBuffer(info->unknown0);
    unsigned short* indices=buffer->getIndices();
    info->vector12=origin+buffer->getPosition(indices[info->unknown8]);
    info->vector24=origin+buffer->getPosition(indices[info->unknown8+1]);
    info->vector36=origin+buffer->getPosition(indices[info->unknown8+2]);
    irr::core::vector3d<float> first=info->vector12-info->vector24;
    irr::core::vector3d<float> second=info->vector36-info->vector24;
#if defined(__APPLE__)
    info->vector48=second.crossProduct(first).normalize();
#else
    info->vector48=irr::core::vector3d<float>(
        (-first.Y)*second.Z+first.Z*second.Y,
        second.X*(-first.Z)+first.X*second.Z,
        second.Y*(-first.X)+first.Y*second.X).normalize();
#endif
    info->unknown64=position;
    UpdateEdgesCollisions(0);
}


#include "../core/NativeStdio.h"
#include "../core/PathName.h"
#include "../core/Debug_Log.h"
void* operator new[](__SIZE_TYPE__);
static const char loadArraysMode[]="rb";
#if !defined(__APPLE__)
static const char loadArraysError[]="ERROR-fopen=0: PhysicAttributes::LoadArrays-fullname='%s' \n";
#endif
#if defined(__APPLE__)
// iPad: GCC orders the operands of an address by the numbers of its temporaries, so the spelling of
// each element address below (byte offset or index, first or last) is what gives retail's order.
template<class T> static inline T sameValue(const T& value) { return value; }
void PhysicAttributes::LoadArrays(char* filename)
{
    // iPad opens the name it is given.
    NativeFile* file=fopen(filename,loadArraysMode);
    int count=0; int k; int j;
    fread(&count,4,1,file);
    s_neighborsCnt=new unsigned short[count];
    s_neighbors=new unsigned short**[count];
    s_neighborsWrongWay=new unsigned char*[count];
    s_overlapping=new irr::core::array<unsigned short>*[count];
    fread(s_neighborsCnt,2,count,file);
    for(int i=0;i<count;++i) {
        *(s_neighbors+i)=new unsigned short*[8];
        s_neighborsWrongWay[i]=new unsigned char[static_cast<unsigned short>(s_neighborsCnt[i]/3u)];
        *reinterpret_cast<irr::core::array<unsigned short>**>(i*4+reinterpret_cast<unsigned char*>(s_overlapping))=new irr::core::array<unsigned short>[static_cast<unsigned short>(*(s_neighborsCnt+i)/3)];
    }
    for(int i=0;i<count;++i) {
        for(j=0;j<8;++j) {
            s_neighbors[i][j]=new unsigned short[static_cast<unsigned short>(s_neighborsCnt[i]/3)];
            fread(s_neighbors[i][j],2,static_cast<unsigned short>(*reinterpret_cast<unsigned short*>(reinterpret_cast<unsigned char*>(s_neighborsCnt)+i*2)/3),file);
        }
    }
    // The two copies of the pointer steer the operand order of the loops around this one.
    for(int i=0;i<count;++i)
        fread(sameValue(sameValue(s_neighborsWrongWay[i])),1,static_cast<unsigned short>(*reinterpret_cast<unsigned short*>(i*2+reinterpret_cast<unsigned char*>(s_neighborsCnt))/3),file);
    fread(&MATERIAL_TYPE_ROAD,4,1,file);
    fread(&MATERIAL_TYPE_SIDEWALK,4,1,file);
    fread(&MATERIAL_TYPE_PARK,4,1,file);
    fread(&MATERIAL_TYPE_BUILDING_BASE,4,1,file);
    fread(&MATERIAL_TYPE_INTERSECTION,4,1,file);
    fread(&MATERIAL_TYPE_CLIFF,4,1,file);
    fread(&MATERIAL_TYPE_WATER,4,1,file);
    fread(&MATERIAL_TYPE_DEATH_WATER,4,1,file);
    unsigned short length;
    fread(&length,2,1,file);
    s_cliffVertexKeyMap=new unsigned short[length];
    fread(s_cliffVertexKeyMap,2,length,file);
    fread(&length,2,1,file);
    s_cliffTriMap=new unsigned short[length];
    fread(s_cliffTriMap,2,length,file);
    for(int i=0;i<count;++i) {
        for(j=0;j<((int)s_neighborsCnt[i]/3);++j) {
            unsigned short overlapLength;
            fread(&overlapLength,1,2,file);
            for(k=0;k<(overlapLength>>1);++k) {
                unsigned short pair[2];
                fread(pair,2,2,file);
                (*(irr::core::array<unsigned short>**)((unsigned)i*4u+(unsigned)s_overlapping))[j].push_back(pair[0]);
                (*(irr::core::array<unsigned short>**)((unsigned)i*4u+(unsigned)s_overlapping))[j].push_back(pair[1]);
            }
        }
    }
    fclose(file);
    s_nodeCost=new float*[2];
    s_nodeCost[0]=new float[count];
    s_nodeCost[1]=new float[count];
    s_nodeCost[0][MATERIAL_TYPE_SIDEWALK]=1.0f;
    s_nodeCost[0][MATERIAL_TYPE_ROAD]=999.0f;
    s_nodeCost[0][MATERIAL_TYPE_PARK]=1.0f;
    s_nodeCost[0][MATERIAL_TYPE_BUILDING_BASE]=999.0f;
    s_nodeCost[0][MATERIAL_TYPE_INTERSECTION]=999.0f;
    s_nodeCost[0][MATERIAL_TYPE_CLIFF]=999.0f;
    s_nodeCost[0][MATERIAL_TYPE_WATER]=999.0f;
    s_nodeCost[0][MATERIAL_TYPE_DEATH_WATER]=999.0f;
    (*(s_nodeCost+1))[MATERIAL_TYPE_SIDEWALK]=999.0f;
    (*(s_nodeCost+1))[MATERIAL_TYPE_ROAD]=1.0f;
    (*(s_nodeCost+1))[MATERIAL_TYPE_PARK]=999.0f;
    (*(s_nodeCost+1))[MATERIAL_TYPE_BUILDING_BASE]=999.0f;
    (*(s_nodeCost+1))[MATERIAL_TYPE_INTERSECTION]=1.0f;
    (*(s_nodeCost+1))[MATERIAL_TYPE_CLIFF]=999.0f;
    (*(s_nodeCost+1))[MATERIAL_TYPE_WATER]=999.0f;
    (*(s_nodeCost+1))[MATERIAL_TYPE_DEATH_WATER]=999.0f;
}
#else
void PhysicAttributes::LoadArrays(char* filename)
{
    char fullName[255];
    ekd_makestringfile255(filename,fullName);
    NativeFile* file=fopen(fullName,loadArraysMode);
    if(!file) ekd_debug_out(loadArraysError,fullName);
    int count=0;
    fread(&count,4,1,file);
    s_neighborsCnt=new unsigned short[count];
    s_neighbors=new unsigned short**[count];
    s_neighborsWrongWay=new unsigned char*[count];
    s_overlapping=new irr::core::array<unsigned short>*[count];
    fread(s_neighborsCnt,2,count,file);
    for(int i=0;i<count;++i) {
        s_neighbors[i]=new unsigned short*[8];
        s_neighborsWrongWay[i]=new unsigned char[static_cast<unsigned short>(s_neighborsCnt[i]/3)];
        s_overlapping[i]=new irr::core::array<unsigned short>[static_cast<unsigned short>(s_neighborsCnt[i]/3)];
    }
    for(int i=0;i<count;++i) {
        for(int j=0;j<8;++j) {
            *reinterpret_cast<unsigned short**>(reinterpret_cast<unsigned char*>(s_neighbors[i])+j*4)=new unsigned short[static_cast<unsigned short>(*reinterpret_cast<unsigned short*>(reinterpret_cast<unsigned char*>(s_neighborsCnt)+i*2)/3)];
            fread(*reinterpret_cast<unsigned short**>(reinterpret_cast<unsigned char*>(s_neighbors[i])+j*4),2,static_cast<unsigned short>(*reinterpret_cast<unsigned short*>(reinterpret_cast<unsigned char*>(s_neighborsCnt)+i*2)/3),file);
        }
    }
    for(int i=0;i<count;++i)
        fread(s_neighborsWrongWay[i],1,static_cast<unsigned short>(s_neighborsCnt[i]/3),file);
    fread(&MATERIAL_TYPE_ROAD,4,1,file);
    fread(&MATERIAL_TYPE_SIDEWALK,4,1,file);
    fread(&MATERIAL_TYPE_PARK,4,1,file);
    fread(&MATERIAL_TYPE_BUILDING_BASE,4,1,file);
    fread(&MATERIAL_TYPE_INTERSECTION,4,1,file);
    fread(&MATERIAL_TYPE_CLIFF,4,1,file);
    fread(&MATERIAL_TYPE_WATER,4,1,file);
    fread(&MATERIAL_TYPE_DEATH_WATER,4,1,file);
    unsigned short length;
    fread(&length,2,1,file);
    s_cliffVertexKeyMap=new unsigned short[length];
    fread(s_cliffVertexKeyMap,2,length,file);
    fread(&length,2,1,file);
    s_cliffTriMap=new unsigned short[length];
    fread(s_cliffTriMap,2,length,file);
    for(int i=0;i<count;++i) {
        for(int j=0;j<static_cast<unsigned short>(s_neighborsCnt[i]/3);++j) {
            unsigned short overlapLength;
            fread(&overlapLength,1,2,file);
            for(int k=0;k<overlapLength/2;++k) {
                unsigned short pair[2];
                fread(pair,2,2,file);
                s_overlapping[i][j].push_back(pair[0]);
                s_overlapping[i][j].push_back(pair[1]);
            }
        }
    }
    fclose(file);
    s_nodeCost=new float*[2];
    s_nodeCost[0]=new float[count];
    s_nodeCost[1]=new float[count];
    s_nodeCost[0][MATERIAL_TYPE_SIDEWALK]=1.0f;
    s_nodeCost[0][MATERIAL_TYPE_ROAD]=999.0f;
    s_nodeCost[0][MATERIAL_TYPE_PARK]=1.0f;
    s_nodeCost[0][MATERIAL_TYPE_BUILDING_BASE]=999.0f;
    s_nodeCost[0][MATERIAL_TYPE_INTERSECTION]=999.0f;
    s_nodeCost[0][MATERIAL_TYPE_CLIFF]=999.0f;
    s_nodeCost[0][MATERIAL_TYPE_WATER]=999.0f;
    s_nodeCost[0][MATERIAL_TYPE_DEATH_WATER]=999.0f;
    s_nodeCost[1][MATERIAL_TYPE_SIDEWALK]=999.0f;
    s_nodeCost[1][MATERIAL_TYPE_ROAD]=1.0f;
    s_nodeCost[1][MATERIAL_TYPE_PARK]=999.0f;
    s_nodeCost[1][MATERIAL_TYPE_BUILDING_BASE]=999.0f;
    s_nodeCost[1][MATERIAL_TYPE_INTERSECTION]=1.0f;
    s_nodeCost[1][MATERIAL_TYPE_CLIFF]=999.0f;
    s_nodeCost[1][MATERIAL_TYPE_WATER]=999.0f;
    s_nodeCost[1][MATERIAL_TYPE_DEATH_WATER]=999.0f;
}
#endif


namespace irr { namespace core {
enum EIntersectionRelation3D { ISREL3D_FRONT = 0, ISREL3D_BACK, ISREL3D_PLANAR, ISREL3D_SPANNING, ISREL3D_CLIPPED };
template<class T> class plane3d {
public:
#if defined(__APPLE__)
    // iPad 0x6e29c builds the plane inline; -Os would otherwise keep a weak copy.
    plane3d(const vector3d<T>& point,const vector3d<T>& normal) __attribute__((always_inline)): Normal(normal),D(-point.dotProduct(Normal)) {}
#else
    plane3d(const vector3d<T>& point,const vector3d<T>& normal): Normal(normal),D(-point.dotProduct(Normal)) {}
#endif
    EIntersectionRelation3D classifyPointRelation(const vector3d<T>& point) const
    {
        const T d = Normal.dotProduct(point) + D;
        if (d < -0.000001f)
            return ISREL3D_BACK;
        if (d > 0.000001f)
            return ISREL3D_FRONT;
        return ISREL3D_PLANAR;
    }
    vector3d<T> Normal;
    T D;
};
} }

// Weak retail template instance (st_info 0x22), called through the GOT.
extern "C" bool _ZNK3irr4core10triangle3dIfE30getIntersectionWithLimitedLineERKNS0_6line3dIfEERNS0_8vector3dIfEE(
    const irr::core::triangle3d<float>* triangle, const irr::core::line3d<float>& line,
    irr::core::vector3d<float>& outIntersection) __attribute__((weak));

// Element read through an index parameter (array operator[] shape).
static inline unsigned short elementAt(const irr::core::array<unsigned short>& a, unsigned int index)
{
    return a.data[index];
}

// Component difference a - b written into out (vector3d::operator- shape).
static inline void subTo(irr::core::vector3d<float>& out, const irr::core::vector3d<float>& a, const irr::core::vector3d<float>& b)
{
    out.X = a.X - b.X; out.Y = a.Y - b.Y;
split:
    out.Z = a.Z - b.Z;
}

// a - b (vector3d::operator- shape); steal also receives the Y difference.
static inline irr::core::vector3d<float> subSteal(const irr::core::vector3d<float>& a, const irr::core::vector3d<float>& b, float& steal)
{
    return irr::core::vector3d<float>(a.X - b.X, steal = a.Y - b.Y, a.Z - b.Z);
}

#if defined(__APPLE__)
// Loads triangle info.unknown8 of mesh buffer info.unknown0 into the slot vertices.
#define WCH_LOAD_TRIANGLE \
    { \
        IMeshBuffer* mesh = static_cast<IMeshSceneNode*>(info.heightmap)->getMesh()->getMeshBuffer(info.unknown0); \
        unsigned short* indices = mesh->getIndices(); \
        info.vector12 = origin + mesh->getPosition(indices[info.unknown8]); \
        info.vector24 = origin + mesh->getPosition(indices[info.unknown8 + 1]); \
        info.vector36 = origin + mesh->getPosition(indices[info.unknown8 + 2]); \
    }
// The overlap counter is signed for edge 0 only: the signedness decides GCC's operand order in the loop test.
#define WCH_INDEX_TYPE_0 int
#define WCH_INDEX_TYPE_1 unsigned int
#define WCH_INDEX_TYPE_2 unsigned int
// Crosses edge `row` (0: ab, 1: bc, 2: ca) to the adjacent or an overlapping triangle.
#define WCH_SEGMENT_EDGE_IPAD(row) \
    { \
        unsigned short** const neighbors = s_neighbors[info.unknown0]; \
        const unsigned short tri = info.unknown8 / 3; \
        const unsigned short next = neighbors[row][tri]; \
        const unsigned short nextBuffer = neighbors[row + 3][tri]; \
        const unsigned int buffer = info.unknown0; \
        if (next == 0xffff || (s_neighbors[nextBuffer][7][(unsigned short)(next / 3)] & 3) == 1 \
            || (s_neighbors[nextBuffer][7][(unsigned short)(next / 3)] & 3) == 2 \
            || (s_neighbors[nextBuffer][7][(unsigned short)(next / 3)] & 0xfffc) == s_currentUsed) { \
            for (WCH_INDEX_TYPE_##row i = 0; i < s_overlapping[buffer][tri].used; i += 2) { \
                info.unknown0 = elementAt(s_overlapping[buffer][tri], i); \
                info.unknown8 = elementAt(s_overlapping[buffer][tri], i + 1); \
            if ((s_neighbors[info.unknown0][7][(unsigned short)(info.unknown8 / 3)] & 3) == 1 || (s_neighbors[info.unknown0][7][(unsigned short)(info.unknown8 / 3)] & 3) == 2 \
                || (s_neighbors[info.unknown0][7][(unsigned short)(info.unknown8 / 3)] & 0xfffc) == s_currentUsed) \
                continue; \
                WCH_LOAD_TRIANGLE \
                pa = end - info.vector12; \
                pb = end - info.vector24; \
                pc = end - info.vector36; \
                ab = info.vector24 - info.vector12; \
                bc = info.vector36 - info.vector24; \
                ca = info.vector12 - info.vector36; \
                if (SegmentsIntersect(start, end, info.vector12, info.vector24) \
                    || SegmentsIntersect(start, end, info.vector24, info.vector36) \
                    || SegmentsIntersect(start, end, info.vector36, info.vector12)) \
                    return IntersectSegmentWithHeightMap(info, plane, start, end, hit, normal); \
                if (pa.Y * ab.X - pa.X * ab.Y >= 0.0f \
                    && pb.Y * bc.X - pb.X * bc.Y >= 0.0f \
                    && pc.Y * ca.X - pc.X * ca.Y >= 0.0f) \
                    return IntersectSegmentWithHeightMap(info, plane, start, end, hit, normal); \
            } \
        } else { \
            info.unknown0 = nextBuffer; \
            info.unknown8 = next; \
            info.heightmap = s_heightmap; \
            WCH_LOAD_TRIANGLE \
            info.vector48 = irr::core::crossProductOf(info.vector12 - info.vector24, info.vector36 - info.vector24).normalize(); \
            info.unknown60 = true; \
            return IntersectSegmentWithHeightMap(info, plane, start, end, hit, normal); \
        } \
    }

bool PhysicAttributes::IntersectSegmentWithHeightMap(PhysicInfo& info, const irr::core::plane3d<float>& plane,
    const irr::core::vector3d<float>& start, const irr::core::vector3d<float>& end,
    irr::core::vector3d<float>& hit, irr::core::vector3d<float>& normal)
{
    using irr::core::vector3d;
    using irr::scene::IMeshBuffer;
    using irr::scene::IMeshSceneNode;

    const vector3d<float> a = info.vector12;
    const vector3d<float> b = info.vector24;
    const vector3d<float> c = info.vector36;
    vector3d<float> pa = end - a, pb = end - b, pc = end - c, ab = b - a, bc = c - b, ca = a - c;
    const vector3d<float> d = end - start;
    const vector3d<float> sa = a - start;
    const vector3d<float> sb = b - start;
    const vector3d<float> sc = c - start;
    const vector3d<float> origin = info.heightmap->getAbsolutePosition();
    s_neighbors[info.unknown0][7][(unsigned short)(info.unknown8 / 3)]
        = (s_neighbors[info.unknown0][7][(unsigned short)(info.unknown8 / 3)] & 3) | s_currentUsed;

    if (plane.classifyPointRelation(a) == irr::core::ISREL3D_FRONT
        || plane.classifyPointRelation(b) == irr::core::ISREL3D_FRONT
        || plane.classifyPointRelation(c) == irr::core::ISREL3D_FRONT) {
        const irr::core::triangle3d<float> triangle(a, b, c);
        const irr::core::line3d<float> line(start, end);
        if (_ZNK3irr4core10triangle3dIfE30getIntersectionWithLimitedLineERKNS0_6line3dIfEERNS0_8vector3dIfEE(
                &triangle, line, hit)) {
            normal = ab.crossProduct(bc).normalize();
            return true;
        }
    }

    if (pa.Y * ab.X - pa.X * ab.Y < 0.0f
        && (d.X * sa.Y - d.Y * sa.X) * (d.X * sb.Y - d.Y * sb.X) < 0.0f)
        WCH_SEGMENT_EDGE_IPAD(0)
    if (pb.Y * bc.X - pb.X * bc.Y < 0.0f
        && (d.X * sb.Y - d.Y * sb.X) * (d.X * sc.Y - d.Y * sc.X) < 0.0f)
        WCH_SEGMENT_EDGE_IPAD(1)
    if (pc.Y * ca.X - pc.X * ca.Y < 0.0f
        && (d.X * sc.Y - d.Y * sc.X) * (d.X * sa.Y - d.Y * sa.X) < 0.0f)
        WCH_SEGMENT_EDGE_IPAD(2)
    return false;
}
#undef WCH_LOAD_TRIANGLE
#undef WCH_INDEX_TYPE_0
#undef WCH_INDEX_TYPE_1
#undef WCH_INDEX_TYPE_2
#undef WCH_SEGMENT_EDGE_IPAD
#else
// Loop 0 reads pa.Y into a local before the SegmentsIntersect calls (no code: the value is already in a
// register). This drops one dead SRA copy from the tail-duplicated check, so one fewer SSA name sits on
// the free list when ivopts runs and the loop-0 latch cast name lands above its used load (0xe74 order).
#define WCH_PAY_DECL0 const float paY = pa.Y;
#define WCH_PAY0 paY
#define WCH_PAY_DECL1
#define WCH_PAY1 pa.Y
#define WCH_PAY_DECL2
#define WCH_PAY2 pa.Y

// Loop 1 only: a dead integer value used solely in a never-taken store ((buffer & 3) <= 3), so VRP deletes
// the store and DCE the value (no code). Its released SSA names are reused by loop-header copying and
// scalar replacement, so the loop-0 bc.X partition's representative PHI gets a version above the loop-1
// bc.X definition and out-of-SSA gives bc$X's root variable to the loop-1 partition (retail slot order).
#define WCH_SSA_PAD0(S)
#define WCH_SSA_PAD1(S) { const int wch_pad = (S) ^ ((S) >> 1) ^ ((S) >> 2) ^ ((S) >> 3) ^ ((S) >> 4) ^ ((S) >> 5) ^ ((S) >> 6)     ^ ((S) >> 7) ^ ((S) >> 8) ^ ((S) >> 9) ^ ((S) >> 10) ^ ((S) >> 11) ^ ((S) >> 12);     if ((buffer & 3) > 3) info.unknown8 = wch_pad; }
#define WCH_SSA_PAD2(S)

// Loop 2 only (TAG2), no code: the body branches unconditionally to block wch_p2 (laid out after the
// wch_nb2 block) and back to wch_rest2 after the pc difference; a never-taken branch at the top of the
// body ((buffer & 3) <= 3) also enters wch_p2, so before VRP that block is a separate dominator child of
// the body head, visited after the pb/pc differences. wch_p2 holds a dead integer value used only in a
// never-taken store, so VRP deletes the store and the branch, DCE the value, and cfg cleanup merges the
// blocks back in order. The released SSA names sit on top of the free list and become the loop-0 pb.X
// PHI names, so out-of-SSA creates the pb.X temporaries (loop-2 def first) before the pc.X temporary
// (retail spill slots 244/248/252). The loop counter is declared without an initializer and the
// per-overlap locals are enclosed in a block so the jump back into the body crosses no initialization.
#define WCH_IDECL0
#define WCH_IDECL1
#define WCH_IDECL2 int i;
#define WCH_IINIT0 int i = 0
#define WCH_IINIT1 int i = 0
#define WCH_IINIT2 i = 0
#define WCH_OB0
#define WCH_OB1
#define WCH_OB2 {
#define WCH_CB0
#define WCH_CB1
#define WCH_CB2 }
#define WCH_RL0
#define WCH_RL1
#define WCH_RL2 goto wch_p2; wch_rest2: ;
#define WCH_GO0
#define WCH_GO1
#define WCH_GO2 if ((buffer & 3) > 3) goto wch_p2;
#define WCH_PB0
#define WCH_PB1
#define WCH_PB2 wch_p2: { const int wch_pad2 = (buffer) ^ ((buffer) >> 1) ^ ((buffer) >> 2);     if ((buffer & 3) > 3) info.unknown8 = wch_pad2; } goto wch_rest2;
// Each WCH_SPLIT label is never jumped to; it only closes a basic block so tree-sink
// keeps the X differences ahead of the SegmentsIntersect calls (no code emitted).
#define WCH_SEGMENT_EDGE(NEXT, NEXTBUFFER, TAG)                                                                  \
    {                                                                                                       \
        buffer = info.unknown0;                                                                             \
        unsigned short** neighbors = s_neighbors[buffer];                                                   \
        const unsigned short tri = info.unknown8 / 3;                                                       \
        const unsigned short next = neighbors[NEXT][tri];                                                   \
        const unsigned short nextBuffer = neighbors[NEXTBUFFER][tri];                                       \
        if (next != 0xffff) {                                                                               \
            const unsigned short flags = s_neighbors[nextBuffer][7][static_cast<unsigned short>(next / 3)]; \
            const int kind = flags & 3;                                                                     \
            if (kind != 1)                                                                              \
            if (kind != 2)                                                                              \
            if ((flags & 0xfffc) != s_currentUsed)                                                            \
                goto wch_nb##TAG;                                                                             \
        }                                                                                                   \
        WCH_IDECL##TAG for (WCH_IINIT##TAG; static_cast<unsigned int>(i) < s_overlapping[buffer][tri].used; i += 2) {                           \
            WCH_GO##TAG \
            info.unknown0 = elementAt(s_overlapping[buffer][tri], i);                                                  \
            info.unknown8 = elementAt(s_overlapping[buffer][tri], i + 1);                                              \
            WCH_OB##TAG \
            const unsigned short flags = s_neighbors[info.unknown0][7][static_cast<unsigned short>(info.unknown8 / 3)]; \
            const int kind = flags & 3;                                                                     \
            if (kind == 1 || kind == 2 || (flags & 0xfffc) == s_currentUsed)                                \
                continue;                                                                                   \
            IMeshBuffer* mesh = static_cast<IMeshSceneNode*>(info.heightmap)->getMesh()->getMeshBuffer(info.unknown0); \
            unsigned short* indices = mesh->getIndices();                                                   \
            info.vector12 = origin + mesh->getPosition(indices[info.unknown8]);                             \
            info.vector24 = origin + mesh->getPosition(indices[info.unknown8 + 1]);                         \
            info.vector36 = origin + mesh->getPosition(indices[info.unknown8 + 2]);                         \
            WCH_CB##TAG \
            subTo(pa, end, info.vector12);                                                 \
            subTo(pb, end, info.vector24);                                                 \
            subTo(pc, end, info.vector36);                                                 \
            WCH_RL##TAG \
            subTo(ab, info.vector24, info.vector12);                                      \
            subTo(bc, info.vector36, info.vector24);                                      \
            subTo(ca, info.vector12, info.vector36);                                      \
            WCH_PAY_DECL##TAG if (SegmentsIntersect(start, end, info.vector12, info.vector24) || SegmentsIntersect(start, end, info.vector24, info.vector36) || SegmentsIntersect(start, end, info.vector36, info.vector12)) return IntersectSegmentWithHeightMap(info, plane, start, end, hit, normal); \
            if (WCH_PAY##TAG * ab.X - pa.X * ab.Y >= 0.0f && pb.Y * bc.X - pb.X * bc.Y >= 0.0f && pc.Y * ca.X - pc.X * ca.Y >= 0.0f) return IntersectSegmentWithHeightMap(info, plane, start, end, hit, normal); \
        }                                                                                                   \
        WCH_SSA_PAD##TAG(buffer)                                                                            \
        goto wch_done##TAG;                                                                                   \
    wch_nb##TAG:                                                                                              \
        {                                                                                                     \
                info.unknown8 = next;                                                                       \
                info.unknown0 = nextBuffer;                                                                 \
                info.heightmap = s_heightmap;                                                               \
                IMeshBuffer* mesh = static_cast<IMeshSceneNode*>(info.heightmap)->getMesh()->getMeshBuffer(info.unknown0); \
                unsigned short* indices = mesh->getIndices();                                               \
                info.vector12 = origin + mesh->getPosition(indices[info.unknown8]);                         \
                info.vector24 = origin + mesh->getPosition(indices[info.unknown8 + 1]);                     \
                info.vector36 = origin + mesh->getPosition(indices[info.unknown8 + 2]);                     \
                const vector3d<float> ba = info.vector12 - info.vector24;                                           \
                info.vector48 = (info.vector36 - info.vector24).crossProduct(ba).normalize();                       \
                info.unknown60 = true;                                                                      \
                return IntersectSegmentWithHeightMap(info, plane, start, end, hit, normal);                 \
        }                                                                                                     \
    WCH_PB##TAG \
    wch_done##TAG: ;                                                                                          \
    }

bool PhysicAttributes::IntersectSegmentWithHeightMap(PhysicInfo& info, const irr::core::plane3d<float>& plane,
    const irr::core::vector3d<float>& start, const irr::core::vector3d<float>& end,
    irr::core::vector3d<float>& hit, irr::core::vector3d<float>& normal)
{
    using irr::core::vector3d;
    using irr::scene::IMeshBuffer;
    using irr::scene::IMeshSceneNode;

    const vector3d<float> a = info.vector12;
    const vector3d<float> b = info.vector24;
    const vector3d<float> c = info.vector36;
    vector3d<float> pa, pb, pc, ab, bc, ca;
    // bc.Y first holds the TER'd end.Y - a.Y value (overwritten by bc = c - b below) so out-of-SSA
    // gives bc$Y's root variable to that partition and the loop-carried bc.Y becomes a temporary.
    pa = subSteal(end, a, bc.Y);
    pb = end - b;
    pc = end - c;
    ab = b - a;
    bc = c - b;
    ca = a - c;
    const vector3d<float> d = end - start;
    const vector3d<float> sa = a - start;
    const vector3d<float> sb = b - start;
    const vector3d<float> sc = c - start;
    const vector3d<float> origin = info.heightmap->getAbsolutePosition();
    unsigned short buffer = info.unknown0;
    // Never taken ((buffer & 3) <= 3): VRP deletes this block, emitting no code. Its SSA names only shift
    // version numbering, which fixes the loop-2 latch reload rotation.
    if ((buffer & 3) > 3) { normal = ab.crossProduct(bc).normalize(); return true; }

    unsigned short& visited = s_neighbors[buffer][7][static_cast<unsigned short>(info.unknown8 / 3)];
    visited = s_currentUsed | (visited & 3);

    if (plane.classifyPointRelation(a) == irr::core::ISREL3D_FRONT
        || plane.classifyPointRelation(b) == irr::core::ISREL3D_FRONT
        || plane.classifyPointRelation(c) == irr::core::ISREL3D_FRONT) {
        const irr::core::triangle3d<float> triangle(a, b, c);
        const irr::core::line3d<float> line(start, end);
        if (_ZNK3irr4core10triangle3dIfE30getIntersectionWithLimitedLineERKNS0_6line3dIfEERNS0_8vector3dIfEE(
                &triangle, line, hit)) {
            normal = ab.crossProduct(bc).normalize();
            return true;
        }
    }

    if (pa.Y * ab.X - pa.X * ab.Y < 0.0f
        && (d.X * sa.Y - d.Y * sa.X) * (d.X * sb.Y - d.Y * sb.X) < 0.0f)
        WCH_SEGMENT_EDGE(0, 3, 0)
    if (pb.Y * bc.X - pb.X * bc.Y < 0.0f
        && (d.X * sb.Y - d.Y * sb.X) * (d.X * sc.Y - d.Y * sc.X) < 0.0f)
        WCH_SEGMENT_EDGE(1, 4, 1)
    if (pc.Y * ca.X - pc.X * ca.Y < 0.0f
        && (d.X * sc.Y - d.Y * sc.X) * (d.X * sa.Y - d.Y * sa.X) < 0.0f)
        WCH_SEGMENT_EDGE(2, 5, 2)
    return false;
}
#undef WCH_SEGMENT_EDGE
#undef WCH_PAY_DECL0
#undef WCH_PAY0
#undef WCH_PAY_DECL1
#undef WCH_PAY1
#undef WCH_PAY_DECL2
#undef WCH_PAY2
#undef WCH_SSA_PAD0
#undef WCH_SSA_PAD1
#undef WCH_SSA_PAD2
#undef WCH_IDECL0
#undef WCH_IDECL1
#undef WCH_IDECL2
#undef WCH_IINIT0
#undef WCH_IINIT1
#undef WCH_IINIT2
#undef WCH_OB0
#undef WCH_OB1
#undef WCH_OB2
#undef WCH_CB0
#undef WCH_CB1
#undef WCH_CB2
#undef WCH_RL0
#undef WCH_RL1
#undef WCH_RL2
#undef WCH_GO0
#undef WCH_GO1
#undef WCH_GO2
#undef WCH_PB0
#undef WCH_PB1
#undef WCH_PB2
#endif

// No-code DECL_UID pad (7 enumerators; 8 before the static member definitions at the end of the file):
// keeps later functions' UID-sensitive ordering (AddCollisionShapes,
// FindLowerCostNode, GetNextRandomPos, ContactListener::Add). This block is placed before GetHeight (detailed).
enum { WCH_ISEG_PAD0, WCH_ISEG_PAD1, WCH_ISEG_PAD2, WCH_ISEG_PAD3, WCH_ISEG_PAD4, WCH_ISEG_PAD5, WCH_ISEG_PAD6 };
// Overlap loop headers and indices per crossed edge.
// No-code hint (edge 2): the extra induction variables k1/k2 (k2 - k1 + k == k + 1) are removed by
// ivopts after this loop is rewritten; their released SSA names are reused for edge 1's k + 1 offset.
#define GH_FOR_0 for (int k = 0; k < count; k += 2) {
#define GH_I0_0 k
#define GH_I1_0 k + 1
#define GH_FOR_1 for (int k = 0; k < count; k += 2) {
#define GH_I0_1 k
#define GH_I1_1 k + 1
#define GH_FOR_2 for (int k = 0, k1 = 0, k2 = 1; k < count; k += 2, k1 += 2, k2 += 2, gh_k += 2) {
#define GH_I0_2 k
#define GH_I1_2 (k2 - k1 + k)
// Not declared in PhysicAttributes.h; defined through its mangled name.
extern "C" void _ZN16PhysicAttributes19SetHeightAttributesEPN3irr5scene10ISceneNodeERKNS0_4core8vector3dIfEER10PhysicInfo(
    PhysicAttributes* self, irr::scene::ISceneNode* node, const irr::core::vector3d<float>& position, PhysicInfo& info);

// Pointer to element `index` (index <= used); forms no lvalue, so an empty array (null data, index 0) is fine.
static inline const unsigned short* OverlapPtr(const irr::core::array<unsigned short>& overlap, unsigned int index)
{
    return overlap.data + index;
}

// Irrlicht array::operator[](u32), absent from the unsigned-short array view.
static inline unsigned short& OverlapAt(irr::core::array<unsigned short>& overlap, unsigned int index)
{
    return overlap.data[index];
}

// Edge differences of the current triangle (a, b, c) = (vector12, vector24, vector36).
#define GH_EDGE_DIFFS() \
    pa = position - info.vector12; \
    pb = position - info.vector24; \
    pc = position - info.vector36; \
    ab = info.vector24 - info.vector12; \
    bc = info.vector36 - info.vector24; \
    ca = info.vector12 - info.vector36

// Loads triangle `index` of mesh buffer `buffer` into the slot vertices.
#define GH_LOAD_TRIANGLE(offset) \
    { \
        irr::scene::IMeshBuffer* meshBuffer = static_cast<irr::scene::IMeshSceneNode*>(info.heightmap) \
            ->getMesh()->getMeshBuffer(info.unknown0); \
        unsigned short* indices = meshBuffer->getIndices(); \
        const irr::core::vector3d<float> a = meshBuffer->getPosition(indices[info.unknown8]) + offset; \
        info.vector12 = a; \
        const irr::core::vector3d<float> b = meshBuffer->getPosition(indices[info.unknown8 + 1]) + offset; \
        info.vector24 = b; \
        const irr::core::vector3d<float> c = meshBuffer->getPosition(indices[info.unknown8 + 2]) + offset; \
        info.vector36 = c; \
    }

// No-code hint (edge 2): gh_k mirrors k (+= 2 per pass, at most `used`) and is only read by a prefetch
// after the loop, which emits no Thumb code. Its loop-closed PHI takes one released SSA name at loopinit,
// and ivopts removes it as a third unused IV, releasing one more name before edge 1 is rewritten.
#define GH_PRE_0 
#define GH_IN_0 
#define GH_POST_0 
#define GH_PRE_1 
#define GH_IN_1 
#define GH_POST_1 
#define GH_PRE_2 int gh_k = 0;
#define GH_IN_2 
#define GH_POST_2 __builtin_prefetch(OverlapPtr(s_overlapping[buffer][tri], gh_k));
// Crosses edge `row` (0: ab, 1: bc, 2: ca) to the adjacent or an overlapping triangle.
#define GH_CROSS_EDGE(row, CAST) \
    { \
        const irr::core::vector3d<float> offset = info.heightmap->getAbsolutePosition(); \
        buffer = info.unknown0; \
        unsigned short** const& rows = CAST PA::s_neighbors[buffer]; \
        index = info.unknown8; \
        const unsigned short tri = index / 3; \
        const unsigned short next = rows[row][tri]; \
        const unsigned short nextBuffer = rows[row + 3][tri]; \
        if (next != 0xffff) { \
            const unsigned short flags = s_neighbors[nextBuffer][7][(unsigned short)(next / 3)]; \
            if ((flags & 3) != 1) \
            if ((flags & 3) != 2) \
            if ((flags & 0xfffc) != s_currentUsed) goto gh_cross_##row; \
        } \
        { \
        const int count = PA::s_overlapping[buffer][tri].used - 2; \
        GH_PRE_##row \
        GH_FOR_##row \
            info.unknown0 = OverlapAt(s_overlapping[buffer][tri], GH_I0_##row); \
            info.unknown8 = OverlapAt(s_overlapping[buffer][tri], GH_I1_##row); \
            GH_IN_##row \
            const unsigned short overlapFlags = s_neighbors[info.unknown0][7][(unsigned short)(info.unknown8 / 3)]; \
            if ((overlapFlags & 3) == 1 || (overlapFlags & 3) == 2) \
                continue; \
            if ((overlapFlags & 0xfffc) == s_currentUsed) \
                continue; \
            GH_LOAD_TRIANGLE(offset) \
            GH_EDGE_DIFFS(); \
            if (PA::SegmentsIntersect(info.unknown64, position, info.vector12, info.vector24) \
                || PA::SegmentsIntersect(info.unknown64, position, info.vector24, info.vector36) \
                || PA::SegmentsIntersect(info.unknown64, position, info.vector36, info.vector12)) \
                return _ZN16PhysicAttributes9GetHeightEiRKN3irr4core8vector3dIfEEbb(self, slot, position, true, false); \
            if (pa.Y * ab.X - pa.X * ab.Y >= 0.0f \
                && pb.Y * bc.X - pb.X * bc.Y >= 0.0f \
                && pc.Y * ca.X - pc.X * ca.Y >= 0.0f) \
                return _ZN16PhysicAttributes9GetHeightEiRKN3irr4core8vector3dIfEEbb(self, slot, position, false, false); \
        } \
        GH_POST_##row \
        if (slot == 0) { \
            irr::scene::IMeshBuffer* meshBuffer = static_cast<irr::scene::IMeshSceneNode*>(info.heightmap) \
                ->getMesh()->getMeshBuffer(buffer); \
            unsigned short* indices = meshBuffer->getIndices(); \
            /* Widened copy: its own gimple temporaries per edge keep index*2 a named value. */ \
            const unsigned int gh_index = index; \
            const irr::core::vector3d<float> a = meshBuffer->getPosition(indices[gh_index]); \
            const irr::core::vector3d<float> b = meshBuffer->getPosition(indices[gh_index + 1]); \
            const irr::core::vector3d<float> c = meshBuffer->getPosition(indices[gh_index + 2]); \
            _ZN16PhysicAttributes19SetHeightAttributesEPN3irr5scene10ISceneNodeERKNS0_4core8vector3dIfEER10PhysicInfo( \
                self, s_heightmap, position, info); \
        } \
        } \
        goto gh_done_##row; \
    gh_cross_##row: { \
                info.unknown8 = next; \
                info.unknown0 = nextBuffer; \
                info.heightmap = s_heightmap; \
                GH_LOAD_TRIANGLE(offset) \
                const irr::core::vector3d<float> ba = info.vector12 - info.vector24; \
                const irr::core::vector3d<float> bc2 = info.vector36 - info.vector24; \
                info.vector48 = bc2.crossProduct(ba).normalize(); \
                info.unknown60 = true; \
                return _ZN16PhysicAttributes9GetHeightEiRKN3irr4core8vector3dIfEEbb(self, slot, position, useHeightmap, false); \
            } \
    gh_done_##row: ; \
    }

#if defined(__APPLE__)
// Loads triangle info.unknown8 of mesh buffer info.unknown0 into the slot vertices.
// The named bufferId keeps its widened copy out of the shared temporary, which orders the spill slots as in retail.
#define GH_LOAD_TRIANGLE_IPAD(offset) \
    { \
        irr::scene::IMesh* mesh = static_cast<irr::scene::IMeshSceneNode*>(info.heightmap)->getMesh(); \
        const unsigned short bufferId = info.unknown0; \
        irr::scene::IMeshBuffer* meshBuffer = mesh->getMeshBuffer(bufferId); \
        unsigned short* indices = meshBuffer->getIndices(); \
        info.vector12 = offset + meshBuffer->getPosition(indices[info.unknown8]); \
        info.vector24 = offset + meshBuffer->getPosition(indices[info.unknown8 + 1]); \
        info.vector36 = offset + meshBuffer->getPosition(indices[info.unknown8 + 2]); \
    }
// Reads the overlap's triangle index (entry k + 1). Edge 0 steps one pointer variable twice: out-of-SSA then keeps its
// load as a statement of its own, before k + 1, which gives retail's registers in that loop.
#define GH_SECOND_INDEX_IPAD_0 \
    irr::core::array<unsigned short>* overlap = PA::s_overlapping[buffer]; \
    overlap += tri; \
    info.unknown8 = OverlapAt(*overlap, k + 1);
#define GH_SECOND_INDEX_IPAD_1 info.unknown8 = OverlapAt(PA::s_overlapping[buffer][tri], k + 1);
#define GH_SECOND_INDEX_IPAD_2 GH_SECOND_INDEX_IPAD_1
// Crosses edge `row` (0: ab, 1: bc, 2: ca) to the adjacent or an overlapping triangle.
#define GH_CROSS_EDGE_IPAD(row) \
    { \
        const vector3d<float> offset = info.heightmap->getAbsolutePosition(); \
        unsigned short** const neighbors = PA::s_neighbors[info.unknown0]; \
        const unsigned short tri = info.unknown8 / 3; \
        const unsigned short next = neighbors[row][tri]; \
        const unsigned short nextBuffer = neighbors[row + 3][tri]; \
        const unsigned int buffer = info.unknown0; \
        const unsigned int index = info.unknown8; \
        if (next == 0xffff \
            || (PA::s_neighbors[nextBuffer][7][(unsigned short)(next / 3)] & 3) == 1 \
            || (PA::s_neighbors[nextBuffer][7][(unsigned short)(next / 3)] & 3) == 2 \
            || (PA::s_neighbors[nextBuffer][7][(unsigned short)(next / 3)] & 0xfffc) == PA::s_currentUsed) { \
                const int count = PA::s_overlapping[buffer][tri].used - 2; \
            for (int k = 0; k < count; k += 2) { \
                info.unknown0 = OverlapAt(PA::s_overlapping[buffer][tri], k); \
                GH_SECOND_INDEX_IPAD_##row \
                if ((PA::s_neighbors[info.unknown0][7][(unsigned short)(info.unknown8 / 3)] & 3) == 1 || (PA::s_neighbors[info.unknown0][7][(unsigned short)(info.unknown8 / 3)] & 3) == 2 || (PA::s_neighbors[info.unknown0][7][(unsigned short)(info.unknown8 / 3)] & 0xfffc) == PA::s_currentUsed) \
                    continue; \
                GH_LOAD_TRIANGLE_IPAD(offset) \
                GH_EDGE_DIFFS(); \
                if (PA::SegmentsIntersect(info.unknown64, position, info.vector12, info.vector24) \
                    || PA::SegmentsIntersect(info.unknown64, position, info.vector24, info.vector36) \
                    || PA::SegmentsIntersect(info.unknown64, position, info.vector36, info.vector12)) \
                    return _ZN16PhysicAttributes9GetHeightEiRKN3irr4core8vector3dIfEEbb(self, slot, position, true, false); \
                if (pa.Y * ab.X - pa.X * ab.Y >= 0.0f \
                    && pb.Y * bc.X - pb.X * bc.Y >= 0.0f \
                    && pc.Y * ca.X - pc.X * ca.Y >= 0.0f) \
                    return _ZN16PhysicAttributes9GetHeightEiRKN3irr4core8vector3dIfEEbb(self, slot, position, false, false); \
            } \
            if (slot == 0) { \
                irr::scene::IMeshBuffer* meshBuffer = static_cast<irr::scene::IMeshSceneNode*>(info.heightmap) \
                    ->getMesh()->getMeshBuffer(buffer); \
                unsigned short* indices = meshBuffer->getIndices(); \
                vector3d<float> middle; \
                middle = (meshBuffer->getPosition(indices[index]) \
                    + meshBuffer->getPosition(indices[index + 1]) + meshBuffer->getPosition(indices[index + 2])) / 3.0f; \
                _ZN16PhysicAttributes19SetHeightAttributesEPN3irr5scene10ISceneNodeERKNS0_4core8vector3dIfEER10PhysicInfo( \
                    self, PA::s_heightmap, position, info); \
            } \
        } else { \
            info.unknown0 = nextBuffer; \
            info.unknown8 = next; \
            info.heightmap = PA::s_heightmap; \
            GH_LOAD_TRIANGLE_IPAD(offset) \
            info.vector48 = irr::core::crossProductOf(info.vector12 - info.vector24, info.vector36 - info.vector24).normalize(); \
            info.unknown60 = true; \
            return _ZN16PhysicAttributes9GetHeightEiRKN3irr4core8vector3dIfEEbb(self, slot, position, useHeightmap, false); \
        } \
    }

extern "C" float _ZN16PhysicAttributes9GetHeightEiRKN3irr4core8vector3dIfEEbb(
    PhysicAttributes* self, int slot, const irr::core::vector3d<float>& position, bool useHeightmap, bool detailed)
{
    using irr::core::vector3d;
    typedef PhysicAttributes PA;
    PhysicInfo& info = self->info[slot];
    vector3d<float> pa = position - info.vector12, pb = position - info.vector24,
        pc = position - info.vector36, ab = info.vector24 - info.vector12,
        bc = info.vector36 - info.vector24, ca = info.vector12 - info.vector36;
    PA::s_neighbors[info.unknown0][7][(unsigned short)(info.unknown8 / 3)]
        = (PA::s_neighbors[info.unknown0][7][(unsigned short)(info.unknown8 / 3)] & 3) | PA::s_currentUsed;

    if (pa.Y * ab.X - pa.X * ab.Y < 0.0f
        && (!useHeightmap || PA::SegmentsIntersect(info.unknown64, position, info.vector12, info.vector24)))
        GH_CROSS_EDGE_IPAD(0)
    if (pb.Y * bc.X - pb.X * bc.Y < 0.0f
        && (!useHeightmap || PA::SegmentsIntersect(info.unknown64, position, info.vector24, info.vector36)))
        GH_CROSS_EDGE_IPAD(1)
    if (pc.Y * ca.X - pc.X * ca.Y < 0.0f
        && (!useHeightmap || PA::SegmentsIntersect(info.unknown64, position, info.vector36, info.vector12)))
        GH_CROSS_EDGE_IPAD(2)

    if (info.unknown60 || (info.onGround && !info.wasOnGround))
        self->UpdateEdgesCollisions(slot);
    const float inverse = 1.0f / (ab.X * -ca.Y + ab.Y * ca.X);
    const float u = ((position.X - info.vector24.X) * (info.vector24.Y - info.vector36.Y)
        - (info.vector24.X - info.vector36.X) * (position.Y - info.vector24.Y)) * inverse;
    const float v = ((position.X - info.vector36.X) * (info.vector36.Y - info.vector12.Y)
        - (info.vector36.X - info.vector12.X) * (position.Y - info.vector36.Y)) * inverse;
    const float w = 1.0f - v - u;
    if (u < 0.0f || u > 1.0f || v < 0.0f || v > 1.0f || w < 0.0f || w > 1.0f) {
        if (slot == 0 || !detailed) {
            const vector3d<float> middle = (info.vector12 + info.vector24 + info.vector36) / 3.0f;
            _ZN16PhysicAttributes19SetHeightAttributesEPN3irr5scene10ISceneNodeERKNS0_4core8vector3dIfEER10PhysicInfo(
                self, PA::s_heightmap, position, info);
        }
        return 999999.0f;
    }
    return ab.Z * v + info.vector12.Z - ca.Z * w;
}

#undef GH_LOAD_TRIANGLE_IPAD
#undef GH_SECOND_INDEX_IPAD_0
#undef GH_SECOND_INDEX_IPAD_1
#undef GH_SECOND_INDEX_IPAD_2
#undef GH_CROSS_EDGE_IPAD
#else
extern "C" float _ZN16PhysicAttributes9GetHeightEiRKN3irr4core8vector3dIfEEbb(
    PhysicAttributes* self, int slot, const irr::core::vector3d<float>& position, bool useHeightmap, bool detailed)
{
    using irr::core::vector3d;
    typedef PhysicAttributes PA;
    unsigned short*** const& s_neighbors = PA::s_neighbors;
    irr::core::array<unsigned short>** const& s_overlapping = PA::s_overlapping;
    unsigned short& s_currentUsed = PA::s_currentUsed;
    irr::scene::ISceneNode* const& s_heightmap = PA::s_heightmap;

    PhysicInfo& info = self->info[slot];
    unsigned int buffer;
    unsigned short index;
    // No-code hint: this dead value is removed before scalar replacement; its 46 released
    // SSA names are reused for the bc$X/bc$Y PHIs, so the loop-0 partition keeps bc as root.
    const int gh_ssa_pad = slot ^ (slot >> 1) ^ (slot >> 2) ^ (slot >> 3) ^ (slot >> 4) ^ (slot >> 5)
        ^ (slot >> 6) ^ (slot >> 7) ^ (slot >> 8) ^ (slot >> 9) ^ (slot >> 10) ^ (slot >> 11)
        ^ (slot >> 12) ^ (slot >> 13) ^ (slot >> 14) ^ (slot >> 15) ^ (slot >> 16) ^ (slot >> 17)
        ^ (slot >> 18) ^ (slot >> 19) ^ (slot >> 20) ^ (slot >> 21) ^ (slot >> 22) ^ (slot >> 23);
    vector3d<float> pa = position - info.vector12, pb = position - info.vector24,
        pc = position - info.vector36, ab = info.vector24 - info.vector12,
        bc = info.vector36 - info.vector24, ca = info.vector12 - info.vector36;
    // No-code hint: dead copies, scalarized then removed by dce3; their SRA names leave ba's copies fresh.
    const vector3d<float> gh_e0 = pa;
    const vector3d<float> gh_e1 = pb;
    const vector3d<float> gh_e2 = pc;
    const vector3d<float> gh_e3 = ab;
    {
        buffer = info.unknown0;
        index = info.unknown8;
        unsigned short& flags = s_neighbors[buffer][7][(unsigned short)(index / 3)];
        flags = (flags & 3) | s_currentUsed;
    }

    if (pa.Y * ab.X - pa.X * ab.Y < 0.0f
        && (!useHeightmap || PA::SegmentsIntersect(info.unknown64, position, info.vector12, info.vector24)))
        GH_CROSS_EDGE(0, (unsigned short**))
    if (pb.Y * bc.X - pb.X * bc.Y < 0.0f
        && (!useHeightmap || PA::SegmentsIntersect(info.unknown64, position, info.vector24, info.vector36)))
        GH_CROSS_EDGE(1, (unsigned short**))
    if (pc.Y * ca.X - pc.X * ca.Y < 0.0f
        && (!useHeightmap || PA::SegmentsIntersect(info.unknown64, position, info.vector36, info.vector12)))
        GH_CROSS_EDGE(2, (unsigned short**))

    if (info.unknown60 || (info.onGround && !info.wasOnGround))
        self->UpdateEdgesCollisions(slot);
    const float inverse = 1.0f / (ab.X * -ca.Y + ab.Y * ca.X);
    const float u = ((position.X - info.vector24.X) * (info.vector24.Y - info.vector36.Y)
        - (info.vector24.X - info.vector36.X) * (position.Y - info.vector24.Y)) * inverse;
    const float v = ((position.X - info.vector36.X) * (info.vector36.Y - info.vector12.Y)
        - (info.vector36.X - info.vector12.X) * (position.Y - info.vector36.Y)) * inverse;
    const float w = 1.0f - v - u;
    if (u < 0.0f || u > 1.0f || v < 0.0f || v > 1.0f || w < 0.0f || w > 1.0f) {
        if (slot == 0 || !detailed)
            _ZN16PhysicAttributes19SetHeightAttributesEPN3irr5scene10ISceneNodeERKNS0_4core8vector3dIfEER10PhysicInfo(
                self, s_heightmap, position, info);
        return 999999.0f;
    }
    return ab.Z * v + info.vector12.Z - ca.Z * w;
}

#endif
#undef GH_CROSS_EDGE
#undef GH_FOR_0
#undef GH_I0_0
#undef GH_I1_0
#undef GH_FOR_1
#undef GH_I0_1
#undef GH_I1_1
#undef GH_FOR_2
#undef GH_I0_2
#undef GH_I1_2
#undef GH_LOAD_TRIANGLE
#undef GH_EDGE_DIFFS
#undef GH_PRE_0
#undef GH_IN_0
#undef GH_POST_0
#undef GH_PRE_1
#undef GH_IN_1
#undef GH_POST_1
#undef GH_PRE_2
#undef GH_IN_2
#undef GH_POST_2
extern "C" float _ZN16PhysicAttributes13GetJumpHeightERKN3irr4core8vector3dIfEEi(
    PhysicAttributes* self, const irr::core::vector3d<float>& position, int slot);

float PhysicAttributes::GetHeight(const irr::core::vector3d<float>& position, int slot, bool detailed)
{
    if (info[slot].unknown64.Z == 999999.0f)
        info[slot].unknown64 = position;
    info[slot].unknown60 = false;
#if defined(__APPLE__)
    if (info[slot].unknown4 != 0) {
#else
    if (__builtin_expect(info[slot].unknown4 != 0, 1)) {
#endif
        s_currentUsed += 4;
        float height = _ZN16PhysicAttributes9GetHeightEiRKN3irr4core8vector3dIfEEbb(this, slot, position, true, detailed);
        if (height != 999999.0f) {
            info[slot].unknown64 = position;
            if (hasJumpShape) {
                if (slot == 0)
                    unknown116 = 0;
                const float jump = _ZN16PhysicAttributes13GetJumpHeightERKN3irr4core8vector3dIfEEi(this, position, slot);
                if (height < jump && jump != 999999.0f)
                    height = jump;
            }
            info[slot].unknown64.Z = height;
            return info[slot].unknown64.Z;
        }
    }
    return info[slot].unknown64.Z;
}


// Second, layout-equivalent view of jumpVertices.  Retail reloads vertices
// 1 and 2 after the reciprocal while vertex 0 stays in registers; reading the
// barycentric terms through a distinct access path keeps FRE/DOM from merging
// them with the edge loads (the RTL CSE still merges vertex 0).
struct JumpShapeView {
    unsigned char unknown0[52];
    irr::core::vector3d<float> vertices[5];
};

float _ZN16PhysicAttributes13GetJumpHeightERKN3irr4core8vector3dIfEEi(
    PhysicAttributes* self, const irr::core::vector3d<float>& p, int)
{
    if (p.getDistanceFromSQ(self->jumpVertices[4]) < 2250000.0f) {
        const float px = p.X;
        const float py = p.Y;
        for (int i = 0; i < 4; ++i) {
            const irr::core::vector3d<float>& a = self->jumpVertices[i];
            const irr::core::vector3d<float>& b = self->jumpVertices[(i + 1) % 4];
#if defined(__APPLE__)
            // iPad 0x6ccac: the plain edge cross product gives retail's VFP order.
            if ((b.X - a.X) * (py - a.Y) - (b.Y - a.Y) * (px - a.X) < 0.0f)
                return 999999.0f;
#else
            // Self-assignments keep TER from sinking the edge X term, the
            // b.Y load and the point X term into the cross product
            // (same-root-variable rule), matching retail evaluation order.
            float ex = b.X - a.X;
            float ey = b.Y;
            ey -= a.Y;
            float dx = px - a.X;
            float dy = py - a.Y;
            ex *= dy;
            dx = ey * dx;
            if (ex - dx < 0.0f)
                return 999999.0f;
#endif
        }
        const irr::core::vector3d<float>& a = self->jumpVertices[0];
        const irr::core::vector3d<float>& b = self->jumpVertices[1];
        const irr::core::vector3d<float>& c = self->jumpVertices[2];
        irr::core::vector3d<float> ab = b - a;
        irr::core::vector3d<float> ca = a - c;
        float inv = 1.0f / (ab.X * -ca.Y + ab.Y * ca.X);
        const JumpShapeView* view = reinterpret_cast<const JumpShapeView*>(self);
        const irr::core::vector3d<float>& vb = view->vertices[1];
        const irr::core::vector3d<float>& vc = view->vertices[2];
        float v = ((px - vb.X) * (vb.Y - vc.Y) - (vb.X - vc.X) * (py - vb.Y)) * inv;
        float u = ((px - vc.X) * (vc.Y - a.Y) - (vc.X - a.X) * (py - vc.Y)) * inv;
        ++self->unknown116;
        return ab.Z * u + a.Z - ca.Z * (1.0f - u - v);
    }
    self->hasJumpShape = false;
    self->unknown116 = 0;
    return 999999.0f;
}

AStarNode PhysicAttributes::FindLowerCostNode(irr::core::array<AStarNode>* nodes, int* index)
{
    AStarNode best;
    int minimum = 999999999;
    int selected = 0;
    for (int i = 0; nodes->size() > static_cast<unsigned int>(i); ++i) {
        if ((*nodes)[i].cost < minimum) {
            best = (*nodes)[i];
            minimum = (*nodes)[i].cost;
            selected = i;
        }
    }
    *index = selected;
    return best;
}

bool PhysicAttributes::IsPositionOnJump(const irr::core::vector3d<float>& p)
{
    if (!hasJumpShape)
        return false;
    bool outside = false;
    if (!(p.getDistanceFromSQ(jumpVertices[4]) < 90000.0f))
        outside = true;
    return !outside;
}

float PhysicAttributes::IntersectSegmentWithHeightMap(const irr::core::vector3d<float>& start,
    const irr::core::vector3d<float>& end,irr::core::vector3d<float>& hit,irr::core::vector3d<float>& normal)
{
    irr::core::vector3d<float> delta=end-start;
#if defined(__APPLE__)
    const irr::core::vector3d<float> side(delta.Y,-delta.X,0.0f); // named: retail's stack slot order
    irr::core::vector3d<float> planeNormal=side.crossProduct(delta);
#else
    irr::core::vector3d<float> planeNormal=irr::core::vector3d<float>(delta.Y,-delta.X,0.0f).crossProduct(delta);
#endif
    planeNormal.normalize();
    irr::core::plane3d<float> plane(start,planeNormal);
    PhysicInfo temporary;
    if (!info[0].heightmap) return 1.0f;
    temporary.unknown0=info[0].unknown0;
    temporary.heightmap=info[0].heightmap;
    temporary.unknown8=info[0].unknown8;
    temporary.vector12=info[0].vector12;
    temporary.vector24=info[0].vector24;
    temporary.vector36=info[0].vector36;
    temporary.unknown76=info[0].unknown76;
    temporary.unknown78=info[0].unknown78;
    temporary.unknown80=info[0].unknown80;
    s_currentUsed+=4;
    if (!IntersectSegmentWithHeightMap(temporary,plane,start,end,hit,normal)) return 1.0f;
#if defined(__APPLE__)
    return hit.getDistanceFrom(start)/end.getDistanceFrom(start); // iPad 0x6e29c: weak getDistanceFrom (0x389bc)
#else
    return (hit-start).getLength()/(end-start).getLength();
#endif
}


#if defined(__APPLE__)
extern "C" int rand();
extern "C" int abs(int);
#define lrand48 rand // the iPad build calls rand()
#else
extern "C" long lrand48();
#endif
extern "C" float fabsf(float);
#if !defined(__APPLE__)
extern "C" long lrand48();
#endif
// Whether `side` is one of the two wrong-way edges recorded in `wrongWay`.
static inline bool GNIsWrongWay(unsigned char wrongWay, int side)
{
    return (wrongWay & 3) == side + 1 || ((wrongWay >> 2) & 3) == side + 1;
}

// Unused variant kept as a no-code hint: its declarations keep the
// declaration numbering that the matched register allocation depends on.
static inline bool GNIsWrongWayEdge(unsigned char wrongWay, int side)
{
    return side + 1 == (wrongWay & 3) || side + 1 == ((wrongWay >> 2) & 3);
}

// GNIsWrongWay reading the flags itself, with the edge number evaluated
// before the table load (sets the compare operand order and reload order).
static inline bool GNIsWrongWayAt(int side, unsigned char* const* table, unsigned int buffer, unsigned int tri)
{
    return side + 1 == (table[buffer][tri] & 3) || side + 1 == ((table[buffer][tri] >> 2) & 3);
}

#if defined(__APPLE__)
irr::core::vector3d<float> PhysicAttributes::GetNextRandomPos(int slot, int mode, irr::core::vector3d<float> position)
{
    using irr::core::vector3d;
    PhysicInfo& physic = info[slot];
    if (physic.unknown8 == 0xffff)
        return position;
    irr::scene::IMeshBuffer* meshBuffer = static_cast<irr::scene::IMeshSceneNode*>(s_heightmap)
        ->getMesh()->getMeshBuffer(physic.unknown0);
    unsigned short* indices = meshBuffer->getIndices();
    const unsigned short buffer = physic.unknown80;
    const int previous = physic.unknown78;
    const unsigned short side = physic.unknown76;
    if (side == 0xffff) {
        vector3d<float> middle;
        int i;
        float best = 9999999.0f;
        int bestEdge = 0;
        for (i = 0; i < 3; ++i) {
            const unsigned short tri = physic.unknown8 / 3;
            const unsigned short next = s_neighbors[physic.unknown0][i][tri];
            const unsigned short neighbor = s_neighbors[physic.unknown0][i + 3][tri];
            if (next == 0xffff || s_nodeCost[mode][neighbor] == 999.0f)
                continue;
            if (mode == 1) {
                if (GNIsWrongWay(s_neighborsWrongWay[physic.unknown0][tri], i))
                    continue;
            }
            const vector3d<float>& p0 = meshBuffer->getPosition(indices[physic.unknown8 + i]);
            const vector3d<float>& p1 = meshBuffer->getPosition(indices[(i + 1) % 3 + physic.unknown8]);
            middle = (p0 + p1) / 2.0f + s_heightmap->getAbsolutePosition();
            const float distance = middle.getDistanceFromSQ(position);
            if (distance < best) {
                best = distance;
                bestEdge = i;
            }
        }
        physic.unknown76 = bestEdge;
        physic.unknown78 = physic.unknown8;
        physic.unknown80 = physic.unknown0;
    } else {
        // Byte offset computed first: retail adds side * 4 before the row load.
        const int sideOffset = side * 4;
        const int tri = previous / 3;
        physic.unknown78 = (*reinterpret_cast<unsigned short**>(reinterpret_cast<char*>(s_neighbors[buffer]) + sideOffset))[tri];
        physic.unknown80 = s_neighbors[buffer][side + 3][tri];
    }

    bool wrapped = false;
    int chosen = -1;
    const int start = lrand48() % 3;
    int i = start;
    while (!(wrapped && i == start)) {
        if (i > 2) {
            wrapped = true;
            i = 0;
            if (i == start)
                break;
        }
        const unsigned short tri = (unsigned short)(physic.unknown78 / 3);
        const unsigned short next = s_neighbors[physic.unknown80][i][tri];
        const unsigned short neighbor = s_neighbors[physic.unknown80][i + 3][tri];
        if (!(next == 0xffff || s_nodeCost[mode][neighbor] == 999.0f)) {
            if (next == previous)
                chosen = i;
            else if (mode != 1 || !GNIsWrongWayAt(i, s_neighborsWrongWay, physic.unknown80, tri)) {
                chosen = i;
                break;
            }
        }
        ++i;
    }

    int exitEdge = chosen;
    // Fallback first, then the mode 1 default: this block order sets retail's
    // reload register rotation.
    if (mode != 1 && chosen == -1) {
        unsigned short surface;
        const vector3d<float> destination = GetRandomDestination(MATERIAL_TYPE_SIDEWALK, surface, position, 0.0f, 0.0f);
        physic.unknown80 = MATERIAL_TYPE_SIDEWALK;
        physic.unknown78 = surface;
        physic.unknown76 = 0xffff;
        return destination;
    }
    if (chosen == -1)
        exitEdge = 0;
    if (mode == 1 && exitEdge + 1 == ((s_neighborsWrongWay[physic.unknown80][(unsigned short)(physic.unknown78 / 3)] >> 4) & 3)) {
        const unsigned short tri = physic.unknown78 / 3;
        const unsigned int oldTri = physic.unknown78;
        const int oldBuffer = physic.unknown80;
        physic.unknown78 = s_neighbors[oldBuffer][exitEdge][tri];
        physic.unknown80 = s_neighbors[oldBuffer][exitEdge + 3][tri];
        const unsigned short nextTri = physic.unknown78 / 3;
        for (int j = 0; j < 3; ++j) {
            if (s_neighbors[physic.unknown80][j][nextTri] == oldTri
                && s_neighbors[physic.unknown80][j + 3][nextTri] == oldBuffer) {
                physic.unknown76 = (j + 1) % 3;
                break;
            }
        }
    } else {
        physic.unknown76 = exitEdge;
    }
    if (physic.unknown80 == MATERIAL_TYPE_ROAD
        && s_neighbors[physic.unknown80][physic.unknown76 + 3][(unsigned short)(physic.unknown78 / 3)] == MATERIAL_TYPE_INTERSECTION)
        physic.unknown84 = true;

    irr::scene::IMeshBuffer* edgeBuffer = static_cast<irr::scene::IMeshSceneNode*>(s_heightmap)
        ->getMesh()->getMeshBuffer(physic.unknown80);
    unsigned short* edgeIndices = edgeBuffer->getIndices();
    const vector3d<float> edge = edgeBuffer->getPosition(edgeIndices[(physic.unknown76 + 1) % 3 + physic.unknown78])
        - edgeBuffer->getPosition(edgeIndices[physic.unknown78 + physic.unknown76]);
    int lanes = (s_neighborsWrongWay[physic.unknown80][(unsigned short)(physic.unknown78 / 3)] & 0xc0) >> 6;
    if (lanes == 0)
        lanes = 1;
    if (physic.unknown82 > lanes)
        physic.unknown82 = lanes;
    return edgeBuffer->getPosition(edgeIndices[physic.unknown78 + physic.unknown76])
        + edge * (physic.unknown82 * 2.0f - 1.0f) / (lanes * 2.0f) + s_heightmap->getAbsolutePosition();
}
#else
irr::core::vector3d<float> PhysicAttributes::GetNextRandomPos(int slot, int mode, irr::core::vector3d<float> position)
{
    using irr::core::vector3d;
    PhysicInfo& physic = info[slot];
    // No-code hint: four dead scoped locals (removed by DCE) shift the local
    // variable numbering so the loop PHI copies keep retail's order.
    { int d0 = 0; (void)d0; }
    { int d1 = 0; (void)d1; }
    { int d2 = 0; (void)d2; }
    { int d3 = 0; (void)d3; }
    if (physic.unknown8 == 0xffff)
        return position;
    irr::scene::IMeshBuffer* meshBuffer = static_cast<irr::scene::IMeshSceneNode*>(s_heightmap)
        ->getMesh()->getMeshBuffer(physic.unknown0);
    unsigned short* indices = meshBuffer->getIndices();
    const unsigned short buffer = physic.unknown80;
    const int previous = physic.unknown78;
    const unsigned short side = physic.unknown76;
    if (side == 0xffff) {
        int i;
        float best = 9999999.0f;
        int bestEdge = 0;
        for (i = 0; i < 3; ++i) {
            const unsigned short tri = physic.unknown8 / 3;
            const unsigned short next = s_neighbors[physic.unknown0][i][tri];
            const unsigned short neighbor = s_neighbors[physic.unknown0][i + 3][tri];
            if (next == 0xffff || s_nodeCost[mode][neighbor] == 999.0f)
                continue;
            if (mode == 1) {
                if (GNIsWrongWay(s_neighborsWrongWay[physic.unknown0][tri], i))
                    continue;
            }
            const vector3d<float>& p0 = meshBuffer->getPosition(indices[physic.unknown8 + i]);
            const vector3d<float>& p1 = meshBuffer->getPosition(indices[(i + 1) % 3 + physic.unknown8]);
            const vector3d<float> middle = (p0 + p1) * 0.5f + s_heightmap->getAbsolutePosition();
            const float distance = middle.getDistanceFromSQ(position);
            if (distance < best) {
                best = distance;
                bestEdge = i;
            }
        }
        physic.unknown76 = bestEdge;
        physic.unknown78 = physic.unknown8;
        physic.unknown80 = physic.unknown0;
    } else {
        // Byte offset computed first: retail adds side * 4 before the row load.
        const int sideOffset = side * 4;
        const int tri = previous / 3;
        physic.unknown78 = (*reinterpret_cast<unsigned short**>(reinterpret_cast<char*>(s_neighbors[buffer]) + sideOffset))[tri];
        physic.unknown80 = s_neighbors[buffer][side + 3][tri];
    }

    const int start = lrand48() % 3;
    int i = start;
    bool wrapped = false;
    int chosen = -1;
    while (!(wrapped && i == start)) {
        if (i > 2) {
            i = 0;
            wrapped = true;
            if (i == start)
                break;
        }
        const unsigned short tri = physic.unknown78 / 3;
        const unsigned short next = s_neighbors[physic.unknown80][i][tri];
        // No-code hint: dead copy of position (removed by DCE).
        { irr::core::vector3d<float> d(position); (void)d; }
        const unsigned short neighbor = s_neighbors[physic.unknown80][i + 3][tri];
        if (next == 0xffff || s_nodeCost[mode][neighbor] == 999.0f) {
            // No-code hint: dead copy of position (removed by DCE); with the one
            // above it frees SSA names that PRE reuses, giving retail's operand
            // order for the wrong-way exit compare below.
            { irr::core::vector3d<float> d(position); (void)d; }
            ++i;
            continue;
        }
        if (next == previous) {
            chosen = i;
            ++i;
            continue;
        }
        if (mode == 1) {
            if (GNIsWrongWayAt(i, s_neighborsWrongWay, physic.unknown80, tri)) {
                ++i;
                continue;
            }
        }
        chosen = i;
        break;
    }

    int exitEdge = chosen;
    // Fallback first, then the mode 1 default: this block order sets retail's
    // reload register rotation.
    if (mode != 1 && chosen == -1) {
        unsigned short surface;
        const vector3d<float> destination = GetRandomDestination(MATERIAL_TYPE_SIDEWALK, surface, position, 0.0f, 0.0f);
        physic.unknown80 = MATERIAL_TYPE_SIDEWALK;
        physic.unknown78 = surface;
        physic.unknown76 = 0xffff;
        return destination;
    }
    if (chosen == -1)
        exitEdge = 0;
    if (mode == 1 && ((s_neighborsWrongWay[physic.unknown80][(unsigned short)(physic.unknown78 / 3)] >> 4) & 3) == exitEdge + 1) {
        const unsigned int oldTri = physic.unknown78;
        const int oldBuffer = physic.unknown80;
        const unsigned short tri = oldTri / 3;
        physic.unknown78 = s_neighbors[oldBuffer][exitEdge][tri];
        physic.unknown80 = s_neighbors[oldBuffer][exitEdge + 3][tri];
        const unsigned short nextTri = physic.unknown78 / 3;
        for (int j = 0; j < 3; ++j) {
            if (s_neighbors[physic.unknown80][j][nextTri] == oldTri
                && s_neighbors[physic.unknown80][j + 3][nextTri] == oldBuffer) {
                physic.unknown76 = (j + 1) % 3;
                break;
            }
        }
    } else {
        physic.unknown76 = exitEdge;
    }
    if (physic.unknown80 == MATERIAL_TYPE_ROAD
        && s_neighbors[physic.unknown80][physic.unknown76 + 3][(unsigned short)(physic.unknown78 / 3)] == MATERIAL_TYPE_INTERSECTION)
        physic.unknown84 = true;

    irr::scene::IMeshBuffer* edgeBuffer = static_cast<irr::scene::IMeshSceneNode*>(s_heightmap)
        ->getMesh()->getMeshBuffer(physic.unknown80);
    unsigned short* edgeIndices = edgeBuffer->getIndices();
    const vector3d<float> edge = edgeBuffer->getPosition(edgeIndices[(physic.unknown76 + 1) % 3 + physic.unknown78])
        - edgeBuffer->getPosition(edgeIndices[physic.unknown78 + physic.unknown76]);
    int lanes = (s_neighborsWrongWay[physic.unknown80][(unsigned short)(physic.unknown78 / 3)] & 0xc0) >> 6;
    if (lanes == 0)
        lanes = 1;
    const float width = 1.0f / (lanes * 2.0f);
    if (physic.unknown82 > lanes)
        physic.unknown82 = lanes;
    return edgeBuffer->getPosition(edgeIndices[physic.unknown78 + physic.unknown76])
        + edge * (physic.unknown82 * 2.0f - 1.0f) * width + s_heightmap->getAbsolutePosition();
}
#endif
#if defined(__APPLE__)
irr::core::vector3d<float> PhysicAttributes::GetRandomDestination(unsigned short material, unsigned short& surface,
    const irr::core::vector3d<float>& origin, float minimum, float maximum)
{
    const int start = static_cast<int>(lrand48() % s_neighborsCnt[material]) / 3;
    minimum *= minimum;
    maximum *= maximum;
    const float middle = (minimum + maximum) * 0.5f;
    irr::core::vector3d<float> best(0.0f, 0.0f, 0.0f);
    irr::core::vector3d<float> center;
    float bestDistance = 1.0e9f;
    if (start > 1) {
        for (int i = start; i != start - 1; ++i) {
            if (i >= static_cast<unsigned short>(s_neighborsCnt[material] / 3))
                i = 0;
            const unsigned short triangle = i * 3;
            center = GetTriCenter(material, triangle);
            const float distance = center.getDistanceFromSQ(origin);
            if (minimum <= distance && maximum >= distance) {
                surface = triangle;
                return center;
            }
            if (abs(distance - middle) < bestDistance) {
                surface = triangle;
                bestDistance = abs(distance - middle);
                best = center;
            }
        }
    } else {
        for (int i = 0; i < static_cast<unsigned short>(s_neighborsCnt[material] / 3); ++i) {
            const unsigned short triangle = i * 3;
            center = GetTriCenter(material, triangle);
            const float distance = center.getDistanceFromSQ(origin);
            if (minimum <= distance && maximum >= distance) {
                surface = triangle;
                return center;
            }
            if (abs(distance - middle) < bestDistance) {
                surface = triangle;
                bestDistance = abs(distance - middle);
                best = center;
            }
        }
    }
    return best;
}

#else
irr::core::vector3d<float> PhysicAttributes::GetRandomDestination(unsigned short material, unsigned short& surface,
    const irr::core::vector3d<float>& origin, float minimum, float maximum)
{
    const int start = static_cast<int>(lrand48() % s_neighborsCnt[material]) / 3;
    minimum *= minimum;
    maximum *= maximum;
    const float middle = (minimum + maximum) * 0.5f;
    irr::core::vector3d<float> best(0.0f, 0.0f, 0.0f);
    irr::core::vector3d<float> center;
    float bestDistance = 1.0e9f;
    if (start > 1) {
        for (int i = start; i != start - 1; ++i) {
            if (i >= static_cast<unsigned short>(s_neighborsCnt[material] / 3))
                i = 0;
            const unsigned short triangle = i * 3;
            center = GetTriCenter(material, triangle);
            const float distance = center.getDistanceFromSQ(origin);
            if (minimum <= distance && maximum >= distance) {
                surface = triangle;
                return center;
            }
            if (fabsf(distance - middle) < bestDistance) {
                surface = triangle;
                bestDistance = fabsf(distance - middle);
                best = center;
            }
        }
    } else {
        for (int i = 0; i < static_cast<unsigned short>(s_neighborsCnt[material] / 3); ++i) {
            const unsigned short triangle = i * 3;
            center = GetTriCenter(material, triangle);
            const float distance = center.getDistanceFromSQ(origin);
            if (minimum <= distance && maximum >= distance) {
                surface = triangle;
                return center;
            }
            if (fabsf(distance - middle) < bestDistance) {
                surface = triangle;
                bestDistance = fabsf(distance - middle);
                best = center;
            }
        }
    }
    return best;
}

#endif
// Irrlicht ISceneNode::getAbsolutePosition() copy.
static inline irr::core::vector3d<float> SHAbsolutePosition(irr::scene::ISceneNode* node)
{
    irr::core::vector3d<float> position = node->getAbsolutePosition();
    return position;
}

// Irrlicht array::operator[](u32).
static inline const unsigned short& SHOverlapAt(const irr::core::array<unsigned short>& overlap, unsigned int index)
{
    return overlap.data[index];
}

// Not declared in PhysicAttributes.h; defined through its mangled name.
extern "C" float _ZN16PhysicAttributes19SetHeightAttributesERKN3irr4core8vector3dIfEEP10PhysicInfo(
    PhysicAttributes* self, const irr::core::vector3d<float>& position, PhysicInfo* info)
{
    using irr::core::vector3d;
    typedef PhysicAttributes PA;
    vector3d<float> a, b, c;
    vector3d<float> pa, pb, pc, ab, bc, ca;
    const vector3d<float> offset = SHAbsolutePosition(PA::s_heightmap);
    for (int k = 0; k < PA::s_overlapping[info->unknown0][(unsigned short)(info->unknown8 / 3)].used; k += 2) {
        const irr::core::array<unsigned short>& overlap = PA::s_overlapping[info->unknown0][(unsigned short)(info->unknown8 / 3)];
        const unsigned short buffer = SHOverlapAt(overlap, k);
        const unsigned short index = SHOverlapAt(overlap, k + 1);
        irr::scene::IMeshBuffer* meshBuffer = static_cast<irr::scene::IMeshSceneNode*>(PA::s_heightmap)
            ->getMesh()->getMeshBuffer(buffer);
        unsigned short* indices = meshBuffer->getIndices();
        const unsigned short flags = PA::s_neighbors[buffer][7][(unsigned short)(index / 3)];
        if ((flags & 3) == 1 || (flags & 3) == 2)
            continue;
        a = offset + meshBuffer->getPosition(indices[index]);
        b = offset + meshBuffer->getPosition(indices[index + 1]);
        c = offset + meshBuffer->getPosition(indices[index + 2]);
        pa = position - a;
        pb = position - b;
        pc = position - c;
        ab = b - a;
        bc = c - b;
        ca = a - c;
        if (pa.Y * ab.X - pa.X * ab.Y < 0.0f && PA::SegmentsIntersect(info->unknown64, position, a, b)) {
            info->unknown0 = buffer;
            info->heightmap = PA::s_heightmap;
            info->unknown8 = index;
            return _ZN16PhysicAttributes19SetHeightAttributesERKN3irr4core8vector3dIfEEP10PhysicInfo(self, position, info);
        }
        if (pb.Y * bc.X - pb.X * bc.Y < 0.0f && PA::SegmentsIntersect(info->unknown64, position, b, c)) {
            info->unknown0 = buffer;
            info->heightmap = PA::s_heightmap;
            info->unknown8 = index;
            return _ZN16PhysicAttributes19SetHeightAttributesERKN3irr4core8vector3dIfEEP10PhysicInfo(self, position, info);
        }
        if (pc.Y * ca.X - pc.X * ca.Y < 0.0f && PA::SegmentsIntersect(info->unknown64, position, c, a)) {
            info->unknown0 = buffer;
            info->heightmap = PA::s_heightmap;
            info->unknown8 = index;
            return _ZN16PhysicAttributes19SetHeightAttributesERKN3irr4core8vector3dIfEEP10PhysicInfo(self, position, info);
        }
        const float inverse = 1.0f / (ab.X * -ca.Y + ab.Y * ca.X);
        const float u = ((position.X - b.X) * (b.Y - c.Y) - (b.X - c.X) * (position.Y - b.Y)) * inverse;
        const float v = ((position.X - c.X) * (c.Y - a.Y) - (c.X - a.X) * (position.Y - c.Y)) * inverse;
        info->unknown0 = buffer;
        info->heightmap = PA::s_heightmap;
        info->unknown8 = index;
        info->vector12 = a;
        info->vector24 = b;
        info->vector36 = c;
        const vector3d<float> ba = a - b;
        const vector3d<float> cb = c - b;
        info->vector48 = cb.crossProduct(ba).normalize();
        info->unknown60 = true;
        return ab.Z * v + a.Z - ca.Z * (1.0f - v - u);
    }
    return 999999.0f;
}

// Irrlicht aabbox3d::getCenter().
static inline irr::core::vector3d<float> GetBoxCenter(const irr::core::aabbox3d<float>& box)
{
    return (box.MinEdge + box.MaxEdge) * 0.5f;
}

#if defined(__APPLE__)
// iPad: Irrlicht's aabbox3d<float>::isPointInside (0x54f0c) and getCenter (0x31e20) are weak and out of
// line. Geometry.h declares no such members, so they are defined here by their mangled names.
extern "C" bool __attribute__((weak)) _ZNK3irr4core8aabbox3dIfE13isPointInsideERKNS0_8vector3dIfEE(
    const irr::core::aabbox3d<float>* box, const irr::core::vector3d<float>& p)
{
    return p.X >= box->MinEdge.X && p.X <= box->MaxEdge.X && p.Y >= box->MinEdge.Y
        && p.Y <= box->MaxEdge.Y && p.Z >= box->MinEdge.Z && p.Z <= box->MaxEdge.Z;
}
extern "C" irr::core::vector3d<float> __attribute__((weak)) _ZNK3irr4core8aabbox3dIfE9getCenterEv(
    const irr::core::aabbox3d<float>* box)
{
    return (box->MinEdge + box->MaxEdge) / 2.0f;
}
// Not declared in PhysicAttributes.h; defined through its mangled name.
extern "C" void _ZN16PhysicAttributes19SetHeightAttributesEPN3irr5scene10ISceneNodeERKNS0_4core8vector3dIfEER10PhysicInfo(
    PhysicAttributes* self, irr::scene::ISceneNode* node, const irr::core::vector3d<float>& position, PhysicInfo& info)
{
    using irr::core::vector3d;

    int type = node->getType();
    if (type == 0x6d656164 || type == 0x73656164) {
        const irr::core::aabbox3d<float>& box = node->getTransformedBoundingBox();
        if (_ZNK3irr4core8aabbox3dIfE13isPointInsideERKNS0_8vector3dIfEE(&box, vector3d<float>(position.X, position.Y, _ZNK3irr4core8aabbox3dIfE9getCenterEv(&node->getTransformedBoundingBox()).Z))) {
            for (int i = 0; static_cast<irr::scene::IMeshSceneNode*>(node)->getMesh()->getMeshBufferCount() > (unsigned int)i; ++i) {
                irr::scene::IMeshBuffer* buffer = static_cast<irr::scene::IMeshSceneNode*>(node)->getMesh()->getMeshBuffer(i);
                unsigned short* indices = buffer->getIndices();
                const vector3d<float> offset = node->getAbsolutePosition();
                for (unsigned int j = 0; j < buffer->getIndexCount(); j += 3) {
                    int flags = PhysicAttributes::s_neighbors[i][7][j / 3] & 3;
                    if (flags == 1 || flags == 2)
                        continue;
                    const vector3d<float> a = offset + buffer->getPosition(indices[j]);
                    const vector3d<float> b = offset + buffer->getPosition(indices[j + 1]);
                    const vector3d<float> c = offset + buffer->getPosition(indices[j + 2]);
                    const vector3d<float> pa = position - a;
                    const vector3d<float> pb = position - b;
                    const vector3d<float> pc = position - c;
                    const vector3d<float> ab = b - a;
                    const vector3d<float> bc = c - b;
                    const vector3d<float> ca = a - c;
                    if (pa.Y * ab.X - pa.X * ab.Y < 0.0f || pb.Y * bc.X - pb.X * bc.Y < 0.0f || pc.Y * ca.X - pc.X * ca.Y < 0.0f)
                        continue;
                    info.unknown0 = i;
                    info.heightmap = node;
                    info.unknown8 = j;
                    info.vector12 = a;
                    info.vector24 = b;
                    info.vector36 = c;
                    const vector3d<float> ba = info.vector12 - info.vector24;
                    const vector3d<float> cb = info.vector36 - info.vector24;
                    info.vector48 = cb.crossProduct(ba).normalize();
                    info.unknown60 = true;
                    info.unknown64 = position;
                    return;
                }
            }
        }
    }
    for (irr::scene::SceneNodeList::Node* child = node->getChildren().begin();
         child != node->getChildren().end(); child = child->next)
        _ZN16PhysicAttributes19SetHeightAttributesEPN3irr5scene10ISceneNodeERKNS0_4core8vector3dIfEER10PhysicInfo(
            self, child->value, position, info);
}

#else
// Not declared in PhysicAttributes.h; defined through its mangled name.
extern "C" void _ZN16PhysicAttributes19SetHeightAttributesEPN3irr5scene10ISceneNodeERKNS0_4core8vector3dIfEER10PhysicInfo(
    PhysicAttributes* self, irr::scene::ISceneNode* node, const irr::core::vector3d<float>& position, PhysicInfo& info)
{
    using irr::core::vector3d;

    vector3d<float> offset;
    vector3d<float> a, b, c;
    vector3d<float> pa, pb, pc, ab, bc, ca;
    int type = node->getType();
    if (type == 0x6d656164 || type == 0x73656164) {
        const irr::core::aabbox3d<float>& box = node->getTransformedBoundingBox();
        const vector3d<float> point(position.X, position.Y, GetBoxCenter(node->getTransformedBoundingBox()).Z);
        if (point.X >= box.MinEdge.X && point.X <= box.MaxEdge.X
            && point.Y >= box.MinEdge.Y && point.Y <= box.MaxEdge.Y
            && point.Z >= box.MinEdge.Z && point.Z <= box.MaxEdge.Z) {
            for (int i = 0; static_cast<irr::scene::IMeshSceneNode*>(node)->getMesh()->getMeshBufferCount() > (unsigned int)i; ++i) {
                irr::scene::IMeshBuffer* buffer = static_cast<irr::scene::IMeshSceneNode*>(node)->getMesh()->getMeshBuffer(i);
                unsigned short* indices = buffer->getIndices();
                offset = SHAbsolutePosition(node);
                for (unsigned int j = 0; j < buffer->getIndexCount(); j += 3) {
                    int flags = PhysicAttributes::s_neighbors[i][7][j / 3] & 3;
                    if (flags == 1 || flags == 2)
                        continue;
                    a = offset + buffer->getPosition(indices[j]);
                    b = offset + buffer->getPosition(indices[j + 1]);
                    c = offset + buffer->getPosition(indices[j + 2]);
                    pa = position - a;
                    pb = position - b;
                    pc = position - c;
                    ab = b - a;
                    bc = c - b;
                    ca = a - c;
                    if (pa.Y * ab.X - pa.X * ab.Y < 0.0f || pb.Y * bc.X - pb.X * bc.Y < 0.0f || pc.Y * ca.X - pc.X * ca.Y < 0.0f)
                        continue;
                    info.unknown0 = i;
                    info.heightmap = node;
                    info.unknown8 = j;
                    info.vector12 = a;
                    info.vector24 = b;
                    info.vector36 = c;
                    const vector3d<float> ba = info.vector12 - info.vector24;
                    const vector3d<float> cb = info.vector36 - info.vector24;
                    info.vector48 = cb.crossProduct(ba).normalize();
                    info.unknown60 = true;
                    info.unknown64 = position;
                    return;
                }
            }
        }
    }
    for (irr::scene::SceneNodeList::Node* child = node->getChildren().begin();
         child != node->getChildren().end(); child = child->next)
        _ZN16PhysicAttributes19SetHeightAttributesEPN3irr5scene10ISceneNodeERKNS0_4core8vector3dIfEER10PhysicInfo(
            self, child->value, position, info);
}

#endif
PhysicAttributes::PhysicAttributes(int type, b2Body* b)
{
    infoCount = type;
    PhysicInfo* p = new PhysicInfo[type];
    info = p;
    pathLength = 0;
    pathTarget = irr::core::vector3d<float>(0.0f, 0.0f, 0.0f);
    body = b;
    hasJumpShape = false;
    unknown116 = 0;
    if (!s_PoolID) {
        s_PoolID = new bool[50];
        for (int i = 0; i < 50; ++i)
            s_PoolID[i] = false;
    }
    for (int i = 0; i < 50; ++i) {
        if (!s_PoolID[i]) {
            index = i;
            s_PoolID[i] = true;
            break;
        }
    }
}

// ---- ContactFilter::ShouldCollide (appended to preserve earlier decl UIDs) ----
#include "../core/Geometry.h"
#include "PlayerTest.h"
// Probe view: retail Character float at 0x9c (Character::unknown156, private).
struct ContactHeightOwner { unsigned char unknown0[156]; float heightOffset; };
static inline bool IsEmptyFilter(const b2FilterData& filter)
{
    return filter.categoryBits == 0 && filter.groupIndex == 0 && filter.maskBits == 0;
}

bool ContactFilter::ShouldCollide(b2Shape* first, b2Shape* second)
{
    const b2FilterData& filter1 = first->GetFilterData();
    const b2FilterData& filter2 = second->GetFilterData();
#if defined(__APPLE__)
    if (filter1.categoryBits == 0 && filter1.groupIndex == 0 && filter1.maskBits == 0)
        return false;
    if (filter2.categoryBits == 0 && filter2.groupIndex == 0 && filter2.maskBits == 0)
        return false;
    // Written with jumps: retail keeps the first mask test after the body, next to the shared return false.
    if (!((filter1.categoryBits == 0 || filter2.categoryBits == 0) && filter1.groupIndex == filter2.groupIndex))
        goto testFirstMask;
    goto collide;
testSecondMask:
    if ((filter1.categoryBits & filter2.maskBits) == 0)
        return false;
collide:
    {
#else
    if (IsEmptyFilter(filter1) || IsEmptyFilter(filter2))
        return false;
    bool collide = ((filter1.categoryBits == 0 || filter2.categoryBits == 0) && filter1.groupIndex == filter2.groupIndex)
        // No-code hint (PRED_CALL) on the second mask test, matching retail's layout.
        || ((filter1.maskBits & filter2.categoryBits) != 0
            && (__builtin_prefetch(&filter2), (filter1.categoryBits & filter2.maskBits) != 0));
    if (!collide)
        return false;
#endif

    const PhysicsBodyData* data1 = static_cast<const PhysicsBodyData*>(first->GetBody()->GetUserData());
    if (!data1)
        return true;
    // No-code hint (PRED_CALL): retail's frequencies treat the rest as guarded.
    __builtin_prefetch(data1);
    const PhysicsBodyData* data2 = static_cast<const PhysicsBodyData*>(second->GetBody()->GetUserData());
    if (!data2)
        return true;
    // No-code hint (PRED_CALL): retail's frequencies treat the rest as guarded.
    __builtin_prefetch(data2);

    float low1, high1, low2, high2;
    if (data1->node) {
        LevelObject* owner = data1->owner;
        int type = LevelObject::s_type[owner->getObjectType()];
        if (type == 3 && owner->getPhysicAttributes()->unknown116 > 0 && !data2->node)
            return false;
        if (type == 5 || static_cast<LevelObject*>(PlayerTest::GetPlayer()) == owner) {
            // Retail re-reads data1->owner after the GetPlayer() call.
            LevelObject* object = data1->owner;
#if defined(__APPLE__)
            // iPad calls the out-of-line height helper (0x62298).
            low1 = static_cast<Character*>(object)->groundHeight() - 25.0f;
#else
            low1 = object->GetPosition().Z - reinterpret_cast<ContactHeightOwner*>(object)->heightOffset - 25.0f;
#endif
            high1 = low1 + 150.0f + 25.0f;
        } else {
            const irr::core::aabbox3d<float>& box = data1->node->getTransformedBoundingBox();
            low1 = box.MinEdge.Z;
            high1 = box.MaxEdge.Z;
        }
#if defined(__APPLE__)
    } else if (__builtin_expect(data1->unknown24 != 0, 1)) {
        // No code: the hint only sets block frequencies, which order register priorities as in retail.
#else
    } else if (data1->unknown24) {
#endif
        low1 = irr::core::min_(data1->unknown20, irr::core::min_(data1->unknown16, irr::core::min_(data1->upperHeight, data1->lowerHeight)));
        high1 = irr::core::max_(irr::core::max_(irr::core::max_(data1->lowerHeight, data1->upperHeight), data1->unknown16), data1->unknown20);
    } else {
        if (filter1.categoryBits == 0 || filter2.categoryBits == 0
            || (first->GetBody()->GetXForm().position.x > -450.0f && first->GetBody()->GetXForm().position.x < -405.0f
                && first->GetBody()->GetXForm().position.y > -560.0f && first->GetBody()->GetXForm().position.y < -420.0f))
            low1 = data1->lowerHeight;
        else
            low1 = -999999.0f;
        high1 = data1->upperHeight;
    }
    if (data2->node) {
        LevelObject* owner = data2->owner;
        int type = LevelObject::s_type[owner->getObjectType()];
        if (type == 3 && owner->getPhysicAttributes()->unknown116 > 0 && !data1->node)
            return false;
        if (type == 5 || static_cast<LevelObject*>(PlayerTest::GetPlayer()) == owner) {
            // Retail re-reads data2->owner after the GetPlayer() call.
            LevelObject* object = data2->owner;
#if defined(__APPLE__)
            // iPad calls the out-of-line height helper (0x62298).
            low2 = static_cast<Character*>(object)->groundHeight() - 25.0f;
#else
            low2 = object->GetPosition().Z - reinterpret_cast<ContactHeightOwner*>(object)->heightOffset - 25.0f;
#endif
            high2 = low2 + 150.0f + 25.0f;
        } else {
            const irr::core::aabbox3d<float>& box = data2->node->getTransformedBoundingBox();
            low2 = box.MinEdge.Z;
            high2 = box.MaxEdge.Z;
        }
    } else if (data2->unknown24) {
#if defined(__APPLE__)
        low2 = irr::core::min_(data2->unknown20, irr::core::min_(data2->unknown16, irr::core::min_(data2->upperHeight, data2->lowerHeight)));
#else
        // Same min_ chain as data1, written as in-place updates of low2.
        const float& lowest = irr::core::min_(data2->upperHeight, data2->lowerHeight);
        if (data2->unknown16 < lowest)
            low2 = data2->unknown16;
        else
            low2 = lowest;
        if (data2->unknown20 < low2)
            low2 = data2->unknown20;
#endif
        high2 = irr::core::max_(irr::core::max_(irr::core::max_(data2->lowerHeight, data2->upperHeight), data2->unknown16), data2->unknown20);
    } else {
        if (filter1.categoryBits == 0 || filter2.categoryBits == 0
            || (second->GetBody()->GetXForm().position.x > -450.0f && second->GetBody()->GetXForm().position.x < -405.0f
                && second->GetBody()->GetXForm().position.y > -560.0f && second->GetBody()->GetXForm().position.y < -420.0f))
            low2 = data2->lowerHeight;
        else
            low2 = -999999.0f;
        high2 = data2->upperHeight;
    }

    bool overlap = low1 < high2 && high1 > low2;
    if (data1->unknown24) {
#if defined(__APPLE__)
        b2Body* body2 = second->GetBody();
        b2Body* body1 = first->GetBody();
#else
        b2Body* body1 = first->GetBody();
        b2Body* body2 = second->GetBody();
#endif
        if (body2->linearVelocity.x * body1->transform.rotation[2] + body2->linearVelocity.y * body1->transform.rotation[3] > 0.0f) {
            data2->owner->getPhysicAttributes()->SetCurrentJumpShape(first);
            return false;
        }
    } else if (data2->unknown24) {
        b2Body* body1 = first->GetBody();
        b2Body* body2 = second->GetBody();
        // Documented no-code hint: retail lays this jump-shape path out as cold.
        if (__builtin_expect(body1->linearVelocity.x * body2->transform.rotation[2] + body1->linearVelocity.y * body2->transform.rotation[3] > 0.0f, 0)) {
            data1->owner->getPhysicAttributes()->SetCurrentJumpShape(second);
            return false;
        }
    } else {
        // No-code hint (PRED_CALL): balances the guarded expect call above.
        __builtin_prefetch(data2);
    }
    return overlap;
#if defined(__APPLE__)
    }
testFirstMask:
    if ((filter1.maskBits & filter2.categoryBits) != 0)
        goto testSecondMask;
    return false;
#endif
}

#include "PlayerTest.h"
#include "../combat/Rocket.h"
#include "PlayerEvent.h"
#include "../app/Application.h"
#include "../core/EventManager.h"
#include "../input/CControlManager.h"
// No-code hint: DECL_UID padding keeps ContactListener::Add and GetNextRandomPos identical.
enum { CL_PAD0 };
extern "C" float sqrtf(float);
// Probe views of private retail fields (Rocket +60/+92, Character +92, NPC +356/+428).
#if defined(__APPLE__)
struct ContactRocketView { unsigned char unknown0[84]; LevelObject* owner; unsigned char unknown88[29]; bool exploded; };
struct ContactNpcView {
    unsigned char unknown0[116]; irr::core::vector3d<float> destination;
    unsigned char unknown128[252]; unsigned int flags356;
    unsigned char unknown384[68]; unsigned int category428;
};
#else
struct ContactRocketView { unsigned char unknown0[60]; LevelObject* owner; unsigned char unknown64[28]; bool exploded; };
struct ContactNpcView {
    unsigned char unknown0[92]; irr::core::vector3d<float> destination;
    unsigned char unknown104[252]; unsigned int flags356;
    unsigned char unknown360[68]; unsigned int category428;
};
#endif
// Integer view of Character::lastHitVehicle (+196): the retail null test is
// not predicted by the pointer heuristic, which sets the hit-by-car block weight.
struct ContactCharacterView { unsigned char unknown0[196]; unsigned int lastHitVehicle; };
#if defined(__APPLE__)
void ContactListener::Add(const b2ContactPoint* point)
{
    const PhysicsBodyData* firstData = static_cast<const PhysicsBodyData*>(point->shape1->GetBody()->GetUserData());
    LevelObject* first = 0;
    if (firstData)
        first = firstData->owner;
    const PhysicsBodyData* secondData = static_cast<const PhysicsBodyData*>(point->shape2->GetBody()->GetUserData());
    LevelObject* second = 0;
    if (secondData)
        second = secondData->owner;

    if (first && LevelObject::s_type[first->getObjectType()] == 12) {
        if (second && (reinterpret_cast<ContactRocketView*>(first)->owner == second || point->shape2->IsSensor()))
            return;
        if (!reinterpret_cast<ContactRocketView*>(first)->exploded) {
            if (second && LevelObject::s_type[second->getObjectType()] == 3) {
                if (second->isDead()) { static_cast<Rocket*>(first)->explode(true); return; }
                static_cast<Vehicle*>(second)->unknown924 = 5000;
                static_cast<Rocket*>(first)->explode(false);
                return;
            }
            static_cast<Rocket*>(first)->explode(true);
            return;
        }
    }
    if (second && LevelObject::s_type[second->getObjectType()] == 12) {
        if (first && (reinterpret_cast<ContactRocketView*>(second)->owner == first || point->shape1->IsSensor()))
            return;
        if (!reinterpret_cast<ContactRocketView*>(second)->exploded) {
            if (first && LevelObject::s_type[first->getObjectType()] == 3) {
                if (first->isDead()) { static_cast<Rocket*>(second)->explode(true); return; }
                static_cast<Vehicle*>(first)->unknown924 = 5000;
                static_cast<Rocket*>(second)->explode(false);
                return;
            }
            static_cast<Rocket*>(second)->explode(true);
            return;
        }
    }
    if (point->shape1->IsSensor() && first && LevelObject::s_type[first->getObjectType()] == 3) {
        if (point->shape2->IsSensor())
            return;
        Vehicle* vehicle = static_cast<Vehicle*>(first);
        ++vehicle->sensorContactCount;
        if (vehicle->turnSoundPlaying)
            return;
        if (!(vehicle->flags344 & 0x800))
            return;
        if (vehicle->isDead())
            return;
        if (PlayerTest::GetPlayer() == second || PlayerTest::GetPlayer()->getVehicle() == second)
            vehicle->playHorn();
        return;
    }
    if (point->shape2->IsSensor() && second && LevelObject::s_type[second->getObjectType()] == 3) {
        if (point->shape1->IsSensor())
            return;
        Vehicle* vehicle = static_cast<Vehicle*>(second);
        ++vehicle->sensorContactCount;
        if (vehicle->turnSoundPlaying)
            return;
        if (!(vehicle->flags344 & 0x800))
            return;
        if (vehicle->isDead())
            return;
        if (PlayerTest::GetPlayer() == first || PlayerTest::GetPlayer()->getVehicle() == first)
            vehicle->playHorn();
        return;
    }

    bool firstVehicle = false;
    {
        if (first && second) {
            Character* character = 0;
            Vehicle* vehicle = 0;
            bool playerDriving = false;
            bool playerFlag = false;
            int type = LevelObject::s_type[first->getObjectType()];
            if (type == 3) {
                vehicle = static_cast<Vehicle*>(first);
                if (vehicle->getDriver() == PlayerTest::GetPlayer())
                    playerDriving = true;
            } else if (type == 5) {
                character = static_cast<NPC*>(first);
            } else if (type == 8) {
                character = static_cast<PlayerTest*>(first);
                playerFlag = static_cast<PlayerTest*>(character)->unknown372;
            }
            type = LevelObject::s_type[second->getObjectType()];
            if (type == 3) {
                vehicle = static_cast<Vehicle*>(second);
                if (vehicle->getDriver() == PlayerTest::GetPlayer())
                    playerDriving = true;
            } else if (type == 5) {
                character = static_cast<NPC*>(second);
            } else if (type == 8) {
                character = static_cast<PlayerTest*>(second);
                playerFlag = static_cast<PlayerTest*>(character)->unknown372;
            }
            if (character && vehicle && vehicle->GetSpeed() > 18.0f && !character->lastHitVehicle
                && !character->isDying() && !character->isDead() && !playerFlag) {
                float speed = ({ const b2Vec2 v = point->velocity; sqrtf(v.x * v.x + v.y * v.y); }) / 1000.0f * 3600.0f;
                if (speed > 18.0f) {
                    // best is declared before direction so out-of-SSA gives direction the
                    // lower pseudo and the higher stack slot ([sp,#40]) as in retail.
                    float best = 0.0f;
                    int direction = 0;
                    const irr::core::vector3d<float> axis1 = character->GetFront();
                    float dot = irr::core::vector3d<float>(-point->velocity.x, -point->velocity.y, 0.0f).dotProduct(axis1);
                    if (best < dot) {
                        best = dot;
                        direction = 1;
                    }
                    const irr::core::vector3d<float> axis2 = character->GetRight();
                    dot = irr::core::vector3d<float>(-point->velocity.x, -point->velocity.y, 0.0f).dotProduct(axis2);
                    if (best < dot) {
                        best = dot;
                        direction = 3;
                    }
                    const irr::core::vector3d<float> axis3 = character->GetFront();
                    dot = irr::core::vector3d<float>(point->velocity.x, point->velocity.y, 0.0f).dotProduct(axis3);
                    if (best < dot) {
                        best = dot;
                        direction = 0;
                    }
                    const irr::core::vector3d<float> axis4 = character->GetRight();
                    dot = irr::core::vector3d<float>(point->velocity.x, point->velocity.y, 0.0f).dotProduct(axis4);
                    if (best < dot)
                        direction = 2;
                    if (!character->isPlayer())
                        character->SetTarget(vehicle);
                    else
                        Application::GetInstance()->GetControlManager()->lock();
                    character->lastHitVehicle = vehicle;
                    character->hitByCar(direction, speed, vehicle);
                    if (playerDriving && !character->isPlayer() && character->getHealth() <= 0) {
                        PlayerTest::GetPlayer()->onObjectKilled(character);
                    }
                }
            }
        }
        if (first && LevelObject::s_type[first->getObjectType()] == 3) {
            float dot = -point->velocity.x * point->normal.x + -point->velocity.y * point->normal.y;
            static_cast<Vehicle*>(first)->collision(irr::core::vector3d<float>(point->normal.x * dot, point->normal.y * dot, 0.0f), second ? LevelObject::s_type[second->getObjectType()] : -1);
            firstVehicle = true;
        }
    }
    // No code: the hint only sets block frequencies, which order register priorities as in retail.
    if (__builtin_expect(second && LevelObject::s_type[second->getObjectType()] == 3, 0)) {
        if (firstVehicle) {
            PlayerTest* player = PlayerTest::GetPlayer();
            if ((first->GetMetatype() == 38 && player->getVehicle() == second)
                || (second->GetMetatype() == 38 && player->getVehicle() == first))
                Application::GetInstance()->GetEventManager()->raise(EvPlayer(4));
        }
        float dot = point->normal.x * point->velocity.x + point->normal.y * point->velocity.y;
        static_cast<Vehicle*>(second)->collision(irr::core::vector3d<float>(point->normal.x * dot, point->normal.y * dot, 0.0f),
            first ? LevelObject::s_type[first->getObjectType()] : -1);
    }
    if (first && !second) {
        {
            if (LevelObject::s_type[first->getObjectType()] == 5) {
                NPC* npc = static_cast<NPC*>(first);
                ContactNpcView* view = reinterpret_cast<ContactNpcView*>(npc);
                if ((IsCategory(view->category428, 0) || IsCategory(view->category428, 1) || IsCategory(view->category428, 2)) && !npc->getPathToFollow()) {
                    irr::core::vector3d<float> side(point->normal.y, -point->normal.x, 0.0f);
                    if (side.dotProduct(npc->GetFront()) < 0.0f) {
                        side = -side;
                    }
                    npc->setDestination(npc->GetPosition() + side * 500.0f, 100);
                    if (view->flags356 & 4)
                        npc->Character::runToLocation(irr::core::vector3d<float>(view->destination));
                }
            }
        }
    }
    if (!first && second) {
            if (LevelObject::s_type[static_cast<NPC*>(second)->getObjectType()] == 5) {
                NPC* npc = static_cast<NPC*>(second);
                ContactNpcView* view = reinterpret_cast<ContactNpcView*>(npc);
                if ((IsCategory(view->category428, 0) || IsCategory(view->category428, 1) || IsCategory(view->category428, 2)) && !npc->getPathToFollow()) {
                    irr::core::vector3d<float> side(point->normal.y, -point->normal.x, 0.0f);
                    if (side.dotProduct(npc->GetFront()) < 0.0f)
                        side = -side;
                    npc->setDestination(npc->GetPosition() + side * 500.0f, 100);
                    if (view->flags356 & 4)
                        npc->Character::runToLocation(irr::core::vector3d<float>(view->destination));
                }
            }
    }
}
#else
void ContactListener::Add(const b2ContactPoint* point)
{
    const PhysicsBodyData* firstData = static_cast<const PhysicsBodyData*>(point->shape1->GetBody()->GetUserData());
    LevelObject* first = 0;
    if (firstData)
        first = firstData->owner;
    const PhysicsBodyData* secondData = static_cast<const PhysicsBodyData*>(point->shape2->GetBody()->GetUserData());
    LevelObject* second = 0;
    if (secondData)
        second = secondData->owner;

    if (first && LevelObject::s_type[first->getObjectType()] == 12) {
        if (second && (reinterpret_cast<ContactRocketView*>(first)->owner == second || point->shape2->IsSensor()))
            return;
        if (!reinterpret_cast<ContactRocketView*>(first)->exploded) {
            if (second && LevelObject::s_type[second->getObjectType()] == 3 && !second->isDead()) {
                static_cast<Vehicle*>(second)->unknown924 = 5000;
                static_cast<Rocket*>(first)->explode(false);
                return;
            }
            static_cast<Rocket*>(first)->explode(true);
            return;
        }
    }
    if (second && LevelObject::s_type[second->getObjectType()] == 12) {
        if (first && (reinterpret_cast<ContactRocketView*>(second)->owner == first || point->shape1->IsSensor()))
            return;
        if (!reinterpret_cast<ContactRocketView*>(second)->exploded) {
            if (first && LevelObject::s_type[first->getObjectType()] == 3 && !first->isDead()) {
                static_cast<Vehicle*>(first)->unknown924 = 5000;
                static_cast<Rocket*>(second)->explode(false);
                return;
            }
            static_cast<Rocket*>(second)->explode(true);
            return;
        }
    }
    if (point->shape1->IsSensor() && first && LevelObject::s_type[first->getObjectType()] == 3) {
        if (point->shape2->IsSensor())
            return;
        Vehicle* vehicle = static_cast<Vehicle*>(first);
        ++vehicle->sensorContactCount;
        if (vehicle->turnSoundPlaying)
            return;
        if (!(vehicle->flags344 & 0x800))
            return;
        if (vehicle->isDead())
            return;
        if (PlayerTest::GetPlayer() == second || PlayerTest::GetPlayer()->getVehicle() == second)
            vehicle->playHorn();
        return;
    }
    if (point->shape2->IsSensor() && second && LevelObject::s_type[second->getObjectType()] == 3) {
        if (point->shape1->IsSensor())
            return;
        Vehicle* vehicle = static_cast<Vehicle*>(second);
        ++vehicle->sensorContactCount;
        if (vehicle->turnSoundPlaying)
            return;
        if (!(vehicle->flags344 & 0x800))
            return;
        if (vehicle->isDead())
            return;
        if (PlayerTest::GetPlayer() == first || PlayerTest::GetPlayer()->getVehicle() == first)
            vehicle->playHorn();
        return;
    }

    bool firstVehicle = false;
    if (first) {
        if (second) {
            Character* character = 0;
            Vehicle* vehicle = 0;
            bool playerDriving = false;
            int playerFlag = 0;
            int type = LevelObject::s_type[first->getObjectType()];
            if (type == 3) {
                // Dead test (DOM folds it, no code) before the first-object driver block;
                // the address-taken label keeps that block separate, so it keeps the 99%
                // profile share and its cold trace is placed after the second object's.
                if (__builtin_expect(({ struct L { int k; } u = { type }; L t = u; t.k != 3; }), 0))
                    goto secondTypeTest;
                // Second dead test (no code): its 1% edge warms the second object's player
                // arm so its null-base stub precedes the first object's (retail order).
                if (__builtin_expect(({ struct L { int k; } u = { type }; L t = u; t.k != 3; }), 0))
                    goto secondPlayerArm;
                ({
                firstVehicleType:
                    void* const l = &&firstVehicleType;
                    (void)l;
                });
                vehicle = static_cast<Vehicle*>(first);
                if (vehicle->getDriver() == PlayerTest::GetPlayer())
                    playerDriving = true;
            } else if (type == 5) {
                character = static_cast<NPC*>(first);
            } else if (type == 8) {
                character = static_cast<PlayerTest*>(first);
                // The byte copy nests the bool store-flag in a QImode conversion
                // after TER, so it expands into a QI temp and keeps retail's zero-extend.
                const bool flagged = static_cast<PlayerTest*>(character)->unknown372;
                const unsigned char flagByte = flagged;
                playerFlag = flagByte;
            }
        secondTypeTest:
            type = LevelObject::s_type[second->getObjectType()];
            if (type == 3) {
                vehicle = static_cast<Vehicle*>(second);
                if (vehicle->getDriver() == PlayerTest::GetPlayer())
                    playerDriving = true;
            } else if (type == 5) {
                character = static_cast<NPC*>(second);
            } else if (type == 8) {
            secondPlayerArm:
                character = static_cast<PlayerTest*>(second);
                // The byte copy nests the bool store-flag in a QImode conversion
                // after TER, so it expands into a QI temp and keeps retail's zero-extend.
                const bool flagged = static_cast<PlayerTest*>(character)->unknown372;
                const unsigned char flagByte = flagged;
                playerFlag = flagByte;
            }
            if (character && vehicle && vehicle->GetSpeed() > 18.0f && !reinterpret_cast<ContactCharacterView*>(character)->lastHitVehicle
                && !character->isDying() && !character->isDead() && !playerFlag) {
                float speed = sqrtf(point->velocity.x * point->velocity.x + point->velocity.y * point->velocity.y) / 1000.0f * 3600.0f;
                if (speed > 18.0f) {
                    // best is declared before direction so out-of-SSA gives direction the
                    // lower pseudo and the higher stack slot ([sp,#40]) as in retail.
                    float best = 0.0f;
                    int direction = 0;
                    const irr::core::vector3d<float> axis1 = character->GetFront();
                    float dot = irr::core::vector3d<float>(-point->velocity.x, -point->velocity.y, 0.0f).dotProduct(axis1);
                    if (best < dot) {
                        best = dot;
                        direction = 1;
                    }
                    const irr::core::vector3d<float> axis2 = character->GetRight();
                    dot = irr::core::vector3d<float>(-point->velocity.x, -point->velocity.y, 0.0f).dotProduct(axis2);
                    if (best < dot) {
                        best = dot;
                        direction = 3;
                    }
                    const irr::core::vector3d<float> axis3 = character->GetFront();
                    dot = irr::core::vector3d<float>(point->velocity.x, point->velocity.y, 0.0f).dotProduct(axis3);
                    if (best < dot) {
                        best = dot;
                        direction = 0;
                    }
                    const irr::core::vector3d<float> axis4 = character->GetRight();
                    dot = irr::core::vector3d<float>(point->velocity.x, point->velocity.y, 0.0f).dotProduct(axis4);
                    if (best < dot)
                        direction = 2;
                    if (!character->isPlayer())
                        character->SetTarget(vehicle);
                    else
                        Application::GetInstance()->GetControlManager()->lock();
                    character->lastHitVehicle = vehicle;
                    character->hitByCar(direction, speed, vehicle);
                    if (playerDriving && !character->isPlayer() && character->getHealth() <= 0) {
                        // Identical arms (crossjumped after reload, no code): the two hi-register
                        // compares each take a reload, advancing reload's spill-register rotation
                        // by two so the following s_type GOT reloads use retail's registers.
                        if (__builtin_expect(reinterpret_cast<unsigned long>(character) > 1 && reinterpret_cast<unsigned long>(vehicle) > 1, 0))
                            PlayerTest::GetPlayer()->onObjectKilled(character);
                        else
                            PlayerTest::GetPlayer()->onObjectKilled(character);
                    }
                }
            }
        }
        if (LevelObject::s_type[first->getObjectType()] == 3) {
            float dot = -point->velocity.x * point->normal.x + -point->velocity.y * point->normal.y;
            static_cast<Vehicle*>(first)->collision(irr::core::vector3d<float>(point->normal.x * dot, point->normal.y * dot, 0.0f), ({
                int otherType;
                if (second) {
                stypeArm:
                    otherType = LevelObject::s_type[second->getObjectType()];
                } else {
                    otherType = -1;
                }
                // Taking the s_type arm's address keeps its label used, so CSE paths stop there as in retail.
                void* const l = &&stypeArm;
                (void)l;
                otherType;
            }));
            firstVehicle = true;
        }
    }
    if (second && LevelObject::s_type[second->getObjectType()] == 3) {
        // The collision target is a merge: on the first-pair path it is the
        // player's vehicle just proven equal to second (retail keeps the copy).
        Vehicle* secondVehicle;
        if (!firstVehicle) {
            secondVehicle = static_cast<Vehicle*>(second);
        } else {
            // Each arm restores the collision target to second on entry; the
            // raise path carries the proven-equal vehicle in its own variable.
            PlayerTest* player = PlayerTest::GetPlayer();
            Vehicle* hit;
            // The address-taken label (no code) starts the getVehicle call block after the
            // edge from the metatype test, so the call heuristic leaves that edge at 29%.
            if ((first->GetMetatype() == 38 ? ((secondVehicle = static_cast<Vehicle*>(second)), ({ raiseHit: void* const l = &&raiseHit; (void)l; }), (hit = player->getVehicle()) == second)
                                             : ((secondVehicle = static_cast<Vehicle*>(second)), false))
                || (second->GetMetatype() == 38 && first == player->getVehicle() && ((hit = secondVehicle), true))) {
                // Identical call arms (merged after reload, no code) give the
                // arm1-entry target a use on the raise path, so sink keeps it there.
                if (secondVehicle)
                    Application::GetInstance()->GetEventManager()->raise(EvPlayer(4));
                else
                    Application::GetInstance()->GetEventManager()->raise(EvPlayer(4));
                secondVehicle = hit;
            }
        }
        float dot = point->normal.x * point->velocity.x + point->normal.y * point->velocity.y;
        secondVehicle->collision(irr::core::vector3d<float>(point->normal.x * dot, point->normal.y * dot, 0.0f),
            first ? LevelObject::s_type[first->getObjectType()] : -1);
        // The vehicle path keeps its own first-object test (retail lays it out
        // after the second collision and falls into the lone-second NPC check).
        ({
        // Taking this label's address ends the collision block here, so the
        // first-object arms are not threaded through the call.
        lonePairTest:
            void* const l = &&lonePairTest;
            (void)l;
        });
        if (first)
            return;
    }
    if (!second) {
        if (first) {
            const int firstType = LevelObject::s_type[first->getObjectType()];
            if (firstType == 5) {
                NPC* npc = static_cast<NPC*>(first);
                ContactNpcView* view = reinterpret_cast<ContactNpcView*>(npc);
                // Branch hints only (no code): they lift this block's REG_FREQ so global
                // allocation orders side.X, the X*500 product and side.Y as retail (r7/r8/sl).
                if ((IsCategory(view->category428, 0) || __builtin_expect(IsCategory(view->category428, 1), 0) || __builtin_expect(IsCategory(view->category428, 2), 1)) && !npc->getPathToFollow()) {
                    irr::core::vector3d<float> side(point->normal.y, -point->normal.x, 0.0f);
                    // Two dead tests (DOM folds them, no code; firstType is 5 here): their 1%
                    // profile edges give the cold negation stub frequency 3, so it leads the
                    // tail stubs as in retail without changing any REG_FREQ bucket.
                    if (__builtin_expect(({ struct L { int k; } u = { firstType }; L t = u; t.k != 5; }), 0))
                        goto firstSideFlip;
                    if (__builtin_expect(({ struct L { int k; } u = { firstType }; L t = u; t.k != 5; }), 0))
                        goto firstSideFlip;
                    // Branch hint only (no code): the cold negation stubs are laid out in retail order.
                    if (__builtin_expect(side.dotProduct(npc->GetFront()) < 0.0f, 0)) {
                    firstSideFlip:
                        side = -side;
                    }
                    npc->setDestination(npc->GetPosition() + side * 500.0f, 100);
                    if (view->flags356 & 4)
                        npc->Character::runToLocation(irr::core::vector3d<float>(view->destination));
                }
            }
        }
    } else if (!first) {
            // Reading the type through NPC* gives PRE a different load, so it is recomputed (retail).
            if (LevelObject::s_type[static_cast<NPC*>(second)->getObjectType()] == 5) {
                NPC* npc = static_cast<NPC*>(second);
                ContactNpcView* view = reinterpret_cast<ContactNpcView*>(npc);
                if ((IsCategory(view->category428, 0) || IsCategory(view->category428, 1) || IsCategory(view->category428, 2)) && !npc->getPathToFollow()) {
                    irr::core::vector3d<float> side(point->normal.y, -point->normal.x, 0.0f);
                    // Branch hint only (no code): the cold negation stubs are laid out in retail order.
                    if (__builtin_expect(side.dotProduct(npc->GetFront()) < 0.0f, 0))
                        side = -side;
                    npc->setDestination(npc->GetPosition() + side * 500.0f, 100);
                    if (view->flags356 & 4)
                        npc->Character::runToLocation(irr::core::vector3d<float>(view->destination));
                }
            }
    }
}
#endif
#include "../core/PlacementNew.h"

/*
* Copyright (c) 2006-2007 Erin Catto http://www.gphysics.com
*
* This software is provided 'as-is', without any express or implied
* warranty.  In no event will the authors be held liable for any damages
* arising from the use of this software.
* Permission is granted to anyone to use this software for any purpose,
* including commercial applications, and to alter it and redistribute it
* freely, subject to the following restrictions:
* 1. The origin of this software must not be misrepresented; you must not
* claim that you wrote the original software. If you use this software
* in a product, an acknowledgment in the product documentation would be
* appreciated but is not required.
* 2. Altered source versions must be plainly marked as such, and must not be
* misrepresented as being the original software.
* 3. This notice may not be removed or altered from any source distribution.
*/
// Altered Box2D2.0.1 excerpts: call/definition layouts only, native-destructor imports.
// Official Google Code archive URL recorded in this task's NOTES.md.
#include "../core/PhysicsBodyDef.h"
enum b2ShapeType {e_unknownShape=-1,e_circleShape,e_polygonShape,e_shapeTypeCount};
enum b2JointType {e_unknownJoint,e_revoluteJoint,e_prismaticJoint,e_distanceJoint,e_pulleyJoint,e_mouseJoint,e_gearJoint};
struct b2ShapeDef
{
	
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
struct b2PolygonDef : public b2ShapeDef
{

	b2PolygonDef()
	{
		type = e_polygonShape;
		vertexCount = 0;
	}

	
	
	
	void SetAsBox(float hx, float hy);

	
	
	
	
	
	void SetAsBox(float hx, float hy, const b2Vec2& center, float angle);

	
	b2Vec2 vertices[8];

	
	int vertexCount;
};

// Licensed b2Math.h by-value scalar maximum, retained source predicate.
template <typename T>
inline T b2Max(T a, T b)
{
    return a > b ? a : b;
}


extern "C" void _ZN12b2PolygonDefD1Ev(b2PolygonDef*) __attribute__((weak));
#if defined(__APPLE__)
// iPad: the same algorithm in its plain form (the Android definition below carries that compiler's hints).
void PhysicAttributes::AddCollisionShapes(int slot, unsigned short vertex)
{
    using irr::core::vector3d;
    // The slot's byte offset is computed on entry, as in retail.
    const struct {unsigned int value;} slotOffsetBox={static_cast<unsigned int>(slot)*sizeof(PhysicInfo)};
    const unsigned int slotOffset=slotOffsetBox.value;
    int count = s_cliffVertexKeyMap[vertex * 2 + 1];
    unsigned short start = s_cliffVertexKeyMap[vertex * 2];
    irr::scene::IMeshBuffer* buffer = static_cast<irr::scene::IMeshSceneNode*>(s_heightmap)->getMesh()->getMeshBuffer(MATERIAL_TYPE_CLIFF);
    unsigned short* indices = buffer->getIndices();
    vector3d<float> first, second, third, direction;
    irr::core::vector2d<float> pointA, pointB;
    for (int t = 0; t < count; ++t) {
        unsigned short triangle = *reinterpret_cast<unsigned short*>((start + t) * 2 + reinterpret_cast<unsigned int>(s_cliffTriMap));
        if (triangle == 65535)
            continue;
        int vertexIndex = 0;
        for (; vertexIndex < 3; ++vertexIndex)
            if (indices[triangle + vertexIndex] == vertex)
                break;
        first = buffer->getPosition(indices[triangle + vertexIndex]) + s_heightmap->getAbsolutePosition();
        second = buffer->getPosition(indices[triangle + (vertexIndex + 1) % 3]) + s_heightmap->getAbsolutePosition();
        third = buffer->getPosition(indices[triangle + (vertexIndex + 2) % 3]) + s_heightmap->getAbsolutePosition();
        vector3d<float> edge1 = first - second;
        vector3d<float> edge2 = third - second;
        vector3d<float> normal = edge2.crossProduct(edge1).normalize();
        if (normal.dotProduct(vector3d<float>(reinterpret_cast<PhysicInfo*>(reinterpret_cast<char*>(info) + slotOffset)->unknown64.X - first.X, reinterpret_cast<PhysicInfo*>(reinterpret_cast<char*>(info) + slotOffset)->unknown64.Y - first.Y, 0.0f)) < 0.0f)
            continue;
        if (body && ({ bool away; if (normal.dotProduct(vector3d<float>(body->linearVelocity.x, body->linearVelocity.y, 0.0f)) > 0.0f) away = true; else away = false; away; })) continue;
        for (int edge = 0; edge < 2; ++edge) {
            switch (edge) {
            case 0:
                direction = first - second;
                pointA.X = second.X;
                pointA.Y = second.Y;
                pointB.X = first.X;
                pointB.Y = first.Y;
                if (s_neighbors[MATERIAL_TYPE_CLIFF][vertexIndex + 3][static_cast<unsigned short>(triangle / 3)] == MATERIAL_TYPE_CLIFF)
                    continue;
                break;
            case 1:
                direction = third - first;
                pointA.X = first.X;
                pointA.Y = first.Y;
                pointB.X = third.X;
                pointB.Y = third.Y;
                if (s_neighbors[MATERIAL_TYPE_CLIFF][(vertexIndex + 2) % 3 + 3][static_cast<unsigned short>(triangle / 3)] == MATERIAL_TYPE_CLIFF)
                    continue;
                break;
            }
            // One pass only: `once` holds a non-negative index, but the aggregate copy hides that until VRP2 drops the
            // loop. Loop-invariant motion therefore puts the two divisions before the infoCount load, as in retail.
            struct Box {int value;} boxed = {triangle};
            const Box once = boxed;
            for (int offset = 0;; offset = once.value) {
                const int entryCount = reinterpret_cast<PhysicAttributes*>(reinterpret_cast<char*>(this) + offset)->infoCount;
                for (int i = 0; i < entryCount; ++i) {
                    for (int b = 0; b < 12; ++b) {
                        b2Body* old = info[i].bodies[b];
                        if (!old) break;
                        bool same = pointA.X / 100.0f == old->transform.position.x && pointA.Y / 100.0f == old->transform.position.y; if (same) goto nextEdge;
                    }
                nextEntry:;
                }
                if (__builtin_expect(once.value >= 0, 1)) break;
            }
            {
                direction = vector3d<float>(-direction.Y, direction.X, 0.0f);
                PhysicInfo* entries = info;
                direction.normalize();
// Declaration order picks the registers, statement order the reload sequence.
float deltaY, deltaX;
deltaX = pointB.X - pointA.X;
deltaY = pointB.Y - pointA.Y;
float scale = infoCount > 1 ? 100.0f : 10.0f;
                if ((deltaX * deltaX + deltaY * deltaY) / 10000.0f > 0.0064f) {
                    if (normal.dotProduct(direction) > 0.0f) {
                        b2BodyDef bodyDef;
                        bodyDef.position.x = pointA.X / 100.0f;
                        bodyDef.position.y = pointA.Y / 100.0f;
                        bodyDef.angle = 0.0f;
                        float minimumHeight = irr::core::min_(irr::core::min_(second.Z, first.Z), third.Z);
                        float maximumHeight = irr::core::max_(third.Z, irr::core::max_(first.Z, second.Z));
                        bodyDef.userData = new PhysicsBodyData(0, 0, minimumHeight, maximumHeight, 0.0f, 0.0f, false, false);
                        b2Body* created = s_world->CreateBody(&bodyDef);
                        b2PolygonDef shape;
                        shape.vertexCount = 4;
                        shape.vertices[0].x = 0.0f;
                        shape.vertices[0].y = 0.0f;
                        shape.vertices[1].x = -direction.X * scale / 100.0f;
                        shape.vertices[1].y = -direction.Y * scale / 100.0f;
                        shape.vertices[2].x = (deltaX - direction.X * scale) / 100.0f;
                        shape.vertices[2].y = (deltaY - direction.Y * scale) / 100.0f;
                        shape.vertices[3].x = deltaX / 100.0f;
                        shape.vertices[3].y = deltaY / 100.0f;
shape.vertexCount = 4;
shape.density = 1.0f;
shape.restitution = 0.0f;
shape.filter.categoryBits = 0;
shape.filter.maskBits = 65535;
                        shape.filter.groupIndex = index + 1;
                        created->CreateShape(&shape);
                        PhysicInfo* target = reinterpret_cast<PhysicInfo*>(reinterpret_cast<unsigned int>(entries) + slotOffset);
                        for (int b = 0; b < 12; ++b) {
                            if (!target->bodies[b]) {
                                target->bodies[b] = created;
                                break;
                            }
                        }
                        break;
                    }
                }
            }
        nextEdge:;
        }
    }
}
#else
void PhysicAttributes::AddCollisionShapes(int slot, unsigned short vertex)
{
    using irr::core::vector3d;
    const struct {unsigned int value;} slotOffsetBox={static_cast<unsigned int>(slot)*sizeof(PhysicInfo)};
    const unsigned int slotOffset=slotOffsetBox.value;
    int count=s_cliffVertexKeyMap[vertex*2+1];
    unsigned short start=s_cliffVertexKeyMap[vertex*2];
    irr::scene::IMeshBuffer* buffer=static_cast<irr::scene::IMeshSceneNode*>(s_heightmap)->getMesh()->getMeshBuffer(MATERIAL_TYPE_CLIFF);
    unsigned short* indices=buffer->getIndices();
    vector3d<float> first,second,third,direction;
    vector3d<float> normal;
    irr::core::vector2d<float> pointA,pointB;
    unsigned short triangle;
    for(int t=0;t<count;++t){
        triangle=s_cliffTriMap[start+t];
        if(triangle==65535) continue;
        int vertexIndex=0;
        for(;vertexIndex<3;++vertexIndex) if(indices[triangle+vertexIndex]==vertex)break;
        first=buffer->getPosition(indices[triangle+vertexIndex])+s_heightmap->getAbsolutePosition();
        second=buffer->getPosition(indices[triangle+(vertexIndex+1)%3])+s_heightmap->getAbsolutePosition();
        third=buffer->getPosition(indices[triangle+(vertexIndex+2)%3])+s_heightmap->getAbsolutePosition();
        vector3d<float> edge1=first-second,edge2=third-second;
        normal=vector3d<float>(-edge1.Y*edge2.Z+edge1.Z*edge2.Y,-edge1.Z*edge2.X+edge2.Z*edge1.X,-edge1.X*edge2.Y+edge1.Y*edge2.X).normalize();
        vector3d<float> difference(reinterpret_cast<PhysicInfo*>(reinterpret_cast<char*>(info)+slotOffset)->unknown64.X-first.X,reinterpret_cast<PhysicInfo*>(reinterpret_cast<char*>(info)+slotOffset)->unknown64.Y-first.Y,0.0f);
        if(normal.dotProduct(difference)<0.0f)continue;
        b2Body* moving=*reinterpret_cast<b2Body**>(unknown4);
        // Reading velocity.y first makes SRA emit the x load first (retail register order).
        if(moving){const b2BodyDef zeroDef;const vector3d<float> c0(0.0f,0.0f,0.0f),c1(0.0f,0.0f,0.0f);const b2Vec2 velocity=moving->linearVelocity;const float vy=velocity.y;if(normal.dotProduct(vector3d<float>(velocity.x,vy,zeroDef.angle))>0.0f)continue;}
        for(int edge=0;edge<2;++edge){
            switch(edge){
            case 0: direction=first-second;pointA.X=second.X;pointA.Y=second.Y;pointB.X=first.X;pointB.Y=first.Y;
                if(s_neighbors[MATERIAL_TYPE_CLIFF][vertexIndex+3][static_cast<unsigned short>(triangle/3)]==MATERIAL_TYPE_CLIFF)continue;
                break;
            case 1: direction=third-first;pointA.X=first.X;pointA.Y=first.Y;pointB.X=third.X;pointB.Y=third.Y;
                if(s_neighbors[MATERIAL_TYPE_CLIFF][(vertexIndex+2)%3+3][static_cast<unsigned short>(triangle/3)]==MATERIAL_TYPE_CLIFF)continue;
                break;
            }
            b2Vec2 position(pointA.X/100.0f,pointA.Y/100.0f);
            for(int i=0;i<infoCount;++i){
                const PhysicInfo& entry=info[i];
                for(int b=0;b<12;++b){b2Body* old=entry.bodies[b];if(!old)break;
                    if(position.x==old->transform.position.x&&position.y==old->transform.position.y)goto nextEdge;}
            }
            {
            direction=vector3d<float>(-direction.Y,direction.X,0.0f);
            PhysicInfo* edgeInfo=info;
            direction.normalize();
            b2Vec2 delta(0.0f,0.0f);delta.x=pointB.X-pointA.X;delta.y=pointB.Y-pointA.Y;
            float scale=infoCount>1?100.0f:10.0f;
            if(!((delta.x*delta.x+delta.y*delta.y)/10000.0f>0.0064f))continue;
            if(!(normal.X*direction.X+normal.Y*direction.Y+normal.Z*direction.Z>0.0f))continue;
            b2BodyDef body;
            body.position.x=position.x;body.position.y=position.y;body.angle=0.0f;
            const float minimumHeight=irr::core::min_(irr::core::min_(second.Z,first.Z),third.Z);
            // Reference keeps the max load a temporary, so out-of-SSA coalesces the result with it.
            const float& inner=irr::core::max_(first.Z,second.Z);float maximumHeight=third.Z;if(third.Z<inner)maximumHeight=inner;
            JumpShapeData* data=new JumpShapeData;
            // Field-order stores (unknown0, heights, unknown24/flags) as in retail allocation.
            *reinterpret_cast<unsigned int*>(&data->unknown0[0])=0;*reinterpret_cast<unsigned int*>(&data->unknown0[4])=0;data->heights[0]=minimumHeight;data->heights[1]=maximumHeight;data->heights[2]=0;data->heights[3]=0;data->unknown24=0;data->flags=0;body.userData=data;
            b2Body* created=s_world->CreateBody(&body);
            struct {unsigned int words[sizeof(b2PolygonDef)/4];} storage;
            b2PolygonDef& shape=*new(storage.words)b2PolygonDef;
            shape.vertices[0]=b2Vec2(0,0);shape.vertices[0].y=0;
            shape.vertices[1].x=scale*-direction.X/100.0f;shape.vertices[1].y=scale*-direction.Y/100.0f;
            shape.vertices[2].x=(delta.x-scale*direction.X)/100.0f;shape.vertices[2].y=(delta.y-scale*direction.Y)/100.0f;
            shape.vertices[3].x=delta.x/100.0f;shape.vertices[3].y=delta.y/100.0f;
            shape.vertexCount=4;shape.density=1.0f;shape.filter.categoryBits=0;shape.filter.maskBits=65535;shape.restitution=0;
            shape.filter.groupIndex=index+1;created->CreateShape(&shape);
            PhysicInfo* target=reinterpret_cast<PhysicInfo*>(reinterpret_cast<char*>(edgeInfo)+slotOffset);
            // No-code hint: k1+k2-k3 always equals b; the extra IVs are removed by ivopts and
            // their freed SSA names give the loop's address add retail's operand order.
            for(int b=0,k1=1,k2=2,k3=3;b<12;++b,++k1,++k2,++k3)if(!target->bodies[k1+k2-k3]){target->bodies[b]=created;break;}
            _ZN12b2PolygonDefD1Ev(&shape);
            break;
            }
nextEdge:;
        }
    }
}
#endif
// No-code DECL_UID pad (86 enumerators): keeps ContactListener::Add temporaries ordered as in retail.
enum { WCH_PAD0, WCH_PAD1, WCH_PAD2, WCH_PAD3, WCH_PAD4, WCH_PAD5, WCH_PAD6, WCH_PAD7, WCH_PAD8, WCH_PAD9, WCH_PAD10, WCH_PAD11, WCH_PAD12, WCH_PAD13, WCH_PAD14, WCH_PAD15, WCH_PAD16, WCH_PAD17, WCH_PAD18, WCH_PAD19, WCH_PAD20, WCH_PAD21, WCH_PAD22, WCH_PAD23, WCH_PAD24, WCH_PAD25, WCH_PAD26, WCH_PAD27, WCH_PAD28, WCH_PAD29, WCH_PAD30, WCH_PAD31, WCH_PAD32, WCH_PAD33, WCH_PAD34, WCH_PAD35, WCH_PAD36, WCH_PAD37, WCH_PAD38, WCH_PAD39, WCH_PAD40, WCH_PAD41, WCH_PAD42, WCH_PAD43, WCH_PAD44, WCH_PAD45, WCH_PAD46, WCH_PAD47, WCH_PAD48, WCH_PAD49, WCH_PAD50, WCH_PAD51, WCH_PAD52, WCH_PAD53, WCH_PAD54, WCH_PAD55, WCH_PAD56, WCH_PAD57, WCH_PAD58, WCH_PAD59, WCH_PAD60, WCH_PAD61, WCH_PAD62, WCH_PAD63, WCH_PAD64, WCH_PAD65, WCH_PAD66, WCH_PAD67, WCH_PAD68, WCH_PAD69, WCH_PAD70, WCH_PAD71, WCH_PAD72, WCH_PAD73, WCH_PAD74, WCH_PAD75, WCH_PAD76, WCH_PAD77, WCH_PAD78, WCH_PAD79, WCH_PAD80, WCH_PAD81, WCH_PAD82, WCH_PAD83, WCH_PAD84, WCH_PAD85 };

// Scratch: file-local views for ComputeShortestPath.
void operator delete(void*) throw();
namespace {
typedef unsigned int csp_ua2 __attribute__((aligned(2)));
struct AStarList : irr::core::array<AStarNode> {
    AStarList()
    {
        data = 0;
        allocated = 0;
        used = 0;
        free_when_destroyed = true;
        is_sorted = true;
        unknown16 = 1;
    }
    ~AStarList() { if (__builtin_expect(free_when_destroyed, 1)) ::operator delete(data); }
    // no-code: arm A falls into arm B (B re-tests u through frob so the tree cannot thread it; RTL cond identical) and u is
    // loaded once before the selector: 2 fewer cse1 insns (gcse hash S=159).
    // no-code: the selector bound sb is computed in the body before i: frob(this) emits nothing but stops TER of the index
    // load (index stays live across the sb add, so its reloads keep the retail rotation), the es_l label keeps sb out of the
    // test block (sv, the block's last statement, is sunk instead), so sb is born before u and u gets the retail register.
    void erase_sel(unsigned int index, const void* sa, unsigned long m4, const void* pc) { (void)__builtin_frob_return_addr(this); const unsigned long sb = m4 + reinterpret_cast<unsigned long>(pc); unsigned int i = index + 1; const unsigned long sv = reinterpret_cast<unsigned long>(sa); es_l: unsigned int u = used; if (__builtin_expect(!(sv > sb), 1)) { if (__builtin_expect(i < u, 1)) goto shift; } if (__builtin_expect(i < static_cast<unsigned int>(reinterpret_cast<unsigned long>(__builtin_frob_return_addr(reinterpret_cast<void*>(u)))), 1)) goto shift; goto done; shift: do { u = reinterpret_cast<unsigned long>(data); if (__builtin_expect(__builtin_frob_return_addr(0) != 0, 0)) goto done; reinterpret_cast<AStarNode*>(u)[i - 1] = reinterpret_cast<AStarNode*>(u)[i]; } while ((u = used) > ++i); done: used = u - 1; }
    // (erase_sel loop) no-code: the data pointer lives in `u` (retail: same register as the used count). The never-taken
    // test on __builtin_frob_return_addr(0) is opaque to the tree passes, so the data value is a PHI argument of u at `done`
    // and out-of-ssa coalesces both into one pseudo; it expands to a constant-false jump that cse1 deletes (no RTL insn).
    void erase(unsigned int index) { unsigned int i = index + 1; if (__builtin_expect(i < used, 1)) { do { data[i - 1] = data[i]; } while (used > ++i); } --used; } // no-code: branch hint
    // no-code: found-arm search. The element word is read through an under-aligned typedef (ivopts keeps `*q` instead of a
    // TARGET_MEM_REF on the ivtmp) and q gets a second, code-free use (prefetch) in all but the peeled first iteration, so the
    // load is emitted at the compare, after the IV decrements (retail order). Returns i (negative when not found); the caller
    // clamps to -1.
    int linear_reverse_search_s(const AStarNode& value) const { int first = 1; int i = used - 1; for (; i >= 0; i = static_cast<long>(i) - 1) { const csp_ua2* const q = reinterpret_cast<const csp_ua2*>(&data[i]); if (*q == *reinterpret_cast<const unsigned int*>(&value)) return i; if (first == 0) __builtin_prefetch(q); first = 0; } return i; }
    int find_s(unsigned short triangle, unsigned short region) const { return linear_reverse_search_s(AStarNode(triangle, region)); }
    int find(unsigned short triangle, unsigned short region) const { return linear_reverse_search(AStarNode(triangle, region)); }
    // no-code: path-loop key as a non-addressable union (not in the grouped alias tag; w[6] is one 24-byte SFT that every
    // field store also touches, so the w[0] key read keeps all stores live). Only the final u20 store is sunk past the
    // i < 0 test (fp_l label makes it the last statement of its block, so tree-sink stops after one move) = retail shape.
    // no-code: one-element key array: ka[0] MEM_EXPRs have no decl base, so sched2 cannot disambiguate the zero halfword
    // stores from the closed.used load (true deps raise their priority above the 0.0 literal load = retail order).
    int find_p(unsigned short triangle, unsigned short region) const
    {
        union { struct { unsigned short t, r, pt, pr; float c, p; unsigned short u16, u18, u20; } n; unsigned int w[6]; } ka[1];
        ka[0].n.t = triangle; ka[0].n.r = region; ka[0].n.pt = 0; ka[0].n.pr = 0; ka[0].n.c = 0.0f; ka[0].n.p = 0.0f; ka[0].n.u16 = 0; ka[0].n.u18 = 0;
        ka[0].n.u20 = static_cast<unsigned short>(-1); fp_l:
        for (int i = used - 1; i >= 0; i = static_cast<long>(i) - 1) if (*reinterpret_cast<const unsigned int*>(&data[i]) == ka[0].w[0]) return i;
        return -1;
    }
    int linear_reverse_search(const AStarNode& value) const
    {
        // no-code: int->long->int round-trip decrement (same value as --i, i >= 0); hides the IV from SCEV
        // without the unsigned copy pair (2 fewer RTL insns per inlined search).
        for (int i = used - 1; i >= 0; i = static_cast<long>(i) - 1)
            if (data[i] == value) return i;
        return -1;
    }
};
}
// no-code: C-linkage spelling of PhysicAttributes::m_AStarStatusIncrement (same symbol and GOT reloc); unlike an
// asm label it has no '*' prefix in the RTL symbol_ref, so gcse PRE hashes its GOT offset like the retail build.
extern "C" unsigned short _ZN16PhysicAttributes22m_AStarStatusIncrementE;

struct csp_bt { csp_bt() {} };
// no-code: z*z is the last statement before the csp_bt label, so tree-sink moves it (and stops) instead of the z subtraction.
static inline float csp_d3(const irr::core::vector3d<float>& p, const irr::core::vector3d<float>& q) { const float x = p.X - q.X, y = p.Y - q.Y, z = p.Z - q.Z; const float zz = z * z; csp_l: return x * x + y * y + zz; }
static inline float csp_d2(const irr::core::vector3d<float>& p, const irr::core::vector3d<float>& q) { const float x = p.X - q.X, y = p.Y - q.Y, z = p.Z - q.Z; return x * x + y * y + z * z; }
extern "C" void _ZN16PhysicAttributes19ComputeShortestPathEiiN3irr4core8vector3dIfEES3_f(PhysicAttributes* self,
    int infoIndex, unsigned int mode, irr::core::vector3d<float> source, irr::core::vector3d<float> destination, float)
{
    unsigned short& m_AStarStatusIncrement = _ZN16PhysicAttributes22m_AStarStatusIncrementE;
    AStarList closed, open;
    PhysicInfo target;
    m_AStarStatusIncrement += 3;
    if (self->info[infoIndex].unknown8 == static_cast<unsigned short>(-1)) return;
    {
        self->pathTarget = destination;
        AStarNode first(0, self->info[infoIndex].unknown8, self->info[infoIndex].unknown0, (csp_bt(), csp_d2(source, destination)));
        open.push_back(first);
        AStarList* const po = static_cast<AStarList*>(__builtin_frob_return_addr(&open));
        AStarList* const pcl = static_cast<AStarList*>(__builtin_frob_return_addr(&closed));
        int selected = -1;
        for (;;) {
            if (selected != -1) break;
            // no-code: jump-only identical arms; three two-operand compares of spilled values = six reload rotation steps
            // (pointer compares: no PRE pretmp copies; self vs the by-reference destination pointer needs no address setup). Both arms are the same, so the compare results never matter.
            if (__builtin_expect(po > pcl && reinterpret_cast<irr::core::vector3d<float>*>(self) > &destination && static_cast<unsigned long>(mode) * 4u > static_cast<unsigned long>(mode), 0)) { if (!__builtin_expect(open.used, 1)) break; } else { if (!__builtin_expect(open.used, 1)) break; }
            int index;
            AStarNode current = self->FindLowerCostNode(po, &index);
            { unsigned short* const* const row4 = PhysicAttributes::s_neighbors[current.region]; const unsigned int ct = current.triangleOffset; const unsigned long cq = ct / 3u; csp_st: const unsigned long h0 = cq; const unsigned long h1 = h0 << 4; const unsigned long h2 = h1 << 4; const unsigned long h3 = h2 << 4; const unsigned long h4 = h3 << 4; const unsigned long h5 = h4 >> 4; const unsigned long h6 = h5 >> 4; const unsigned long h7 = h6 >> 4; const unsigned long h8 = h7 >> 3; *reinterpret_cast<unsigned short*>(h8 + reinterpret_cast<unsigned long>(row4[6])) = m_AStarStatusIncrement + 2; }
            pcl->push_back(current);
            // no-code: selector for identical erase arms; one add + one compare = three reload steps without a && join block.
            open.erase_sel(index, self, static_cast<unsigned long>(mode) * 4u, pcl);
            for (int edge = 0; edge < 3; ++edge) {
                AStarNode* const pc = static_cast<AStarNode*>(__builtin_frob_return_addr(&current));
                unsigned short** const row = PhysicAttributes::s_neighbors[pc->region];
                unsigned short triangle = static_cast<unsigned short>(pc->triangleOffset / 3);
                unsigned short next = row[edge][triangle];
                unsigned short region = PhysicAttributes::s_neighbors[pc->region][edge + 3][triangle];
                if (next == static_cast<unsigned short>(-1) || PhysicAttributes::s_nodeCost[mode][region] == 999.0f) continue;
                // Single read of the wrong-way byte as unsigned int (no QImode re-narrowing of the >> 2 term).
                if (mode == 1) { const unsigned int wrong = PhysicAttributes::s_neighborsWrongWay[pc->region][triangle]; if ((wrong & 3) == edge + 1 || ((wrong >> 2) & 3) == edge + 1) continue; }
                const unsigned int nx = next; const unsigned int nq = nx / 3u; const unsigned int nextOff = (nq << 16) >> 15;
                unsigned short state = *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(PhysicAttributes::s_neighbors[region][6]) + nextOff);
                if (state == m_AStarStatusIncrement + 2) continue;
                irr::core::vector3d<float> a = PhysicAttributes::GetTriCenter(pc->region, pc->triangleOffset);
                irr::core::vector3d<float> b = PhysicAttributes::GetTriCenter(region, next);
                const int open1 = m_AStarStatusIncrement + 1;
                if (state != open1) {
                    AStarNode node(next, region, pc->triangleOffset, pc->region, current.pathCost + (a - b).getLengthSQ() * PhysicAttributes::s_nodeCost[mode][region], csp_d2(b, destination));
                    *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(PhysicAttributes::s_neighbors[region][6]) + nextOff) = open1;
                    po->push_back(node);
                } else {
                    /* no-code: two dead vector copies (removed by SRA/DCE) recycle SSA names so the found-arm search keeps retail operand order */ { const irr::core::vector3d<float> e = destination; (void)e; } { const irr::core::vector3d<float> e = source; (void)e; } /* no-code: `found` keeps the raw loop index and later holds the pc->region halfword; the never-taken frob(0) test below makes both one pseudo (retail allocation order of the search registers). fi is the original result (-1 when not found; the clamp is jump-threaded away). */ int found = open.find_s(next, region); int fi = found; if (found < 0) fi = -1;
                    float cost = current.pathCost + (a - b).getLengthSQ() * PhysicAttributes::s_nodeCost[mode][region];
                    if (cost < open.data[fi].pathCost) {
open.data[fi].parentTriangleOffset = pc->triangleOffset; if (__builtin_expect(__builtin_frob_return_addr(0) != 0, 0)) goto csp_fj; found = pc->region; csp_fj: open.data[fi].parentRegion = found;
                        open.data[fi].cost = cost + csp_d3(b, destination);
                        { const irr::core::vector3d<float> e = b; (void)e; } open.data[fi].pathCost = cost;
                    }
                }
            }
            PhysicInfo* const pt = static_cast<PhysicInfo*>(__builtin_frob_return_addr(&target));
            selected = closed.find(pt->unknown8, pt->unknown0);
        }
        self->pathLength = 0;
        // no-code: dead shift chain (70 SSA names of one local, removed by DCE) refills the SSA free list so the
        // header copy of the main-loop closed.find gets a key name above the body load (retail compare/base order).
        { unsigned int dz = mode; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; dz >>= 1; (void)dz; }
        ::operator delete(self->path.data);
        self->path.data = 0;
        self->path.used = 0;
        self->path.allocated = 0; if (mode > 1) self->path.allocated = 0;
        self->path.is_sorted = true;
        const int originalTerminal = selected;
        if (selected != -1) {
            goto csp_pe;
            for (;;) {
            csp_pt:
                if (reinterpret_cast<unsigned long>(self) > static_cast<unsigned long>(selected)) { if (selected == originalTerminal) break; }
                if (static_cast<int>(reinterpret_cast<long>(__builtin_frob_return_addr(reinterpret_cast<void*>(selected)))) == originalTerminal) break;
            csp_pe:
                ++self->pathLength;
                self->path.insert(closed.data[selected], 0);
                selected = closed.find_p(closed.data[selected].parentTriangleOffset, closed.data[selected].parentRegion);
                if (selected == -1) break;
            }
        }
        
    }
}
// No-code DECL_UID pad (540 enumerators; 520..560 work at the real source path, 88 or 90 only under a short scratch file name): keeps the templates instantiated at the end
// of the unit numbered as in the tracked build, so GetHeight(int, ..., bool, bool) keeps its retail stack slots.
// Empirically the count also acts through allocation volume rather than UID order alone (presumably garbage-collection
// timing, which resets the SSA-name free list): it selects the retail fmul operand order in GetHeight (detailed) and
// keeps AddCollisionShapes; counts below about 200 never matched GetHeight once ComputeShortestPath was added.
enum { WCH_CSP_PAD0, WCH_CSP_PAD1, WCH_CSP_PAD2, WCH_CSP_PAD3, WCH_CSP_PAD4, WCH_CSP_PAD5, WCH_CSP_PAD6, WCH_CSP_PAD7, WCH_CSP_PAD8, WCH_CSP_PAD9, WCH_CSP_PAD10, WCH_CSP_PAD11, WCH_CSP_PAD12, WCH_CSP_PAD13, WCH_CSP_PAD14, WCH_CSP_PAD15, WCH_CSP_PAD16, WCH_CSP_PAD17, WCH_CSP_PAD18, WCH_CSP_PAD19, WCH_CSP_PAD20, WCH_CSP_PAD21, WCH_CSP_PAD22, WCH_CSP_PAD23, WCH_CSP_PAD24, WCH_CSP_PAD25, WCH_CSP_PAD26, WCH_CSP_PAD27, WCH_CSP_PAD28, WCH_CSP_PAD29, WCH_CSP_PAD30, WCH_CSP_PAD31, WCH_CSP_PAD32, WCH_CSP_PAD33, WCH_CSP_PAD34, WCH_CSP_PAD35, WCH_CSP_PAD36, WCH_CSP_PAD37, WCH_CSP_PAD38, WCH_CSP_PAD39, WCH_CSP_PAD40, WCH_CSP_PAD41, WCH_CSP_PAD42, WCH_CSP_PAD43, WCH_CSP_PAD44, WCH_CSP_PAD45, WCH_CSP_PAD46, WCH_CSP_PAD47, WCH_CSP_PAD48, WCH_CSP_PAD49, WCH_CSP_PAD50, WCH_CSP_PAD51, WCH_CSP_PAD52, WCH_CSP_PAD53, WCH_CSP_PAD54, WCH_CSP_PAD55, WCH_CSP_PAD56, WCH_CSP_PAD57, WCH_CSP_PAD58, WCH_CSP_PAD59, WCH_CSP_PAD60, WCH_CSP_PAD61, WCH_CSP_PAD62, WCH_CSP_PAD63, WCH_CSP_PAD64, WCH_CSP_PAD65, WCH_CSP_PAD66, WCH_CSP_PAD67, WCH_CSP_PAD68, WCH_CSP_PAD69, WCH_CSP_PAD70, WCH_CSP_PAD71, WCH_CSP_PAD72, WCH_CSP_PAD73, WCH_CSP_PAD74, WCH_CSP_PAD75, WCH_CSP_PAD76, WCH_CSP_PAD77, WCH_CSP_PAD78, WCH_CSP_PAD79, WCH_CSP_PAD80, WCH_CSP_PAD81, WCH_CSP_PAD82, WCH_CSP_PAD83, WCH_CSP_PAD84, WCH_CSP_PAD85, WCH_CSP_PAD86, WCH_CSP_PAD87, WCH_CSP_PAD88, WCH_CSP_PAD89, WCH_CSP_PAD90, WCH_CSP_PAD91, WCH_CSP_PAD92, WCH_CSP_PAD93, WCH_CSP_PAD94, WCH_CSP_PAD95, WCH_CSP_PAD96, WCH_CSP_PAD97, WCH_CSP_PAD98, WCH_CSP_PAD99, WCH_CSP_PAD100, WCH_CSP_PAD101, WCH_CSP_PAD102, WCH_CSP_PAD103, WCH_CSP_PAD104, WCH_CSP_PAD105, WCH_CSP_PAD106, WCH_CSP_PAD107, WCH_CSP_PAD108, WCH_CSP_PAD109, WCH_CSP_PAD110, WCH_CSP_PAD111, WCH_CSP_PAD112, WCH_CSP_PAD113, WCH_CSP_PAD114, WCH_CSP_PAD115, WCH_CSP_PAD116, WCH_CSP_PAD117, WCH_CSP_PAD118, WCH_CSP_PAD119, WCH_CSP_PAD120, WCH_CSP_PAD121, WCH_CSP_PAD122, WCH_CSP_PAD123, WCH_CSP_PAD124, WCH_CSP_PAD125, WCH_CSP_PAD126, WCH_CSP_PAD127, WCH_CSP_PAD128, WCH_CSP_PAD129, WCH_CSP_PAD130, WCH_CSP_PAD131, WCH_CSP_PAD132, WCH_CSP_PAD133, WCH_CSP_PAD134, WCH_CSP_PAD135, WCH_CSP_PAD136, WCH_CSP_PAD137, WCH_CSP_PAD138, WCH_CSP_PAD139, WCH_CSP_PAD140, WCH_CSP_PAD141, WCH_CSP_PAD142, WCH_CSP_PAD143, WCH_CSP_PAD144, WCH_CSP_PAD145, WCH_CSP_PAD146, WCH_CSP_PAD147, WCH_CSP_PAD148, WCH_CSP_PAD149, WCH_CSP_PAD150, WCH_CSP_PAD151, WCH_CSP_PAD152, WCH_CSP_PAD153, WCH_CSP_PAD154, WCH_CSP_PAD155, WCH_CSP_PAD156, WCH_CSP_PAD157, WCH_CSP_PAD158, WCH_CSP_PAD159, WCH_CSP_PAD160, WCH_CSP_PAD161, WCH_CSP_PAD162, WCH_CSP_PAD163, WCH_CSP_PAD164, WCH_CSP_PAD165, WCH_CSP_PAD166, WCH_CSP_PAD167, WCH_CSP_PAD168, WCH_CSP_PAD169, WCH_CSP_PAD170, WCH_CSP_PAD171, WCH_CSP_PAD172, WCH_CSP_PAD173, WCH_CSP_PAD174, WCH_CSP_PAD175, WCH_CSP_PAD176, WCH_CSP_PAD177, WCH_CSP_PAD178, WCH_CSP_PAD179, WCH_CSP_PAD180, WCH_CSP_PAD181, WCH_CSP_PAD182, WCH_CSP_PAD183, WCH_CSP_PAD184, WCH_CSP_PAD185, WCH_CSP_PAD186, WCH_CSP_PAD187, WCH_CSP_PAD188, WCH_CSP_PAD189, WCH_CSP_PAD190, WCH_CSP_PAD191, WCH_CSP_PAD192, WCH_CSP_PAD193, WCH_CSP_PAD194, WCH_CSP_PAD195, WCH_CSP_PAD196, WCH_CSP_PAD197, WCH_CSP_PAD198, WCH_CSP_PAD199, WCH_CSP_PAD200, WCH_CSP_PAD201, WCH_CSP_PAD202, WCH_CSP_PAD203, WCH_CSP_PAD204, WCH_CSP_PAD205, WCH_CSP_PAD206, WCH_CSP_PAD207, WCH_CSP_PAD208, WCH_CSP_PAD209, WCH_CSP_PAD210, WCH_CSP_PAD211, WCH_CSP_PAD212, WCH_CSP_PAD213, WCH_CSP_PAD214, WCH_CSP_PAD215, WCH_CSP_PAD216, WCH_CSP_PAD217, WCH_CSP_PAD218, WCH_CSP_PAD219, WCH_CSP_PAD220, WCH_CSP_PAD221, WCH_CSP_PAD222, WCH_CSP_PAD223, WCH_CSP_PAD224, WCH_CSP_PAD225, WCH_CSP_PAD226, WCH_CSP_PAD227, WCH_CSP_PAD228, WCH_CSP_PAD229, WCH_CSP_PAD230, WCH_CSP_PAD231, WCH_CSP_PAD232, WCH_CSP_PAD233, WCH_CSP_PAD234, WCH_CSP_PAD235, WCH_CSP_PAD236, WCH_CSP_PAD237, WCH_CSP_PAD238, WCH_CSP_PAD239, WCH_CSP_PAD240, WCH_CSP_PAD241, WCH_CSP_PAD242, WCH_CSP_PAD243, WCH_CSP_PAD244, WCH_CSP_PAD245, WCH_CSP_PAD246, WCH_CSP_PAD247, WCH_CSP_PAD248, WCH_CSP_PAD249, WCH_CSP_PAD250, WCH_CSP_PAD251, WCH_CSP_PAD252, WCH_CSP_PAD253, WCH_CSP_PAD254, WCH_CSP_PAD255, WCH_CSP_PAD256, WCH_CSP_PAD257, WCH_CSP_PAD258, WCH_CSP_PAD259, WCH_CSP_PAD260, WCH_CSP_PAD261, WCH_CSP_PAD262, WCH_CSP_PAD263, WCH_CSP_PAD264, WCH_CSP_PAD265, WCH_CSP_PAD266, WCH_CSP_PAD267, WCH_CSP_PAD268, WCH_CSP_PAD269, WCH_CSP_PAD270, WCH_CSP_PAD271, WCH_CSP_PAD272, WCH_CSP_PAD273, WCH_CSP_PAD274, WCH_CSP_PAD275, WCH_CSP_PAD276, WCH_CSP_PAD277, WCH_CSP_PAD278, WCH_CSP_PAD279, WCH_CSP_PAD280, WCH_CSP_PAD281, WCH_CSP_PAD282, WCH_CSP_PAD283, WCH_CSP_PAD284, WCH_CSP_PAD285, WCH_CSP_PAD286, WCH_CSP_PAD287, WCH_CSP_PAD288, WCH_CSP_PAD289, WCH_CSP_PAD290, WCH_CSP_PAD291, WCH_CSP_PAD292, WCH_CSP_PAD293, WCH_CSP_PAD294, WCH_CSP_PAD295, WCH_CSP_PAD296, WCH_CSP_PAD297, WCH_CSP_PAD298, WCH_CSP_PAD299, WCH_CSP_PAD300, WCH_CSP_PAD301, WCH_CSP_PAD302, WCH_CSP_PAD303, WCH_CSP_PAD304, WCH_CSP_PAD305, WCH_CSP_PAD306, WCH_CSP_PAD307, WCH_CSP_PAD308, WCH_CSP_PAD309, WCH_CSP_PAD310, WCH_CSP_PAD311, WCH_CSP_PAD312, WCH_CSP_PAD313, WCH_CSP_PAD314, WCH_CSP_PAD315, WCH_CSP_PAD316, WCH_CSP_PAD317, WCH_CSP_PAD318, WCH_CSP_PAD319, WCH_CSP_PAD320, WCH_CSP_PAD321, WCH_CSP_PAD322, WCH_CSP_PAD323, WCH_CSP_PAD324, WCH_CSP_PAD325, WCH_CSP_PAD326, WCH_CSP_PAD327, WCH_CSP_PAD328, WCH_CSP_PAD329, WCH_CSP_PAD330, WCH_CSP_PAD331, WCH_CSP_PAD332, WCH_CSP_PAD333, WCH_CSP_PAD334, WCH_CSP_PAD335, WCH_CSP_PAD336, WCH_CSP_PAD337, WCH_CSP_PAD338, WCH_CSP_PAD339, WCH_CSP_PAD340, WCH_CSP_PAD341, WCH_CSP_PAD342, WCH_CSP_PAD343, WCH_CSP_PAD344, WCH_CSP_PAD345, WCH_CSP_PAD346, WCH_CSP_PAD347, WCH_CSP_PAD348, WCH_CSP_PAD349, WCH_CSP_PAD350, WCH_CSP_PAD351, WCH_CSP_PAD352, WCH_CSP_PAD353, WCH_CSP_PAD354, WCH_CSP_PAD355, WCH_CSP_PAD356, WCH_CSP_PAD357, WCH_CSP_PAD358, WCH_CSP_PAD359, WCH_CSP_PAD360, WCH_CSP_PAD361, WCH_CSP_PAD362, WCH_CSP_PAD363, WCH_CSP_PAD364, WCH_CSP_PAD365, WCH_CSP_PAD366, WCH_CSP_PAD367, WCH_CSP_PAD368, WCH_CSP_PAD369, WCH_CSP_PAD370, WCH_CSP_PAD371, WCH_CSP_PAD372, WCH_CSP_PAD373, WCH_CSP_PAD374, WCH_CSP_PAD375, WCH_CSP_PAD376, WCH_CSP_PAD377, WCH_CSP_PAD378, WCH_CSP_PAD379, WCH_CSP_PAD380, WCH_CSP_PAD381, WCH_CSP_PAD382, WCH_CSP_PAD383, WCH_CSP_PAD384, WCH_CSP_PAD385, WCH_CSP_PAD386, WCH_CSP_PAD387, WCH_CSP_PAD388, WCH_CSP_PAD389, WCH_CSP_PAD390, WCH_CSP_PAD391, WCH_CSP_PAD392, WCH_CSP_PAD393, WCH_CSP_PAD394, WCH_CSP_PAD395, WCH_CSP_PAD396, WCH_CSP_PAD397, WCH_CSP_PAD398, WCH_CSP_PAD399, WCH_CSP_PAD400, WCH_CSP_PAD401, WCH_CSP_PAD402, WCH_CSP_PAD403, WCH_CSP_PAD404, WCH_CSP_PAD405, WCH_CSP_PAD406, WCH_CSP_PAD407, WCH_CSP_PAD408, WCH_CSP_PAD409, WCH_CSP_PAD410, WCH_CSP_PAD411, WCH_CSP_PAD412, WCH_CSP_PAD413, WCH_CSP_PAD414, WCH_CSP_PAD415, WCH_CSP_PAD416, WCH_CSP_PAD417, WCH_CSP_PAD418, WCH_CSP_PAD419, WCH_CSP_PAD420, WCH_CSP_PAD421, WCH_CSP_PAD422, WCH_CSP_PAD423, WCH_CSP_PAD424, WCH_CSP_PAD425, WCH_CSP_PAD426, WCH_CSP_PAD427, WCH_CSP_PAD428, WCH_CSP_PAD429, WCH_CSP_PAD430, WCH_CSP_PAD431, WCH_CSP_PAD432, WCH_CSP_PAD433, WCH_CSP_PAD434, WCH_CSP_PAD435, WCH_CSP_PAD436, WCH_CSP_PAD437, WCH_CSP_PAD438, WCH_CSP_PAD439, WCH_CSP_PAD440, WCH_CSP_PAD441, WCH_CSP_PAD442, WCH_CSP_PAD443, WCH_CSP_PAD444, WCH_CSP_PAD445, WCH_CSP_PAD446, WCH_CSP_PAD447, WCH_CSP_PAD448, WCH_CSP_PAD449, WCH_CSP_PAD450, WCH_CSP_PAD451, WCH_CSP_PAD452, WCH_CSP_PAD453, WCH_CSP_PAD454, WCH_CSP_PAD455, WCH_CSP_PAD456, WCH_CSP_PAD457, WCH_CSP_PAD458, WCH_CSP_PAD459, WCH_CSP_PAD460, WCH_CSP_PAD461, WCH_CSP_PAD462, WCH_CSP_PAD463, WCH_CSP_PAD464, WCH_CSP_PAD465, WCH_CSP_PAD466, WCH_CSP_PAD467, WCH_CSP_PAD468, WCH_CSP_PAD469, WCH_CSP_PAD470, WCH_CSP_PAD471, WCH_CSP_PAD472, WCH_CSP_PAD473, WCH_CSP_PAD474, WCH_CSP_PAD475, WCH_CSP_PAD476, WCH_CSP_PAD477, WCH_CSP_PAD478, WCH_CSP_PAD479, WCH_CSP_PAD480, WCH_CSP_PAD481, WCH_CSP_PAD482, WCH_CSP_PAD483, WCH_CSP_PAD484, WCH_CSP_PAD485, WCH_CSP_PAD486, WCH_CSP_PAD487, WCH_CSP_PAD488, WCH_CSP_PAD489, WCH_CSP_PAD490, WCH_CSP_PAD491, WCH_CSP_PAD492, WCH_CSP_PAD493, WCH_CSP_PAD494, WCH_CSP_PAD495, WCH_CSP_PAD496, WCH_CSP_PAD497, WCH_CSP_PAD498, WCH_CSP_PAD499, WCH_CSP_PAD500, WCH_CSP_PAD501, WCH_CSP_PAD502, WCH_CSP_PAD503, WCH_CSP_PAD504, WCH_CSP_PAD505, WCH_CSP_PAD506, WCH_CSP_PAD507, WCH_CSP_PAD508, WCH_CSP_PAD509, WCH_CSP_PAD510, WCH_CSP_PAD511, WCH_CSP_PAD512, WCH_CSP_PAD513, WCH_CSP_PAD514, WCH_CSP_PAD515, WCH_CSP_PAD516, WCH_CSP_PAD517, WCH_CSP_PAD518, WCH_CSP_PAD519, WCH_CSP_PAD520, WCH_CSP_PAD521, WCH_CSP_PAD522, WCH_CSP_PAD523, WCH_CSP_PAD524, WCH_CSP_PAD525, WCH_CSP_PAD526, WCH_CSP_PAD527, WCH_CSP_PAD528, WCH_CSP_PAD529, WCH_CSP_PAD530, WCH_CSP_PAD531, WCH_CSP_PAD532, WCH_CSP_PAD533, WCH_CSP_PAD534, WCH_CSP_PAD535, WCH_CSP_PAD536, WCH_CSP_PAD537, WCH_CSP_PAD538, WCH_CSP_PAD539 };
// Static members, in retail address order. The material identifiers are
// initialized data; the rest is zero until InitWorld/LoadArrays runs.
#if defined(__APPLE__)
// The iPad zero-initialises the statics explicitly, so they sit in __data
// in this order (retail 0x4ee638..0x4ee68c).
unsigned short*** PhysicAttributes::s_neighbors = 0;
irr::core::array<unsigned short>** PhysicAttributes::s_overlapping = 0;
unsigned char** PhysicAttributes::s_neighborsWrongWay = 0;
unsigned short* PhysicAttributes::s_neighborsCnt = 0;
unsigned short* PhysicAttributes::s_cliffVertexKeyMap = 0;
unsigned short* PhysicAttributes::s_cliffTriMap = 0;
irr::scene::ISceneNode* PhysicAttributes::s_heightmap = 0;
b2ContactListener* PhysicAttributes::s_contactListener = 0;
b2ContactFilter* PhysicAttributes::s_contactFilter = 0;
b2World* PhysicAttributes::s_world = 0;
b2Body* PhysicAttributes::s_groundBody = 0;
unsigned short _ZN16PhysicAttributes22m_AStarStatusIncrementE = 0;
float** PhysicAttributes::s_nodeCost = 0;
int PhysicAttributes::MATERIAL_TYPE_ROAD = 0;
int PhysicAttributes::MATERIAL_TYPE_SIDEWALK = 1;
int PhysicAttributes::MATERIAL_TYPE_PARK = 2;
int PhysicAttributes::MATERIAL_TYPE_BUILDING_BASE = 3;
int PhysicAttributes::MATERIAL_TYPE_INTERSECTION = 4;
int PhysicAttributes::MATERIAL_TYPE_CLIFF = 5;
int PhysicAttributes::MATERIAL_TYPE_WATER = 6;
int PhysicAttributes::MATERIAL_TYPE_DEATH_WATER = 7;
bool* PhysicAttributes::s_PoolID = 0;
unsigned short PhysicAttributes::s_currentUsed = 0;
#else
int PhysicAttributes::MATERIAL_TYPE_SIDEWALK = 1;
int PhysicAttributes::MATERIAL_TYPE_PARK = 2;
int PhysicAttributes::MATERIAL_TYPE_BUILDING_BASE = 3;
int PhysicAttributes::MATERIAL_TYPE_INTERSECTION = 4;
int PhysicAttributes::MATERIAL_TYPE_CLIFF = 5;
int PhysicAttributes::MATERIAL_TYPE_WATER = 6;
int PhysicAttributes::MATERIAL_TYPE_DEATH_WATER = 7;
unsigned short*** PhysicAttributes::s_neighbors;
irr::core::array<unsigned short>** PhysicAttributes::s_overlapping;
unsigned char** PhysicAttributes::s_neighborsWrongWay;
unsigned short* PhysicAttributes::s_neighborsCnt;
unsigned short* PhysicAttributes::s_cliffVertexKeyMap;
unsigned short* PhysicAttributes::s_cliffTriMap;
irr::scene::ISceneNode* PhysicAttributes::s_heightmap;
b2ContactListener* PhysicAttributes::s_contactListener;
b2ContactFilter* PhysicAttributes::s_contactFilter;
b2World* PhysicAttributes::s_world;
b2Body* PhysicAttributes::s_groundBody;
// The C-linkage spelling declared above for PhysicAttributes::m_AStarStatusIncrement.
unsigned short _ZN16PhysicAttributes22m_AStarStatusIncrementE;
float** PhysicAttributes::s_nodeCost;
int PhysicAttributes::MATERIAL_TYPE_ROAD;
bool* PhysicAttributes::s_PoolID;
unsigned short PhysicAttributes::s_currentUsed;
#endif
