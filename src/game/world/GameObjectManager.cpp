/*
 * GameObjectManager
 *
 * Original file: GameObjectManager.cpp
 * Area:          world
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of GameObjectManager.cpp here, in the order they appear in the library.
 */

#include "../core/Sections.h"
#include "GameObjectManager.h"
#include "LevelObject.h"
#include "ObjectData.h"
#include "ResStream.h"
#include "Path.h"
#include "SpawnPoint.h"
#include "../app/CGameFactory.h"
#include "../app/Application.h"
#include "../characters/NPCDespawnEvent.h"
#include "../characters/PhysicAttributes.h"
#include "../ai/NPC.h"
#include "../meta/Factions.h"
#include "../characters/PlayerTest.h"
#include "../vehicles/Vehicle.h"
#include "../combat/Weapon.h"
#include "../combat/Rocket.h"
#include "../missions/Checkpoint.h"
#include "../ui/Shop.h"
#include "../meta/Item.h"
#include "../core/SceneCamera.h"
#include "../core/EventManager.h"
#include "../core/Lock.h"
#include "../persistence/DataStream.h"
#include "../persistence/BufferStream.h"

extern "C" int strncasecmp(const char*, const char*, unsigned int);
extern "C" long lrand48();
#if defined(__APPLE__)
// The iPad calls the C library's rand(); Android's rand() is lrand48().
extern "C" int rand();
#define lrand48 rand
#endif

GameObjectManager* GameObjectManager::s_gom = 0;

// The iPad's metatype table numbers these NPC templates differently.
#if defined(__APPLE__)
#define NPC_METATYPE(android, ipad) (ipad)
#else
#define NPC_METATYPE(android, ipad) (android)
#endif

NPC* GameObjectManager::spawnNPC(int metatype, int variant, int chance)
{
    if (metatype == -1) {
        if (variant == -1)
            variant = lrand48() % 2;
        if (chance == -1)
            chance = lrand48() % 100;
        const unsigned int roll = lrand48() % 100;

        if (variant == 0) {
            if (chance <= 70) {
                if (roll < 70) metatype = NPC_METATYPE(107, 109);
                else if (roll - 70 <= 29) metatype = NPC_METATYPE(166, 168);
            } else {
                if (roll < 25) metatype = NPC_METATYPE(56, 57);
                else if (roll - 25 <= 24) metatype = NPC_METATYPE(60, 61);
                else if (roll - 50 <= 9) metatype = NPC_METATYPE(63, 64);
                else if (roll - 60 <= 9) metatype = NPC_METATYPE(64, 65);
                else if (roll - 70 <= 9) metatype = NPC_METATYPE(57, 58);
                else if (roll - 80 <= 9) metatype = NPC_METATYPE(58, 59);
                else if (roll - 90 <= 9) metatype = NPC_METATYPE(59, 60);
            }
        } else if (chance <= 70) {
            if (roll < 50) metatype = NPC_METATYPE(108, 110);
            else if (roll - 50 <= 24) metatype = NPC_METATYPE(167, 169);
            else if (roll - 75 <= 24) metatype = NPC_METATYPE(168, 170);
        } else {
            if (roll < 35) metatype = NPC_METATYPE(54, 55);
            else if (roll - 35 <= 34) metatype = NPC_METATYPE(55, 56);
            else if (roll - 70 <= 14) metatype = NPC_METATYPE(95, 97);
            else if (roll - 85 <= 14) metatype = NPC_METATYPE(96, 98);
        }
    }
    return static_cast<NPC*>(SpawnGameObject(metatype));
}

NPC* GameObjectManager::spawnNPCInVehicle(Vehicle* vehicle, int metatype, int behavior)
{
    NPC* npc = spawnNPC(metatype, behavior, -1);
    npc->OnSpawn();
    npc->initInVehicle(vehicle);
    AddGameObjectOfType(LevelObject::s_type[npc->getObjectType()]);
    return npc;
}

NPC* GameObjectManager::spawnNPC(int metatype, int behavior, irr::core::vector3d<float> position,
    unsigned short region, unsigned short surface)
{
    NPC* npc = spawnNPC(metatype, behavior, -1);
    npc->OnSpawn();
    npc->SetPosition(position);
    npc->getPhysicAttributes()->Init(region, surface, npc->GetPosition());
    position.Z = npc->getPhysicAttributes()->GetHeight(position, 0, false);
    npc->SetPosition(position);
    AddGameObjectOfType(LevelObject::s_type[npc->getObjectType()]);
    return npc;
}

void GameObjectManager::AddGameObjectOfType(int type) { ++typeCounts[type]; }
void GameObjectManager::RemoveGameObjectOfType(int type) { --typeCounts[type]; }

LevelObject* GameObjectManager::Remove(LevelObject* object)
{
    return object->objectList->Remove(object);
}

GameObjectList* GameObjectManager::getObjectList(int list)
{
    if (list == 0) return &list0;
    if (list == 2) return &list2;
    return &list1;
}

void GameObjectManager::Clear()
{
    if (s_gom) {
        list0.Clear();
        list2.Clear();
        list1.Clear();
    }
    delete this;
    s_gom = 0;
}

LevelObject* GameObjectManager::GetFirst(int list)
{
    switch (list) {
    case 0: return list0.GetFirst();
    case 1: return list1.GetFirst();
    default: return list2.GetFirst();
    }
}

void GameObjectManager::Add(LevelObject* object, int list)
{
    switch (list) {
    case 0: list0.Add(object, false); break;
    case 1: list1.Add(object, false); break;
    default: list2.Add(object, false); break;
    }
}

LevelObject* GameObjectManager::GetGameObjectByName(const char* name, bool respawnDead) const
{
    LevelObject* object = list0.GetGameObjectByName(name, true, respawnDead);
    if (object) return object;
    object = list2.GetGameObjectByName(name, true, respawnDead);
    if (object) return object;
    return list1.GetGameObjectByName(name, true, respawnDead);
}

void Structs::SVector3::Read(DataStream& stream)
{
    X = stream.ReadInt();
    Y = stream.ReadInt();
    Z = stream.ReadInt();
}

#if defined(__APPLE__)
inline
#endif
void Structs::GameObjectHeader::Read(DataStream& stream)
{
    type = stream.ReadInt();
    name = stream.ReadAndAllocateString();
}

void Structs::GameObjectBasic::Read(DataStream& stream)
{
    GameObjectHeader::Read(stream);
    flags = stream.ReadInt();
    list = stream.ReadInt();
    unknown16 = stream.ReadInt();
    highlight = stream.ReadInt();
    sceneName = stream.ReadAndAllocateString();
    nodeName = stream.ReadAndAllocateString();
    poolSize = stream.ReadInt();
    position.Read(stream);
    rotation.Read(stream);
    scale.Read(stream);
}

void Structs::Vehicle::Read(DataStream& stream)
{
    GameObjectBasic::Read(stream);
    unknown72 = stream.ReadInt();
    unknown76 = stream.ReadInt();
    unknown80 = stream.ReadInt();
    unknown84 = stream.ReadAndAllocateString();
    unknown88 = stream.ReadInt();
    unknown92 = stream.ReadInt();
    unknown96 = stream.ReadInt();
    unknown100 = stream.ReadInt();
    unknown104 = stream.ReadInt();
    unknown108 = stream.ReadAndAllocateString();
    unknown112 = float(stream.ReadInt()) * (1.0f / 65536.0f);
    unknown116 = stream.ReadAndAllocateString();
    unknown120 = float(stream.ReadInt()) * (1.0f / 65536.0f);
    unknown124 = stream.ReadInt();
    unknown128 = stream.ReadInt();
    unknown132 = stream.ReadAndAllocateString();
    unknown136 = stream.ReadInt();
    unknown140 = stream.ReadInt();
    unknown144 = stream.ReadInt();
    unknown148 = stream.ReadInt();
    unknown152 = stream.ReadInt();
    unknown156 = stream.ReadInt();
    unknown160 = stream.ReadInt();
    unknown164 = stream.ReadInt();
    unknown168 = stream.ReadInt();
    unknown172 = stream.ReadAndAllocateString();
    unknown176 = stream.ReadInt();
    unknown180 = float(stream.ReadInt()) * (1.0f / 65536.0f);
    unknown184 = float(stream.ReadInt()) * (1.0f / 65536.0f);
    unknown188 = float(stream.ReadInt()) * (1.0f / 65536.0f);
    unknown192 = float(stream.ReadInt()) * (1.0f / 65536.0f);
    unknown196 = float(stream.ReadInt()) * (1.0f / 65536.0f);
    unknown200 = float(stream.ReadInt()) * (1.0f / 65536.0f);
    unknown204 = float(stream.ReadInt()) * (1.0f / 65536.0f);
    unknown208 = float(stream.ReadInt()) * (1.0f / 65536.0f);
    unknown212 = stream.ReadInt();
    unknown216 = stream.ReadInt();
    unknown220 = stream.ReadInt();
    unknown224 = stream.ReadInt();
}

void Structs::Rocket::Read(DataStream& stream)
{
    GameObjectBasic::Read(stream);
    unknown72 = stream.ReadInt();
    unknown76 = stream.ReadInt();
    unknown80 = stream.ReadInt();
    unknown84 = stream.ReadInt();
    unknown88 = stream.ReadInt();
    unknown92 = stream.ReadInt();
}

void Structs::NPC::Read(DataStream& stream)
{
    GameObjectBasic::Read(stream);
    unknown72 = stream.ReadInt();
    unknown76 = stream.ReadInt();
    unknown80 = stream.ReadInt();
    unknown84 = stream.ReadInt();
    unknown88 = stream.ReadInt();
    unknown92 = stream.ReadInt();
    unknown96 = stream.ReadInt();
    unknown100 = stream.ReadInt();
    unknown104 = stream.ReadInt();
    unknown108 = stream.ReadInt();
    unknown112 = stream.ReadInt();
}

void Structs::Marker::Read(DataStream& stream)
{
    GameObjectBasic::Read(stream);
    unknown72 = stream.ReadInt();
    unknown76 = stream.ReadInt();
}

void Structs::Item::Read(DataStream& stream)
{
    Marker::Read(stream);
    unknown80 = stream.ReadInt();
    unknown84 = stream.ReadInt();
    unknown88 = stream.ReadInt();
}

void Structs::Weapon::Read(DataStream& stream)
{
    GameObjectBasic::Read(stream);
    ammoType = stream.ReadInt();
    clipSize = stream.ReadInt();
    cone = stream.ReadInt();
    damage = stream.ReadInt();
    dryShootFrequency = stream.ReadInt();
    muzzleName = stream.ReadAndAllocateString();
    doubleWeapon = stream.ReadBoolean();
    twoHanded = stream.ReadBoolean();
    range = stream.ReadInt();
    shootFrequency = stream.ReadInt();
    weaponType = stream.ReadInt();
}

void Structs::SceneCamera::Read(DataStream& stream)
{
    GameObjectBasic::Read(stream);
    unknown72 = stream.ReadBoolean();
    unknown76 = float(stream.ReadInt()) * (1.0f / 65536.0f);
    unknown80 = float(stream.ReadInt()) * (1.0f / 65536.0f);
    unknown84 = float(stream.ReadInt()) * (1.0f / 65536.0f);
    unknown88.Read(stream);
}

void Structs::Checkpoint::Read(DataStream& stream)
{
    Marker::Read(stream);
    unknown80 = stream.ReadInt();
    unknown84 = stream.ReadInt();
    unknown88 = stream.ReadInt();
    unknown92 = stream.ReadBoolean();
}

void Structs::SpawnPoint::Read(DataStream& stream)
{
    GameObjectBasic::Read(stream);
    unknown72 = stream.ReadInt();
    count = stream.ReadInt();
    values = new int[count];
    for (int i = 0; i < count; ++i) values[i] = stream.ReadInt();
    unknown84 = stream.ReadInt();
    unknown88 = stream.ReadInt();
}

void Structs::Path::Read(DataStream& stream)
{
    GameObjectBasic::Read(stream);
    count = stream.ReadInt();
    values = new int[count];
    for (int i = 0; i < count; ++i) values[i] = stream.ReadInt();
}

LevelObject* GameObjectManager::LoadGameObject(DataStream& stream)
{
    LevelObject* object = 0;
    int type = stream.Peek4();
    if (type == 0) {
        Structs::GameObjectBasic data;
        data.Read(stream);
        object = new LevelObject(0);
        static_cast<LevelObject*>(object)->Load(data, CGameFactory::getInstance());
        object->WarmUp();
    } else if (type == 3) {
        Structs::Car data;
        data.Read(stream);
        object = new Vehicle(3);
        static_cast<Vehicle*>(object)->Load(data);
        object->WarmUp();
    } else if (type == 4) {
        Structs::Weapon data;
        data.Read(stream);
        object = new Weapon(4);
        static_cast<Weapon*>(object)->Load(data);
        object->WarmUp();
    } else if (type == 5) {
        Structs::NPC data;
        data.Read(stream);
        object = new NPC(5);
        static_cast<NPC*>(object)->Load(data);
        object->WarmUp();
    } else if (type == 6) {
        Structs::Checkpoint data;
        data.Read(stream);
        object = new Checkpoint(6);
        static_cast<Checkpoint*>(object)->Load(data);
        object->WarmUp();
    } else if (type == 13) {
        Structs::CheckpointShop data;
        data.Read(stream);
        object = new Shop(13);
        static_cast<Shop*>(object)->Load(data);
        object->WarmUp();
    } else if (type == 7) {
        Structs::SceneCamera data;
        data.Read(stream);
        object = new SceneCamera(7);
        static_cast<SceneCamera*>(object)->Load(data);
        object->WarmUp();
    } else if (type == 10) {
        Structs::Marker data;
        data.Read(stream);
        object = new Transformation(10);
        static_cast<Transformation*>(object)->Load(data, CGameFactory::getInstance());
        object->WarmUp();
    } else if (type == 12) {
        Structs::Rocket data;
        data.Read(stream);
        object = new Rocket(12);
        static_cast<Rocket*>(object)->Load(data);
        object->WarmUp();
    } else if (type == 14) {
        Structs::Path data;
        data.Read(stream);
        object = new Path(14);
        static_cast<Path*>(object)->Load(data, CGameFactory::getInstance());
        object->WarmUp();
    } else if (type == 15) {
        Structs::Item data;
        data.Read(stream);
        object = new Item(15);
        static_cast<Item*>(object)->Load(data);
        object->WarmUp();
    } else if (type == 9) {
        Structs::SpawnPoint data;
        data.Read(stream);
        SpawnPoint* point = new SpawnPoint(9);
        point->Load(data);
    } else {
        Structs::GameObjectBasic data;
        data.Read(stream);
        object = new LevelObject(type);
        object->Load(data, CGameFactory::getInstance());
        object->WarmUp();
    }
    return object;
}

LevelObject* GameObjectManager::CreateGameObjectFromMetatype(int type)
{
    BufferStream buffer(1, metatypeSizes[type], metatypeData[type]);
    DataStream stream(buffer, DataStream::BigEndian);
    LevelObject* object = LoadGameObject(stream);
    object->objectType = type;
    return object;
}

LevelObject* GameObjectManager::SpawnGameObject(int type)
{
    LevelObject* object = CreateGameObjectFromMetatype(type);
    Add(object, object->unknown40);
    delete[] object->unknown28;
    object->unknown28 = 0;
    return object;
}

int GameObjectManager::GetMetatypeFromName(const char* name)
{
    int result = -1;
    int bestLength = 0;
    for (int i = 0; i < metatypeCount; ++i) {
        BufferStream buffer(1, metatypeSizes[i], metatypeData[i]);
        DataStream stream(buffer, DataStream::BigEndian);
        if (stream.ReadInt() != -1) {
            int length = stream.ReadInt();
            const char* candidate = buffer.GetPtr();
            if (length > bestLength && strncasecmp(name, candidate, length) == 0) {
                result = i;
                bestLength = length;
            }
        }
    }
    return result;
}

void GameObjectManager::LoadMetatypes()
{
    ResStream buffer("./metatypes.gmap", 1);
    DataStream stream(buffer, DataStream::BigEndian);
    metatypeCount = stream.ReadInt();
    metatypeData = new unsigned char*[metatypeCount];
    metatypeSizes = new int[metatypeCount];
    for (int i = 0; i < metatypeCount; ++i) {
        metatypeSizes[i] = stream.ReadInt();
        metatypeData[i] = new unsigned char[metatypeSizes[i]];
        stream.Read(metatypeData[i], metatypeSizes[i]);
    }
}

void GameObjectManager::LoadSpawnPoints(const char* filename)
{
    ResStream buffer(filename, 1);
    DataStream stream(buffer, DataStream::BigEndian);
    int count = stream.ReadInt();
    for (int i = 0; i < count; ++i) {
        int size = stream.ReadInt();
        int end = stream.Tell() + size;
        if (stream.Peek4() == 9) LoadGameObject(stream);
        if (stream.Tell() != end) stream.Seek(end, 0);
    }
}

void GameObjectManager::Load(char* filename)
{
    ResStream buffer(filename, 1);
    DataStream stream(buffer, DataStream::BigEndian);
    int count = stream.ReadInt();
    for (int i = 0; i < count; ++i) {
        int size = stream.ReadInt();
        int end = stream.Tell() + size;
        if (stream.Peek4() == 9) {
            if (stream.Tell() != end) stream.Seek(end, 0);
        } else {
            LevelObject* object = LoadGameObject(stream);
            if (stream.Tell() != end) stream.Seek(end, 0);
            if (object) {
                if ((object->unknown4 & 1) || (object->unknown4 & 2))
                    Add(object, object->unknown40);
                else
                    Add(object, 2);
            }
        }
    }
}


GameObjectManager::GameObjectManager()
    : unknown1032(0), metatypeCount(0), metatypeData(0)
{
    LoadMetatypes();
#if defined(__APPLE__)
    // The iPad counts 18 object types.
    typeCounts = new int[18];
    for (int i = 0; i < 18; ++i) typeCounts[i] = 0;
#else
    typeCounts = new int[17];
    for (int i = 0; i < 17; ++i) typeCounts[i] = 0;
#endif
}

void GameObjectManager::Setup() { s_gom = new GameObjectManager; }

LevelObject* GameObjectManager::RemoveAndDestroy(LevelObject* object)
{
    if (!object) return 0;
    RemoveGameObjectOfType(LevelObject::s_type[object->getObjectType()]);
    return object->objectList->RemoveAndDestroy(object);
}

LevelObject* GameObjectManager::despawn(LevelObject* object)
{
    if (Lock::getInstance()->target == object)
        Lock::getInstance()->setTarget(0);

#if defined(__APPLE__)
    // iPad 1.0.0 (0x3ac14): each type test is two separate branches (type 5
    // first), which the combined condition does not give.
    {
        int type = LevelObject::s_type[object->getObjectType()];
        if (type == 5) goto despawned;
        if (type == 3) {
despawned:
            EventManager* events = Application::GetInstance()->GetEventManager();
            EvNPCDespawn event(object);
            events->raise(event);
        }
    }

    if (object->getName()) {
        LevelObject* next = object->next;
        object->disable();
        return next;
    }

    object->OnDespawn();
    {
        int type = LevelObject::s_type[object->getObjectType()];
        if (type == 5) goto released;
        if (type == 3) {
released:
            SpawnPoint::releaseSpawnObject(object);
            return Remove(object);
        }
    }
    return RemoveAndDestroy(object);
#else
    int type = LevelObject::s_type[object->getObjectType()];
    if (type == 5 || type == 3) {
        EventManager* events = Application::GetInstance()->GetEventManager();
        EvNPCDespawn event(object);
        events->raise(event);
    }

    if (object->getName()) {
        LevelObject* next = object->next;
        object->disable();
        return next;
    }

    object->OnDespawn();
    type = LevelObject::s_type[object->getObjectType()];
    if (type == 5 || type == 3) {
        SpawnPoint::releaseSpawnObject(object);
        return Remove(object);
    }
    return RemoveAndDestroy(object);
#endif
}

GameObjectManager::~GameObjectManager()
{
    for (int i = 0; i < metatypeCount; ++i) delete[] metatypeData[i];
    delete[] metatypeData;
    metatypeData = 0;
    delete[] metatypeSizes;
    metatypeSizes = 0;
    delete[] typeCounts;
    typeCounts = 0;
}

// Recovered module startup family; storage remains local to this TU.
#include "../core/LocalStartupStorage.h"

#include "../core/LocalStartupText.h"
void operator delete(void*) throw();
extern "C" {
static void __tcf_4() __attribute__((used));
}

#include "../ai/AITransitionTables.h"

extern void* __dso_handle;
extern "C" {
int __aeabi_atexit(void*, void (*)(void*), void*);
void* _ZN3irr4core6stringIcNS0_12irrAllocatorIcEEEaSIcEERS4_PKT_(void*, const char*) __attribute__((weak));
}

extern "C" {
static void __tcf_4()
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
        __aeabi_atexit(0, reinterpret_cast<void (*)(void*)>(__tcf_4), &__dso_handle);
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
static void _GLOBAL__I__ZN17GameObjectManagerC2Ev() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN17GameObjectManagerC2Ev;
static void _GLOBAL__I__ZN17GameObjectManagerC2Ev()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}

LevelObject* GameObjectManager::getAttackableTarget(Character* character)
{
    LevelObject* best = 0;
    int bestDistance;
#if defined(__APPLE__)
    // iPad 1.0.0: plain loop; weapon types from 9 up are +1.
    for (LevelObject* object = s_gom->GetFirst(0); object; object = object->next) {
        if (LevelObject::s_type[object->getObjectType()] != 5)
            continue;
        if (object->isEnabled() || (object->unknown4 & 0x80)) {
            int distance = getDistanceFromAttackableTarget(character, character->getWeapon()->getRange(),
                object, character->getWeapon()->getWeaponType() != 10);
            if (distance <= -1)
                continue;
            if (!best || distance < bestDistance) {
                bestDistance = distance;
                best = object;
            }
        }
    }
#else
    LevelObject* object = s_gom->GetFirst(0);
    if (object) {
        for (; object; object = object->next) {
            if (LevelObject::s_type[object->getObjectType()] != 5)
                continue;
            if (object->isEnabled() || (object->unknown4 & 0x80)) {
                int distance = getDistanceFromAttackableTarget(character, character->getWeapon()->getRange(),
                    object, character->getWeapon()->getWeaponType() != 9);
                if (distance <= -1)
                    continue;
                if (!best || distance < bestDistance) {
                    bestDistance = distance;
                    best = object;
                }
            }
        }
    }
#endif
    if (LevelObject::s_type[character->getObjectType()] == 5
        && static_cast<NPC*>(character)->faction == 2) {
        int distance = getDistanceFromAttackableTarget(character, character->getWeapon()->getRange(),
            PlayerTest::GetPlayer(), true);
        if (distance > -1 && (!best || distance < bestDistance))
            best = PlayerTest::GetPlayer();
    }
    return best;
}
static inline bool areFactionsHostile(unsigned int otherFaction, int faction)
{
    if (faction == 2)
        return otherFaction == 1;
    if (faction == 1)
        return otherFaction == 2;
    return false;
}

int GameObjectManager::getDistanceFromAttackableTarget(Character* character, int range, LevelObject* target, bool flag)
{
    if (target == character)
        return -1;
    if (LevelObject::s_type[target->getObjectType()] != 8 && !(target->unknown4 & 4))
        return -1;
    if (target->isDead())
        return -1;
    NPC* npc = 0;
    if (LevelObject::s_type[target->getObjectType()] == 5)
        npc = static_cast<NPC*>(target);
    if (character->isPlayer()) {
        if (flag && npc && !npc->isHostileTo(character) && !Factions::isFactionEnemy(npc->faction))
            return -1;
        if (!target->isVisibleOnScreen())
            return -1;
    } else if (npc) {
        if (!npc->isHostileTo(character)
            && !areFactionsHostile(static_cast<NPC*>(character)->faction, npc->faction))
            return -1;
        if (static_cast<NPC*>(character)->faction == 2 && npc->getHealth() <= 25)
            return -1;
    } else if (LevelObject::s_type[target->getObjectType()] == 8
               && Factions::isFactionFriendly(static_cast<NPC*>(character)->faction)) {
        return -1;
    }
    irr::core::vector3d<float> targetPos = target->GetPosition();
    irr::core::vector3d<float> characterPos = character->GetPosition();
#if defined(__APPLE__)
    // iPad 1.0.0 calls the weak out-of-line vector3d::getDistanceFrom (0x389bc).
    int distance = (int)targetPos.getDistanceFrom(characterPos);
#else
    float dx = targetPos.X - characterPos.X;
    float dy = targetPos.Y - characterPos.Y;
    float dz = targetPos.Z - characterPos.Z;
    int distance = (int)(float)sqrt((double)(dx * dx + dy * dy + dz * dz));
#endif
    if (character->isPlayer() && distance > range)
        return -1;
    return distance;
}
