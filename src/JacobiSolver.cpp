#include "JacobiSolver.h" 
#include <chrono>           // tempo di esecuzione
#include <stdexcept>       // invalid_argument, runtime_error

// aggiorna x usando solo la diagonale di A
SolverResult JacobiSolver::solve(const Eigen::SparseMatrix<double>& A,
                                  const Eigen::VectorXd&             b) const
{ // const, non modifica lo stato interno dell'oggetto
   
    // controlla se la matrice è quadrata
    if(A.cols() != A.rows()){
        throw std::invalid_argument("Coefficient matrix A must be square");
    }

    const int n = static_cast<int>(b.size()); // dimensione del vettore b (e quindi di x)
    Eigen::VectorXd x = Eigen::VectorXd::Zero(n);
   
    // Inverso della diagonale di A elemento x elemento
    // usa op. typesafe di Eigen cwiseInverse()
    const Eigen::VectorXd inv_diag = A.diagonal().cwiseInverse();

    const double b_norm = b.norm(); // norma di b per il criterio di convergenza
    SolverResult result;            // inizializzo a default struct risultato
    int iter = 0;                   // inizializzo contatore iterazioni

    // tempo di inizio esecuzione
    const auto t_start = std::chrono::high_resolution_clock::now();

    while (true) {
        // Computa il residual r^(k) = A x^(k) - b
        const Eigen::VectorXd r = A * x - b;

        // check criterio di convergenza: ||r|| / ||b|| < tol
        if (r.norm() / b_norm < tol_) {
            result.converged  = true;
            result.iterations = iter;
            break;
        }

        // Check max iterations:
        if (iter >= maxIter_) {
            result.converged  = false;
            result.iterations = iter;
            break;
        }

        // Jacobi update: x^(k+1) = x^(k) + D^{-1} r^(k)
        // ggiungo quindi il prodotto dell'inversa della diagonale con il residual
        x += inv_diag.cwiseProduct(-r);
        ++iter;
    }

    // tempo di fine esecuzione
    const auto t_end = std::chrono::high_resolution_clock::now();
    // calcolo tempo di esecuzione = fine-inzio
    // duration restituisce un oggetto <Rep, Period>, 
    // estraggo rep, period di default a secondi
    result.execution_seconds =
        std::chrono::duration<double>(t_end - t_start).count();

    result.solVector = x;

    return result;
}
