#include "Gauss_SeidelSolver.h" 
#include "triangularSolvers.hpp"
#include <chrono>

SolverResult Gauss_SeidelSolver::solve(
    const Eigen::SparseMatrix<double>& A,
    const Eigen::VectorXd& b) const
{

    const unsigned int n = static_cast<unsigned int>(b.size());

    // matrice di input viene scomposta in matrice diagonale D,
    // triangolare inferiore L e triangolare superiore U
    Eigen::MatrixXd D(n, n);
    Eigen::MatrixXd L(n, n);
    Eigen::MatrixXd U(n, n);

    for(unsigned int row = 0; row < n; ++row){

        for(unsigned int col = 0; col < n; ++col){

            if(row == col){
                D(row, col) = A.coeff(row, col);
            }
            else if(row > col){
                L(row, col) = A.coeff(row, col);
            }
            else{
                U(row, col) = A.coeff(row, col);
            }
        }
    }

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

        // update soluzione
        Eigen::VectorXd x_new = lowerTriang(D - L, U * x + b);

        ++iter;

        // condizione di arresto sulla norma: ||Ax^(k) - b|| / ||b|| < tol
        // if(relative_error(x_new, x) < tol_){   // vecchio criterio: differenza tra iterate
        if((A * x_new - b).norm() / b.norm() < tol_){
            result.converged  = true;
            result.iterations = iter;
            result.solVector  = x_new;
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