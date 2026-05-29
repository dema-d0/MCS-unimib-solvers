#include "SimpleGradientSolver.h"
#include "triangularSolvers.hpp"
#include <chrono>

SolverResult SimpleGradientSolver::solve(const Eigen::SparseMatrix<double>& A,
                                         const Eigen::VectorXd& b) const
{
    // inizializzazione size del vettore termini noti
    const unsigned int n = b.size();
    // inizializzazione x0: vettore di soli zeri
    Eigen::VectorXd x = Eigen::VectorXd::Zero(n);   
    // struct result, riempita in iterazione e restituita alla fine
    SolverResult result;
    unsigned int iter = 0;
    // tempo di inizio esecuzione
    const auto t_start = std::chrono::high_resolution_clock::now();

    while(true){
        // condizione di arresto: computazione va oltre il numero massimo di iterazioni
        if(iter >= maxIter_){
            result.converged  = false;
            result.iterations = iter;
            break;
        }
        // calcolo del residuo pk = b - A xk
        Eigen::VectorXd pk = b - (A * x);

        /* per qualche strano motivo di tipi fare direttamente la divisione tra i due
            termini successivi non piace al compilatore */
        // spiega in commenti successivi:
        double a = pk.transpose() * pk;       // eigen restituisce una expression template
        double c = pk.transpose() * (A * pk); // idem, ma assegnando a double eigen converte implicitamente
        double alpha_k = a / c;               // divisione tra double

        // update soluzione
        Eigen::VectorXd x_new = x + alpha_k * pk;

        ++iter;

        // condizione di arresto sulla norma
        if(relative_error(x_new, x) < tol_){
            result.converged  = true;
            result.iterations = iter;
            break;
        }

        x = x_new;

    }

    // tempo di fine esecuzione
    const auto t_end = std::chrono::high_resolution_clock::now();
    // calcolo tempo di esecuzione = fine - inizio
    result.execution_seconds =
        std::chrono::duration<double>(t_end - t_start).count();

    result.solVector = x;

    return result;

}