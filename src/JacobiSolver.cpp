#include "JacobiSolver.h"
#include <chrono>

SolverResult JacobiSolver::solve(const Eigen::SparseMatrix<double>& A,
                                  const Eigen::VectorXd&             b,
                                  Eigen::VectorXd&                   x) const
{
    const int n = static_cast<int>(b.size());
    x = Eigen::VectorXd::Zero(n);

    // Precompute D^{-1} (diagonal of A is strictly positive for SPD matrices)
    const Eigen::VectorXd inv_diag = A.diagonal().cwiseInverse();

    const double b_norm = b.norm();

    SolverResult result;
    int iter = 0;

    const auto t_start = std::chrono::high_resolution_clock::now();

    while (true) {
        // Compute residual r^(k) = b - A x^(k)
        const Eigen::VectorXd r = b - A * x;

        // Check stopping criterion: ||r|| / ||b|| < tol
        if (r.norm() / b_norm < tol_) {
            result.converged  = true;
            result.iterations = iter;
            break;
        }

        // Check maximum iterations: stop if k > maxIter_
        if (iter >= maxIter_) {
            result.converged  = false;
            result.iterations = iter;
            break;
        }

        // Jacobi update: x^(k+1) = x^(k) + D^{-1} r^(k)
        x += inv_diag.cwiseProduct(r);
        ++iter;
    }

    const auto t_end = std::chrono::high_resolution_clock::now();
    result.elapsed_seconds =
        std::chrono::duration<double>(t_end - t_start).count();

    return result;
}
