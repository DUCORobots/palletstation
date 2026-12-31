#pragma once

#include <Eigen/Dense>

#include <limits>

namespace s {

namespace common {

class LinearAlgebra
{
public:
    template<class R>
    static inline bool isOrthonormal(const Eigen::MatrixBase<R>& r, typename R::Scalar precision = std::numeric_limits<typename R::Scalar>::epsilon())
    {
        return (r * r.transpose()).isIdentity(precision);
    }

    template<class R>
    static inline bool isProperOrthonormal(const Eigen::MatrixBase<R>& r, typename R::Scalar precision = std::numeric_limits<typename R::Scalar>::epsilon())
    {
        return isOrthonormal(r, precision) && fabs(r.determinant() - 1.0) <= precision;
    }

    template<class R>
    static inline bool isSO(const Eigen::MatrixBase<R>& M)
    {
        return M.cols() == M.rows() && isProperOrthonormal(M);
    }

    template<class R>
    static inline bool isSO(const Eigen::MatrixBase<R>& M, typename R::Scalar precision)
    {
        return M.cols() == M.rows() && isProperOrthonormal(M, precision);
    }
};

}}
