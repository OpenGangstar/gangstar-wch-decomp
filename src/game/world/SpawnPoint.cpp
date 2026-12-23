/*
 * SpawnPoint
 *
 * Original file: SpawnPoint.cpp
 * Area:          world
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of SpawnPoint.cpp here, in the order they appear in the library.
 */

// Recovered translation-unit SDK and AI startup callbacks.
#include "../core/Sections.h"
#include "../core/LocalStartupStorage.h"
#include "../missions/WantedLevelManagerSingleton.h"
#include "../core/LocalStartupText.h"

void operator delete(void*) throw();
extern "C" {
static void __tcf_5() __attribute__((used));
}

#include "../ai/AITransitionTables.h"

extern void* __dso_handle;
extern "C" {
int __aeabi_atexit(void*, void (*)(void*), void*);
void* _ZN3irr4core6stringIcNS0_12irrAllocatorIcEEEaSIcEERS4_PKT_(void*, const char*) __attribute__((weak));
}


#include "SpawnPoint.h"
#include "GameObjectManager.h"
#include "LevelObject.h"
#include "../ai/AIManagerSingleton.h"
#include "../ai/NPC.h"
#include "../characters/PhysicAttributes.h"
#include "../characters/PlayerTest.h"
#include "../core/MemHint.h"
#include "../core/SafeDelete.h"
#include "../core/Randomizer.h"
#include "../vehicles/Vehicle.h"

// The vehicle's spawn node is observed at offset 672 in the retail layout.
struct VehicleSpawnNodeView {
#if defined(__APPLE__)
    // The iPad Vehicle keeps it at offset 696.
    unsigned char prefix[696];
#else
    unsigned char prefix[672];
#endif
    irr::scene::ISceneNode* node;
};

#if defined(__APPLE__)
// The iPad spawns more, further away.
SpawnPoint::SpawnConstants SpawnPoint::s_carSpawnCst =
    {3, 7, 500, 1000, 2000, 4000, 72893344, 4500, 100000000, 6000};
SpawnPoint::SpawnConstants SpawnPoint::s_civSpawnCst =
    {5, 8, 1000, 2000, 5000, 8000, 20250000, 2500, 36000000, 3500};
SpawnPoint::SpawnConstants SpawnPoint::s_prisonerSpawnCst =
    {16, 5, 1000, 2000, 5000, 8000, 20250000, 2500, 36000000, 3500};
SpawnPoint::SpawnConstants SpawnPoint::s_parkedCarSpawnCst =
    {11, 5, 500, 1000, 2000, 4000, 14062500, 2200, 34222500, 4500};
#else
SpawnPoint::SpawnConstants SpawnPoint::s_carSpawnCst =
    {3, 3, 500, 1000, 2000, 4000, 6250000, 3039, 32397042, 3900};
SpawnPoint::SpawnConstants SpawnPoint::s_civSpawnCst =
    {5, 3, 1000, 2000, 5000, 8000, 4000000, 1000, 9000000, 1700};
SpawnPoint::SpawnConstants SpawnPoint::s_prisonerSpawnCst =
    {16, 5, 1000, 2000, 5000, 8000, 4000000, 1000, 9000000, 1700};
SpawnPoint::SpawnConstants SpawnPoint::s_parkedCarSpawnCst =
    {11, 2, 500, 1000, 2000, 4000, 6250000, 1500, 10240000, 3000};
#endif

SpawnPoint::Center SpawnPoint::s_innerCenterCiv;
SpawnPoint::Center SpawnPoint::s_outterCenterCiv;
SpawnPoint::Center SpawnPoint::s_innerCenterCar;
SpawnPoint::Center SpawnPoint::s_outterCenterCar;
SpawnPoint::Center SpawnPoint::s_innerCenterParkedCar;
SpawnPoint::Center SpawnPoint::s_outterCenterParkedCar;

SpawnPointList SpawnPoint::s_spawnPoints;
LevelObject* SpawnPoint::s_spawnPool[SpawnPoolSize] = {0};
unsigned char SpawnPoint::s_spawnedCops = 0;
unsigned char** SpawnPoint::s_spawnMetatypes = 0;
unsigned char* SpawnPoint::s_metatypesCount = 0;
const SpawnPoint::SpawnConstants** SpawnPoint::s_metatypesSpawnCst = 0;

void SpawnPoint::add(SpawnPoint* point)
{
#if defined(__APPLE__)
    s_spawnPoints.push_back(point);
#else
    SpawnPointList::Node* node = new (irr::DefaultMemHint) SpawnPointList::Node;
    node->next = 0;
    node->previous = 0;
    node->value = point;
    ++s_spawnPoints.count;
    if (!s_spawnPoints.head)
        s_spawnPoints.head = node;
    node->previous = s_spawnPoints.tail;
    if (s_spawnPoints.tail)
        s_spawnPoints.tail->next = node;
    s_spawnPoints.tail = node;
#endif
}

SpawnPoint::~SpawnPoint() {}

void __attribute__((weak)) SpawnPoint::SetRotation(const irr::core::vector3d<float>& degrees)
{
    const float radiansPerDegree = 0.0174532925f;
    const irr::core::quaternion radians(degrees * radiansPerDegree);
    rotation.X = radians.X;
    rotation.Y = radians.Y;
    rotation.Z = radians.Z;
    rotation.W = radians.W;
}

void SpawnPoint::resetSpawnTime(int minimum, int maximum)
{
    int range = maximum - minimum;
    spawnTime = minimum + irr::os::Randomizer::rand() % range;
}

static inline const SpawnPoint::Center& selectSpawnCenter(int type,
    const SpawnPoint::Center& car, const SpawnPoint::Center& parkedCar,
    const SpawnPoint::Center& civilian)
{
    if (type == 3)
        return car;
    if (type == 11)
        return parkedCar;
    return civilian;
}

const SpawnPoint::Center& SpawnPoint::GetOutterSpawnCenter() const
{
    return selectSpawnCenter(s_metatypesSpawnCst[spawnGroup]->type,
        s_outterCenterCar, s_outterCenterParkedCar, s_outterCenterCiv);
}

const SpawnPoint::Center& SpawnPoint::GetInnerSpawnCenter() const
{
    return selectSpawnCenter(s_metatypesSpawnCst[spawnGroup]->type,
        s_innerCenterCar, s_innerCenterParkedCar, s_innerCenterCiv);
}

#if defined(__APPLE__)
// iPad metatype ids (one more metatype before each).
#define WCH_COP_METATYPE 49
#define WCH_SWAT_METATYPE 163
#else
#define WCH_COP_METATYPE 48
#define WCH_SWAT_METATYPE 161
#endif

static inline __attribute__((always_inline)) bool isCopMetatype(LevelObject* object)
{
    return object->GetMetatype() == WCH_COP_METATYPE || object->GetMetatype() == WCH_SWAT_METATYPE || object->GetMetatype() == 38;
}

void SpawnPoint::releaseSpawnObject(LevelObject* object)
{
    GameObjectManager::s_gom->RemoveGameObjectOfType(object->getSpawnType());
    for (int i = 0; i < SpawnPoolSize; ++i) {
        if (!s_spawnPool[i]) {
            s_spawnPool[i] = object;
            if (isCopMetatype(object) && s_spawnedCops)
                --s_spawnedCops;
            return;
        }
    }
}

void SpawnPoint::CreateAllSpawnInstances()
{
    GameObjectManager* manager = GameObjectManager::s_gom;
#if defined(__APPLE__)
    // The list's end node, held in a variable: retail compares against a zero
    // kept in a register. The two views share their initial member.
    union {
        struct { SpawnPointList::Node* node; } written;
        struct { SpawnPointList::Node* node; } read;
    } end;
    end.written.node = 0;
#define WCH_SPAWN_LIST_MORE(node) (end.read.node != (node))
#define WCH_SPAWN_LIKELY(test) __builtin_expect(test, 1) // frequency hint for the registers
#else
#define WCH_SPAWN_LIST_MORE(node) (node)
#define WCH_SPAWN_LIKELY(test) (test)
#endif
    int counts[SpawnPoolSize] = {0};
    for (SpawnPointList::Node* node = s_spawnPoints.head; WCH_SPAWN_LIST_MORE(node); node = node->next) {
        SpawnPoint* point = node->value;
        unsigned char group = point->spawnGroup;
        unsigned char count = s_metatypesCount[group];
        for (int i = 0; WCH_SPAWN_LIKELY(i < count); ++i) {
            int metatype = s_spawnMetatypes[group][i];
            int needed = (metatype == WCH_COP_METATYPE || metatype == WCH_SWAT_METATYPE || metatype == 38) ? 3 : 1;
            if (counts[metatype] < needed)
                counts[metatype] = needed;
        }
    }
#undef WCH_SPAWN_LIST_MORE
#undef WCH_SPAWN_LIKELY
    counts[WCH_SWAT_METATYPE] = 3;
    int slot = 0;
    for (int metatype = 0; metatype < SpawnPoolSize; ++metatype) {
        int count = counts[metatype];
#if defined(__APPLE__)
        // iPad: guarded do-while (retail tests the count once, then at the
        // bottom with !=); the slot advances by the whole count afterwards.
        if (count > 0) {
            int i = 0;
            do {
                s_spawnPool[slot + i] = manager->CreateGameObjectFromMetatype(metatype);
                s_spawnPool[slot + i]->GetMetatype();
                LevelObject* object = s_spawnPool[slot + i];
                delete[] object->unknown28;
                object->unknown28 = 0;
                s_spawnPool[slot + i]->clean();
            } while (++i != count);
            slot += count;
        }
#else
        for (int i = 0; i < count; ++i) {
            s_spawnPool[slot] = manager->CreateGameObjectFromMetatype(metatype);
            s_spawnPool[slot]->GetMetatype();
            LevelObject* object = s_spawnPool[slot];
            delete[] object->unknown28;
            object->unknown28 = 0;
            s_spawnPool[slot]->clean();
            ++slot;
        }
#endif
    }
    while (s_spawnPoints.head) {
        SpawnPointList::Node* next = s_spawnPoints.head->next;
        delete s_spawnPoints.head;
        s_spawnPoints.head = next;
    }
    s_spawnPoints.tail = 0;
    s_spawnPoints.count = 0;
}

LevelObject* SpawnPoint::getSpawnObject(int metatype)
{
    GameObjectManager* manager = GameObjectManager::s_gom;
    for (int i = 0; i < SpawnPoolSize; ++i) {
        if (s_spawnPool[i] && s_spawnPool[i]->GetMetatype() == metatype) {
            LevelObject* object = s_spawnPool[i];
            s_spawnPool[i] = 0;
            if (isCopMetatype(object))
                ++s_spawnedCops;
            if (object)
                manager->Add(object, object->unknown40);
            return object;
        }
    }
    return 0;
}

void SpawnPoint::spawn()
{
    GameObjectManager* manager = GameObjectManager::s_gom;
    int random = irr::os::Randomizer::rand();
    int metatype = s_spawnMetatypes[spawnGroup][random % s_metatypesCount[spawnGroup]];
    int spawnedCops = s_spawnedCops;
    if (spawnedCops < WantedLevelManager::getInstance()->unknown8) {
        if (random & 1) {
            PlayerTest* player = PlayerTest::GetPlayer();
            int type = s_metatypesSpawnCst[spawnGroup]->type;
            if (type == 5)
                metatype = player->contextWord == 0 ? WCH_COP_METATYPE : WCH_SWAT_METATYPE;
            else if (type == 3)
                metatype = 38;
        }
    } else if (metatype == WCH_COP_METATYPE || metatype == 38 || metatype == WCH_SWAT_METATYPE) {
        return;
    }

    LevelObject* object = getSpawnObject(metatype);
    if (!object)
        return;

    manager->AddGameObjectOfType(s_metatypesSpawnCst[spawnGroup]->type);
    object->setSpawnType(s_metatypesSpawnCst[spawnGroup]->type);
    object->OnSpawn();
    const irr::core::quaternion orientation = rotation;
    object->SetRotation(orientation);
    irr::core::vector3d<float> spawnPosition = position;
    object->SetPosition(spawnPosition);
    object->getPhysicAttributes()->Init(materialId, triangleId, object->GetPosition());
    spawnPosition.Z = object->getPhysicAttributes()->GetHeight(spawnPosition, 0, false);
    object->SetPosition(spawnPosition);

    int type = LevelObject::s_type[object->getObjectType()];
    if (type == 3) {
        Vehicle* vehicle = static_cast<Vehicle*>(object);
        VehicleSpawnNodeView* visual = reinterpret_cast<VehicleSpawnNodeView*>(vehicle);
#if defined(__APPLE__)
        // iPad tests the spawn node first.
        if (visual->node) {
            visual->node->setRotation(orientation);
            visual->node->setPosition(vehicle->GetPosition());
        }
#else
        visual->node->setRotation(orientation);
        visual->node->setPosition(vehicle->GetPosition());
#endif
        if (s_metatypesSpawnCst[spawnGroup]->type != 11) {
            vehicle->setSpeed();
            AIManager::getInstance()->addAI(vehicle, static_cast<gameloft::ai::StateID>(0));
        }
    } else if (type == 5) {
        AIManager::getInstance()->addAI(static_cast<NPC*>(object), static_cast<gameloft::ai::StateID>(0));
    }
    object->GetMetatype();
    delete[] object->unknown28;
    object->unknown28 = 0;
}

LevelObject* SpawnPoint::spawn(int metatype)
{
    PlayerTest* player = PlayerTest::GetPlayer();
    const irr::core::vector3d<float> origin = player->GetPosition();
    const irr::core::quaternion orientation = player->GetRotation();
    const unsigned short material = player->GetMatID();
    const unsigned short triangle = player->GetTriID();
    irr::core::vector3d<float> position(origin);
    GameObjectManager* manager = GameObjectManager::s_gom;
    LevelObject* object = getSpawnObject(metatype);
    if (object) {
        manager->AddGameObjectOfType(LevelObject::s_type[object->getObjectType()]);
        object->setSpawnType(LevelObject::s_type[object->getObjectType()]);
        object->OnSpawn();
        object->SetRotation(orientation);
        object->SetPosition(position);
        object->getPhysicAttributes()->Init(material, triangle, object->GetPosition());
        position.Z = object->getPhysicAttributes()->GetHeight(position, 0, false);
        object->SetPosition(position);
        object->GetMetatype();
        delete[] object->unknown28;
        object->unknown28 = 0;
    }
    return object;
}

void SpawnPoint::ClearAllSpawnInstances()
{
#if defined(__APPLE__)
    // iPad releases the pool through the out-of-line SafeDelete<LevelObject> (0x7d024).
    for (int i = 0; i < SpawnPoolSize; ++i)
        SafeDelete(s_spawnPool[i]);
#else
    for (LevelObject** slot = s_spawnPool; slot != s_spawnPool + SpawnPoolSize; ++slot) {
        delete *slot;
        *slot = 0;
    }
#endif
    if (s_spawnMetatypes) {
        for (int i = 0; i < SpawnPoolSize; ++i) {
            unsigned char*& entry = s_spawnMetatypes[i];
            delete[] entry;
            entry = 0;
        }
        delete[] s_spawnMetatypes;
    }
    s_spawnMetatypes = 0;
    delete[] s_metatypesCount;
    s_metatypesCount = 0;
    delete[] s_metatypesSpawnCst;
    s_metatypesSpawnCst = 0;
}

#if defined(__APPLE__)
// iPad's constructor leaves materialId unset.
SpawnPoint::SpawnPoint(int) {}
#else
SpawnPoint::SpawnPoint(int) : materialId(0) {}
#endif

#include "../core/CameraManager.h"
#if defined(__APPLE__)
// iPad 0x4f1a2c: the 16-byte performance profile; its second word selects the spawn density.
struct SpawnPerformanceProfile { int level; int density; unsigned char unknown8[8]; };
extern "C" SpawnPerformanceProfile unknown4f1a2c;
// Spawn distances in percent for each density.
static const int s_spawnDensityPercent[5] = { 100, 80, 60, 40, 20 };

namespace irr { namespace core {
template<class Scalar, class T>
vector3d<T> operator*(Scalar scalar, const vector3d<T>& vector) __attribute__((weak, noinline));
template<class Scalar, class T>
vector3d<T> operator*(Scalar scalar, const vector3d<T>& vector)
{
    return vector3d<T>(scalar * vector.X, scalar * vector.Y, scalar * vector.Z);
}
} }

void SpawnPoint::UpdateSpawnCenters()
{
    irr::scene::ICameraSceneNode* camera = CameraManager::getInstance()->getCamera();
    const irr::core::vector3d<float>& eye = camera->getPosition();
    const irr::core::vector3d<float> position(eye.X, eye.Y, eye.Z);
    irr::core::vector3d<float> direction = camera->getTarget() - position;
    direction.normalize();
    Vehicle* vehicle = PlayerTest::GetPlayer()->getVehicle();
    irr::core::vector3d<float> offset;
    if (vehicle) {
        if (vehicle->GetSpeed() >= 100.0f)
            offset = direction * 1000.0f;
    }
    const float densityScale = s_spawnDensityPercent[unknown4f1a2c.density] / 100.0f;
    irr::core::vector3d<float> center = position + densityScale * (direction * 4500.0f) + offset;
    s_innerCenterCar.x = center.X;
    s_innerCenterCar.y = center.Y;
    s_innerCenterCar.z = center.Z;
    center = position + densityScale * (direction * 6000.0f) + offset;
    s_outterCenterCar.x = center.X;
    s_outterCenterCar.y = center.Y;
    s_outterCenterCar.z = center.Z;
    center = position + densityScale * (direction * 2200.0f) + offset;
    s_innerCenterParkedCar.x = center.X;
    s_innerCenterParkedCar.y = center.Y;
    s_innerCenterParkedCar.z = center.Z;
    irr::core::vector3d<float> moved = position + densityScale * (direction * 4500.0f);
    // Added by component: the order of these sums sets the operand order of retail's vadds.
    center.Y = moved.Y + offset.Y;
    center.Z = moved.Z + offset.Z;
    center.X = moved.X + offset.X;
    s_outterCenterParkedCar.x = center.X;
    s_outterCenterParkedCar.y = center.Y;
    s_outterCenterParkedCar.z = center.Z;
    center = position + densityScale * (direction * 2500.0f);
    s_innerCenterCiv.x = center.X;
    s_innerCenterCiv.y = center.Y;
    s_innerCenterCiv.z = center.Z;
    center = position + densityScale * (direction * 3500.0f);
    s_outterCenterCiv.x = center.X;
    s_outterCenterCiv.y = center.Y;
    s_outterCenterCiv.z = center.Z;
    PlayerTest* player = PlayerTest::GetPlayer();
    Vehicle* current = player->getVehicle();
    float height;
    if (current)
        height = current->GetPosition().Z;
    else
        height = player->GetPosition().Z;
    s_innerCenterCar.z = height;
    s_outterCenterCar.z = height;
    s_innerCenterParkedCar.z = height;
    s_outterCenterParkedCar.z = height;
    s_innerCenterCiv.z = height;
    s_outterCenterCiv.z = height;
}
#else
void SpawnPoint::UpdateSpawnCenters()
{
    irr::scene::ICameraSceneNode* camera = CameraManager::getInstance()->getCamera();
    const irr::core::vector3d<float> position = camera->getPosition();
    irr::core::vector3d<float> direction = camera->getTarget() - position;
    direction.normalize();
    irr::core::vector3d<float> offset;
    Vehicle* vehicle = PlayerTest::GetPlayer()->getVehicle();
    if (vehicle) {
        if (vehicle->GetSpeed() >= 100.0f)
            offset = direction * 1000.0f;
    }
    irr::core::vector3d<float> center = position + direction * 3039.0f + offset;
    reinterpret_cast<irr::core::vector3d<float>&>(s_innerCenterCar) = center;
    center = position + direction * 3900.0f + offset;
    reinterpret_cast<irr::core::vector3d<float>&>(s_outterCenterCar) = center;
    center = position + direction * 1500.0f + offset;
    reinterpret_cast<irr::core::vector3d<float>&>(s_innerCenterParkedCar) = center;
    center = position + direction * 3000.0f + offset;
    reinterpret_cast<irr::core::vector3d<float>&>(s_outterCenterParkedCar) = center;
    center = position + direction * 1000.0f;
    reinterpret_cast<irr::core::vector3d<float>&>(s_innerCenterCiv) = center;
    center = position + direction * 1700.0f;
    reinterpret_cast<irr::core::vector3d<float>&>(s_outterCenterCiv) = center;
    PlayerTest* player = PlayerTest::GetPlayer();
    Vehicle* current = player->getVehicle();
    float height;
    if (current)
        height = current->GetPosition().Z;
    else
        height = player->GetPosition().Z;
    s_innerCenterCar.z = height;
    s_outterCenterCar.z = height;
    s_innerCenterParkedCar.z = height;
    s_outterCenterParkedCar.z = height;
    s_innerCenterCiv.z = height;
    s_outterCenterCiv.z = height;
}
#endif

void SpawnPoint::Update(int elapsed)
{
    if (spawnTime > 0) {
        spawnTime -= elapsed;
        return;
    }

    int minimum;
    int maximum;
#if defined(__APPLE__)
    // iPad lays the spawn branch first.
    if (canSpawn()) {
        spawn();
        const SpawnConstants& constants = *s_metatypesSpawnCst[spawnGroup];
        minimum = constants.respawnMin;
        maximum = constants.respawnMax;
    } else {
        const SpawnConstants& constants = *s_metatypesSpawnCst[spawnGroup];
        minimum = constants.retryMin;
        maximum = constants.retryMax;
    }
#else
    if (!canSpawn()) {
        const SpawnConstants& constants = *s_metatypesSpawnCst[spawnGroup];
        minimum = constants.retryMin;
        maximum = constants.retryMax;
    } else {
        spawn();
        const SpawnConstants& constants = *s_metatypesSpawnCst[spawnGroup];
        minimum = constants.respawnMin;
        maximum = constants.respawnMax;
    }
#endif
    resetSpawnTime(minimum, maximum);
}

extern "C" {
static void __tcf_6() __attribute__((used));
}
#if defined(__APPLE__)
#include "../core/IPadSdkStartup.h"
#endif
static void __static_initialization_and_destruction_0(int initialize, int priority) __attribute__((used));
static void __static_initialization_and_destruction_0(int initialize, int priority)
{
#if defined(__APPLE__)
    // iPad: the spawn centres and the list are zero already.
    WCH_IPAD_SDK_STARTUP(__tcf_5,
        __cxa_atexit(reinterpret_cast<void (*)(void*)>(__tcf_6), 0, &__dso_handle);)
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
        SpawnPoint::s_innerCenterCiv.x = 0.0f;
        SpawnPoint::s_innerCenterCiv.y = 0.0f;
        SpawnPoint::s_innerCenterCiv.z = 0.0f;
        SpawnPoint::s_outterCenterCiv.x = 0.0f;
        SpawnPoint::s_outterCenterCiv.y = 0.0f;
        SpawnPoint::s_outterCenterCiv.z = 0.0f;
        SpawnPoint::s_innerCenterCar.x = 0.0f;
        SpawnPoint::s_innerCenterCar.y = 0.0f;
        SpawnPoint::s_innerCenterCar.z = 0.0f;
        SpawnPoint::s_outterCenterCar.x = 0.0f;
        SpawnPoint::s_outterCenterCar.y = 0.0f;
        SpawnPoint::s_outterCenterCar.z = 0.0f;
        SpawnPoint::s_innerCenterParkedCar.x = 0.0f;
        SpawnPoint::s_innerCenterParkedCar.y = 0.0f;
        SpawnPoint::s_innerCenterParkedCar.z = 0.0f;
        SpawnPoint::s_outterCenterParkedCar.x = 0.0f;
        SpawnPoint::s_outterCenterParkedCar.y = 0.0f;
        SpawnPoint::s_outterCenterParkedCar.z = 0.0f;
        SpawnPoint::s_spawnPoints.head = 0;
        SpawnPoint::s_spawnPoints.tail = 0;
        SpawnPoint::s_spawnPoints.count = 0;
        __aeabi_atexit(0, reinterpret_cast<void (*)(void*)>(__tcf_6), &__dso_handle);
    }
#endif
}

extern "C" {
static void _GLOBAL__I__ZN10SpawnPoint16s_innerCenterCivE() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN10SpawnPoint16s_innerCenterCivE;
static void _GLOBAL__I__ZN10SpawnPoint16s_innerCenterCivE()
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

extern "C" {
static void __tcf_6()
{
    while (SpawnPoint::s_spawnPoints.head) {
        SpawnPointList::Node* node = SpawnPoint::s_spawnPoints.head;
        SpawnPointList::Node* next = node->next;
        ::operator delete(node);
        SpawnPoint::s_spawnPoints.head = next;
    }
    SpawnPoint::s_spawnPoints.tail = 0;
    SpawnPoint::s_spawnPoints.count = 0;
}
}

bool SpawnPoint::hasCloseNeighbors() const
{
    for (LevelObject* object=GameObjectManager::s_gom->GetFirst(0);object;object=object->next) {
        if (LevelObject::s_type[object->getObjectType()]==6)
            continue;
        if (!(object->unknown4&1))
            continue;
#if defined(__APPLE__)
        // iPad: flattened positions through the out-of-line getDistanceFromSQ, 400000 threshold.
        irr::core::vector3d<float> location=object->GetPosition();
        irr::core::vector3d<float> origin(position);
        origin.Z=0.0f;
        location.Z=0.0f;
        if (location.getDistanceFromSQ(origin)<400000.0f)
            return true;
#else
        irr::core::vector3d<float> location=object->GetPosition();
        irr::core::vector3d<float> origin(position);
        irr::core::vector3d<float> difference=location-origin;
        difference.Z=0.0f;
        if (difference.getLengthSQ()<1000000.0f)
            return true;
#endif
    }
    return false;
}
#include "ObjectData.h"
void SpawnPoint::Load(const Structs::SpawnPoint& data)
{
    position=irr::core::vector3d<float>(data.position.X,data.position.Y,data.position.Z);
    SetRotation(irr::core::vector3d<float>(data.rotation.X,data.rotation.Y,data.rotation.Z));
    materialId=data.unknown72;
    triangleId=data.unknown88;
#if !defined(__APPLE__)
    // iPad has no material id range check.
    if (materialId>59999) triangleId=materialId=0;
#endif
    if (!s_metatypesCount) {
        s_metatypesCount=new unsigned char[256];
        s_spawnMetatypes=new unsigned char*[256];
        s_metatypesSpawnCst=new const SpawnConstants*[256];
        for (unsigned index=0;index<256;++index) {
            s_metatypesCount[index]=0;
            s_spawnMetatypes[index]=0;
        }
    }
    const SpawnConstants* constants;
#if defined(__APPLE__)
    // iPad: civilian preset before the switch; blocks come out prisoner, civilian, car, parked.
    constants=&s_civSpawnCst;
    switch (data.unknown84) {
    case 3: constants=&s_carSpawnCst;break;
    case 11: constants=&s_parkedCarSpawnCst;break;
    case 16: constants=&s_prisonerSpawnCst;break;
    }
#else
    switch (data.unknown84) {
    case 11: constants=&s_parkedCarSpawnCst;break;
    case 16: constants=&s_prisonerSpawnCst;break;
    case 3: constants=&s_carSpawnCst;break;
    default: constants=&s_civSpawnCst;break;
    }
#endif
    spawnGroup=GameObjectManager::s_gom->GetMetatypeFromName(data.name);
    if (!s_metatypesCount[spawnGroup]) {
        s_metatypesCount[spawnGroup]=data.count;
        s_spawnMetatypes[spawnGroup]=new unsigned char[s_metatypesCount[spawnGroup]];
        s_metatypesSpawnCst[spawnGroup]=constants;
        for (int index=0;index<s_metatypesCount[spawnGroup];++index)
            s_spawnMetatypes[spawnGroup][index]=data.values[index];
    }
    resetSpawnTime(s_metatypesSpawnCst[spawnGroup]->retryMin,s_metatypesSpawnCst[spawnGroup]->retryMax);
    delete[] data.sceneName;
    delete[] data.name;
    delete[] data.nodeName;
    delete[] data.values;
    add(this);
}
extern "C" float fabsf(float);
struct SpawnGameObjectManagerCountView {
    unsigned char prefix[1048];
    int* typeCounts;
};

#if defined(__APPLE__)
extern "C" int abs(int);
extern "C" bool unknown4ee140;
#include "../app/Application.h"
#include "../core/VideoDriver.h"
#include "../core/IrrlichtDevice.h"

// iPad 0x7d120 (name unknown): the direction the point faces.
irr::core::vector3d<float> SpawnPoint::unknown7d120() const
{
    return rotation * irr::core::vector3d<float>(0.0f, -1.0f, 0.0f);
}

bool SpawnPoint::canSpawn() const
{
    const SpawnConstants* constants = s_metatypesSpawnCst[spawnGroup];
    const int* counts = reinterpret_cast<SpawnGameObjectManagerCountView*>(GameObjectManager::s_gom)->typeCounts;
    if (counts[constants->type] >= constants->unknown4)
        return false;
    if (counts[3] + counts[11] + counts[5] + counts[16] > 20)
        return false;
    irr::core::vector3d<float> origin(position);
    const irr::core::vector3d<float>& inner = reinterpret_cast<const irr::core::vector3d<float>&>(GetInnerSpawnCenter());
    if (abs(static_cast<int>(inner.Z - origin.Z)) >= 300.0f && !unknown4ee140)
        return false;
    const float outerDistance = reinterpret_cast<const irr::core::vector3d<float>&>(GetOutterSpawnCenter()).getDistanceFromSQ(origin);
    const float densityScale = s_spawnDensityPercent[unknown4f1a2c.density] / 100.0f;
    constants = s_metatypesSpawnCst[spawnGroup];
    const int maximumDistance = constants->unknown32;
    if (!(inner.getDistanceFromSQ(origin) >= constants->unknown24 * densityScale))
        return false;
    const float maximum = maximumDistance * densityScale;
    if (!(outerDistance <= maximum))
        return false;
    // The hint keeps the two type tests separate, as in retail.
    if (constants->type == 11 || __builtin_expect(constants->type == 3, 1)) {
        if (hasCloseNeighbors())
            return false;
        if (s_metatypesSpawnCst[spawnGroup]->type == 3) {
            int lanes = (PhysicAttributes::s_neighborsWrongWay[materialId][static_cast<unsigned short>(static_cast<unsigned int>(triangleId) / 3)] >> 6) & 3;
            if (!lanes)
                lanes = 1;
            const float distance = lanes * 20.0f;
            PlayerTest* player = PlayerTest::GetPlayer();
            LevelObject* target;
            if (player->getVehicle())
                target = player->getVehicle();
            else
                target = player;
            irr::core::vector3d<float> direction = unknown7d120().normalize() * distance;
            irr::core::vector3d<float> velocity = target->GetFront().normalize() * target->GetSpeed();
            irr::core::vector3d<float> relative = direction - velocity;
            const float alignment = relative.dotProduct(position - target->GetPosition());
            return alignment <= 0.0f;
        }
    }
    // iPad limits the primitives drawn in a frame.
    irr::video::IVideoDriver* driver = Application::GetInstance()->GetDevice()->getVideoDriver();
    typedef int (*PrimitiveCountDrawn)(irr::video::IVideoDriver*, int mode); // virtual slot 63
    return (*reinterpret_cast<PrimitiveCountDrawn* const*>(driver))[63](driver, 0) <= 8500;
}
#else
static inline irr::core::vector3d<float> spawnFacing(const irr::core::quaternion& rotation)
{
    return rotation * irr::core::vector3d<float>(0.0f, -1.0f, 0.0f);
}

bool SpawnPoint::canSpawn() const
{
    const SpawnConstants* constants = s_metatypesSpawnCst[spawnGroup];
    const int* counts = reinterpret_cast<SpawnGameObjectManagerCountView*>(GameObjectManager::s_gom)->typeCounts;
    if (counts[constants->type] >= constants->unknown4)
        return false;
    if (counts[3] + counts[11] + counts[5] + counts[16] > 5)
        return false;
    irr::core::vector3d<float> origin(position);
    if (fabsf(GetInnerSpawnCenter().z - origin.Z) >= 300.0f)
        return false;
    const Center& inner = GetInnerSpawnCenter();
    float innerDistance = irr::core::vector3d<float>(inner.x - origin.X, inner.y - origin.Y, inner.z - origin.Z).getLengthSQ();
    const Center& outer = GetOutterSpawnCenter();
    irr::core::vector3d<float> outerOffset(outer.x - origin.X, outer.y - origin.Y, outer.z - origin.Z);
    constants = s_metatypesSpawnCst[spawnGroup];
    int minimumDistance = constants->unknown24;
    int maximumDistance = constants->unknown32;
    if (innerDistance >= minimumDistance) {
        if (outerOffset.getLengthSQ() <= maximumDistance) {
            int type = constants->type;
            // Branch hint: type 11 is tested first and is the cold path.
            if (!__builtin_expect(type == 11, 0)) {
                switch (type) {
                default:
                    return true;
                case 3:
                    break;
                }
            }
            // Branch hint: crowded spawn points are the cold path.
            if (__builtin_expect(hasCloseNeighbors(), 0))
                return false;
            if (s_metatypesSpawnCst[spawnGroup]->type == 3) {
                int lanes = (PhysicAttributes::s_neighborsWrongWay[materialId][static_cast<unsigned short>(triangleId / 3)] >> 6) & 3;
                // Aggregate wrapper only shapes the scalarised distance's spill slot.
                struct { float value; } distance = { 20.0f };
                if (lanes)
                    distance.value = lanes * 20.0f;
                PlayerTest* player = PlayerTest::GetPlayer();
                LevelObject* target;
                if (player->getVehicle())
                    target = player->getVehicle();
                else
                    target = player;
                irr::core::vector3d<float> direction = spawnFacing(rotation).normalize() * distance.value;
                irr::core::vector3d<float> velocity = target->GetFront().normalize() * target->GetSpeed();
                irr::core::vector3d<float> relative = direction - velocity;
                float alignment = relative.dotProduct(position - target->GetPosition());
                return alignment <= 0.0f;
            }
            return true;
        }
    }
    return false;
}
#endif
