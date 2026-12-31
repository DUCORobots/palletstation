#include <iostream>

#include "s/common/Math/Vector.h"
#include "s/common/Math/Matrix.h"
#include "s/common/Math/Transform3D.h"
#include "s/common/Math/Pose3D.h"

using namespace s::common;

int main(int argc, char* argv[])
{
    Vector3D v(1,2,3);
    Vector3D vv(v);
    vv = v;
    v[0] = 1;
    v[1] = 2;
    v[2] = 3;
    std::cout << v.size() << std::endl;
    std::cout << v(0) << std::endl;
    std::cout << v(1) << std::endl;
    std::cout << v(2) << std::endl;
    Eigen::Vector3d ev(1,2,3);
    Vector3d v2(ev);
    std::cout << v2(0) << std::endl;
    std::cout << v2(1) << std::endl;
    std::cout << v2(2) << std::endl;
    Vector3d v3(v2);
    std::cout << v3(0) << std::endl;
    std::cout << v3(1) << std::endl;
    std::cout << v3(2) << std::endl;

    auto v231 = v2.cross(v3);
    auto v232 = v2.dot(v3);
    auto v233 = v2.angle(v3);

    std::cout << v231.eigen() << std::endl;
    std::cout << v232 << std::endl;
    std::cout << v233 << std::endl;

    Matrix2d m21(1,2,3,4);
    Matrix2d m22(1,2,3,4);
    auto m23 = m21*m22;
    std::cout << m23.eigen() << std::endl;

    Matrix4d m44 = Matrix4d::identity();
    Vector4d v4(1,2,3,4);
    auto v44 = m44*v4;
    std::cout << v44.eigen() << std::endl;

    Transform3D tf1;
    Transform3D tf2;
    auto tf3 = tf1 * tf2;
    tf3.eigen();
    Pose3D pose(1,2,3,4,5,6);
    auto a = pose.toTransform3D().eigen();
    std::cout << a << std::endl;

    tf3.transpose();
    tf3.transposed();
    tf3.inverse();
    tf3.inversed();

    tf3.eigen();

    Eigen::Vector4d ev2;
    ev.x();
    ev.y();
    ev.z();

    v4.x();
    v4.y();
    v4.z();
    v4.w();
    v4.unitX();
    v4.unitY();
    v4.unitZ();
    v4.unitW();

    v3*(int)3;
    3*v3;

    ev2.cast<float>();

    Eigen::Matrix<double,4,1> evv;
    evv.cast<float>();

    auto v4f = v4.cast<float>();

    m44.block<1,1>(1,1);

    return 0;
}
