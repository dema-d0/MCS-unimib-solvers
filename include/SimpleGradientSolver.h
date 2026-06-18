#ifndef SIMPLE_GRADIENT_SOLVER
#define SIMPLE_GRADIENT_SOLVER

#include "IterativeSolver.h"

/**
 * @brief classe risolutore iterativo con metodo del gradiente generico
 */
class SimpleGradientSolver : public IterativeSolver{
public:
    // eredita il costruttore con tol, maxIter da interfaccia
    using IterativeSolver::IterativeSolver;

    /**
     * @brief override del metodo solve: implementa l'algoritmo del Gradiente semplice

     * @param A matrice sparsa del sistema lineare
     * @param b vettore dei termini noti

     * @return SolverResult struttura con i risultati del solver: convergenza, iterazioni, tempo di esecuzione, errore relativo
     */
    SolverResult solve(const Eigen::SparseMatrix<double>& A, 
                       const Eigen::VectorXd&             b) const override;
    /**
     * @brief restituisce il nome del risolutore
     * 
     * @return std::string 
     */
    std::string name() const override { return "Gradiente semplice"; }
};

#endif