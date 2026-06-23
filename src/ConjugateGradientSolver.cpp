#include "ConjugateGradientSolver.h"
#include <stdexcept>    // invalid_argument, runtime_error
#include <chrono>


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
    try {
        Eigen::SimplicialLLT<Eigen::SparseMatrix<double>> chol(A);
        if(chol.info() != Eigen::Success)
            throw std::runtime_error("Matrix is not symmetric or positive definite");
    } catch (const std::bad_alloc&) {
        throw std::runtime_error("Not enough memory for Cholesky factorization");
    }

    

    ///// INIT strutture e var /////
    const int n = static_cast<int>(b.size());           // Dimensione del sistema
    Eigen::VectorXd x = Eigen::VectorXd::Zero(n); // Inizializza x^(0) = 0
    const double b_norm = b.norm();                    // Norma di b

    Eigen::VectorXd r = b;        // r^(0) = b - A*0 = b  (residuo)
    Eigen::VectorXd p = r;        // d^(0) = r^(0)        (direzione di discesa)

    SolverResult result;
    int iter = 0;
    // Tempo di inizio esecuzione
    const auto t_start = std::chrono::high_resolution_clock::now();

    // ciclo iterativo del Gradiente Coniugato (Algoritmo 9, pag. 83)
    while (true) {
        // Check tol: ||r^(k)|| / ||b|| < tol
        if (r.norm() / b_norm < tol_) {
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

        // y = Ad^(k)
        const Eigen::VectorXd y = A * p;
        // alpha_k = (d^(k) · r^(k)) / (d^(k) · Ad^(k))
        const double alpha = p.dot(r) / p.dot(y);
        // x^(k+1) = x^(k) + alpha_k * d^(k)
        x += alpha * p;
        // r^(k+1) = b - Ax^(k+1)
        r = b - A * x;
        // w = Ar^(k+1)
        const Eigen::VectorXd w = A * r;
        // beta_k = (d^(k) · Ar^(k+1)) / (d^(k) · Ad^(k))
        const double beta = p.dot(w) / p.dot(y);
        // d^(k+1) = r^(k+1) - beta_k * d^(k)
        p = r - beta * p;

        ++iter;
    }

    // Tempo di fine esecuzione
    const auto t_end = std::chrono::high_resolution_clock::now();
    // calcolo tempo di esecuzione = fine - inizio
    result.execution_seconds =
        std::chrono::duration<double>(t_end - t_start).count();
    
    return result;
}
