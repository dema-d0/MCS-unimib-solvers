#ifndef ITERATIVE_SOLVER
#define ITERATIVE_SOLVER

#include <string>
#include <Eigen/Sparse>
#include "SolverResult.h"

/**
    @brief Classe astratta interfaccia per tutti i solver iterativi
        Ogni solver iterativo eredita da questa classe e implementa solve() e name()
*/
class IterativeSolver {
public:


    /**
     * @brief Construttore 2 param, tol e maxIter
        explicit perché ha 2 param, ma il secondo ha in default 
        --> può essere chiamato con un solo parametro --> conversioni implicite
     * 
     * @param tolerance tolleranza per il criterio di convergenza (default 1e-6)
     * @param maxIterations numero massimo di iterazioni (default 20000)
     */
    explicit IterativeSolver(double tolerance, int maxIterations = 20000)
        : tol_(tolerance), maxIter_(maxIterations) {}
    
    /**
     * @brief distruttore virtuale dei solver iterativi
     */
    virtual ~IterativeSolver() = default;

    /**
     * @brief Risolve il sistema lineare A x = b partendo da x = 0
     * @param A Matrice del sistema lineare
     * @param b Vettore dei termini noti
     * @param x Vettore della soluzione (o miglior iterato in caso di fallimento)
     * @return struct SolverResult con i risultati (convergenza, iterazioni, tempo di esecuzione, errore relativo)
    */
    virtual SolverResult solve(const Eigen::SparseMatrix<double>& A,
                               const Eigen::VectorXd&             b) const = 0;
    
    /**
     * @brief Restituisce il nome del solver
     * 
     * @return std::string nome del solver
     */
    virtual std::string name() const = 0;
    
    double tolerance() const {return tol_;}         // getter tolleranza
    int    maxIterations() const {return maxIter_;} // getter max iterazioni

// così sono accessibili solo attraverso i solver 
protected:
    double tol_;     ///< parametro di tolleranza per la convergenza
    int    maxIter_; ///< numero massimo di iterazioni per il solver
};

#endif