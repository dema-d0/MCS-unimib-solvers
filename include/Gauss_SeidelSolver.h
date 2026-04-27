#pragma once
#include "IterativeSolver.h"

/**
 * @brief classe risolutore iterativo Gauss-Seidel
 */
class Gauss_SeidelSolver : public IterativeSolver{
    using IterativeSolver::IterativeSolver;

    // override del metodo solve: implementa l'algoritmo di Gauss-Seidel
    SolverResult solve(const Eigen::SparseMatrix<double>& A,
                       const Eigen::VectorXd&             b) const override;

    std::string name() const override { return "Gauß-Seidel"; }
};