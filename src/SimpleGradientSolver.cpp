#include "SimpleGradientSolver.h"
#include "triangularSolvers.hpp"
#include <chrono>

SolverResult SimpleGradientSolver::solve(const Eigen::SparseMatrix<double>& A,
                       const Eigen::VectorXd& b) const
{

    const unsigned int n = b.size();

    Eigen::VectorXd x = Eigen::VectorXd::Zero(n);   // inizializziamo x0: vettore di soli zeri

    SolverResult result;

    unsigned int iter = 0;

    const auto t_start = std::chrono::high_resolution_clock::now();

    while(true){

        // condizione di arresto: computazione va oltre il numero massimo di iterazioni
        if(iter >= maxIter_){
            result.converged  = false;
            result.iterations = iter;
            break;
        }

        Eigen::VectorXd pk = b - (A * x);

        /* per qualche strano motivo di tipi fare direttamente la divisione tra i due
            termini successivi non piace al compilatore */
        double a = pk.transpose() * pk;
        double b = pk.transpose() * (A * pk);
        double alpha_k = a / b;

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

    const auto t_end = std::chrono::high_resolution_clock::now();
    result.execution_seconds =
        std::chrono::duration<double>(t_end - t_start).count();

    result.solVector = x;

    return result;

}