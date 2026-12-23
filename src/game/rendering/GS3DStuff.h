#ifndef WCH_RENDERING_GS3D_STUFF_H
#define WCH_RENDERING_GS3D_STUFF_H

#include "../core/SceneNode.h"
#include "../core/Color.h"
#include "../core/Material.h"
#include "../core/StateBase.h"
#include "../core/GameEvents.h"
#include "../core/PointerVector.h"
#include "../core/Array.h"
#include "../core/VideoDriver.h"
#if defined(__APPLE__)
#include "../world/LevelObject.h"
#endif

class CollisionBodyDef;
class SpawnPoint;
class BulletTraceManager;
class TrailMgr;
class OctTreeAABB;
class DataStream;
class Vehicle;
class Item;
class LevelObject;
class PlayerTest;
class GameObjectManager;
class WorldDescriptor;
namespace irr { namespace scene { class IBillboardSceneNode; } }
namespace irr { namespace video { class ITexture; } }
namespace Structs {
struct PhonePerformanceProfile {
    int unknown0;
    int unknown4;
    char* textureNameSuffix;
    void Read(DataStream&) __attribute__((weak));
};
}

// Observed 28-byte prefix, two bases and their virtual slots only.
// Do not instantiate or infer complete scene-state layout from this prefix.
typedef irr::core::array<irr::scene::ISceneNode*> GS3DLightNodes;

class LODSceneNode;

class GS3DStuff : public StateBase, public IEventReceiver {
public:
    static GS3DLightNodes lightsNodes;
    static int load(int step, int& percent);
    static void unload();
    static void tearDown();
    static int PrintNodeProperties(irr::scene::ISceneNode*, bool, int);
    static irr::scene::ISceneNode* sunNode;
    static irr::core::array<CollisionBodyDef*>* VisibleNodes;
    static irr::core::array<CollisionBodyDef*>* LastVisibleNodes;
    static irr::core::array<irr::scene::ISceneNode*>* VisibleSceneNodes;
    static irr::core::array<irr::scene::ISceneNode*>* LastVisibleSceneNodes;
    static irr::core::array<SpawnPoint*>* VisibleSpawnPoint;
    static int s_orientation;
    static bool b_isAutoOri;
    static void SetCurrentOrientation(irr::video::E_ORTHO_ORIENTATION orientation);

    GS3DStuff();
    virtual ~GS3DStuff();
    virtual void ctor(const StateMachine*);
    virtual void dtor(const StateMachine*);
    virtual void resume(const StateMachine*);
    virtual void update(StateMachine*);
    virtual void draw(const StateMachine*);
    virtual void draw2d(const StateMachine*);
#if defined(__APPLE__)
    void unknown2edb8(); // draws the sun's lens flare
#endif
    virtual void wakeup(const StateMachine*);
    virtual bool isDrawable() { return drawable; }
#if defined(__APPLE__)
    // The iPad's vtable keeps StateBase::isKindOf. This unused overload stands
    // in for the override: string::subString in Weapon.cpp (0x80860) compares
    // in retail's order only with as many declarations before it.
    bool isKindOf(unsigned char kind) {
        if (kind == 1) return true;
        return StateBase::isKindOf(kind);
    }
#else
    virtual bool isKindOf(int kind) {
        if (kind == 1) return true;
        return StateBase::isKindOf(kind);
    }
#endif
    virtual void onEvent(const IEvent*, const EventManager*);

    static LODSceneNode* parseSceneNodeForLOD(irr::scene::ISceneNode* node, LODSceneNode* lod);
    void AddToSceneMgr(irr::scene::ISceneNode* node, irr::scene::ISceneNode* parent);
    static void setPerformanceType(const char* name);
    static void loadPerformanceProfile(const char* name);
    static bool getProperty(const void* properties, const char* name, char* output);
    static BulletTraceManager* GetBulletManager();
    static TrailMgr* GetTrailMgr();
    // Retail returns zero; the source-level return type remains provisional.
    static irr::scene::ISceneNode* OptimizeHierarchy(irr::scene::ISceneNode*);
    static irr::scene::ISceneNode* getSkyBox();
    static irr::video::ITexture* getSkyBoxTexture();
    static char* getTextureNameSuffix();
    static OctTreeAABB* getSceneOctTree();
    enum eColorType { Color0, Color1, Color2, Color3 };
    static void SetAlpha(irr::scene::ISceneNode* node, unsigned char alpha, eColorType type);
    static void SetColor(irr::scene::ISceneNode* node, irr::video::SColor color, eColorType type);
    static void SetMaterialType(irr::scene::ISceneNode* node, irr::video::E_MATERIAL_TYPE type);
    static void SetMaterial(irr::scene::ISceneNode* node, irr::video::SMaterial* material);
    static void SetMaterialFiltering(irr::scene::ISceneNode* node, bool enabled, bool force);
    static void SetMaterialTypeCondition(irr::scene::ISceneNode* node,
        irr::video::E_MATERIAL_TYPE type, irr::video::ITexture* texture);
    static void SetMaterialFlag(irr::scene::ISceneNode* node, irr::video::E_MATERIAL_FLAG flag, bool enabled);
    static void SetVisibility(irr::scene::ISceneNode* node, bool visible);
    static void SetCulling(irr::scene::ISceneNode* node, irr::scene::E_CULLING_TYPE type);
    static void SetMaterialTexture(irr::scene::ISceneNode* node, irr::video::ITexture* texture);
    static irr::scene::ISceneNode* FindAMesh(irr::scene::ISceneNode* node);
    static void CleanNode(irr::scene::ISceneNode* node);
    static void AddRenderables(irr::scene::ISceneNode* node,
        irr::core::array<irr::scene::ISceneNode*>& renderables, irr::scene::ESCENE_NODE_TYPE type);
    static void freeGameData(irr::scene::ISceneNode* node);
    static void setSkyColor(bool enabled);
    static void AddXRef(irr::scene::ISceneNode* node);
    static int loadCityDesc(const char* path, char**& parts);
    static void loadCityGameObjects(const WorldDescriptor& descriptor, bool spawnPointsOnly);
    static void loadCityVisual(const WorldDescriptor& descriptor);
    static void loadCityPart(const WorldDescriptor& descriptor, irr::scene::ISceneNode*& parent);
    static irr::scene::ISceneNode* loadCityPart(const char* path);
    static void forceDespawn(LevelObject* object);
    static void forceDespawn(int type);
#if defined(__APPLE__)
    // iPad 1.0.0 (0x2f598): a weak inline the visibility tests share.
    static bool isObjectVisible(const LevelObject* object)
    {
        return object->sceneNode && object->sceneNode->isVisible();
    }
    // iPad 1.0.0 only, without recovered names (address in the name): the
    // steps of the restart sequence update() runs, and the mission stop.
    void unknown2a504();
    void unknown2a61c();
    void unknown2a688();
    void unknown2a724();
    static void unknown2ab5c();
#endif

    static BulletTraceManager* s_bulletManager;
    static TrailMgr* s_TrailMgr;
    static irr::scene::ISceneNode* skyBox;
    static irr::scene::ISceneNode* city;
    static irr::video::ITexture* skyBoxTexture;
    static OctTreeAABB* sceneOcttree;
    static int s_perfConfig;
    static Structs::PhonePerformanceProfile s_phonePerformanceProfile;
    static unsigned int lastTime;
    static char** s_cityParts;
    static int s_cityPartsNum, s_curCityPart, s_curCityStep;
    static irr::scene::IBillboardSceneNode* sunGlow;
    static Vehicle* s_vehicle;
    static PlayerTest* playerTest;
    static GameObjectManager* gom;
    LevelObject* checkForDespawn(LevelObject*);
    void checkVehicleProximity(std::vector<Vehicle*>&);
    void checkPickableProximity(std::vector<Item*>&);
    void updateVisibility(unsigned int);
private:
    unsigned char unknown8[12];
    bool unknownFlag20;
    bool drawable;
    unsigned char unknown22[2];
    int unknown24;
#if defined(__APPLE__)
    bool unknown28;
    // "./lensflare1.tga" and "./lensflare2.tga", loaded on first use.
    irr::video::ITexture* lensFlare1;
    irr::video::ITexture* lensFlare2;
#endif
};

#endif
