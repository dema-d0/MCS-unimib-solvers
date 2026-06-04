#ifndef SOLVER_RESULT
#define SOLVER_RESULT

#include <Eigen/Sparse>

/**
 * @brief struct con i risultati di un solver iterativo
 * 
 */
struct SolverResult {
    bool   converged          = false; ///< true se il solver raggiunge il criterio di convergenza
    int    iterations         = 0;     ///< # iterazioni eseguite
    double execution_seconds  = 0.0;   ///< tempo di esecuzione solver
    Eigen::VectorXd solVector;         ///< vettore soluzione, l'errore relativo si calcola nel main
};

#endif