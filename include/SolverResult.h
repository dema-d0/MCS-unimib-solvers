#pragma once
#include <Eigen/Sparse>

/**
 * @brief struct con i risultati di un solver iterativo
 * 
 */
struct SolverResult {
    bool   converged          = false; ///< true se il solver raggiunge il criterio di convergenza
    int    iterations         = 0;     ///< # iterazioni eseguite
    double execution_seconds  = 0.0;   ///< tempo di esecuzione solver
    double errore_relativo    = 0.0;   ///< ||x_exact - x|| / ||x_exact||
    Eigen::VectorXd solVector;         // vettore soluzione. Considerando che i solver non prendono x esatto come input, credo che l'errore relativo vada calcolato esternamente

    // rimuovere errore_relativo se usiamo solVector: lo si calcolerebbe nel main, trovandosi lì il vettore esatto
};
