#ifndef CONJUGATE_GRADIENT_SOLVER
#define CONJUGATE_GRADIENT_SOLVER

#include "IterativeSolver.h"

/// Update rule:
///   alpha^(k) = ( r^(k), r^(k) ) / ( p^(k), A p^(k) )
///   x^(k+1)   = x^(k) + alpha^(k) p^(k)
///   r^(k+1)   = r^(k) - alpha^(k) A p^(k)
///   beta^(k)  = ( r^(k+1), r^(k+1) ) / ( r^(k), r^(k) )
///   p^(k+1)   = r^(k+1) + beta^(k) p^(k)

/**
 * @brief Classe per il solver iterativo del Gradiente Coniugato
    Eredita da IterativeSolver e implementa solve() e name()
    solve() implementa l'algoritmo del Gradiente Coniugato per risolvere A x = b partendo da x=0
 */
class ConjugateGradientSolver : public IterativeSolver {
public:
    // eredita il costruttore con tol, maxIter da interfaccia
    using IterativeSolver::IterativeSolver;

    /**
     * @brief solve: implementa l'algoritmo del Gradiente Coniugato 
     * 
     * @param A Matrice del sistema lineare, deve essere simmetrica definita positiva
     * @param b vettore dei termini noti
     * @return SolverResult struttura con i risultati del solver: convergenza, iterazioni, tempo di esecuzione, errore relativo
     */
    SolverResult solve(const Eigen::SparseMatrix<double>& A,
                       const Eigen::VectorXd&             b) const override;
                       //Eigen::VectorXd&                   x) const override;
    
    /**
     * @brief stampa il nome del solver 
     * 
     * @return std::string 
     */
    std::string name() const override { return "Conjugate Gradient"; }
};

#endif