#pragma once
#include "IterativeSolver.h"

/// Jacobi iterative solver sistemi SPD .
///
/// Update rule (component-wise):
///   x_i^(k+1) = ( b_i - sum_{j≠i} A_ij x_j^(k) ) / A_ii
///
/// Equivalently in matrix form:
///   x^(k+1) = x^(k) + D^{-1} r^(k),  where r^(k) = b - A x^(k).
/**
    @brief Classe per il solver iterativo di Jacobi
    Eredita da IterativeSolver e implementa solve() e name()
    solve() implementa l'algoritmo di Jacobi per risolvere A x = b partendo da x=0
*/
class JacobiSolver : public IterativeSolver {
public:
    using IterativeSolver::IterativeSolver;

    // override del metodo solve: implementa l'algoritmo di Jacobi
    SolverResult solve(const Eigen::SparseMatrix<double>& A,
                       const Eigen::VectorXd&             b,
                       Eigen::VectorXd&                   x) const override;

    std::string name() const override { return "Jacobi"; }
};
