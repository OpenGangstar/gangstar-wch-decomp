// Copyright (C) 2002-2008 Nikolaus Gebhardt
// Altered excerpt of Irrlicht 1.4.2 vector3d.h: partial three-component value interface only.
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
#ifndef WCH_CORE_VECTOR3_H
#define WCH_CORE_VECTOR3_H

extern "C" double sqrt(double);

namespace irr { namespace core {
#if defined(__APPLE__)
template<class T> class vector3d;
// iPad keeps one weak out-of-line cross product (0x2f62c): other first, self second.
template<class T> vector3d<T> crossProductOf(const vector3d<T>& other, const vector3d<T>& self) __attribute__((noinline));
#endif
// Observed three-component value type and nontrivial copy ABI.
template<class T> class vector3d {
public:
    T X, Y, Z;
    vector3d() : X(0), Y(0), Z(0) {}
    vector3d(T x, T y, T z) : X(x), Y(y), Z(z) {}
    vector3d<T> operator*(T scalar) const { return vector3d<T>(X * scalar, Y * scalar, Z * scalar); }
    vector3d<T> operator+(const vector3d<T>& other) const { return vector3d<T>(X + other.X, Y + other.Y, Z + other.Z); }
    vector3d<T> operator-(const vector3d<T>& other) const { return vector3d<T>(X - other.X, Y - other.Y, Z - other.Z); }
    vector3d<T> operator-() const { return vector3d<T>(-X, -Y, -Z); }
    vector3d(const vector3d& other) : X(other.X), Y(other.Y), Z(other.Z) {}
    vector3d<T>& operator=(const vector3d<T>& other) { X=other.X; Y=other.Y; Z=other.Z; return *this; }
    vector3d<T>& operator+=(const vector3d<T>& other) { X+=other.X; Y+=other.Y; Z+=other.Z; return *this; }
    vector3d<T>& operator*=(T scalar) { X*=scalar; Y*=scalar; Z*=scalar; return *this; }
#if defined(__APPLE__)
    // iPad keeps Irrlicht's vector divide weak and out of line (0x2f928).
    vector3d<T> operator/(T v) const __attribute__((noinline)) { T i=(T)1.0/v; return vector3d<T>(X * i, Y * i, Z * i); }
#endif
    // Modified-fork/native-expression reconstruction of Irrlicht crossProduct.
    // Upstream 1.4.2 uses subtraction; retail preserves signed products plus adds.
    vector3d<T> crossProduct(const vector3d<T>& other) const
    {
#if defined(__APPLE__)
        return crossProductOf(other, *this);
#else
        return vector3d<T>(-other.Y * Z + other.Z * Y,
                           -other.Z * X + Z * other.X,
                           Y * -other.X + other.Y * X);
#endif
    }
    vector3d<T>& normalize() __attribute__((weak));
    T getLength() const { return (T) sqrt((double)(X*X + Y*Y + Z*Z)); }
    T getLengthSQ() const { return X*X + Y*Y + Z*Z; }
    T dotProduct(const vector3d<T>& other) const
    {
        return X * other.X + Y * other.Y + Z * other.Z;
    }
    T getDistanceFromSQ(const vector3d<T>& other) const {
        return vector3d<T>(X - other.X, Y - other.Y, Z - other.Z).getLengthSQ();
    }
    T getDistanceFrom(const vector3d<T>& other) const {
        return vector3d<T>(X - other.X, Y - other.Y, Z - other.Z).getLength();
    }
    void rotateXYBy(double degrees, const vector3d<T>& center) __attribute__((weak));
    void rotateXZBy(double degrees, const vector3d<T>& center) __attribute__((weak));
    void rotateYZBy(double degrees, const vector3d<T>& center) __attribute__((weak));
};
#if defined(__APPLE__)
} }
extern "C" double cos(double);
extern "C" double sin(double);
namespace irr { namespace core {
// iPad emits Irrlicht 1.4.2's rotateXYBy weak and out of line (0x4b9ec).
template<class T> void vector3d<T>::rotateXYBy(double degrees, const vector3d<T>& center)
{
    degrees *= 0.017453292519943295;
    T cs = (T)cos(degrees);
    T sn = (T)sin(degrees);
    X -= center.X;
    Y -= center.Y;
    *this = vector3d<T>(X*cs - Y*sn, X*sn + Y*cs, Z);
    X += center.X;
    Y += center.Y;
}
template<class T> vector3d<T> crossProductOf(const vector3d<T>& other, const vector3d<T>& self)
{
    return vector3d<T>(-other.Y * self.Z + other.Z * self.Y,
                       -other.Z * self.X + self.Z * other.X,
                       self.Y * -other.X + other.Y * self.X);
}
#endif
template<class T> T lerp(const T&, const T&, float) __attribute__((weak));
} }

#endif
