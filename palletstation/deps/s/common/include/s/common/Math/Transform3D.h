#pragma once

#include "s/common/Math/Vector.h"
#include "s/common/Math/Rotation3D.h"

namespace s {
namespace common {

class Transform3D : public Matrix4d
{
public:
    Transform3D() : Matrix4d(Matrix4d::identity())
    {
    }

    Transform3D(const Matrix4d& m) : Matrix4d(m)
    {
    }

    Transform3D(const Vector3D& v, const Rotation3D& r) : Matrix4d(Matrix4d::identity())
    {
        _m.block<3, 1>(0, 3) = v.eigen();
        _m.block<3, 3>(0, 0) = r.eigen();
    }

    explicit Transform3D(const Rotation3D& r) : Matrix4d(Matrix4d::identity())
    {
        _m.block<3, 3>(0, 0) = r.eigen();
    }

    explicit Transform3D(const Vector3D& v) : Matrix4d(Matrix4d::identity())
    {
        _m.block<3, 1>(0, 3) = v.eigen();
    }

    template <class ET>
    explicit Transform3D(const Eigen::MatrixBase<ET>& em)
    {
        _m = em;
    }

    Rotation3D rotation() { return Rotation3D(_m.block<3,3>(0,0)); }

    const Rotation3D rotation() const { return Rotation3D(_m.block<3,3>(0,0)); }

    Vector3D translation() { return Vector3D(_m.block<3,1>(0,3)); }

    const Vector3D translation() const { return Vector3D(_m.block<3,1>(0,3)); }
};

using Transform3DList = std::vector<Transform3D, Eigen::aligned_allocator<Transform3D>>;

}}
