#include "s/common/Math/RPY.h"

using namespace s::common;

RPY::RPY(Rotation3D r, RPYType rpy_type, ReferenceType ref_type) : _rpy_type(rpy_type), _ref_type(ref_type)
{
    // TODO
    if((_rpy_type == RPYType::XYZ && _ref_type == ReferenceType::EXTRINSIC) || (_rpy_type == RPYType::ZYX && _ref_type == ReferenceType::INTRINSIC))
    {
        // Eigen::Vector3d zyx = 180.0 * r.eigen().eulerAngles(2,1,0) /3.1415926;
        //_rpy = Vector3D(zyx[2], zyx[1], zyx[0]);

        double zer = 1e-8;
        double rx  = 0;
        double ry  = 0;
        double rz  = 0;
        ry         = atan2(-r(2, 0), sqrt(r(0, 0) * r(0, 0) + r(1, 0) * r(1, 0)));
        if(ry < M_PI / 2 + zer && ry > M_PI / 2 - zer)
        {
            ry = M_PI / 2;
            rx = atan2(r(0, 1), r(1, 1));
            rz = 0;
        }
        else if(ry > -M_PI / 2 - zer && ry < -M_PI / 2 + zer)
        {
            ry = -M_PI / 2;
            rx = -atan2(r(0, 1), r(1, 1));
            rz = 0;
        }
        else
        {
            rz = atan2(r(1, 0) / cos(ry), r(0, 0) / cos(ry));
            rx = atan2(r(2, 1) / cos(ry), r(2, 2) / cos(ry));
        }

        rx = rx / M_PI * 180;
        ry = ry / M_PI * 180;
        rz = rz / M_PI * 180;

        _v[0] = rx;
        _v[1] = ry;
        _v[2] = rz;
    }
    else
    {
        S_ASSERT("Unsupported RPYType & ReferenceType");
    }
}

const Rotation3D RPY::toRotation3D() const
{
    // TODO
    if((_rpy_type == RPYType::XYZ && _ref_type == ReferenceType::EXTRINSIC) || (_rpy_type == RPYType::ZYX && _ref_type == ReferenceType::INTRINSIC))
    {
        // Eigen::Vector3d eulerAngle = _rpy.eigen() / 180.0 * 3.1415926;
        //
        // Eigen::AngleAxisd rollAngle(Eigen::AngleAxisd(eulerAngle(0),Eigen::Vector3d::UnitX()));
        // Eigen::AngleAxisd pitchAngle(Eigen::AngleAxisd(eulerAngle(1),Eigen::Vector3d::UnitY()));
        // Eigen::AngleAxisd yawAngle(Eigen::AngleAxisd(eulerAngle(2),Eigen::Vector3d::UnitZ()));
        //
        // Eigen::Matrix3d rotation_matrix;
        // rotation_matrix=yawAngle*pitchAngle*rollAngle;
        //
        // return Rotation3D(rotation_matrix);

        Rotation3D r;
        r(0, 0) = cos(_v[2] / 180 * M_PI) * cos(_v[1] / 180 * M_PI);
        r(0, 1) = cos(_v[2] / 180 * M_PI) * sin(_v[1] / 180 * M_PI) * sin(_v[0] / 180 * M_PI) - sin(_v[2] / 180 * M_PI) * cos(_v[0] / 180 * M_PI);
        r(0, 2) = cos(_v[2] / 180 * M_PI) * sin(_v[1] / 180 * M_PI) * cos(_v[0] / 180 * M_PI) + sin(_v[2] / 180 * M_PI) * sin(_v[0] / 180 * M_PI);
        r(1, 0) = sin(_v[2] / 180 * M_PI) * cos(_v[1] / 180 * M_PI);
        r(1, 1) = sin(_v[2] / 180 * M_PI) * sin(_v[1] / 180 * M_PI) * sin(_v[0] / 180 * M_PI) + cos(_v[2] / 180 * M_PI) * cos(_v[0] / 180 * M_PI);
        r(1, 2) = sin(_v[2] / 180 * M_PI) * sin(_v[1] / 180 * M_PI) * cos(_v[0] / 180 * M_PI) - cos(_v[2] / 180 * M_PI) * sin(_v[0] / 180 * M_PI);
        r(2, 0) = -sin(_v[1] / 180 * M_PI);
        r(2, 1) = cos(_v[1] / 180 * M_PI) * sin(_v[0] / 180 * M_PI);
        r(2, 2) = cos(_v[1] / 180 * M_PI) * cos(_v[0] / 180 * M_PI);
        return (r);
    }
    else
    {
        S_ASSERT("Unsupported RPYType & ReferenceType");
    }
    return Rotation3D();
}

Rotation3D RPY::fromRPY(RPY v, s::common::RPY::RPYType rpy_type, s::common::RPY::ReferenceType ref_type)
{
    double     r1    = v.rx() * M_PI / 180;
    double     r2    = v.ry() * M_PI / 180;
    double     r3    = v.rz() * M_PI / 180;
    Matrix4d   trans = Matrix4d::identity();
    Rotation3D rm_r1 = Rotation3D();
    Rotation3D rm_r2 = Rotation3D();
    Rotation3D rm_r3 = Rotation3D();
    Rotation3D m     = Rotation3D();
    switch(rpy_type)
    {
        case s::common::RPY::RPYType::XYZ: {
            rm_r1 = Rotation3D::RotX(r1);
            rm_r2 = Rotation3D::RotY(r2);
            rm_r3 = Rotation3D::RotZ(r3);
            break;
        }
        case s::common::RPY::RPYType::XZY: {
            rm_r1 = Rotation3D::RotX(r1);
            rm_r2 = Rotation3D::RotZ(r2);
            rm_r3 = Rotation3D::RotY(r3);
            break;
        }
        case s::common::RPY::RPYType::YXZ: {
            rm_r1 = Rotation3D::RotY(r1);
            rm_r2 = Rotation3D::RotX(r2);
            rm_r3 = Rotation3D::RotZ(r3);
            break;
        }
        case s::common::RPY::RPYType::YZX: {
            rm_r1 = Rotation3D::RotY(r1);
            rm_r2 = Rotation3D::RotZ(r2);
            rm_r3 = Rotation3D::RotX(r3);
            break;
        }
        case s::common::RPY::RPYType::ZXY: {
            rm_r1 = Rotation3D::RotZ(r1);
            rm_r2 = Rotation3D::RotX(r2);
            rm_r3 = Rotation3D::RotY(r3);
            break;
        }
        case s::common::RPY::RPYType::ZYX: {
            rm_r1 = Rotation3D::RotZ(r1);
            rm_r2 = Rotation3D::RotY(r2);
            rm_r3 = Rotation3D::RotX(r3);
            break;
        }
        case s::common::RPY::RPYType::XYX: {
            rm_r1 = Rotation3D::RotX(r1);
            rm_r2 = Rotation3D::RotY(r2);
            rm_r3 = Rotation3D::RotX(r3);
            break;
        }
        case s::common::RPY::RPYType::XZX: {
            rm_r1 = Rotation3D::RotX(r1);
            rm_r2 = Rotation3D::RotZ(r2);
            rm_r3 = Rotation3D::RotX(r3);
            break;
        }
        case s::common::RPY::RPYType::YXY: {
            rm_r1 = Rotation3D::RotY(r1);
            rm_r2 = Rotation3D::RotX(r2);
            rm_r3 = Rotation3D::RotY(r3);
            break;
        }
        case s::common::RPY::RPYType::YZY: {
            rm_r1 = Rotation3D::RotY(r1);
            rm_r2 = Rotation3D::RotZ(r2);
            rm_r3 = Rotation3D::RotY(r3);
            break;
        }
        case s::common::RPY::RPYType::ZXZ: {
            rm_r1 = Rotation3D::RotZ(r1);
            rm_r2 = Rotation3D::RotX(r2);
            rm_r3 = Rotation3D::RotZ(r3);
            break;
        }
        case s::common::RPY::RPYType::ZYZ: {
            rm_r1 = Rotation3D::RotZ(r1);
            rm_r2 = Rotation3D::RotY(r2);
            rm_r3 = Rotation3D::RotZ(r3);
            break;
        }
    }

    switch(rpy_type)
    {
        case s::common::RPY::RPYType::XYZ:
        case s::common::RPY::RPYType::XZY:
        case s::common::RPY::RPYType::YXZ:
        case s::common::RPY::RPYType::YZX:
        case s::common::RPY::RPYType::ZXY:
        case s::common::RPY::RPYType::ZYX:
        case s::common::RPY::RPYType::XYX:
        case s::common::RPY::RPYType::XZX:
        case s::common::RPY::RPYType::YXY:
        case s::common::RPY::RPYType::YZY:
        case s::common::RPY::RPYType::ZXZ:
        case s::common::RPY::RPYType::ZYZ: {
            if(ref_type == s::common::RPY::ReferenceType::EXTRINSIC) { m = rm_r3.eigen() * rm_r2.eigen() * rm_r1.eigen(); }
            else
            {
                m = rm_r1.eigen() * rm_r2.eigen() * rm_r3.eigen();
            }
            break;
        }
    }
    return m;
}

RPY RPY::toRPY(Rotation3D r, s::common::RPY::RPYType rpy_type, s::common::RPY::ReferenceType ref_type)
{
    double r1;
    double r2;
    double r3;
    double eps = 1e-9;

    switch(rpy_type)
    {
        case s::common::RPY::RPYType::XYZ:
        case s::common::RPY::RPYType::ZYX: {
            if((rpy_type == s::common::RPY::RPYType::XYZ && ref_type == s::common::RPY::ReferenceType::EXTRINSIC) ||
               (rpy_type == s::common::RPY::RPYType::ZYX && ref_type == s::common::RPY::ReferenceType::INTRINSIC))
            {
                // XYZ_E,ZYX_I
                r2 = atan2(-r(2, 0), sqrt(r(0, 0) * r(0, 0) + r(1, 0) * r(1, 0)));

                if(r2 < M_PI / 2 + eps && r2 > M_PI / 2 - eps)
                {
                    r2 = M_PI / 2;
                    r1 = atan2(-r(1, 2), r(1, 1));
                    r3 = 0;
                }
                else if(r2 > (-M_PI / 2 - eps) && r2 < (-M_PI / 2 + eps))
                {
                    r2 = -M_PI / 2;
                    r1 = atan2(-r(1, 2), r(1, 1));
                    r3 = 0;
                }
                else
                {
                    double c2 = cos(r2);
                    r3        = atan2(r(1, 0) / c2, r(0, 0) / c2);
                    r1        = atan2(r(2, 1) / c2, r(2, 2) / c2);
                }
            }
            else
            {
                // XYZ_I,ZYX_E
                r2 = atan2(r(0, 2), sqrt(r(1, 2) * r(1, 2) + r(2, 2) * r(2, 2)));

                if(r2 < M_PI / 2 + eps && r2 > M_PI / 2 - eps)
                {
                    r2 = M_PI / 2;
                    r1 = atan2(r(1, 0), r(1, 1));
                    r3 = 0;
                }
                else if(r2 > (-M_PI / 2 - eps) && r2 < (-M_PI / 2 + eps))
                {
                    r2 = -M_PI / 2;
                    r1 = atan2(r(1, 0), r(1, 1));
                    r3 = 0;
                }
                else
                {
                    double c2 = cos(r2);
                    r3        = atan2(-r(1, 2) / c2, r(2, 2) / c2);
                    r1        = atan2(-r(0, 1) / c2, r(0, 0) / c2);
                }
            }
            break;
        }
        case s::common::RPY::RPYType::XZY:
        case s::common::RPY::RPYType::YZX: {
            if((rpy_type == s::common::RPY::RPYType::XZY && ref_type == s::common::RPY::ReferenceType::EXTRINSIC) ||
               (rpy_type == s::common::RPY::RPYType::YZX && ref_type == s::common::RPY::ReferenceType::INTRINSIC))
            {    // XZY_E,YZX_I
                r2 = atan2(r(1, 0), sqrt(r(1, 1) * r(1, 1) + r(1, 2) * r(1, 2)));

                if(r2 < M_PI / 2 + eps && r2 > M_PI / 2 - eps)
                {
                    r2 = M_PI / 2;
                    r1 = atan2(r(2, 1), r(2, 2));
                    r3 = 0;
                }
                else if(r2 > (-M_PI / 2 - eps) && r2 < (-M_PI / 2 + eps))
                {
                    r2 = -M_PI / 2;
                    r1 = atan2(r(2, 1), r(2, 2));
                    r3 = 0;
                }
                else
                {
                    double c2 = cos(r2);
                    r3        = atan2(-r(2, 0) / c2, r(0, 0) / c2);
                    r1        = atan2(-r(1, 2) / c2, r(1, 1) / c2);
                }
            }
            else
            {
                // YZX_E,XZY_I
                r2 = atan2(-r(0, 1), sqrt(r(0, 0) * r(0, 0) + r(0, 2) * r(0, 2)));
                if(r2 < M_PI / 2 + eps && r2 > M_PI / 2 - eps)
                {
                    r2 = M_PI / 2;
                    r1 = atan2(-r(2, 0), r(2, 2));
                    r3 = 0;
                }
                else if(r2 > (-M_PI / 2 - eps) && r2 < (-M_PI / 2 + eps))
                {
                    r2 = -M_PI / 2;
                    r1 = atan2(-r(2, 0), r(2, 2));
                    r3 = 0;
                }
                else
                {
                    double c2 = cos(r2);
                    r3        = atan2(r(2, 1) / c2, r(1, 1) / c2);
                    r1        = atan2(r(0, 2) / c2, r(0, 0) / c2);
                }
            }
            break;
        }
        case s::common::RPY::RPYType::YXZ:
        case s::common::RPY::RPYType::ZXY: {
            if((rpy_type == s::common::RPY::RPYType::YXZ && ref_type == s::common::RPY::ReferenceType::EXTRINSIC) ||
               (rpy_type == s::common::RPY::RPYType::ZXY && ref_type == s::common::RPY::ReferenceType::INTRINSIC))
            {
                // YXZ_E,ZXY_I
                r2 = atan2(r(2, 1), sqrt(r(2, 0) * r(2, 0) + r(2, 2) * r(2, 2)));

                if(r2 < M_PI / 2 + eps && r2 > M_PI / 2 - eps)
                {
                    r2 = M_PI / 2;
                    r1 = atan2(r(0, 2), r(0, 0));
                    r3 = 0;
                }
                else if(r2 > (-M_PI / 2 - eps) && r2 < (-M_PI / 2 + eps))
                {
                    r2 = -M_PI / 2;
                    r1 = atan2(r(0, 2), r(0, 0));
                    r3 = 0;
                }
                else
                {
                    double c2 = cos(r2);
                    r1        = atan2(-r(2, 0) / c2, r(2, 2) / c2);
                    r3        = atan2(-r(0, 1) / c2, r(1, 1) / c2);
                }
            }
            else
            {    // ZXY_E,YXZ_I
                r2 = atan2(-r(1, 2), sqrt(r(0, 2) * r(0, 2) + r(2, 2) * r(2, 2)));

                if(r2 < M_PI / 2 + eps && r2 > M_PI / 2 - eps)
                {
                    r2 = M_PI / 2;
                    r1 = atan2(-r(0, 1), r(0, 0));
                    r3 = 0;
                }
                else if(r2 > (-M_PI / 2 - eps) && r2 < (-M_PI / 2 + eps))
                {
                    r2 = -M_PI / 2;
                    r1 = atan2(-r(0, 1), r(0, 0));
                    r3 = 0;
                }
                else
                {
                    double c2 = cos(r2);
                    r3        = atan2(r(0, 2) / c2, r(2, 2) / c2);
                    r1        = atan2(r(1, 0) / c2, r(1, 1) / c2);
                }
            }
            break;
        }
        case s::common::RPY::RPYType::XYX: {
            r2 = atan2(sqrt(r(0, 1) * r(0, 1) + r(0, 2) * r(0, 2)), r(0, 0));

            if(r2 < eps && r2 > -eps)
            {
                r2 = 0;
                r1 = atan2(-r(1, 2), r(1, 1));
                r3 = 0;
            }
            else
            {
                double s2 = sin(r2);
                r3        = atan2(r(1, 0), -r(2, 0));
                r1        = atan2(r(0, 1) / s2, r(0, 2) / s2);
            }
            break;
        }
        case s::common::RPY::RPYType::XZX: {
            r2 = atan2(sqrt(r(0, 1) * r(0, 1) + r(0, 2) * r(0, 2)), r(0, 0));

            if(r2 < eps && r2 > -eps)
            {
                r2 = 0;
                r1 = atan2(r(2, 1), r(2, 2));
                r3 = 0;
            }
            else
            {
                double s2 = sin(r2);
                r3        = atan2(r(2, 0) / s2, r(1, 0) / s2);
                r1        = atan2(r(0, 2) / s2, -r(0, 1) / s2);
            }
            break;
        }
        case s::common::RPY::RPYType::YXY: {
            r2 = atan2(sqrt(r(1, 0) * r(1, 0) + r(1, 2) * r(1, 2)), r(1, 1));

            if(r2 < eps && r2 > -eps)
            {
                r2 = 0;
                r1 = atan2(r(0, 2), r(0, 0));
                r3 = 0;
            }
            else
            {
                double s2 = sin(r2);
                r3        = atan2(r(0, 1) / s2, r(2, 1) / s2);
                r1        = atan2(r(1, 0) / s2, -r(1, 2) / s2);
            }
            break;
        }
        case s::common::RPY::RPYType::YZY: {
            r2 = atan2(sqrt(r(1, 0) * r(1, 0) + r(1, 2) * r(1, 2)), r(1, 1));

            if(r2 < eps && r2 > -eps)
            {
                r2 = 0;
                r1 = atan2(-r(2, 0), r(2, 2));
                r3 = 0;
            }
            else
            {
                double s2 = sin(r2);
                r3        = atan2(r(2, 1) / s2, -r(0, 1) / s2);
                r1        = atan2(r(1, 2) / s2, r(1, 0) / s2);
            }
            break;
        }
        case s::common::RPY::RPYType::ZXZ: {
            r2 = atan2(sqrt(r(2, 0) * r(2, 0) + r(2, 1) * r(2, 1)), r(2, 2));

            if(r2 < eps && r2 > -eps)
            {
                r2 = 0;
                r1 = atan2(-r(0, 1), r(0, 0));
                r3 = 0;
            }
            else
            {
                double s2 = sin(r2);
                r3        = atan2(r(0, 2) / s2, -r(1, 2) / s2);
                r1        = atan2(r(2, 0) / s2, r(2, 1) / s2);
            }
            break;
        }
        case s::common::RPY::RPYType::ZYZ: {
            r2 = atan2(sqrt(r(2, 0) * r(2, 0) + r(2, 1) * r(2, 1)), r(2, 2));

            if(r2 < eps && r2 > -eps)
            {
                r2 = 0;
                r1 = atan2(r(1, 0), r(1, 1));
                r3 = 0;
            }
            else
            {
                double s2 = sin(r2);
                r3        = atan2(r(1, 2) / s2, r(0, 2) / s2);
                r1        = atan2(r(2, 1) / s2, -r(2, 0) / s2);
            }
            break;
        }
    }
    if(rpy_type == s::common::RPY::RPYType::XYZ || rpy_type == s::common::RPY::RPYType::XZY || rpy_type == s::common::RPY::RPYType::YXZ ||
       rpy_type == s::common::RPY::RPYType::YZX || rpy_type == s::common::RPY::RPYType::ZXY || rpy_type == s::common::RPY::RPYType::ZYX ||
       rpy_type == s::common::RPY::RPYType::XYX || rpy_type == s::common::RPY::RPYType::XZX || rpy_type == s::common::RPY::RPYType::YXY ||
       rpy_type == s::common::RPY::RPYType::YZY || rpy_type == s::common::RPY::RPYType::ZXZ || rpy_type == s::common::RPY::RPYType::ZYZ)
    {
        if(ref_type == s::common::RPY::ReferenceType::INTRINSIC) { std::swap(r1, r3); }
    }

    return RPY(r1 * 180 / M_PI, r2 * 180 / M_PI, r3 * 180 / M_PI);
}
