/*
 * Rocket
 *
 * Original file: Rocket.cpp
 * Area:          combat
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of Rocket.cpp here, in the order they appear in the library.
 */

#if defined(__APPLE__)
// iPad: retail's unit compiled its own copy of these singletons; the guard
// pointer slots after its data stay (docs/IPAD.md, "Guard slots").
#include "../app/CGameFactory.h"
#endif
#include "../core/Sections.h"
#include "Rocket.h"
#include "../core/LocalStartupStorage.h"
#include "Explosion.h"
#include "Weapon.h"
#include "../characters/PlayerTest.h"
#include "../characters/PhysicAttributes.h"
#include "../core/Physics.h"
#include "../world/ObjectData.h"
#include "../audio/SoundManager.h"
#include "../app/Application.h"
#include "../core/IrrlichtDevice.h"
#include "../vehicles/VehicleBodyShapes.h"
#include "../rendering/GS3DStuff.h"
#include "../world/GameObjectManager.h"
#if defined(__APPLE__)
#include "../core/Collada.h"
#endif

void* operator new(__SIZE_TYPE__);
void operator delete(void*) throw();
void operator delete[](void*) throw();
// The stored owner is Character's observed address, represented by the partial
// secondary-base interface. Bind its native method without inventing the full
// Character hierarchy; the implementation remains a retail import.
extern "C" void _ZN9Character16onRocketLaunchedEv(SavePositionInterface* owner);
// The factory's primary base has the native return address; import its weak
// getter without emitting an unrelated copy of its factory implementation.
extern "C" irr::collada::CColladaFactory* _ZN12CGameFactory11getInstanceEv() __attribute__((weak));

#if !defined(__APPLE__)
// Android layouts; the iPad's differ (docs/IPAD.md) and its bytes check them.
typedef char RocketExtent[sizeof(Rocket) == 120 ? 1 : -1];
typedef char RocketPhysicExtent[sizeof(PhysicAttributes) == 120 ? 1 : -1];
#else
typedef char RocketExtent[sizeof(Rocket) == 152 ? 1 : -1];
#endif

static const char rocketAttachmentUid[] WCH_SECTION(".rodata.rocket_attach_uid") = "rocket_dummy_gun-node";

// Observed inline reference count and owner-physics prefixes, not complete
// engine/Character layouts. References preserve the native non-null grab ABI.
struct RocketReferenceView { unsigned int unknown0; int references; };
struct RocketOwnerPhysicsView { unsigned char unknown0[24]; PhysicAttributes* attributes; };
// Observed body state written by the inlined sleep operation; the shared
// call-only Box2D interface keeps its existing extent and declarations.
struct RocketSleepingBodyView {
    unsigned short flags;
    unsigned char unknown2[62];
    float unknown64, unknown68, unknown72, unknown76, unknown80, unknown84;
    unsigned char unknown88[52];
    float unknown140;
};

void Rocket::debug(irr::video::IVideoDriver*)
{
}

extern "C" {
static void __tcf_3(void*) __attribute__((used));
static void __tcf_3(void*)
{
    irr::scene::quake3::LocalStringStorage& value = irr::scene::quake3::irrEmptyStringc;
    if (!value.reference && value.array && value.array != WCH_LOCAL_INLINE_BUFFER(value))
        ::operator delete(value.array);
}
// Import the existing singleton and its weak destructor without emitting a
// second factory implementation in this partial translation unit.
extern unsigned char _ZZN12CGameFactory11getInstanceEvE2gf[];
void _ZN12CGameFactoryD1Ev(void*) __attribute__((weak));
static void __tcf_1(void*) __attribute__((used));
static void __tcf_1(void*)
{
    _ZN12CGameFactoryD1Ev(_ZZN12CGameFactory11getInstanceEvE2gf);
}
}

void Rocket::Load(const Structs::Rocket& data)
{
    LevelObject::Load(data, _ZN12CGameFactory11getInstanceEv());
    delete[] unknown28;
    unknown28 = 0;
    unknown64 = data.unknown76;
    unknown68 = data.unknown80;
    unknown72 = data.unknown92;
    unknown76 = data.unknown84;
    unknown80 = data.unknown72;
    unknown84 = data.unknown88;
    unknown24 = new PhysicAttributes(1, 0);
    weapon = owner->getWeapon();
#if defined(__APPLE__)
    // iPad 1.0.0: weapon type 9 also carries a rocket, attached to the
    // collectible glow dummy; each arm has its own copy of the attach code.
    irr::scene::ISceneNode* node;
    if (weapon->getWeaponType() == 7) {
        node = weapon->projectileSceneNode()->getSceneNodeFromUID(rocketAttachmentUid);
        if (node) {
            node->addChild(sceneNode);
            ++reinterpret_cast<RocketReferenceView*>(&static_cast<irr::IReferenceCounted&>(*sceneNode))->references;
            sceneNode->setVisible(true);
            unknown24->SetPhysicInfo(*reinterpret_cast<RocketOwnerPhysicsView*>(owner)->attributes->info, 0);
        }
    } else if (weapon->getWeaponType() == 9) {
        node = weapon->projectileSceneNode()->getSceneNodeFromUID("collectible_glow_dummy-node");
        if (node) {
            node->addChild(sceneNode);
            ++reinterpret_cast<RocketReferenceView*>(&static_cast<irr::IReferenceCounted&>(*sceneNode))->references;
            sceneNode->setVisible(true);
            unknown24->SetPhysicInfo(*reinterpret_cast<RocketOwnerPhysicsView*>(owner)->attributes->info, 0);
        }
    } else {
        weapon = 0;
    }
#else
    if (weapon->getWeaponType() != 7) {
        weapon = 0;
    } else {
        irr::scene::ISceneNode* node = weapon->projectileSceneNode()->getSceneNodeFromUID(rocketAttachmentUid);
        if (node) {
            node->addChild(sceneNode);
            ++reinterpret_cast<RocketReferenceView*>(&static_cast<irr::IReferenceCounted&>(*sceneNode))->references;
            sceneNode->setVisible(true);
            unknown24->SetPhysicInfo(*reinterpret_cast<RocketOwnerPhysicsView*>(owner)->attributes->info, 0);
        }
    }
#endif
}

#if defined(__APPLE__)
// iPad 0x950a4: b2Body::PutToSleep, kept out of line among the unit's weak
// functions (Box2D's body; the shared b2Body has no such declaration).
inline void unknown950a4(RocketSleepingBodyView* state) __attribute__((noinline));
inline void unknown950a4(RocketSleepingBodyView* state)
{
    state->flags |= 8;
    state->unknown140 = 0.0f;
    state->unknown64 = 0.0f;
    state->unknown68 = 0.0f;
    state->unknown72 = 0.0f;
    state->unknown76 = 0.0f;
    state->unknown80 = 0.0f;
    state->unknown84 = 0.0f;
}

void Rocket::explode(bool drawEffect)
{
    // iPad 1.0.0: the smoke node that unknown94ea0 attached is taken off first.
    if (smokeNode) {
        sceneNode->removeChild(smokeNode);
        smokeNode->drop();
        smokeNode = 0;
    }
    unknown950a4(reinterpret_cast<RocketSleepingBodyView*>(body));
    unknown92 = true;
    SoundManager::getInstance()->unknown316fc(262, false, 0, true);
    if (drawEffect)
        Explosion::drawExplosion(GetPosition(), irr::core::vector3d<float>(unknown80, unknown80, unknown80));
    Explosion::applyExplosionDamage(this, GetPosition(), static_cast<float>(unknown68), unknown64);
}
#else
void Rocket::explode(bool drawEffect)
{
    RocketSleepingBodyView* state = reinterpret_cast<RocketSleepingBodyView*>(body);
    state->flags |= 8;
    state->unknown140 = 0.0f;
    state->unknown64 = 0.0f;
    state->unknown68 = 0.0f;
    state->unknown72 = 0.0f;
    state->unknown76 = 0.0f;
    state->unknown80 = 0.0f;
    state->unknown84 = 0.0f;
    unknown92 = true;
    SoundManager* sound = SoundManager::getInstance();
    sound->unknown140 = true;
    sound->playEx(260, 0, false, 1.0f, 0, true, 1.0f, 0);
    sound->unknown140 = false;
    if (drawEffect)
        Explosion::drawExplosion(GetPosition(), irr::core::vector3d<float>(unknown80, unknown80, unknown80));
    Explosion::applyExplosionDamage(this, GetPosition(), static_cast<float>(unknown68), unknown64);
}
#endif

Rocket::~Rocket()
{
    if (body) {
        if (body->data) {
            delete static_cast<PhysicsBodyData*>(body->data);
            body->data = 0;
        }
        PhysicAttributes::s_world->DestroyBody(body);
        body = 0;
    }
    if (unknown24) {
        delete unknown24;
        unknown24 = 0;
    }
    if (launched) {
        _ZN9Character16onRocketLaunchedEv(owner);
        unknown88 = 0;
        launched = false;
    }
}

#if defined(__APPLE__)
Rocket::Rocket(int type)
    : LevelObject(type), smokeNode(0), body(0), weapon(0), owner(PlayerTest::GetPlayer()),
      unknown88(0), unknown116(false), unknown92(false), launched(false)
{
#else
Rocket::Rocket(int type)
    : LevelObject(type), body(0), weapon(0), owner(PlayerTest::GetPlayer()),
      unknown88(0), unknown92(false), launched(false)
{
#endif
    Explosion::loadExplosion();
}

void Rocket::Update(int elapsed)
{
#if defined(__APPLE__)
    if (body) {
        float y = body->GetXForm().position.y * 100.0f;
        float x = body->GetXForm().position.x;
        float currentZ = GetPosition().Z;
        float z;
        // iPad 1.0.0: a falling rocket integrates gravity instead. The old
        // values stay on the left of both sums and the seconds are written out
        // twice: together these give retail's registers.
        if (unknown116) {
            unknown144 = unknown144 + static_cast<float>(elapsed) / 1000.0f * -980.0f;
            z = currentZ + static_cast<float>(elapsed) / 1000.0f * unknown144;
        } else {
            z = (y - unknown108.Y) / unknown96.Y * unknown96.Z + unknown108.Z;
        }
        SetPosition(irr::core::vector3d<float>(x * 100.0f, y, z));
    }
#else
    if (body) {
        float y = body->GetXForm().position.y * 100.0f;
        float z = (y - unknown108.Y) / unknown96.Y * unknown96.Z + unknown108.Z;
        SetPosition(irr::core::vector3d<float>(body->GetXForm().position.x * 100.0f, y, z));
    }
#endif
    if (launched) {
        unknown88 += elapsed;
        if (unknown88 >= unknown84) {
            _ZN9Character16onRocketLaunchedEv(owner);
            unknown88 = 0;
            launched = false;
        }
    }
    if (GetPosition().Z <= unknown24->GetHeight(GetPosition(), 0, false))
        explode(true);
    if (unknown92) {
        unknown4 |= 16;
        unknown92 = false;
    }
}

#include "../ai/AITransitionTables.h"

extern void* __dso_handle;
extern "C" {
int __aeabi_atexit(void*, void (*)(void*), void*);
void* _ZN3irr4core6stringIcNS0_12irrAllocatorIcEEEaSIcEERS4_PKT_(void*, const char*) __attribute__((weak));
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
        _ZN3irr4core6stringIcNS0_12irrAllocatorIcEEEaSIcEERS4_PKT_(&value, "");
        __aeabi_atexit(0, __tcf_3, &__dso_handle);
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
static void _GLOBAL__I__ZN6RocketC2Ei() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN6RocketC2Ei;
static void _GLOBAL__I__ZN6RocketC2Ei()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}

void Rocket::launch(irr::core::vector3d<float> direction)
{
    unknown96 = direction;
    unknown24->SetPhysicInfo(*reinterpret_cast<RocketOwnerPhysicsView*>(owner)->attributes->info, 0);
    unknown108 = GetPosition();
    launched = true;
    unknown88 = 0;
    irr::core::matrix4 transformation(sceneNode->getAbsoluteTransformation(), irr::core::matrix4::EM4CONST_COPY);
    Application::GetInstance()->GetDevice()->getSceneManager()->getRootSceneNode()->addChild(sceneNode);
    sceneNode->setRelativeTransformation(transformation);
    if (direction.getLengthSQ() == 0.0f) {
        direction = -GetRight();
    } else {
        irr::core::quaternion rotation;
        rotation.rotationFromTo(direction, irr::core::vector3d<float>(1, 0, 0));
        sceneNode->setRotation(rotation);
    }
    sceneNode->updateAbsolutePosition(false);
    sceneNode->setVisible(true);
    b2BodyDef bodyDefinition;
#if !defined(__APPLE__)
    bodyDefinition.linearDamping = 0.0f;
    bodyDefinition.angularDamping = 0.0f;
    bodyDefinition.isBullet = false;
#endif
    bodyDefinition.position = b2Vec2(GetPosition().X / 100.0f, GetPosition().Y / 100.0f);
    bodyDefinition.allowSleep = true;
    body = PhysicAttributes::s_world->CreateBody(&bodyDefinition);
    b2CircleDef circle;
    circle.radius = static_cast<float>(unknown76) / 100.0f;
    circle.density = 1.0f;
    circle.restitution = 0.0f;
    circle.friction = 0.3f;
    circle.filter.categoryBits = 2;
    circle.filter.maskBits = 0xffff;
    circle.filter.groupIndex = unknown24->getIndex() + 1;
    circle.isSensor = true;
    body->CreateShape(&circle);
    body->SetMassFromShapes();
    body->data = new PhysicsBodyData(this, GS3DStuff::FindAMesh(sceneNode));
    GameObjectManager::s_gom->Add(this, 0);
    body->linearVelocity = b2Vec2(static_cast<float>(unknown72) * direction.X, static_cast<float>(unknown72) * direction.Y);
    RocketSleepingBodyView* state = reinterpret_cast<RocketSleepingBodyView*>(body);
    state->flags &= ~8;
    state->unknown140 = 0.0f;
    unknown24->SetIsOnGround(0, false);
#if defined(__APPLE__)
    unknown116 = false;
#endif
}

#if defined(__APPLE__)
// iPad 1.0.0 (0x94ea0): the launch of weapon type 9. The longer the attack
// button was held, the higher the projectile starts to climb; it falls under
// Update's gravity and trails smoke.
void Rocket::unknown94ea0(irr::core::vector3d<float> direction)
{
    const int now = Application::GetInstance()->GetDevice()->getTimer()->getRealTime();
    float charge = static_cast<int>(now - PlayerTest::GetPlayer()->attackPressTime) / 1500.0f;
    if (charge < 0.0f)
        charge = 0.0f;
    else if (charge > 1.0f)
        charge = 1.0f;
    launch(direction);
    unknown116 = true;
    unknown72 = static_cast<int>(unknown72 * 0.5f);
    unknown144 = (charge * 0.95f + 0.05f) * 980.0f;
    sceneNode->setScale(irr::core::vector3d<float>(1, 1, 1));
    smokeNode = irr::collada::CColladaDatabase::constructScene("./p_smoke_00.bdae", _ZN12CGameFactory11getInstanceEv());
    sceneNode->addChild(smokeNode);
    smokeNode->setVisible(true);
    irr::scene::ITimelineController* timeline = (*smokeNode->getAnimators().begin())->getTimelineCtrl();
    if (timeline) {
        timeline->jumpTo(static_cast<int>((timeline->startTime + timeline->endTime) * 0.5f));
        timeline->setScale(1.0f);
        timeline->setLoop(true);
    }
    GS3DStuff::SetMaterialFlag(smokeNode, irr::video::MaterialFlag2, false);
    GS3DStuff::SetMaterialType(smokeNode, static_cast<irr::video::E_MATERIAL_TYPE>(25));
}
#endif
