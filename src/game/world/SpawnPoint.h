#ifndef WCH_WORLD_SPAWN_POINT_H
#define WCH_WORLD_SPAWN_POINT_H
#include "../core/Vector3.h"
#include "../core/Quaternion.h"
namespace Structs { struct SpawnPoint; }
class SpawnPoint;
class LevelObject;
#if defined(__APPLE__)
#include "../core/MemHint.h"
// iPad keeps Irrlicht 1.4.2's list<SpawnPoint*>::push_back out of line (0x7d050).
namespace irr { namespace core {
template<class T> class list {
public:
    struct Node {
        Node() : next(0), previous(0) {}
        Node* next;
        Node* previous;
        T value;
    };
    void push_back(const T& element) __attribute__((noinline));
    Node* head;
    Node* tail;
    unsigned int count;
};
template<class T> void list<T>::push_back(const T& element)
{
    Node* node = new (irr::DefaultMemHint) Node;
    node->value = element;
    ++count;
    if (head == 0)
        head = node;
    node->previous = tail;
    if (tail != 0)
        tail->next = node;
    tail = node;
}
} }
typedef irr::core::list<SpawnPoint*> SpawnPointList;
#else
struct SpawnPointList {
    struct Node { Node* next; Node* previous; SpawnPoint* value; };
    Node* head;
    Node* tail;
    unsigned int count;
};
#endif
// Separate polymorphic type: the dispatcher does not return a LevelObject.
// The constructor and dispatcher establish a 40-byte allocation extent.
class SpawnPoint {
public:
    static void CreateAllSpawnInstances();
    SpawnPoint(int type);
    virtual ~SpawnPoint();
    static void add(SpawnPoint* point);
    void SetRotation(const irr::core::vector3d<float>& degrees);
    void Load(const Structs::SpawnPoint&);
    static void UpdateSpawnCenters();
    static void releaseSpawnObject(LevelObject* object);
    static LevelObject* getSpawnObject(int metatype);
    static LevelObject* spawn(int metatype);
    static void ClearAllSpawnInstances();
    void Update(int elapsed);
    bool hasCloseNeighbors() const;
    const irr::core::vector3d<float>& getPosition() const { return position; }

    struct Center { float x, y, z; };
    const Center& GetInnerSpawnCenter() const;
    const Center& GetOutterSpawnCenter() const;
    static Center s_innerCenterCiv;
    static Center s_outterCenterCiv;
    static Center s_innerCenterCar;
    static Center s_outterCenterCar;
    static Center s_innerCenterParkedCar;
    static Center s_outterCenterParkedCar;
    static SpawnPointList s_spawnPoints;
private:
    struct SpawnConstants {
        int type;
        int unknown4;
        int retryMin;
        int retryMax;
        int respawnMin;
        int respawnMax;
        int unknown24;
        int unknown28;
        int unknown32;
        int unknown36;
    };
    void resetSpawnTime(int minimum, int maximum);
    bool canSpawn() const;
    void spawn();
    enum { SpawnPoolSize = 256 };
    static LevelObject* s_spawnPool[SpawnPoolSize];
    static unsigned char s_spawnedCops;
    static unsigned char** s_spawnMetatypes;
    static unsigned char* s_metatypesCount;
    static const SpawnConstants** s_metatypesSpawnCst;
    static SpawnConstants s_carSpawnCst;
    static SpawnConstants s_civSpawnCst;
    static SpawnConstants s_prisonerSpawnCst;
    static SpawnConstants s_parkedCarSpawnCst;
    irr::core::vector3d<float> position;
    irr::core::quaternion rotation;
    unsigned short materialId;
    unsigned short triangleId;
    short spawnTime;
    unsigned char spawnGroup;
    unsigned char unknown39;
#if defined(__APPLE__)
    irr::core::vector3d<float> unknown7d120() const __attribute__((weak, noinline));
#endif
};
#endif
