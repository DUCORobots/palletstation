#pragma once

#include <gtest/gtest.h>
#include "s/common/Math/Matrix.h"
#include "s/common/Math/Transform3D.h"

using namespace s::common;

TEST(Matrix, Matrix)
{
    Transform3D tf1;
    Transform3D tf2;
    Transform3D tf = tf1*tf2;
}
