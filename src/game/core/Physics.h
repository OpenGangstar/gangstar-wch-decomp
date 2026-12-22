#ifndef WCH_CORE_PHYSICS_H
#define WCH_CORE_PHYSICS_H

class LevelObject;
namespace irr { namespace scene { class ISceneNode; } }

// Partial retail Box2D call interfaces and observed field prefixes only.
// b2Body and b2Shape are call-only views.
// The small vector, bounds and segment records describe the observed call ABI.
// No complete engine object layouts or additional matched symbols are asserted.
struct b2Vec2 {
    float x, y;
    b2Vec2() {}
    void SetZero() { x = 0.0f; y = 0.0f; }
    b2Vec2(float x, float y) : x(x), y(y) {}
};
struct b2MassData;
struct b2AABB { b2Vec2 lowerBound, upperBound; };
struct b2Segment { b2Vec2 p1, p2; };
struct b2XForm { b2Vec2 position; float rotation[4]; };
#if defined(__APPLE__)
// Box2D 2.0.1 b2Math.h transform helpers. The iPad keeps b2Mul(const b2XForm&,
// const b2Vec2&) weak and out of line (0x2f3ec).
struct b2Mat22 { b2Vec2 col1, col2; };
inline b2Vec2 operator+(const b2Vec2& a, const b2Vec2& b) { return b2Vec2(a.x + b.x, a.y + b.y); }
inline b2Vec2 b2Mul(const b2Mat22& A, const b2Vec2& v)
{
    return b2Vec2(A.col1.x * v.x + A.col2.x * v.y, A.col1.y * v.x + A.col2.y * v.y);
}
inline b2Vec2 b2Mul(const b2XForm& T, const b2Vec2& v) __attribute__((noinline));
inline b2Vec2 b2Mul(const b2XForm& T, const b2Vec2& v)
{
    // b2XForm's rotation[4] is Box2D's b2Mat22 R (col1, col2).
    return T.position + b2Mul(*reinterpret_cast<const b2Mat22*>(T.rotation), v);
}
#endif
#include "PhysicsFilterData.h"
struct PhysicsBodyData {
#if defined(__APPLE__)
    // iPad keeps this constructor weak and out of line (C1 0x2f550 calls C2 0x2f508).
    PhysicsBodyData(LevelObject* object, irr::scene::ISceneNode* mesh, float lower = 0, float upper = 0,
                    float value16 = 0, float value20 = 0, bool flag24 = false, bool flag25 = false) __attribute__((noinline))
        : owner(object), node(mesh), lowerHeight(lower), upperHeight(upper), unknown16(value16), unknown20(value20),
          unknown24(flag24), unknown25(flag25), unknown26(false) {}
#else
    PhysicsBodyData(LevelObject* object, irr::scene::ISceneNode* mesh) : owner(object), node(mesh), lowerHeight(0), upperHeight(0), unknown16(0), unknown20(0), unknown24(false), unknown25(false) {}
#endif
    LevelObject* owner;
    irr::scene::ISceneNode* node;
    float lowerHeight, upperHeight;
    float unknown16, unknown20;
    bool unknown24, unknown25;
#if defined(__APPLE__)
    bool unknown26;
#endif
};
class b2ShapeDef;
class b2Shape;
class b2Body {
public:
    unsigned char unknown0[4];
    b2Shape* CreateShape(b2ShapeDef*);
    void SetMassFromShapes();
    void SetMass(const b2MassData* massData);
    bool SetXForm(const b2Vec2& position, float angle);
    const b2XForm& GetXForm() const { return transform; }
    void* GetUserData() const { return data; }
    b2XForm transform;
    b2Vec2 localCenter;
    unsigned char unknown36[20];
    float angle;
    unsigned char unknown60[4];
    b2Vec2 linearVelocity;
    float angularVelocity;
    unsigned char unknown76[24];
    b2Shape* shapeList;
    unsigned char unknown104[20];
    float inertia;
    unsigned char unknown128[16];
    void* data;
};
class b2Shape {
public:
    virtual void unknown0();
    virtual int TestSegment(const b2XForm&, float*, b2Vec2*, const b2Segment&, float) const;
    unsigned char unknown4[4];
    b2Shape* next;
    b2Body* body;
    unsigned char unknown16[18];
    b2FilterData filter;
    bool isSensor;
    const b2FilterData& GetFilterData() const { return filter; }
    bool IsSensor() const { return isSensor; }
    b2Body* GetBody() { return body; }
};
class b2PolygonShape : public b2Shape {
    unsigned char unknown41[47];
public:
    b2Vec2 vertices[4];
};
class b2ContactFilter;
class b2ContactListener;
struct b2BodyDef;
class b2World {
public:
    b2World(const b2AABB& bounds, const b2Vec2& gravity, bool allowSleep);
    ~b2World();
    b2Body* CreateBody(const b2BodyDef* definition);
    void DestroyBody(b2Body* body);
    void Refilter(b2Shape* shape);
    void Step(float, int);
    int Query(const b2AABB&, b2Shape**, int);
    void SetContactListener(b2ContactListener* listener);
    void SetContactFilter(b2ContactFilter* filter);
    void SetPositionCorrection(bool enabled) { positionCorrection = enabled; }
    void SetContinuousPhysics(bool enabled) { continuousPhysics = enabled; }
private:
    // Observed allocation extent and configuration flag offsets.
    unsigned int unknown0;
    unsigned char unknown4[0x19275 - 4];
    bool positionCorrection;
    bool continuousPhysics;
};

struct b2ContactPoint;
struct b2ContactResult;
class b2ContactListener {
public:
    virtual ~b2ContactListener() {}
    virtual void Add(const b2ContactPoint*) {}
    virtual void Persist(const b2ContactPoint*) {}
    virtual void Remove(const b2ContactPoint*) {}
    virtual void Result(const b2ContactResult*) {}
};
class b2ContactFilter {
public:
    virtual ~b2ContactFilter() {}
    virtual bool ShouldCollide(b2Shape* first, b2Shape* second);
};

#endif
