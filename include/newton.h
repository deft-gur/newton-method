#ifndef NEWTON
#define NEWTON

#include <Eigen/Dense>

using namespace Eigen;

template <typename T>
concept ObjectiveImpl = requires(const T &obj, const VectorXd &x, int it) {
    { obj.value_impl(x) } -> std::convertible_to<double>;
    { obj.gradient_impl(x) } -> std::convertible_to<VectorXd>;
    { obj.hessian_impl(x) } -> std::convertible_to<MatrixXd>;
    { obj.newtonDirection_impl(x) } -> std::same_as<VectorXd>;
    { obj.converged_impl(x, it) } -> std::same_as<bool>;
    { obj.stepsize_impl(x, it) } -> std::same_as<double>;
};

template <class Derived> class ObjectiveBase {
public:
    double value(const VectorXd& x) const {
        return static_cast<const Derived*>(this)->value_impl(x);
    }

    VectorXd gradient(const VectorXd& x) const {
        return static_cast<const Derived*>(this)->gradient_impl(x);
    }

    MatrixXd hessian(const VectorXd& x) const {
        return static_cast<const Derived*>(this)->hessian_impl(x);
    }

    MatrixXd newtonDirection(const VectorXd& x) const {
        return static_cast<const Derived*>(this)->newtonDirection_impl(x);
    }

    bool converged(const VectorXd& x, int it) const {
        return static_cast<const Derived*>(this)->converged_impl(x, it);
    }

    double stepsize(const VectorXd& x, int it) const {
        return static_cast<const Derived*>(this)->stepsize_impl(x, it);
    }
};

template <ObjectiveImpl Obj>
class NewtonSolver {
public:
    NewtonSolver(Obj& objective) : obj_(objective) {}

    bool solve() {
        int i = 0;
        while(!obj_.converged(cur_sol_, i)) {
            cur_sol_ = cur_sol_ + obj_.stepsize(cur_sol_, i) * obj_.newtonDirection(cur_sol_);
            ++i;
        }
        return true;
    }

    // TODO: Currently max_iter_ and tol_ are not used...
    NewtonSolver& set_max_iter(int n) { max_iter_ = n; return *this; }
    NewtonSolver& set_tolerance_max_iter(double tol) { tol_ = tol; return *this; }
    NewtonSolver& set_initial_sol(const VectorXd& x) { cur_sol_ = x; return *this; }
    VectorXd get_sol() { return cur_sol_; }
private:
    Obj& obj_;
    int max_iter_ = 100;
    double tol_ = 1e-8;
    VectorXd cur_sol_;
};

#endif // NEWTON
