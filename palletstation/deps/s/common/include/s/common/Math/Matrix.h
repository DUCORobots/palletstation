#pragma once

#include <Eigen/Dense>
#include <Eigen/Geometry>

#include "s/common/Math/Vector.h"

namespace s {
namespace common {

#define _S_COMMON_M2_C_PARAMS T m1, T m2, T m3, T m4
#define _S_COMMON_M3_C_PARAMS _S_COMMON_M2_C_PARAMS, T m5, T m6, T m7, T m8, T m9
#define _S_COMMON_M4_C_PARAMS _S_COMMON_M3_C_PARAMS, T m10, T m11, T m12, T m13, T m14, T m15, T m16

#define _S_COMMON_M2_C_CODE this->_m << m1 , m2 , m3 , m4
#define _S_COMMON_M3_C_CODE _S_COMMON_M2_C_CODE, m5 , m6 , m7 , m8 , m9
#define _S_COMMON_M4_C_CODE _S_COMMON_M3_C_CODE, m10 , m11 , m12 , m13 , m14 , m15 , m16

#define _S_COMMON_GEN_MATRIX_CONSTRUCTOR_CHECK(S) \
    if(S != _m.rows() || S != _m.cols()) \
    { \
        S_ASSERT("Create matrix with wrong constructor!"); \
    }

#define _S_COMMON_GEN_MATRIX_CONSTRUCTOR(S) \
    Matrix(_S_COMMON_M##S##_C_PARAMS) \
    { \
        _S_COMMON_GEN_MATRIX_CONSTRUCTOR_CHECK(S) \
        _S_COMMON_M##S##_C_CODE; \
    }

template <typename T, int R, int C>
class Matrix
{
public:
    EIGEN_MAKE_ALIGNED_OPERATOR_NEW

    Matrix()
    {
        _m = Eigen::Matrix<T, R, C>::Zero();
    }

    _S_COMMON_GEN_MATRIX_CONSTRUCTOR(2)
    _S_COMMON_GEN_MATRIX_CONSTRUCTOR(3)
    _S_COMMON_GEN_MATRIX_CONSTRUCTOR(4)

    Matrix(const Matrix &m)
    {
        _m = m.eigen();
    }

    template <class ET>
    explicit Matrix(const Eigen::MatrixBase<ET>& m)
    {
        _m = m;
    }

    const Eigen::Matrix<T, R, C> eigen() const
    {
        return _m;
    }

    int rows() const { return _m.rows(); }

    int cols() const { return _m.cols(); }

    const T& operator()(int i, int j) const { return _m(i, j); }

    T& operator()(int i, int j) { return _m(i, j); }

    const T& operator[](int i) const { return _m[i]; }

    T& operator[](int i) { return _m[i]; }

    template<typename TC>
    Matrix<TC, R, C> cast() const
    {
        return Matrix<TC, R, C>(_m.template cast<TC>());
    }

    template<int MR, int MC>
    Matrix<T, MR, MC> block(int row, int col) const
    {
        return Matrix<T, MR, MC>(_m.template block<MR, MC>(row, col));
    }

    const Vector<T, C> row(int i) const
    {
        return Vector<T, C>(_m.row(i).transpose());
    }

    const Vector<T, R> col(int i) const
    {
        return Vector<T, C>(_m.col(i));
    }

    const Matrix operator/(T s) const
    {
        return Matrix(_m / s);
    }

    const Matrix operator*(T s) const
    {
        return Matrix(_m * s);
    }

    friend const Matrix operator*(T s, const Matrix& m)
    {
        return Matrix(m.eigen() * s);
    }

    const Matrix operator-( const Matrix& m) const
    {
        return Matrix(_m - m.eigen());
    }

    const Matrix operator+( const Matrix& m) const
    {
        return Matrix(_m + m.eigen());
    }

    const Matrix operator*(const Matrix& m) const
    {
        return Matrix(_m * m.eigen());
    }

    const Vector<T, R> operator*(const Vector<T, C>& v) const
    {
        return Vector<T, R>(_m * v.eigen());
    }

    Matrix& operator*=(T s)
    {
        _m *= s;
        return *this;
    }

    Matrix& operator/=(T s)
    {
        _m /= s;
        return *this;
    }

    Matrix& operator+=(const Matrix& m)
    {
        _m += m.eigen();
        return *this;
    }

    Matrix& operator-=(const Matrix& m)
    {
        _m -= m.eigen();
        return *this;
    }

    const Matrix operator-() const
    {
        return Matrix(-_m);
    }

    void inverse()
    {
        _m = _m.inverse().eval();
    }

    Matrix inversed() const
    {
        return Matrix(_m.inverse());
    }

    void transpose()
    {
        _m.transposeInPlace();
    }

    Matrix transposed() const
    {
        return Matrix(_m.transpose());
    }

    static Matrix zero()
    {
        return Matrix(Eigen::Matrix<T, R, C>::Zero());
    }

    static Matrix identity()
    {
        return Matrix(Eigen::Matrix<T, R, C>::Identity());
    }

protected:
    Eigen::Matrix<T, R, C> _m;
};

#define _S_COMMON_GEN_MATRIX_TYPE(T, TNAME, S) \
    using Matrix##S##T = Matrix<TNAME, S, S>; \
    using Matrix##S##T##List = std::vector<Matrix##S##T, Eigen::aligned_allocator<Matrix##S##T>>;

#define _S_COMMON_GEN_MATRIX(S) \
    _S_COMMON_GEN_MATRIX_TYPE(i, int,    S) \
    _S_COMMON_GEN_MATRIX_TYPE(f, float,  S) \
    _S_COMMON_GEN_MATRIX_TYPE(d, double, S)

_S_COMMON_GEN_MATRIX(2)
_S_COMMON_GEN_MATRIX(3)
_S_COMMON_GEN_MATRIX(4)

}}
