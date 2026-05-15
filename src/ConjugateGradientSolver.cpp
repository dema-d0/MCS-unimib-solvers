#include "ConjugateGradientSolver.h"
#include <chrono>
#include <cmath>

SolverResult ConjugateGradientSolver::solve(
    const Eigen::SparseMatrix<double>& A,
    const Eigen::VectorXd&             b,
    Eigen::VectorXd&                   x) const
{
    const int n = static_cast<int>(b.size());
    x = Eigen::VectorXd::Zero(n);

    const double b_norm = b.norm();

    // r^(0) = b - A x^(0) = b,  p^(0) = r^(0)
    Eigen::VectorXd r  = b;
    Eigen::VectorXd p  = r;
    double          rr = r.squaredNorm();   // (r^(k), r^(k))

    SolverResult result;
    int iter = 0;

    const auto t_start = std::chrono::high_resolution_clock::now();

    while (true) {
        // Check stopping criterion: ||r^(k)|| / ||b|| < tol
        if (std::sqrt(rr) / b_norm < tol_) {
            result.converged  = true;
            result.iterations = iter;
            break;
        }

        // Check maximum iterations
        if (iter >= maxIter_) {
            result.converged  = false;
            result.iterations = iter;
            break;
        }

        // alpha^(k) = (r^(k), r^(k)) / (p^(k), A p^(k))
        const Eigen::VectorXd Ap    = A * p;
        const double          alpha = rr / p.dot(Ap);

        // x^(k+1) = x^(k) + alpha^(k) p^(k)
        x += alpha * p;

        // r^(k+1) = r^(k) - alpha^(k) A p^(k)
        r -= alpha * Ap;

        const double rr_new = r.squaredNorm();

        // beta^(k) = (r^(k+1), r^(k+1)) / (r^(k), r^(k))
        const double beta = rr_new / rr;

        // p^(k+1) = r^(k+1) + beta^(k) p^(k)
        p  = r + beta * p;
        rr = rr_new;

        ++iter;
    }

    const auto t_end = std::chrono::high_resolution_clock::now();
    result.elapsed_seconds =
        std::chrono::duration<double>(t_end - t_start).count();

    return result;
}
