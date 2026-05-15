#pragma once
#include "IterativeSolver.h"

/// Conjugate Gradient solver for SPD systems.
///
/// Update rule:
///   alpha^(k) = ( r^(k), r^(k) ) / ( p^(k), A p^(k) )
///   x^(k+1)   = x^(k) + alpha^(k) p^(k)
///   r^(k+1)   = r^(k) - alpha^(k) A p^(k)
///   beta^(k)  = ( r^(k+1), r^(k+1) ) / ( r^(k), r^(k) )
///   p^(k+1)   = r^(k+1) + beta^(k) p^(k)
class ConjugateGradientSolver : public IterativeSolver {
public:
    using IterativeSolver::IterativeSolver;

    SolverResult solve(const Eigen::SparseMatrix<double>& A,
                       const Eigen::VectorXd&             b,
                       Eigen::VectorXd&                   x) const override;

    std::string name() const override { return "Conjugate Gradient"; }
};
