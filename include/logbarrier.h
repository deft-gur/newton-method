#ifndef LOGBARRIER
#define LOGBARRIER

#include "newton.h"

struct LogBarrier : ObjectiveBase<LogBarrier> {
    double value_impl(const VectorXd& x) const;
    VectorXd gradient_impl(const VectorXd& x) const;
    MatrixXd hessian_impl(const VectorXd& x) const;
    VectorXd newtonDirection_impl(const VectorXd& x) const;
    bool converged_impl(const VectorXd& x, int it) const;
    double stepsize_impl(const VectorXd& x, int it) const;

    // Assume of the program min c^T x s.t. Ax <= b.
    LogBarrier(const MatrixXd& A, const VectorXd& b, const VectorXd& c, double t = 1) : A_(A), b_(b), c_(c), t_(t), m_(A.rows()), n_(A.cols()) {}

private:
    MatrixXd A_;
    VectorXd b_;
    VectorXd c_;
    double t_;
    int m_, n_;
};

#endif // LOGBARRIER
