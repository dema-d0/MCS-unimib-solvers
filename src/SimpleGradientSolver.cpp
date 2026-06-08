#include "SimpleGradientSolver.h"
#include <chrono>

SolverResult SimpleGradientSolver::solve(const Eigen::SparseMatrix<double>& A,
                                         const Eigen::VectorXd& b) const
{

    // controlla se la matrice è quadrata
    if(A.cols() != A.rows()){
        throw std::invalid_argument("Coefficient matrix must be square");
    }

    // verifica se la matrice è simmetrica e definita positiva tramite algoritmo di Cholesky
    try{
        Eigen::SimplicialLLT choleskyVerificator(A);    // istanziazione della classe-fattorizzazione di Cholesky esegue direttamente la fattorizzazione
    }catch(const std::exception& e){    // se l'istanziazione della classe che fornisce Cholesky fallisce vuol dire che la matrice non rispetta i requisiti
        throw std::runtime_error("Matrix is not symmetric or positive definite");
    }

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
            result.solVector  = x;
            break;
        }
        // calcolo del residuo pk = b - A xk
        Eigen::VectorXd pk = b - (A * x);
        
        // dividiamo in tre passaggi perché: 
        // eigen restituisce una expression template invece di un double,
        // expression template acquistano un tipo solo quando assegnate 
        // il compilatore non saprebbe che tipo di dato deve dividere in num/den
        double num = pk.transpose() * pk;       
        double den = pk.transpose() * (A * pk);
        double alpha_k = num / den;

        // update soluzione
        Eigen::VectorXd x_new = x + alpha_k * pk;

        ++iter;

        // condizione di arresto sulla norma: ||Ax^(k) - b|| / ||b|| < tol
        // if(relative_error(x_new, x) < tol_){   // vecchio criterio: differenza tra iterate
        if((A * x_new - b).norm() / b.norm() < tol_){
            result.converged  = true;
            result.iterations = iter;
            result.solVector = x_new;
            break;
        }

        x = x_new;

    }

    // tempo di fine esecuzione
    const auto t_end = std::chrono::high_resolution_clock::now();
    // calcolo tempo di esecuzione = fine - inizio
    result.execution_seconds =
        std::chrono::duration<double>(t_end - t_start).count();

    return result;

}