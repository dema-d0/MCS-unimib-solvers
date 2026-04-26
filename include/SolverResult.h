#pragma once

/**
 * @brief struct con i risultati di un solver iterativo
 * 
 */
struct SolverResult {
    bool   converged          = false; ///< true se il solver raggiunge il criterio di convergenza
    int    iterations         = 0;     ///< # iterazioni eseguite
    double execution_seconds  = 0.0;   ///< tempo di esecuzione solver
    double errore_relativo    = 0.0;   ///< ||x_exact - x|| / ||x_exact||
};
