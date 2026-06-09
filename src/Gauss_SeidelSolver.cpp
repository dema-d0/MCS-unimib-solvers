#include "Gauss_SeidelSolver.h" 
#include "triangularSolvers.h"
#include <chrono>
#include <vector>
#include <stdexcept>       // invalid_argument, runtime_error

SolverResult Gauss_SeidelSolver::solve(
    const Eigen::SparseMatrix<double>& A,
    const Eigen::VectorXd& b) const
{

    // controlla se la matrice è quadrata
    if(A.cols() != A.rows()){
        throw std::invalid_argument("Coefficient matrix must be square");
    }

    const unsigned int n = static_cast<unsigned int>(b.size());

    // matrice di input viene scomposta in matrice diagonale D,
    // triangolare inferiore L e triangolare superiore U
    Eigen::SparseMatrix<double> D(n, n);
    Eigen::SparseMatrix<double> L(n, n);
    Eigen::SparseMatrix<double> U(n, n);
    // inizializzate A, D, L, U
    // --> fill x costruire i sistemi triangolari da risolvere in ogni iterazione

    // --- ALTERNATIVA 1(scartata): costruzione D, L, U con doppio for su tutti gli n*n elementi ---
    // rovina la natura sparsa della matrice: inserisce degli zeri in D, L, U dove A ha zero,
    // invece di lasciare quei posti vuoti (non-zero) nelle sparse matrix.
    // --> annulla tutto l'obbiettivo di usare matrici sparse, 
    /*
    for(unsigned int row = 0; row < n; ++row){

        for(unsigned int col = 0; col < n; ++col){

            if(row == col){
                D.coeffRef(row, col) = A.coeff(row, col);
            }
            else if(row > col){
                L.coeffRef(row, col) = A.coeff(row, col);
            }
            else{
                U.coeffRef(row, col) = A.coeff(row, col);
            }
        }
    }
    */
    
    // --- ALTERNATIVA 2: costruzione D, L, U con triplets ---
    // Scorre solo gli elementi non-zero di A grazie ad InnerIterator,
    // li accumula in liste, poi costruisce le tre matrici in un colpo solo.
    // mantiene la struttura sparsa della matrice.
    std::vector<Eigen::Triplet<double>> tripletsD, tripletsL, tripletsU;
    // scorre le colonne di A (outerSize)
    for(int k = 0; k < A.outerSize(); ++k){
        // iteratore sulla colonna k di A, solo elementi !=0
        for(Eigen::SparseMatrix<double>::InnerIterator it(A, k); it; ++it){
            // diagonale --> D
            if(it.row() == it.col()) 
                tripletsD.push_back({(int)it.row(), (int)it.col(), it.value()});
            // sotto-diagonale --> L
            else if(it.row() > it.col()) 
                tripletsL.push_back({(int)it.row(), (int)it.col(), it.value()});
            // sopra-diagonale --> U
            else 
                tripletsU.push_back({(int)it.row(), (int)it.col(), it.value()});
        }
    }
    // costruisce le matrici dalle eigen triplets
    // setfromtriplets di eigen sa tradurre da triplets a SparseMatrix
    D.setFromTriplets(tripletsD.begin(), tripletsD.end());
    L.setFromTriplets(tripletsL.begin(), tripletsL.end());
    U.setFromTriplets(tripletsU.begin(), tripletsU.end());
    
    // inizializziamo x0: vettore di soli zeri
    Eigen::VectorXd x = Eigen::VectorXd::Zero(n); 

    SolverResult result;

    unsigned int iter = 0;
    // tempo di inizio esecuzione
    const auto t_start = std::chrono::high_resolution_clock::now();

    while(true){
        // condizione di arresto: computazione va oltre il numero massimo di iterazioni
        if(iter >= maxIter_){
            result.converged  = false;
            result.iterations = iter;
            result.solVector = x;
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
    // tempo di fine esecuzione
    const auto t_end = std::chrono::high_resolution_clock::now();
    // tempo di esecuzione = fine - inizio
    result.execution_seconds =
        std::chrono::duration<double>(t_end - t_start).count();
  
    return result;
}