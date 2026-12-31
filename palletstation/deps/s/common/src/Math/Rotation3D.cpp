#include "s/common/Math/Rotation3D.h"

using namespace s::common;

bool Rotation3D::isProperRotation() const {
    return LinearAlgebra::isSO(eigen());
}

bool Rotation3D::isProperRotation(double precision) const {
    return LinearAlgebra::isSO(eigen(), precision);
}
