#ifndef WCH_CORE_PHYSICS_BODY_DEF_H
#define WCH_CORE_PHYSICS_BODY_DEF_H

#include "Physics.h"

struct b2MassData { float mass; b2Vec2 center; float I; };
struct b2BodyDef {
#if defined(__APPLE__)
    // iPad: Box2D 2.0.1 store order; GCC keeps it weak and out of line by itself (0x2f4c0).
    // No noinline: that would keep a C1 thunk the retail callers do not use.
    b2BodyDef()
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
#else
    b2BodyDef()
    {
        massData.center.x = 0.0f;
        massData.center.y = 0.0f;
        massData.mass = 0.0f;
        massData.I = 0.0f;
        userData = 0;
        linearDamping = 0.0f;
        angularDamping = 0.0f;
        position.x = 0.0f;
        position.y = 0.0f;
        angle = 0.0f;
        allowSleep = true;
        isSleeping = false;
        fixedRotation = false;
        isBullet = false;
    }
#endif

    b2MassData massData;
    void* userData;
    b2Vec2 position;
    float angle, linearDamping, angularDamping;
    bool allowSleep, isSleeping, fixedRotation, isBullet;
};

#endif
