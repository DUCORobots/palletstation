#pragma once

#include "s/common/Math/Rotation3D.h"
#include "s/common/Math/Vector.h"

namespace s {
namespace common {

class RPY : public Vector3D
{
public:
    EIGEN_MAKE_ALIGNED_OPERATOR_NEW

    typedef enum ReferenceType
    {
        INTRINSIC = 0,
        EXTRINSIC = 1
    } ReferenceType;

    typedef enum RPYType
    {
        XYZ = 0,
        XZY = 1,
        YXZ = 2,
        YZX = 3,
        ZXY = 4,
        ZYX = 5,
        XYX = 6,
        XZX = 7,
        YXY = 8,
        YZY = 9,
        ZXZ = 10,
        ZYZ = 11
    } RPYType;

    RPY(RPYType rpy_type = RPYType::XYZ, ReferenceType ref_type = ReferenceType::EXTRINSIC) :
        Vector3d(0.0, 0.0, 0.0), _rpy_type(rpy_type), _ref_type(ref_type)
    {
    }

    RPY(double roll, double pitch, double yaw, RPYType rpy_type = RPYType::XYZ, ReferenceType ref_type = ReferenceType::EXTRINSIC) :
        Vector3d(roll, pitch, yaw), _rpy_type(rpy_type), _ref_type(ref_type)
    {
    }

    RPY(Rotation3D r, RPYType rpy_type = RPYType::XYZ, ReferenceType ref_type = ReferenceType::EXTRINSIC);

    const Rotation3D toRotation3D() const;

    RPYType getRPYType() const
    {
        return _rpy_type;
    }

    ReferenceType getReferenceType() const
    {
        return _ref_type;
    }

    double &rx()
    {
        return _v[0];
    }

    double &ry()
    {
        return _v[1];
    }

    double &rz()
    {
        return _v[2];
    }

    void setRPYType(RPYType r) {
        _rpy_type = r;
    }

    void setReferenceType(ReferenceType r) {
        _ref_type = r;
    }

    static Rotation3D fromRPY(RPY v, RPYType rpy_type, ReferenceType ref_type);
    static RPY        toRPY(Rotation3D r, RPYType rpy_type, ReferenceType ref_type);

private:
    RPYType       _rpy_type;
    ReferenceType _ref_type;
};

}    // namespace common
}    // namespace s
