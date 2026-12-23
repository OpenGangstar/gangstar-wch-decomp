#ifndef WCH_CORE_IPAD_S3D_VERTEX_H
#define WCH_CORE_IPAD_S3D_VERTEX_H

#include "Color.h"
#include "Geometry.h"

#if defined(__APPLE__)
namespace irr {
namespace video {
// The iPad keeps the standard vertex's constructor (0x692ec, 0x6932c) and copy
// (0x69508) out of line, shared by the sky box and the bullet traces.
struct S3DVertex {
    S3DVertex() : u(0), v(0) {}
    S3DVertex(float x, float y, float z, float nx, float ny, float nz, SColor color, float tu, float tv);
    S3DVertex& operator=(const S3DVertex& other)
    {
        position = other.position;
        normal = other.normal;
        color = other.color;
        u = other.u;
        v = other.v;
        return *this;
    }

    core::vector3d<float> position;
    core::vector3d<float> normal;
    SColor color;
    float u, v;
};
inline S3DVertex::S3DVertex(float x, float y, float z, float nx, float ny, float nz, SColor color, float tu, float tv)
    : position(x, y, z), normal(nx, ny, nz), color(color), u(tu), v(tv)
{
}
}
}
#endif

#endif
