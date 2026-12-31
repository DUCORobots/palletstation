#pragma once

#include "s/common/Math/LinearAlgebra.h"
#include "s/common/Math/Matrix.h"
#include "s/common/Math/Vector.h"

#include <Eigen/Dense>
#include <limits>

namespace s {
namespace common {

class Rotation3D : public Matrix3d
{
public:
    EIGEN_MAKE_ALIGNED_OPERATOR_NEW

    Rotation3D() : Matrix3d(Matrix3d::identity()) {}

    Rotation3D(const Matrix3d& m) : Matrix3d(m) {}

    Rotation3D(double r11, double r12, double r13, double r21, double r22, double r23, double r31, double r32, double r33) :
        Matrix3d(r11, r12, r13, r21, r22, r23, r31, r32, r33)
    {
    }

    Rotation3D(const Vector3d& i, const Vector3d& j, const Vector3d& k)
    {
        _m.col(0) = i.eigen();
        _m.col(1) = j.eigen();
        _m.col(2) = k.eigen();
    }

    template <class T>
    Rotation3D(const Eigen::MatrixBase<T>& m) : Matrix3d(m)
    {
    }

    bool equal(const Rotation3D& rot, const double precision = std::numeric_limits<double>::epsilon()) const
    {
        for(int i = 0; i < 3; i++)
            for(int j = 0; j < 3; j++)
                if(fabs(_m(i, j) - rot(i, j)) > precision) return false;
        return true;
    }

    bool isProperRotation() const;

    bool                                isProperRotation(double precision) const;
    inline static s::common::Rotation3D RotX(const double angle)
    {
        s::common::Rotation3D tmp = Rotation3D();
        double                ct  = cos(angle);
        double                st  = sin(angle);
        tmp(1, 1)                 = ct;
        tmp(1, 2)                 = -st;
        tmp(2, 1)                 = st;
        tmp(2, 2)                 = ct;
        return tmp;
    }

    inline static s::common::Rotation3D RotY(const double angle)
    {
        s::common::Rotation3D tmp = Rotation3D();
        double                ct  = cos(angle);
        double                st  = sin(angle);
        tmp(0, 0)                 = ct;
        tmp(0, 2)                 = st;
        tmp(2, 0)                 = -st;
        tmp(2, 2)                 = ct;
        return tmp;
    }

    inline static s::common::Rotation3D RotZ(const double angle)
    {
        s::common::Rotation3D tmp = Rotation3D();
        double                ct  = cos(angle);
        double                st  = sin(angle);
        tmp(0, 0)                 = ct;
        tmp(0, 1)                 = -st;
        tmp(1, 0)                 = st;
        tmp(1, 1)                 = ct;
        return tmp;
    }
};

typedef std::vector<Rotation3D, Eigen::aligned_allocator<Rotation3D>> Rotation3DList;

}    // namespace common
}    // namespace s
