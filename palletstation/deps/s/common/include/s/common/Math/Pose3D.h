#pragma once

#include "s/common/Math/Vector.h"
#include "s/common/Math/Transform3D.h"
#include "s/common/Math/RPY.h"

namespace s {
namespace common {

class Pose3D
{
public:
    Pose3D() = default;

    Pose3D(double x, double y, double z, double rx, double ry, double rz) :
        _v(Vector3D(x, y, z)),
        _rpy(RPY(rx, ry, rz))
    {}

    Pose3D(const Vector3D& v, const RPY& rpy) :
        _v(v),
        _rpy(rpy)
    {}

    Pose3D(Transform3D tf) :
        _v(tf.translation()),
        _rpy(RPY(tf.rotation()))
    {

    }

    double& operator[](int i)
    {
        if(0 <= i && i <= 2)
        {
            return _v(i);
        }
        else if (3 <= i && i <= 5)
        {
           return _rpy(i-3);
        }
        else
        {
            //S_THROW("Index out of range");
        }
    }

    const double operator[](int i) const
    {
        if(0 <= i && i <= 2)
        {
            double value = _v(i);
            return value;
        }
        else if (3 <= i && i <= 5)
        {
           double value = _rpy(i-3);
           return value;
        }
        else
        {
            //S_THROW("Index out of range");
        }
    }

    Pose3D& operator = (const Pose3D tmp)
    {
        if(this != &tmp)
        {
            _v = Vector3D(tmp.x(), tmp.y(), tmp.z());
            _rpy = RPY(tmp.rx(), tmp.ry(), tmp.rz());
        }
    }

    Vector3D xyz()
    {
        return _v;
    }

    RPY rpy()
    {
        return _rpy;
    }

    Transform3D toTransform3D()
    {
         return Transform3D(_v, _rpy.toRotation3D());
    }

    double x() const{ return _v[0]; }

    double y() const{ return _v[1]; }

    double z() const { return _v[2]; }

    double rx() const{ return _rpy[0]; }

    double ry() const{ return _rpy[1]; }

    double rz() const{ return _rpy[2]; }

private:
     Vector3D _v;
     RPY _rpy;
};

}
}
