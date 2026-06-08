#include "ConjugateGradientSolver.h"
#include <chrono>
#include <cmath>

SolverResult ConjugateGradientSolver::solve(
    const Eigen::SparseMatrix<double>& A,
    const Eigen::VectorXd&             b) const
{

    // controlla se la matrice è quadrata
    if(A.cols() != A.rows()){
        throw std::invalid_argument("Coefficient matrix must be square");
    }

    // verifica se la matrice è simmetrica e definita positiva tramite algoritmo di Cholesky
    // TODO: in questo caso va bene usare l'implementazione fornita da Eigen essendo un metodo diretto, quindi non esplicitamente richiesto dalla traccia?
    try{
        Eigen::SimplicialLLT choleskyVerificator(A);    // istanziazione della classe-fattorizzazione di Cholesky esegue direttamente la fattorizzazione
    }catch(const std::exception& e){    // se l'istanziazione della classe che fornisce Cholesky fallisce vuol dire che la matrice non rispetta requisiti
        throw std::runtime_error("Matrix is not symmetric or positive definite");
    }
    

    ///// INIT strutture e var /////
    const int n = static_cast<int>(b.size());           // Dimensione del sistema
    Eigen::VectorXd x = Eigen::VectorXd::Zero(n); // Inizializza x^(0) = 0
    const double b_norm = b.norm();                    // Norma di b

    Eigen::VectorXd r = b;        // r^(0) = b - A*0 = b  (residuo)
    Eigen::VectorXd p = r;        // p^(0) = r^(0)        (direzione di discesa)
    double rr = r.squaredNorm();  // ||r^(k)||²

    SolverResult result;
    int iter = 0;
    // Tempo di inizio esecuzione
    const auto t_start = std::chrono::high_resolution_clock::now();

    // ciclo iterativo del Gradient Coniugato
    while (true) {
        // Check tol
        if (std::sqrt(rr) / b_norm < tol_) {
            result.converged  = true;
            result.iterations = iter;
            result.solVector = x;
            break;
        }
        // Check maxIter
        if (iter >= maxIter_) {
            result.converged  = false;
            result.iterations = iter;
            result.solVector = x;
            break;
        }

        const Eigen::VectorXd Ap = A * p;
        const double alpha = rr / p.dot(Ap);  // passo ottimale lungo p^(k)
        x += alpha * p;                         // spostamento di alpha passi lungo p^(k)
        r -= alpha * Ap;                        // aggiornamento residuo senza ricalcolarlo

        const double rr_new = r.squaredNorm(); // ||r^(k+1)||²
        const double beta = rr_new / rr;       // scala il contributo della direzione precedente
        p = r + beta * p;                      // nuova direzione coniugata a tutte le precedenti
        rr = rr_new;                           // aggiorno rr

        ++iter;
    }

    // Tempo di fine esecuzione
    const auto t_end = std::chrono::high_resolution_clock::now();
    // calcolo tempo di esecuzione = fine - inizio
    result.execution_seconds =
        std::chrono::duration<double>(t_end - t_start).count();
    
    return result;
}
