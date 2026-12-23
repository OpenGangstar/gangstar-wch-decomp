/*
 * Trail
 *
 * Original file: Trail.cpp
 * Area:          world
 *
 * This file mirrors the layout of the retail build.  Add the decompiled
 * functions of Trail.cpp here, in the order they appear in the library.
 */

#if defined(__APPLE__)
// Unused: keeps the iPad compiler's declaration numbers, which decide operand order.
class StartupDeclarationPad0;
class StartupDeclarationPad1;
class StartupDeclarationPad2;
class StartupDeclarationPad3;
class StartupDeclarationPad4;
class StartupDeclarationPad5;
class StartupDeclarationPad6;
class StartupDeclarationPad7;
#endif

// Recovered translation-unit SDK startup callbacks.
#if defined(__APPLE__)
#include "../core/IPadBox2D.h" // operand order of array<S3DVertex>::reallocate (0xa70fc)
#endif
#include "../core/Sections.h"
#include "../core/LocalSdkStartupStorage.h"
#include "../core/LocalStartupText.h"
#include "Trail.h"
#include "../app/Application.h"
#include "../core/SceneNode.h"
#include "../core/IrrlichtDevice.h"
#include "../core/MeshSceneInterfaces.h"
#include "../core/MeshBufferInterfaces.h"

#if defined(__APPLE__)
// iPad: the point count is cleared in the body, before the colour.
Trail::Trail() : lastAddedPoint()
{
    trailLifetime = 600;
    segmentWidth = 25.0f;
    trailPointCount = 0;
    segmentCount = 0;
    unknown64[0] = unknown64[1] = unknown64[2] = unknown64[3] = 255;
    triangleCount = 0;
#else
Trail::Trail() : trailPointCount(0), lastAddedPoint()
{
    trailLifetime = 600;
    segmentWidth = 25.0f;
    segmentCount = 0;
    triangleCount = 0;
    unknown64[0] = unknown64[1] = unknown64[2] = unknown64[3] = 255;
#endif
    vertexCount = 0;
    indexCount = 0;
    points = 0;
    unknown40 = 0;
    activePointCount = 0;
    unknown76 = false;
}

void Trail::CleanUp()
{
    irr::scene::ISceneManager* manager = Application::GetInstance()->GetDevice()->getSceneManager();
    // Trail cleanup uses retail scene-manager slot 69.
    manager->addToDeletionQueue(meshSceneNode);
    trailLifetime = 600;
    segmentWidth = 25.0f;
    trailPointCount = 0;
    segmentCount = 0;
    triangleCount = 0;
    vertexCount = 0;
    indexCount = 0;
    unknown40 = 0;
    activePointCount = 0;
    delete[] points;
    delete[] indices;
    unknown76 = false;
}

Trail::~Trail()
{
    CleanUp();
}

#if defined(__APPLE__)
// The Y square comes first: it sets the registers of both differences. The + 0.0f is the squared Z.
static inline float trailDistanceSquared(float deltaX, float deltaY)
{
    const float squareY = deltaY * deltaY;
    const float squareX = deltaX * deltaX;
    return squareX + squareY + 0.0f;
}
#endif

bool Trail::Update(irr::core::vector3d<float>& left, irr::core::vector3d<float>& right, bool force)
{
#if defined(__APPLE__)
    if (activePointCount <= 1) {
        AddPoint(left, right, false);
        return true;
    }
    const float deltaX = left.X - lastAddedPoint.X;
    const float deltaY = left.Y - lastAddedPoint.Y;
    if (force || trailDistanceSquared(deltaX, deltaY) > trailScaleSquared) {
        if (unknown76) {
            AddPoint(lastAddedPoint, right, true);
            AddPoint(left, right, true);
            AddPoint(left, right, false);
            unknown76 = false;
            return true;
        }
        AddPoint(left, right, false);
        return true;
    }
    points[0].remainingLife = trailLifetime;
    points[0].left = left;
    points[0].right = right;
    BuildPoint(0, false);
    return false;
#else
    if (activePointCount > 1) {
        const irr::core::vector3d<float> delta(left.X - lastAddedPoint.X, left.Y - lastAddedPoint.Y, 0.0f);
        if (!force && !(delta.getLengthSQ() > trailScaleSquared)) {
            points[0].remainingLife = trailLifetime;
            points[0].left = left;
            points[0].right = right;
            BuildPoint(0, false);
            return false;
        }
        if (unknown76) {
            AddPoint(lastAddedPoint, right, true);
            AddPoint(left, right, true);
            AddPoint(left, right, false);
            unknown76 = false;
            return true;
        }
    }
    AddPoint(left, right, false);
    return true;
#endif
}

void Trail::ModifyLife(float scale)
{
    activePointCount = 0;
    for (int i = 0; i < trailPointCount && points[i].remainingLife > 0; ++i) {
        points[i].remainingLife = static_cast<int>(points[i].remainingLife * scale);
        ++activePointCount;
    }
}

bool Trail::Init(int pointCount, int mode, int lifetime, float width, float scale)
{
#if defined(__APPLE__)
    trailMode = mode;
    trailLifetime = lifetime;
    trailScaleSquared = scale * scale;
    segmentWidth = width;
    trailPointCount = pointCount;
    vertexCount = pointCount * 2;
    segmentCount = pointCount - 1;
    triangleCount = segmentCount * 2;
    indexCount = triangleCount * 3;
#else
    trailMode = mode;
    trailScaleSquared = scale * scale;
    segmentWidth = width;
    vertexCount = pointCount * 2;
    segmentCount = pointCount - 1;
    trailLifetime = lifetime;
    trailPointCount = pointCount;
    triangleCount = segmentCount * 2;
    indexCount = triangleCount * 3;
#endif
    points = new TrailPoint[pointCount];
    meshSceneNode = 0;
    unknown76 = false;
    CreateMeshSceneNode();
    return true;
}

void Trail::SetSegmentWidth(float width)
{
    segmentWidth = width;
}

void Trail::Render()
{
}

void Trail::SetLastAddedPoint(irr::core::vector3d<float> point)
{
    lastAddedPoint = point;
}

void operator delete(void*) throw();
extern "C" {
static void __tcf_2() __attribute__((used));
}

extern void* __dso_handle;
extern "C" {
int __aeabi_atexit(void*, void (*)(void*), void*);
void* _ZN3irr4core6stringIcNS0_12irrAllocatorIcEEEaSIcEERS4_PKT_(void*, const char*) __attribute__((weak));
}

#include "../core/IPadSdkStartup.h"
static void __static_initialization_and_destruction_0(int initialize, int priority) __attribute__((used));
static void __static_initialization_and_destruction_0(int initialize, int priority)
{
#if defined(__APPLE__)
    WCH_IPAD_SDK_STARTUP(__tcf_2)
#else
    if (initialize == 1) if (priority == 65535) {
        irr::scene::quake3::LocalStringStorage& value = irr::scene::quake3::irrEmptyStringc;
        value.array = 0;
        value.allocated = 0;
        value.used = 0;
        value.reference = false;
        _ZN3irr4core6stringIcNS0_12irrAllocatorIcEEEaSIcEERS4_PKT_(&value, localStartupEmptyText);
        __aeabi_atexit(0, reinterpret_cast<void (*)(void*)>(__tcf_2), &__dso_handle);
        new (irr::ps::vHalf) irr::ps::LocalVector3(0.5f, 0.5f, 0.5f);
    }
#endif
}

extern "C" {
static void _GLOBAL__I__ZN5TrailC2Ev() __attribute__((used));
// The unit's static constructor entry: the retail .init_array word
// (docs/matches/static-constructors.md).
static void (*wch_init_array_entry)() WCH_INIT_ARRAY = _GLOBAL__I__ZN5TrailC2Ev;
static void _GLOBAL__I__ZN5TrailC2Ev()
{
    __static_initialization_and_destruction_0(1, 65535);
}
}

extern "C" {
static void __tcf_2()
{
    irr::scene::quake3::LocalStringStorage& value = irr::scene::quake3::irrEmptyStringc;
    if (!value.reference && value.array && value.array != WCH_LOCAL_INLINE_BUFFER(value))
        ::operator delete(value.array);
}
}

#if defined(__APPLE__)
#include "../core/IPadS3DVertex.h"
#endif

namespace {
#if defined(__APPLE__)
typedef irr::video::S3DVertex TrailVertex; // the iPad copies it with the shared 0x69508
#else
struct TrailVertex {
    irr::core::vector3d<float> position;
    irr::core::vector3d<float> normal;
    unsigned int color;
    float u;
    float v;

    void operator=(const TrailVertex& other)
    {
        position = other.position;
        normal = other.normal;
        color = other.color;
        u = other.u;
        v = other.v;
    }
};
#endif

struct TrailMeshBufferView {
    unsigned char unknown0[120];
    TrailVertex* vertices;
};
}

void Trail::AddPoint(irr::core::vector3d<float>& left,
    irr::core::vector3d<float>& right, bool buildFlag)
{
    irr::scene::IMeshBuffer* buffer =
        static_cast<irr::scene::IMeshSceneNode*>(meshSceneNode)->getMesh()->getMeshBuffer(0);
    TrailMeshBufferView* mesh = reinterpret_cast<TrailMeshBufferView*>(buffer);
    lastAddedPoint = left;

    for (int i = trailPointCount - 1; i > 0; --i) {
        points[i] = points[i - 1];
        const int current = 2 * i;
        const int previous = current - 2;
        mesh->vertices[current] = mesh->vertices[previous];
        const int destination = current + 1;
        const int source = current - 1;
        mesh->vertices[destination] = mesh->vertices[source];
    }

    points[0].remainingLife = trailLifetime;
    points[0].left = left;
    points[0].right = right;
    ++activePointCount;
    if (activePointCount > trailPointCount)
        activePointCount = trailPointCount;
    if (activePointCount == 2)
        BuildPoint(1, buildFlag);
    if (activePointCount > 1)
        BuildPoint(0, buildFlag);
}

#include "../core/Array.h"
#include "../core/VideoDriver.h"

namespace irr {
namespace video {
#if !defined(__APPLE__)
struct S3DVertex {
    core::vector3d<float> position;
    core::vector3d<float> normal;
    SColor color;
    float textureCoordinates[2];
};
#endif
}
namespace scene {
template <class Vertex>
struct CMeshBuffer : IMeshBuffer, virtual IReferenceCounted {
    CMeshBuffer() __attribute__((weak));
    unsigned char unknown4[116];
    core::array<Vertex> vertices;
    core::array<unsigned short> indices;
    unsigned char unknown160[24];
};

struct SMesh : IMesh, virtual IReferenceCounted {
    unsigned char unknown4[32];
    core::array<IMeshBuffer*> meshBuffers;
    unsigned char unknown56[24];
};
}
}

extern "C" void _ZN3irr5scene5SMeshC1Ev(irr::scene::SMesh*) __attribute__((weak));

namespace trail_assets {
extern const char meshName[] __attribute__((visibility("hidden")));
extern const char texturePath[] __attribute__((visibility("hidden")));
const char meshName[] = "TrailMesh";
const char texturePath[] = "./trail.tga";
}

// Observed scene-manager prefix used only by the mesh factory call. Keeping
// this view local avoids changing unrelated legacy-compiler translation units.
class TrailMeshFactory {
public:
    virtual void unknown0(); virtual void unknown1(); virtual void unknown2();
    virtual void unknown3(); virtual void unknown4(); virtual void unknown5();
    virtual void unknown6(); virtual void unknown7(); virtual void unknown8();
    virtual void unknown9(); virtual void unknown10(); virtual void unknown11();
    virtual void unknown12();
    virtual irr::scene::ISceneNode* addMeshSceneNode(irr::scene::IMesh*,
        irr::scene::ISceneNode*, int, const irr::core::vector3d<float>&,
        const irr::core::vector3d<float>&, const irr::core::vector3d<float>&, bool);
};

#if defined(__APPLE__)
// 0xa7308: Irrlicht's SMesh::addMeshBuffer, out of line on the iPad.
static void addTrailMeshBuffer(irr::scene::SMesh* mesh, irr::scene::IMeshBuffer* buffer) __attribute__((noinline));
static void addTrailMeshBuffer(irr::scene::SMesh* mesh, irr::scene::IMeshBuffer* buffer)
{
    if (buffer) {
        ++static_cast<irr::scene::CMeshBuffer<irr::video::S3DVertex>*>(buffer)->references;
        mesh->meshBuffers.push_back(buffer);
    }
}
#endif
void Trail::CreateMeshSceneNode()
{
    using namespace irr;
    scene::CMeshBuffer<video::S3DVertex>* buffer = new scene::CMeshBuffer<video::S3DVertex>();
    const unsigned int usedVertices = vertexCount;
    if (usedVertices > buffer->vertices.allocated)
        buffer->vertices.reallocate(usedVertices);
    buffer->vertices.used = usedVertices;

    indices = new unsigned short[indexCount];
#if defined(__APPLE__)
    for (int i = 1; i < trailPointCount; ++i) {
        const int index = i * 6;
        const unsigned short vertex = (i - 1) * 2;
        const int following = i * 2;
        const int right = vertex + 1;
        indices[index - 6] = vertex;
        indices[index - 5] = right;
        indices[index - 4] = following;
        indices[index - 3] = vertex + 3;
        indices[index - 2] = following;
        indices[index - 1] = right;
    }
#else
    int i = 1;
    int index = 6;
    for (; i < trailPointCount; ++i, index += 6) {
        const unsigned short vertex = static_cast<unsigned short>((static_cast<unsigned int>(i) - 1u) * 2u);
        const unsigned short following = static_cast<unsigned short>(i) << 1;
        const unsigned short right = vertex + 1;
        indices[index - 6] = vertex;
        indices[index - 5] = right;
        indices[index - 4] = following;
        indices[index - 3] = vertex + 3;
        indices[index - 2] = following;
        indices[index - 1] = right;
    }
#endif

    scene::SMesh* mesh = static_cast<scene::SMesh*>(::operator new(sizeof(scene::SMesh)));
    _ZN3irr5scene5SMeshC1Ev(mesh);
#if defined(__APPLE__)
    addTrailMeshBuffer(mesh, buffer);
#else
    scene::IMeshBuffer* meshBuffer = buffer;
    ++buffer->references;
    mesh->meshBuffers.push_back(meshBuffer);
#endif
    buffer->drop();

    scene::ISceneManager* sceneManager = Application::GetInstance()->GetDevice()->getSceneManager();
    meshSceneNode = reinterpret_cast<TrailMeshFactory*>(sceneManager)->addMeshSceneNode(mesh, 0, -1,
        core::vector3d<float>(), core::vector3d<float>(), core::vector3d<float>(1.0f, 1.0f, 1.0f), false);
    mesh->drop();
    if (meshSceneNode) {
        sceneManager->getRootSceneNode()->addChild(meshSceneNode);
        meshSceneNode->setName(trail_assets::meshName);
        meshSceneNode->setMaterialType(static_cast<video::E_MATERIAL_TYPE>(25));
        meshSceneNode->setMaterialFlag(video::MaterialFlag256, false);
        meshSceneNode->setMaterialFlag(video::MaterialFlag128, true);
        meshSceneNode->setMaterialFlag(video::MaterialFlag16, false);
        meshSceneNode->setMaterialFlag(video::MaterialFlag2, false);
        meshSceneNode->setAutomaticCulling(scene::EAC_OFF);
        meshSceneNode->setVisible(false);
        video::ITexture* texture = Application::GetInstance()->GetDevice()->getVideoDriver()->getTexture(trail_assets::texturePath);
        meshSceneNode->setMaterialTexture(0, texture);
    }
}

typedef char CheckVertex36[sizeof(irr::video::S3DVertex)==36?1:-1];
typedef char CheckBuffer196[sizeof(irr::scene::CMeshBuffer<irr::video::S3DVertex>)==196?1:-1];
typedef char CheckMesh92[sizeof(irr::scene::SMesh)==92?1:-1];
// Integrate with the shared trail mesh vertex/buffer view if available.
#include "Trail.h"
#include "../core/Color.h"
#include "../core/MeshBufferInterfaces.h"
#include "../core/MeshSceneInterfaces.h"

extern "C" float sqrtf(float value);
extern const float g_trailTexOffsetY[3][2] __attribute__((visibility("hidden")));
const float g_trailTexOffsetY[3][2] = {
    {0.0f, 1.0f},
    {0.25f, 0.5f},
    {0.5f, 0.75f}
};

namespace {
struct TrailBuildVertexView {
    irr::core::vector3d<float> position;
    irr::core::vector3d<float> normal;
    irr::video::SColor color;
    float u;
    float v;
};
struct TrailBuildMeshBufferView {
    unsigned char unknown0[120];
    TrailBuildVertexView* vertices;
};
}

void Trail::BuildPoint(int index, bool transparent)
{
    typedef irr::core::vector3d<float> Vector;
    Vector direction;
    if (index == 0)
        direction = points[0].left - points[1].left;
    else
        direction = points[index - 1].left - points[index].left;
    direction.normalize();

    Vector normal;
    normal = points[index].right.crossProduct(direction);
    normal.normalize();

    const Vector& center = points[index].left;
    const float halfWidth = 0.5f * segmentWidth;
    Vector p1 = center - normal * halfWidth;
    Vector p2 = normal * halfWidth + center;
    float length = 0.0f;
    if (index != activePointCount) {
        Vector d = center - points[index + 1].left;
#if defined(__APPLE__)
        length += sqrt(static_cast<double>(d.X * d.X + d.Y * d.Y + d.Z * d.Z));
#else
        length += sqrtf(d.X * d.X + d.Y * d.Y + d.Z * d.Z);
#endif
    }

    irr::scene::IMeshBuffer* buffer =
        static_cast<irr::scene::IMeshSceneNode*>(meshSceneNode)->getMesh()->getMeshBuffer(0);
    TrailBuildMeshBufferView* mesh = reinterpret_cast<TrailBuildMeshBufferView*>(buffer);
    float leftU = 0.0f;
    float rightU = 0.0f;
    if (index == 0) {
        TrailBuildVertexView* vertices = mesh->vertices;
        leftU = length + vertices[2].u;
        rightU = length + vertices[3].u;
    }

    const int leftIndex = 2 * index;
    const int rightIndex = leftIndex + 1;
    mesh->vertices[leftIndex].position.X = p1.X;
    mesh->vertices[leftIndex].position.Y = p1.Y;
    mesh->vertices[leftIndex].position.Z = p1.Z;
    *reinterpret_cast<unsigned int*>(&mesh->vertices[leftIndex].color) =
        *reinterpret_cast<const unsigned int*>(unknown64);
    mesh->vertices[rightIndex].position.X = p2.X;
    mesh->vertices[rightIndex].position.Y = p2.Y;
    mesh->vertices[rightIndex].position.Z = p2.Z;
    *reinterpret_cast<unsigned int*>(&mesh->vertices[rightIndex].color) =
        *reinterpret_cast<const unsigned int*>(unknown64);
    if (transparent) {
        mesh->vertices[leftIndex].u = 0.0f;
        mesh->vertices[leftIndex].v = 0.0f;
        mesh->vertices[rightIndex].u = 0.0f;
        mesh->vertices[rightIndex].v = 0.0f;
        mesh->vertices[rightIndex].color.a = 0;
        mesh->vertices[leftIndex].color.a = 0;
    } else {
        mesh->vertices[leftIndex].u = leftU;
        mesh->vertices[leftIndex].v = 1.0f - g_trailTexOffsetY[trailMode][1];
        mesh->vertices[rightIndex].u = rightU;
        mesh->vertices[rightIndex].v = 1.0f - g_trailTexOffsetY[trailMode][0];
    }
}

#include "../core/Geometry.h"
#include "../core/MeshSceneInterfaces.h"
void Trail::Update()
{
    activePointCount = 0;
    for (int i = 0; i < trailPointCount; ++i) {
        points[i].remainingLife = irr::core::max_(points[i].remainingLife - 1, 0);
        if (points[i].remainingLife <= 0)
            break;
        ++activePointCount;
    }

    const int activeIndexCount = activePointCount * 6 - 6;
    if (activeIndexCount > 0) {
        irr::scene::CMeshBuffer<irr::video::S3DVertex>* buffer = static_cast<irr::scene::CMeshBuffer<irr::video::S3DVertex>*>(static_cast<irr::scene::IMeshSceneNode*>(meshSceneNode)->getMesh()->getMeshBuffer(0));
        if (static_cast<unsigned int>(activeIndexCount) > buffer->indices.allocated)
            buffer->indices.reallocate(activeIndexCount);
        buffer->indices.used = activeIndexCount;
        for (int i = 0; i < activeIndexCount; ++i)
            buffer->indices.data[i] = indices[i];

        for (int i = 0; i < trailPointCount; ++i) {
            const unsigned char alpha = static_cast<unsigned char>(static_cast<float>(points[i].remainingLife) / trailLifetime * 192.0f);
            buffer->vertices[i * 2].color.a = alpha;
            buffer->vertices[i * 2 + 1].color.a = alpha;
        }
        meshSceneNode->setVisible(true);
    } else {
        meshSceneNode->setVisible(false);
    }
}
