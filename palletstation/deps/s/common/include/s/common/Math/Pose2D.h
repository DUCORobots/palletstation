#pragma once

#include "s/common/Math/Vector.h"

namespace s {
namespace common {

class Pose2D
{
public:
    Pose2D() : _v(Vector2D(0, 0)), _angle(0) {}

    Pose2D(double x, double y, double angle) : _v(Vector2D(x, y)), _angle(angle) {}

    Pose2D(const Vector2D& v, double angle) : _v(v), _angle(angle) {}

    double& operator[](int i)
    {
        if(0 <= i && i <= 1) { return _v(i); }
        else if(i == 2)
        {
            return _angle;
        }
        else
        {
            S_ASSERT_UB();
        }
    }

    const double operator[](int i) const
    {
        if(0 <= i && i <= 1)
        {
            double value = _v(i);
            return value;
        }
        else if(i == 2)
        {
            double value = _angle;
            return value;
        }
        else
        {
            S_ASSERT_UB();
        }
    }

    const double x() const
    {
        double value = _v(0);
        return value;
    }

    const double y() const
    {
        double value = _v(1);
        return value;
    }

    const double angle() const
    {
        return _angle;
    }

    Vector2D center()
    {
        return _v;
    }

public:
    Vector2D _v;
    double   _angle;
};

}    // namespace common
}    // namespace s
