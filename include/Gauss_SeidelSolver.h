#ifndef GAUSS_SEIDEL_SOLVER
#define GAUSS_SEIDEL_SOLVER

#include "IterativeSolver.h"

/**
 * @brief classe risolutore iterativo Gauss-Seidel
 */
class Gauss_SeidelSolver : public IterativeSolver{
public:
    // eredita il costruttore con tol, maxIter da interfaccia
    using IterativeSolver::IterativeSolver;
    
    /**
     * @brief override del metodo solve: implementa l'algoritmo di Gauss-Seidel
     * 
     * @param A matrice sparsa del sistema lineare
     * @param b vettore dei termini noti
     * @return SolverResult struct con i risultati del solver: convergenza, iterazioni, tempo di esecuzione, errore relativo
     */
    SolverResult solve(const Eigen::SparseMatrix<double>& A,
                       const Eigen::VectorXd&             b) const override;

    std::string name() const override { return "Gauss-Seidel"; }
};

#endif