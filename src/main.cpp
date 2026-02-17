#include <iostream>

#include "logbarrier.h"

//int main() {
//    int n = 100;
//    int m = 1000;
//    MatrixXd A = Eigen::MatrixXd::Random(m, n);
//    MatrixXd b = Eigen::VectorXd::Random(m);
//    MatrixXd c = Eigen::VectorXd::Random(n);
//    LogBarrier LB(A, b, c);
//
//    NewtonSolver<LogBarrier> newton(LB);
//    newton.set_initial_sol()
//    newton.solve();
//}



int main() {
    int n = 2;   // number of variables
    int m = 4;   // number of constraints

    // Problem: min c^T x  s.t. Ax >= b
    // Example: Simple 2D LP
    MatrixXd A(m, n);
    A << -1, 0,
        0, -1,
        1, 0,
        0, 1;

    VectorXd b(m);
    b << -10, -10, 0, 0;  // x in [0, 10], y in [0, 10]

    VectorXd c(n);
    c << -1, -1;  // minimize -x - y (maximize x + y)

    // Create the log barrier objective
    double t = 0.1;  // barrier parameter
    LogBarrier lb(A, b, c, t);

    // Create solver and set initial solution (must be strictly feasible: Ax < b)
    VectorXd x0(n);
    x0 << 0.1, 3;

    NewtonSolver<LogBarrier> solver(lb);
    solver.set_initial_sol(x0);
    solver.solve();

    std::cout << "Solution: " << solver.get_sol().transpose() << std::endl;

    return 0;
}
