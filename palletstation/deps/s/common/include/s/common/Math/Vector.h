#pragma once

#include <Eigen/Dense>
#include <Eigen/Geometry>
#include "s/common/Macro.h"

namespace s {
namespace common {

#define _S_COMMON_V1_C_PARAMS T v1
#define _S_COMMON_V2_C_PARAMS _S_COMMON_V1_C_PARAMS, T v2
#define _S_COMMON_V3_C_PARAMS _S_COMMON_V2_C_PARAMS, T v3
#define _S_COMMON_V4_C_PARAMS _S_COMMON_V3_C_PARAMS, T v4
#define _S_COMMON_V5_C_PARAMS _S_COMMON_V4_C_PARAMS, T v5
#define _S_COMMON_V6_C_PARAMS _S_COMMON_V5_C_PARAMS, T v6

#define _S_COMMON_V1_C_CODE this->operator[](0) = v1;
#define _S_COMMON_V2_C_CODE _S_COMMON_V1_C_CODE; this->operator[](1) = v2;
#define _S_COMMON_V3_C_CODE _S_COMMON_V2_C_CODE; this->operator[](2) = v3;
#define _S_COMMON_V4_C_CODE _S_COMMON_V3_C_CODE; this->operator[](3) = v4;
#define _S_COMMON_V5_C_CODE _S_COMMON_V4_C_CODE; this->operator[](4) = v5;
#define _S_COMMON_V6_C_CODE _S_COMMON_V5_C_CODE; this->operator[](5) = v6;

#define _S_COMMON_GEN_VECTOR_CONSTRUCTOR_CHECK(S) \
    if(S != _v.rows()) \
    { \
        S_ASSERT("Create vector with wrong constructor!"); \
    } \

#define _S_COMMON_GEN_VECTOR_CONSTRUCTOR(S) \
    Vector(_S_COMMON_V##S##_C_PARAMS) \
    { \
        _S_COMMON_GEN_VECTOR_CONSTRUCTOR_CHECK(S) \
        _S_COMMON_V##S##_C_CODE \
    }

/**
 * @brief 3维数组
 */

template <typename T, int S>
class Vector
{
public:
    EIGEN_MAKE_ALIGNED_OPERATOR_NEW

    Vector()
    {
        _v = Eigen::Matrix<T, S, 1>::Zero();
    }

    _S_COMMON_GEN_VECTOR_CONSTRUCTOR(1)
    _S_COMMON_GEN_VECTOR_CONSTRUCTOR(2)
    _S_COMMON_GEN_VECTOR_CONSTRUCTOR(3)
    _S_COMMON_GEN_VECTOR_CONSTRUCTOR(4)

    Vector(const Vector<T, S> &v)
    {
        _v = v.eigen();
    }

    template <class ET>
    explicit Vector(const Eigen::MatrixBase<ET>& ev)
    {
        _v = ev;
    }

    const Eigen::Matrix<T, S, 1> eigen() const
    {
        return _v;
    }

    int size() const { return _v.rows(); }

    const T& operator()(int i) const { return _v(i); }

    T& operator()(int i) { return _v(i); }

    const T& operator[](int i) const { return _v(i); }

    T& operator[](int i) { return _v(i); }

    const T& x() const { return _v.x(); }

    const T& y() const { return _v.y(); }

    const T& z() const { return _v.z(); }

    const T& w() const { return _v.w(); }

    template<typename TC>
    Vector<TC, S> cast() const
    {
        return Vector<TC, S>(_v.template cast<TC>());
    }

    const Vector operator/(T s) const
    {
        return Vector(_v / s);
    }

    const Vector operator*(T s) const
    {
        return Vector(_v * s);
    }

    const Vector operator-( const Vector& b) const
    {
        return Vector(_v - b.eigen());
    }

    const Vector operator+( const Vector& b) const
    {
        return Vector(_v + b.eigen());
    }

    Vector& operator*=(T s)
    {
        _v *= s;
        return *this;
    }

    friend const Vector operator*(T s, const Vector& v)
    {
        return Vector(v.eigen() * s);
    }

    Vector& operator/=(T s)
    {
        _v /= s;
        return *this;
    }

    Vector& operator+=(const Vector& v)
    {
        _v += v.eigen();
        return *this;
    }

    Vector& operator-=(const Vector& v)
    {
        _v -= v.eigen();
        return *this;
    }

    const Vector operator-() const
    {
        return Vector(-_v);
    }

    T norm() const
    {
        return _v.norm();
    }

    void normalize()
    {
        _v.normalize();
    }

    Vector normalized() const
    {
        return Vector(_v.normalized());
    }

    double dot(const Vector& v) const
    {
        return _v.dot(v.eigen());
    }

    Vector cross(const Vector& v) const
    {
        return Vector(_v.cross(v.eigen()));
    }

    double angle(const Vector& v) const
    {
        Vector nv1 = this->normalized();
        v.normalized();
        Vector nv2;
        Vector nn = this->cross(v).normalized();

        return atan2(nn.dot(nv1.cross(nv2)), nv1.dot(nv2));
    }

    static Vector zero()
    {
        return Vector(Eigen::Matrix<T, S, 1>::Zero());
    }

    static Vector unitX()
    {
        return Vector(Eigen::Matrix<T, S, 1>::UnitX());
    }

    static Vector unitY()
    {
        return Vector(Eigen::Matrix<T, S, 1>::UnitY());
    }

    static Vector unitZ()
    {
        return Vector(Eigen::Matrix<T, S, 1>::UnitZ());
    }

    static Vector unitW()
    {
        return Vector(Eigen::Matrix<T, S, 1>::UnitW());
    }

protected:
    Eigen::Matrix<T, S, 1> _v;
};

#define _S_COMMON_GEN_VECTOR_TYPE(T, TNAME, S) \
    using Vector##S##T = Vector<TNAME, S>; \
    using Vector##S##T##List = std::vector<Vector##S##T, Eigen::aligned_allocator<Vector##S##T>>;

#define _S_COMMON_GEN_VECTOR(S) \
    _S_COMMON_GEN_VECTOR_TYPE(i, int,    S) \
    _S_COMMON_GEN_VECTOR_TYPE(f, float,  S) \
    _S_COMMON_GEN_VECTOR_TYPE(d, double, S)

_S_COMMON_GEN_VECTOR(1)
_S_COMMON_GEN_VECTOR(2)
_S_COMMON_GEN_VECTOR(3)
_S_COMMON_GEN_VECTOR(4)

using Vector2D = Vector2d;
using Vector3D = Vector3d;
using Vector4D = Vector4d;

using Vector2DList = std::vector<Vector2D, Eigen::aligned_allocator<Vector2D>>;
using Vector3DList = std::vector<Vector3D, Eigen::aligned_allocator<Vector3D>>;

}}
