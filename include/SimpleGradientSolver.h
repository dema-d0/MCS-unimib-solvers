#pragma once
#include "IterativeSolver.h"

/**
 * @brief classe risolutore iterativo con metodo del gradiente generico
 */
class SimpleGradientSolver : public IterativeSolver{
    using IterativeSolver::IterativeSolver;

    // override del metodo solve: implementa l'algoritmo di Gauss-Seidel
    SolverResult solve(const Eigen::SparseMatrix<double>& A,
                       const Eigen::VectorXd&             b) const override;

    std::string name() const override { return "Gradiente semplice"; }
};