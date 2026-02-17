#include "logbarrier.h"

double LogBarrier::value_impl(const VectorXd& x) const {
    return t_ * c_.dot(x) - (A_ * x - b_).array().log().sum();
}

VectorXd LogBarrier::gradient_impl(const VectorXd& x) const {
    VectorXd s = A_ * x - b_;
    return t_ * c_ - A_.transpose() * s.cwiseInverse();
}

MatrixXd LogBarrier::hessian_impl(const VectorXd& x) const {
    VectorXd s = A_ * x - b_;
    VectorXd s_inv_sq = s.array().square().inverse();
    return A_.transpose() * s_inv_sq.asDiagonal() * A_;
}

VectorXd LogBarrier::newtonDirection_impl(const VectorXd& x) const {
    return -(hessian_impl(x).lu().solve(gradient_impl(x)));
}

bool LogBarrier::converged_impl(const VectorXd& x, int it) const {
    return it >= 27;
}

double LogBarrier::stepsize_impl(const VectorXd& x, int it) const {
    // TODO: Should optimize this to resuse previously computed values if possible.
    double lambda = sqrt(gradient_impl(x).dot(hessian_impl(x).lu().solve(gradient_impl(x))));
    double alpha;

    double m_lambda = m_*lambda;

    if (m_lambda <= 0.5) {
        alpha = (1+m_lambda)/(1+m_lambda+m_lambda*m_lambda);
    } else {
        alpha = 1/(1+m_lambda);
    }

    return alpha;
}
