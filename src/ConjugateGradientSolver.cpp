#include "ConjugateGradientSolver.h"
#include <chrono>
#include <cmath>

SolverResult ConjugateGradientSolver::solve(
    const Eigen::SparseMatrix<double>& A,
    const Eigen::VectorXd&             b) const
    //Eigen::VectorXd&                   x) const
{
    // Dimensione del sistema
    const int n = static_cast<int>(b.size());
    // Inizializza x^(0) = 0
    Eigen::VectorXd x = Eigen::VectorXd::Zero(n);
    // Norma di b
    const double b_norm = b.norm();

    // r^(0) = b - A x^(0) = b,  p^(0) = r^(0)
    Eigen::VectorXd r  = b;
    Eigen::VectorXd p  = r;
    double          rr = r.squaredNorm();   // (r^(k), r^(k))

    SolverResult result;
    int iter = 0;

    // Tempo di inizio esecuzione
    const auto t_start = std::chrono::high_resolution_clock::now();

    // effettivo ciclo iterativo del Gradient Coniugato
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

    // Tempo di fine esecuzione
    const auto t_end = std::chrono::high_resolution_clock::now();
    // calcolo tempo di esecuzione = fine - inizio
    result.execution_seconds =
        std::chrono::duration<double>(t_end - t_start).count();

    return result;
}
