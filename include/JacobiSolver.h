#ifndef JACOBI_SOLVER
#define JACOBI_SOLVER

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
    // eredita il costruttore con tol, maxIter da interfaccia
    using IterativeSolver::IterativeSolver;

    /**
     * @brief override del metodo solve() per risolvere A x = b usando l'algoritmo di Jacobi
     * 
     * @param A matrice del sistema lineare
     * @param b vettore dei termini noti
     * @return struct SolverResult con i risultati (convergenza, iterazioni, tempo di esecuzione, errore relativo)
     */
    SolverResult solve(const Eigen::SparseMatrix<double>& A,
                       const Eigen::VectorXd&             b) const override;
    /**
     * @brief override del metodo name() 
     * 
     * @return std::string
     */
    std::string name() const override { return "Jacobi"; }
};

#endif