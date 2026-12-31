#pragma once

#include <gtest/gtest.h>
#include "s/common/Math/Vector.h"

using namespace s::common;

TEST(Vector, Vector2dConstructor)
{
    Eigen::Vector2d ev(1.1, 2.2);
    Vector2d v1(1.1, 2.2);
    Vector2d v2(v1);
    Vector2d v3(ev);
    for(int i = 0; i < ev.size(); i++)
    {
        EXPECT_NEAR(v1[i], ev[i], 1e-6);
        EXPECT_NEAR(v2[i], ev[i], 1e-6);
        EXPECT_NEAR(v3[i], ev[i], 1e-6);
    }
}

TEST(Vector, Vector3dConstructor)
{
    Eigen::Vector3d ev(1.1, 2.2, 3.3);
    Vector3d v1(1.1, 2.2, 3.3);
    Vector3d v2(v1);
    Vector3d v3(ev);
    for(int i = 0; i < ev.size(); i++)
    {
        EXPECT_NEAR(v1[i], ev[i], 1e-6);
        EXPECT_NEAR(v2[i], ev[i], 1e-6);
        EXPECT_NEAR(v3[i], ev[i], 1e-6);
    }
}

TEST(Vector, Vector4dConstructor)
{
    Eigen::Vector4d ev(1.1, 2.2, 3.3, 4.4);
    Vector4d v1(1.1, 2.2, 3.3, 4.4);
    Vector4d v2(v1);
    Vector4d v3(ev);
    for(int i = 0; i < ev.size(); i++)
    {
        EXPECT_NEAR(v1[i], ev[i], 1e-6);
        EXPECT_NEAR(v2[i], ev[i], 1e-6);
        EXPECT_NEAR(v3[i], ev[i], 1e-6);
    }
}

TEST(Vector, VectorCross)
{
    Eigen::Vector3d ev1(1.1, 2.2, 3.3);
    Eigen::Vector3d ev2(-4.4, -5.5, -6.6);
    Vector3d v1(1.1, 2.2, 3.3);
    Vector3d v2(-4.4, -5.5, -6.6);
    Eigen::Vector3d ev = ev1.cross(ev2);
    Vector3d v = v1.cross(v2);
    for(int i = 0; i < ev.size(); i++)
    {
        EXPECT_NEAR(v[i], ev[i], 1e-6);
    }
}

TEST(Vector, VectorDot)
{
    Eigen::Vector3d ev1(1.1, 2.2, 3.3);
    Eigen::Vector3d ev2(-4.4, -5.5, -6.6);
    Vector3d v1(1.1, 2.2, 3.3);
    Vector3d v2(-4.4, -5.5, -6.6);
    double ev = ev1.dot(ev2);
    double v = v1.dot(v2);
    EXPECT_NEAR(v, ev, 1e-6);
}

TEST(Vector, VectorNormalize)
{
    Eigen::Vector3d ev(1.1, 2.2, 3.3);
    Vector3d v(1.1, 2.2, 3.3);
    ev.normalize();
    v.normalize();
    for(int i = 0; i < ev.size(); i++)
    {
        EXPECT_NEAR(v[i], ev[i], 1e-6);
    }
}

TEST(Vector, VectorNormalized)
{
    Eigen::Vector3d ev(1.1, 2.2, 3.3);
    Vector3d v(1.1, 2.2, 3.3);
    auto evn = ev.normalized();
    auto vn = v.normalized();
    for(int i = 0; i < ev.size(); i++)
    {
        EXPECT_NEAR(vn[i], evn[i], 1e-6);
    }
}
