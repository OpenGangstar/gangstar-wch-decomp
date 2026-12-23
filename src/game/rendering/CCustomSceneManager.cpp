// CCustomSceneManager and the CLowResCitySceneManager that draws the distant city.
// This unit has only the iPad bodies; the Android build does not compile them. The
// engine bases are partial declarations with the slots and extents of the iPad vtables.
#if defined(__APPLE__)
#include "../core/SceneNode.h"
#include "../core/VideoDriver.h"
#include "../core/Array.h"
#include "../core/IPadArray.h"

namespace irr {
namespace io { class IFileSystem; }
namespace gui { class ICursorControl; class IGUIEnvironment; }
namespace scene { class IMeshCache; }
}

#define WCH_SLOTS4(name) virtual void name##0(); virtual void name##1(); virtual void name##2(); virtual void name##3();
#define WCH_SLOTS16(name) WCH_SLOTS4(name##0) WCH_SLOTS4(name##1) WCH_SLOTS4(name##2) WCH_SLOTS4(name##3)

namespace irr { namespace os {
class Timer { public: static unsigned int getTime(); };
} }

namespace irr { namespace scene {
// ISceneManager as the iPad vtables show it: reference counted through a virtual
// base, destructors first. The shared declaration has the slots but not the base.
class SceneManagerInterface : public virtual IReferenceCounted {
public:
    virtual ~SceneManagerInterface();
    virtual void slot2(); virtual void slot3(); virtual void slot4(); virtual void slot5();
    WCH_SLOTS16(a) WCH_SLOTS16(b) WCH_SLOTS4(c) WCH_SLOTS4(d) WCH_SLOTS4(e)
    virtual void update(float elapsed, bool updateOnly); // 0xc8
    WCH_SLOTS16(f) WCH_SLOTS16(g) WCH_SLOTS16(h)
    virtual void removeAll(); // 0x18c
    virtual void slot100(); virtual void slot101();
};
class CSceneManager : public SceneManagerInterface, public ISceneNode {
public:
    CSceneManager(video::IVideoDriver* driver, io::IFileSystem* fileSystem, gui::ICursorControl* cursor,
        IMeshCache* cache, gui::IGUIEnvironment* environment);
    virtual ~CSceneManager();
    virtual void render(void* context);
    virtual const core::aabbox3d<float>& getBoundingBox() const;
    virtual void removeAll();
    void clearDeletionList();
    unsigned int registerNodeForRendering(ISceneNode*, const video::SMaterial*, void*, E_SCENE_NODE_RENDER_PASS);
    struct SDefaultNodeEntry {
        ISceneNode* node;
        void* renderData;
        const video::SMaterial* material;
        bool operator<(const SDefaultNodeEntry& other) const;
    };
};
} }

namespace {
// irr::core::array with the constructor, destructor and search the shared view lacks.
struct NodeArray : irr::core::array<irr::scene::ISceneNode*> {
    NodeArray() { data = 0; allocated = 0; used = 0; free_when_destroyed = true; is_sorted = true; unknown16 = 1; }
    ~NodeArray() { irr::core::arrayDestroy(static_cast<irr::core::array<irr::scene::ISceneNode*>&>(*this)); }
    int linear_search(irr::scene::ISceneNode* const& element) const
    {
        for (unsigned int i = 0; i < used; ++i)
            if (element == data[i])
                return (int)i;
        return -1;
    }
};

// Views of the engine interfaces up to the slots that drawAll calls.
class DriverOptionView {
public:
    WCH_SLOTS16(a) WCH_SLOTS16(b) WCH_SLOTS16(c) WCH_SLOTS16(d) WCH_SLOTS16(e) WCH_SLOTS16(f) WCH_SLOTS16(g)
    WCH_SLOTS4(h)
    virtual bool getOption(int option) const;        // 0x1d0
    virtual void setOption(int option, bool enabled); // 0x1d4
};
class ManagerCameraView {
public:
    WCH_SLOTS16(a) WCH_SLOTS16(b) WCH_SLOTS4(c) WCH_SLOTS4(d)
    WCH_SLOTS4(e)
    virtual void setActiveCamera(irr::scene::ICameraSceneNode* camera); // 0xb0
};
class CameraRangeView {
public:
    WCH_SLOTS16(a) WCH_SLOTS16(b) WCH_SLOTS16(c) WCH_SLOTS16(d) WCH_SLOTS4(e) WCH_SLOTS4(f) WCH_SLOTS4(g)
    virtual float getNearValue() const; // 0x130
    virtual float getFarValue() const;  // 0x134
};
#undef WCH_SLOTS16
#undef WCH_SLOTS4

inline irr::scene::ISceneManager* interfaceOf(irr::scene::CSceneManager* manager) { return reinterpret_cast<irr::scene::ISceneManager*>(manager); }
inline DriverOptionView* options(irr::video::IVideoDriver* driver) { return reinterpret_cast<DriverOptionView*>(driver); }
inline ManagerCameraView* cameras(irr::scene::ISceneManager* manager) { return reinterpret_cast<ManagerCameraView*>(manager); }
inline CameraRangeView* range(irr::scene::ICameraSceneNode* camera) { return reinterpret_cast<CameraRangeView*>(camera); }

enum { AlphaOption = 128 }; // the driver option that drawAll turns off
}

// The scene-node base without its virtual bases.
struct NodeExtent { unsigned char bytes[328]; };

class CLowResCitySceneManager;
class CCustomSceneManager : public irr::scene::CSceneManager {
public:
    CCustomSceneManager(irr::video::IVideoDriver* driver, irr::io::IFileSystem* fileSystem,
        irr::gui::ICursorControl* cursor, irr::scene::IMeshCache* cache, irr::gui::IGUIEnvironment* environment);
    virtual ~CCustomSceneManager() { removeAll(); }
    virtual void removeAll();
    virtual void update(float elapsed, bool updateOnly);
    virtual void OnRegisterSceneNode();
    unsigned int registerNodeForRendering(irr::scene::ISceneNode* node, const irr::video::SMaterial* material,
        void* renderData, irr::scene::E_SCENE_NODE_RENDER_PASS pass);
    void DropScene(irr::scene::ISceneNode* node);
    void clean();
    CLowResCitySceneManager* getLowResCitySceneManager();
    void toggleCullBatch();
    void setBatchRoot(irr::scene::ISceneNode* node);
    void* getRenderableNodeList();
    static void CleanParents(irr::scene::ISceneNode* node);

protected:
    unsigned char unknown338[0x14c - 4 - sizeof(NodeExtent)];
    irr::video::IVideoDriver* driver; // 0x14c
    irr::io::IFileSystem* fileSystem;
    irr::gui::IGUIEnvironment* environment;
    irr::gui::ICursorControl* cursor;
    unsigned char unknown15c[84];
    struct { SDefaultNodeEntry* data; unsigned int allocated; unsigned int used; bool ownsData; bool isSorted;
        unsigned int size() const { return used; } } solidNodes; // 0x1b0
    unsigned char unknown1c0[184];
    irr::scene::IMeshCache* meshCache; // 0x278
    int renderPass; // 0x27c
    unsigned char unknown280[256];
    float time; // 0x380
    unsigned char unknown384[40];
    struct { irr::scene::ISceneNode** data; unsigned int allocated; unsigned int used; } renderableNodes; // 0x3ac
    unsigned char unknown3b8[32];
    irr::scene::ISceneNode* batchNode; // 0x3d8
    struct Zeroed { int value; Zeroed() : value(0) {} } unknown3dc;
    CLowResCitySceneManager* lowResCity; // 0x3e0
    int unknown3e4;
    bool drawBatch; // 0x3e8
    bool cullBatch; // 0x3e9
    bool dropsNodes; // 0x3ea
    irr::scene::ISceneNode* batchRoot; // 0x3ec
    NodeArray collectedNodes; // 0x3f0
};

class CLowResCitySceneManager : public CCustomSceneManager {
public:
    CLowResCitySceneManager(irr::video::IVideoDriver* driver, irr::io::IFileSystem* fileSystem,
        irr::gui::ICursorControl* cursor, irr::scene::IMeshCache* cache, irr::gui::IGUIEnvironment* environment);
    void setNearPlane(float value);
    virtual void drawAll(irr::scene::ISceneManager* manager); // 0x1a4

private:
    float nearPlane; // 0x404
};

CCustomSceneManager::CCustomSceneManager(irr::video::IVideoDriver* driver, irr::io::IFileSystem* fileSystem,
    irr::gui::ICursorControl* cursor, irr::scene::IMeshCache* cache, irr::gui::IGUIEnvironment* environment)
    : irr::scene::CSceneManager(driver, fileSystem, cursor, cache, environment)
{
    batchNode = 0;
    drawBatch = true;
    cullBatch = false;
    dropsNodes = false;
    batchRoot = 0;
    lowResCity = 0;
}

CLowResCitySceneManager::CLowResCitySceneManager(irr::video::IVideoDriver* driver_, irr::io::IFileSystem* fileSystem,
    irr::gui::ICursorControl* cursor, irr::scene::IMeshCache* cache, irr::gui::IGUIEnvironment* environment)
    : CCustomSceneManager(driver_, fileSystem, cursor, cache, environment), nearPlane(20000.0f)
{
    ++reinterpret_cast<irr::scene::ISceneNode*>(driver)->references;
}

void CLowResCitySceneManager::setNearPlane(float value)
{
    nearPlane = value;
}

void CCustomSceneManager::removeAll()
{
    CSceneManager::removeAll();
    if (lowResCity) {
        lowResCity->removeAll();
        lowResCity->drop();
        lowResCity = 0;
    }
    clearDeletionList();
}

void CCustomSceneManager::update(float elapsed, bool updateOnly)
{
    float now;
    if (elapsed == -123456.0f) // the engine's "use the timer" value
        now = static_cast<float>(irr::os::Timer::getTime());
    else {
        now = time;
        now += elapsed;
    }
    time = now;
    if (!updateOnly)
        OnAnimate(static_cast<unsigned int>(now));
}

void CCustomSceneManager::toggleCullBatch()
{
    cullBatch = !cullBatch;
}

void CCustomSceneManager::setBatchRoot(irr::scene::ISceneNode* node)
{
    batchRoot = node;
}

void* CCustomSceneManager::getRenderableNodeList()
{
    return &renderableNodes;
}

void CCustomSceneManager::CleanParents(irr::scene::ISceneNode* node)
{
    do {
        irr::scene::ISceneNode* parent = node->getParent();
        if (node->getChildren().begin() == node->getChildren().end())
            node->remove();
        node = parent;
    } while (node);
}

void CCustomSceneManager::DropScene(irr::scene::ISceneNode* node)
{
    if (node->references > 1)
        node->drop();
    for (irr::scene::SceneNodeList::Node* child = node->getChildren().begin();
         child != node->getChildren().end(); child = child->next)
        DropScene(child->value);
}

void CCustomSceneManager::clean()
{
    DropScene(this);
    collectedNodes.clear();
    batchNode = 0;
}

CLowResCitySceneManager* CCustomSceneManager::getLowResCitySceneManager()
{
    if (!lowResCity)
        lowResCity = new CLowResCitySceneManager(driver, fileSystem, cursor, meshCache, environment);
    return lowResCity;
}

void CCustomSceneManager::OnRegisterSceneNode()
{
    if (batchNode && !dropsNodes) {
        batchNode->OnRegisterSceneNode();
        const int compiling = dropsNodes;
        batchNode->setVisible(!compiling);
    }
    for (unsigned int i = 0; i < renderableNodes.used; ++i)
        renderableNodes.data[i]->OnRegisterSceneNode();
    if (batchNode && !dropsNodes)
        batchNode->setVisible(true);
}

unsigned int CCustomSceneManager::registerNodeForRendering(irr::scene::ISceneNode* node,
    const irr::video::SMaterial* material, void* renderData, irr::scene::E_SCENE_NODE_RENDER_PASS pass)
{
    if (dropsNodes && (pass == 3 || pass == 4 || pass == 6)) {
        ++node->references;
        if (collectedNodes.linear_search(node) == -1)
            collectedNodes.push_back(node);
    }
    return CSceneManager::registerNodeForRendering(node, material, renderData, pass);
}

// Draws the distant city with the camera of the main scene manager.
void CLowResCitySceneManager::drawAll(irr::scene::ISceneManager* manager)
{
    const bool option = options(interfaceOf(this)->getVideoDriver())->getOption(AlphaOption);
    if (option)
        options(interfaceOf(this)->getVideoDriver())->setOption(AlphaOption, false);
    irr::scene::ICameraSceneNode* camera = manager->getActiveCamera();
    if (camera) {
        ++camera->references;
        cameras(manager)->setActiveCamera(0);
        const float nearValue = range(camera)->getNearValue();
        const float farValue = range(camera)->getFarValue();
        camera->setNearValue(farValue);
        camera->setFarValue(nearPlane);
        camera->OnRegisterSceneNode();
        camera->render(0);
        cameras(interfaceOf(this))->setActiveCamera(camera);
        interfaceOf(this)->unknown98();
        if (dropsNodes)
            for (int i = 0; static_cast<unsigned int>(i) < collectedNodes.used; ++i)
                collectedNodes.data[i]->drop();
        renderPass = 4;
        if (!solidNodes.isSorted && solidNodes.used > 1) {
            irr::core::heapsort(solidNodes.data, solidNodes.used);
            solidNodes.isSorted = true;
        }
        if (dropsNodes) {
            for (int i = 0; static_cast<unsigned int>(i) < solidNodes.size(); ++i) {
                solidNodes.data[i].node->render(solidNodes.data[i].renderData);
                if (solidNodes.data[i].node->references == 1) {
                    irr::scene::ISceneNode* parent = solidNodes.data[i].node->getParent();
                    solidNodes.data[i].node->remove();
                    if (parent)
                        CleanParents(parent);
                } else {
                    solidNodes.data[i].node->drop();
                }
            }
        } else {
            for (int i = 0; static_cast<unsigned int>(i) < solidNodes.size(); ++i)
                solidNodes.data[i].node->render(solidNodes.data[i].renderData);
        }
        solidNodes.used = 0;
        camera->setNearValue(nearValue);
        camera->setFarValue(farValue);
        camera->OnRegisterSceneNode();
        camera->render(0);
        cameras(manager)->setActiveCamera(camera);
        camera->drop();
    }
    if (option)
        options(interfaceOf(this)->getVideoDriver())->setOption(AlphaOption, true);
}

#define WCH_IPAD_STARTUP_ENTRY _GLOBAL__I_CCustomSceneManager
#include "../core/IPadSdkStartupUnit.h"
#endif
