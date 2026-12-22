// Copyright (C) 2002-2008 Nikolaus Gebhardt
// Altered excerpt of Irrlicht 1.4.2 quaternion.h: partial Euler-conversion interface only.
// This software is provided 'as-is', without any express or implied
// warranty. In no event will the authors be held liable for any damages
// arising from the use of this software.
// Permission is granted to anyone to use this software for any purpose,
// including commercial applications, and to alter it and redistribute it
// freely, subject to the following restrictions:
// 1. The origin of this software must not be misrepresented; you must not
// claim that you wrote the original software. If you use this software
// in a product, an acknowledgement in the product documentation would be
// appreciated but is not required.
// 2. Altered source versions must be clearly marked as such, and must not be
// misrepresented as being the original software.
// 3. This notice may not be removed or altered from any source distribution.
#ifndef WCH_CORE_QUATERNION_H
#define WCH_CORE_QUATERNION_H
#include "Vector3.h"
#if defined(__APPLE__)
#include "Matrix4.h"
extern "C" float sqrtf(float);
#endif

namespace irr { namespace core {
// Observed four-float value and external Euler conversion interface.
template<class T> class CMatrix4;

class quaternion {
public:
    float X, Y, Z, W;
    // SDK reconstruction adapter: begin a quaternion lifetime before set().
    // This tag is not a recovered retail API and adds no instance storage.
    struct uninitialized_t {};
    explicit quaternion(uninitialized_t);
    quaternion() : X(0),Y(0),Z(0),W(1) {}
    quaternion(float x, float y, float z) { set(x, y, z); }
    quaternion(const CMatrix4<float>& matrix) { *this = matrix; }
    quaternion(const vector3d<float>& v) { set(v.X, v.Y, v.Z); }
    quaternion& operator=(const quaternion& other)
    {
        X = other.X;
        Y = other.Y;
        Z = other.Z;
        W = other.W;
        return *this;
    }
#if defined(__APPLE__)
    // iPad keeps Irrlicht's matrix assignment weak and out of line (0x30e50).
    inline quaternion& operator=(const CMatrix4<float>& matrix) __attribute__((noinline));
#else
    quaternion& operator=(const CMatrix4<float>& matrix) __attribute__((weak));
#endif
    void toEulerDegree(vector3d<float>& angles) const __attribute__((weak));
    quaternion& normalize() __attribute__((weak));
    quaternion& rotationFromTo(const vector3d<float>& from, const vector3d<float>& to) __attribute__((weak));
    quaternion& fromAngleAxis(float angle, const vector3d<float>& axis) __attribute__((weak));
    quaternion& set(float x, float y, float z) __attribute__((weak));
    vector3d<float> operator*(const vector3d<float>& vector) const __attribute__((weak));
    quaternion operator*(const quaternion& other) const __attribute__((weak));
#if defined(__APPLE__)
    // iPad keeps Irrlicht's operator*= weak and out of line (0x7bb74).
    __attribute__((noinline)) quaternion& operator*=(const quaternion& other) { return (*this = other * (*this)); }
    // Glitch/Irrlicht value helpers used by the iPad's weak slerp (0x4bef4).
    quaternion(float x, float y, float z, float w) : X(x), Y(y), Z(z), W(w) {}
    quaternion operator*(float s) const { return quaternion(s*X, s*Y, s*Z, s*W); }
    quaternion operator+(const quaternion& b) const { return quaternion(X+b.X, Y+b.Y, Z+b.Z, W+b.W); }
    quaternion& operator*=(float s) { X*=s; Y*=s; Z*=s; W*=s; return *this; }
    float dotProduct(const quaternion& q2) const { return (X * q2.X) + (Y * q2.Y) + (Z * q2.Z) + (W * q2.W); }
    quaternion& set(float x, float y, float z, float w) { X = x; Y = y; Z = z; W = w; return *this; }
    inline quaternion& slerp(quaternion q1, quaternion q2, float time) __attribute__((noinline));
#endif
};
#if defined(__APPLE__)
} }
extern "C" float acosf(float);
extern "C" float sinf(float);
namespace irr { namespace core {
// iPad keeps irrMath's reciprocal weak and out of line (0x255d0).
inline float reciprocal(const float f) __attribute__((noinline));
inline float reciprocal(const float f) { return 1.f / f; }
// Glitch slerp (iPad 0x4bef4): Irrlicht 1.5 shape, the linear branch renormalises.
inline quaternion& quaternion::slerp(quaternion q1, quaternion q2, float time)
{
    float angle = q1.dotProduct(q2);
    if (angle < 0.0f)
    {
        q1 *= -1.0f;
        angle *= -1.0f;
    }
    if ((angle + 1.0f) > 0.05f)
    {
        if ((1.0f - angle) >= 0.05f) // spherical interpolation
        {
            const float theta = acosf(angle);
            const float invsintheta = reciprocal(sinf(theta));
            const float scale = sinf(theta * (1.0f-time)) * invsintheta;
            const float invscale = sinf(theta * time) * invsintheta;
            return (*this = (q1*scale) + (q2*invscale));
        }
        else // linear interpolation
        {
            const float scale = 1.0f - time;
            *this = (q1*scale) + (q2*time);
            normalize();
            return *this;
        }
    }
    q2.set(-q1.Y, q1.X, -q1.W, q1.Z);
    const float scale = sinf(3.14159265359f * (0.5f - time));
    const float invscale = sinf(3.14159265359f * time);
    return (*this = (q1*scale) + (q2*invscale));
}
#endif
#if defined(__APPLE__)
// Glitch fork's trace-based matrix to quaternion conversion (native expression order).
inline quaternion& quaternion::operator=(const CMatrix4<float>& m)
{
    const float trace = m[0] + m[5] + m[10];
    if (trace > 0.0f)
    {
        const float s = sqrtf(trace + 1.0f);
        W = s * 0.5f;
        const float inv = 0.5f / s;
        X = (m[9] - m[6]) * inv;
        Y = (m[2] - m[8]) * inv;
        Z = (m[4] - m[1]) * inv;
    }
    else if (m[0] > m[5] && m[0] > m[10])
    {
        const float s = sqrtf(m[0] + 1.0f - m[5] - m[10]);
        X = s * 0.5f;
        const float inv = 0.5f / s;
        Y = (m[1] + m[4]) * inv;
        Z = (m[8] + m[2]) * inv;
        W = (m[9] - m[6]) * inv;
    }
    else if (m[5] > m[10])
    {
        const float s = sqrtf(m[5] + 1.0f - m[0] - m[10]);
        Y = s * 0.5f;
        const float inv = 0.5f / s;
        X = (m[1] + m[4]) * inv;
        Z = (m[6] + m[9]) * inv;
        W = (m[2] - m[8]) * inv;
    }
    else
    {
        const float s = sqrtf(m[10] + 1.0f - m[0] - m[5]);
        Z = s * 0.5f;
        const float inv = 0.5f / s;
        X = (m[2] + m[8]) * inv;
        Y = (m[6] + m[9]) * inv;
        W = (m[4] - m[1]) * inv;
    }
    return normalize();
}
#endif
} }

#endif
