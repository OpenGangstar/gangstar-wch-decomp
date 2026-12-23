// Copyright (C) 2002-2008 Nikolaus Gebhardt
// Altered excerpt of Irrlicht 1.4.2 matrix4.h: rotation setup and matrix product.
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
#ifndef WCH_CORE_MATRIX4_ROTATION_H
#define WCH_CORE_MATRIX4_ROTATION_H

#if defined(__APPLE__)
#include "Matrix4.h"

extern "C" double cos(double);
extern "C" double sin(double);

namespace irr { namespace core {
// iPad 0x5795c: weak, called by Wheel::draw2d and TargetMarker::draw. It has its
// own header because further declarations in Matrix4.h change unrelated units.
template<class T>
CMatrix4<T>& CMatrix4<T>::setRotationRadians(const vector3d<T>& rotation)
{
    const double cr = cos(rotation.X);
    const double sr = sin(rotation.X);
    const double cp = cos(rotation.Y);
    const double sp = sin(rotation.Y);
    const double cy = cos(rotation.Z);
    const double sy = sin(rotation.Z);

    M[0] = (T)(cp * cy);
    M[1] = (T)(cp * sy);
    M[2] = (T)(-sp);

    const double srsp = sr * sp;
    const double crsp = cr * sp;

    M[4] = (T)(srsp * cy - cr * sy);
    M[5] = (T)(srsp * sy + cr * cy);
    M[6] = (T)(sr * cp);

    M[8] = (T)(crsp * cy + sr * sy);
    M[9] = (T)(crsp * sy - sr * cy);
    M[10] = (T)(cr * cp);
    definitelyIdentityMatrix = false;
    return *this;
}
} }

// iPad 0x57ab8: CMatrix4<float>::operator*(const CMatrix4<float>&) const, weak,
// called by Wheel::draw2d. Defined by symbol, because a further declaration in
// Matrix4.h changes the operand order of unrelated units (SideMission.cpp).
extern "C" irr::core::CMatrix4<float> _ZNK3irr4core8CMatrix4IfEmlERKS2_(
    const irr::core::CMatrix4<float>& a, const irr::core::CMatrix4<float>& b) __attribute__((weak));
irr::core::CMatrix4<float> _ZNK3irr4core8CMatrix4IfEmlERKS2_(
    const irr::core::CMatrix4<float>& a, const irr::core::CMatrix4<float>& b)
{
    typedef irr::core::CMatrix4<float> Matrix;
    // The identity flag is private: it is the byte after the sixteen elements.
    if (reinterpret_cast<const unsigned char*>(&a)[64])
        return Matrix(b, Matrix::EM4CONST_COPY);
    if (reinterpret_cast<const unsigned char*>(&b)[64])
        return Matrix(a, Matrix::EM4CONST_COPY);
    Matrix product(Matrix::EM4CONST_NOTHING);
    product.mutableElement(0) = a[0]*b[0] + a[4]*b[1] + a[8]*b[2] + a[12]*b[3];
    product.mutableElement(1) = a[1]*b[0] + a[5]*b[1] + a[9]*b[2] + a[13]*b[3];
    product.mutableElement(2) = a[2]*b[0] + a[6]*b[1] + a[10]*b[2] + a[14]*b[3];
    product.mutableElement(3) = a[3]*b[0] + a[7]*b[1] + a[11]*b[2] + a[15]*b[3];
    product.mutableElement(4) = a[0]*b[4] + a[4]*b[5] + a[8]*b[6] + a[12]*b[7];
    product.mutableElement(5) = a[1]*b[4] + a[5]*b[5] + a[9]*b[6] + a[13]*b[7];
    product.mutableElement(6) = a[2]*b[4] + a[6]*b[5] + a[10]*b[6] + a[14]*b[7];
    product.mutableElement(7) = a[3]*b[4] + a[7]*b[5] + a[11]*b[6] + a[15]*b[7];
    product.mutableElement(8) = a[0]*b[8] + a[4]*b[9] + a[8]*b[10] + a[12]*b[11];
    product.mutableElement(9) = a[1]*b[8] + a[5]*b[9] + a[9]*b[10] + a[13]*b[11];
    product.mutableElement(10) = a[2]*b[8] + a[6]*b[9] + a[10]*b[10] + a[14]*b[11];
    product.mutableElement(11) = a[3]*b[8] + a[7]*b[9] + a[11]*b[10] + a[15]*b[11];
    product.mutableElement(12) = a[0]*b[12] + a[4]*b[13] + a[8]*b[14] + a[12]*b[15];
    product.mutableElement(13) = a[1]*b[12] + a[5]*b[13] + a[9]*b[14] + a[13]*b[15];
    product.mutableElement(14) = a[2]*b[12] + a[6]*b[13] + a[10]*b[14] + a[14]*b[15];
    product.mutableElement(15) = a[3]*b[12] + a[7]*b[13] + a[11]*b[14] + a[15]*b[15];
    return Matrix(product, Matrix::EM4CONST_COPY);
}
#endif

#endif
