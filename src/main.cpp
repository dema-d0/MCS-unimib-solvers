#include <iostream>
//#include <cmath> // matematica da eigen
#include <exception>    
#include "SolverResult.h"
#include "utils.h"
//#include "triangularSolvers.h" // triangularSolversTets
#include "JacobiSolver.h"
#include "Gauss_SeidelSolver.h"
#include "SimpleGradientSolver.h"
#include "ConjugateGradientSolver.h"

using namespace std;


// // Test costruzione matrice sparsa da file .mtx
// void matrixCreationTest(string inputFile){

//     try {
//         const Eigen::MatrixXd m = getSparseMatrix(inputFile);  

//         cout << "--- TEST COSTRUZIONE MATRICE ---" << endl;
//         cout << "ultimo elemento della matrice: " << m(m.rows() - 1, m.cols() - 1) << endl;   // controllare prima entrata nel file che si usa
//         // o beh, qualsiasi altra entrata nel file
//     } catch (const exception& e) {
//         cerr << "Error: " << e.what() << "\n";
//     }

// }


// // Test per costruzione vettore b dei termini noti
// void bVectorCalculationTest(){

//     const Eigen::VectorXd x = Eigen::VectorXd::Ones(3);
//     Eigen::MatrixXd A(3, 3);
//     for(unsigned int i = 0; i < 3; ++i){
//         for(unsigned int j = 0; j < 3; ++j){
//             if(i == j){
//                 A(i, j) = 3;
//             }
//             else{
//                 A(i, j) = -1;
//             }
//         }
//     }

//     cout << "--- TEST COSTRUZIONE VETTORE TERMINI NOTI ---" << endl;
//     cout << "Vettore x esatto:" <<  endl << x << endl;
//     cout << "Matrice A:" << endl << A << endl;
//     cout << "b = Ax:" << endl << A*x << endl;

// }


// // Test per risoluzione sistemi triangolari
// void triangularSolversTest(){

//     // matrice triangolare inferiore 3x3
//     Eigen::Matrix3d l;
//     for(unsigned int i = 0; i < l.rows(); ++i){
//         for(unsigned int j = 0; j < l.cols(); ++j){
//             if(i == j){
//                 l(i, j) = 3;
//             }
//             else{
//                 l(i, j) = -1;
//             }
//         }
//     }

//     Eigen::Vector3d v(1, 2, 3);
//     cout << "--- TEST RISOLUTORI TRIANGOLARI ---" << endl;
//     cout << "Inferiore:" << endl << lowerTriang(l, v) << endl;

//     // matrice triangolare superiore 3x3
//     Eigen::Matrix3d u;
//     for(unsigned int i = 0; i < u.rows(); ++i){
//         for(unsigned int j = i; j < u.cols(); ++j){
//             if(i == j){
//                 u(i, j) = 3;
//             }
//             else{
//                 u(i, j) = -1;
//             }
//         }
//     }

//     cout << "Superiore:" << endl << upperTriang(u, v) << endl;

// }



int main(int argc, char *argv[]){

    double tol = 1e-6;     // default tol = 1e-6
    const double tols[] =  // tol arr for tests (da guidelines)
    {1e-4, 1e-6, 1e-8, 1e-10};
    int maxIter = 20000;   // default maxIter = 20k
    
    // la notazione scientifica è supportata nativamente in C++
    // (1e-4 è interpretato come 1 * 10^(-4))
    if (argc > 2 && argc < 5) {
        string file(argv[1]);                   // 1° arg = filepath .mtx
        try {
            tol = stod(argv[2]);       // 2° arg = tolleranza (strtodouble)
        } catch (const exception& e) {
            cerr << "Error: tol must be a double, sci-notation supported (e.g., 1e-6)" << e.what() << "\n";
            return 1;
        }                     // default maxIter = 20k
        if (argc == 4){                           // maxIter custom from file input
            try {
                maxIter = stoi(argv[3]);     // optional3° arg = maxIter (strtoint)
                // if(maxIter < 20000){
                //     cerr << "Warning: maxIter is set to a value lower than the default (20000), this may lead to non-convergence of the solvers." << "\n";
                // }
            } catch (const exception& e) {
                cerr << "Error: maxIter must be an integer" << e.what() << "\n";
                return 1;
            }
        }
        
        // matrice dei coefficienti del sistema lineare da risolvere
        Eigen::SparseMatrix<double> coeff_mat;
        try {
            // estraggo la matrice dei coefficienti dal file dato in input
            coeff_mat = getSparseMatrix(file);  
        } catch (const exception& e) {
            cerr << "Error: " << e.what() << "\n";
            return 1;
        }
        // costruisco il vettore soluzione esatta
        const Eigen::VectorXd x_exact = Eigen::VectorXd::Ones(coeff_mat.size());
        // vettore dei termini noti
        const Eigen::VectorXd b = coeff_mat * x_exact;
        
        ///// da qui istanziare vari solver e result, 
        cout << "Testing with tol = " << tol << " and maxIter = " << maxIter << "..." << endl;
            // istanziare e testare i solver con tol e maxIter, calcolare errori relativi
            JacobiSolver jacobi_solver(tol, maxIter);
                    SolverResult jacobi_result = jacobi_solver.solve(coeff_mat, b);
                    // stampa attributi struct result
                    cout << "Jacobi solver: " << "\n";
                    cout << "converged: " << jacobi_result.converged << "\n";
                    cout << "iterations: " << jacobi_result.iterations << "\n";
                    cout << "execution time: " << jacobi_result.execution_seconds << "\n";
                    double jacobi_error = relative_error(x_exact, jacobi_result.solVector);
                    cout << "Jacobi solver error: " << jacobi_error << endl;

                    Gauss_SeidelSolver gs_solver(tol, maxIter);
                    SolverResult gs_result = gs_solver.solve(coeff_mat, b);
                    // stampa attributi struct result
                    cout << "Gauss-Seidel solver: " << "\n";
                    cout << "converged: " << gs_result.converged << "\n";
                    cout << "iterations: " << gs_result.iterations << "\n";
                    cout << "execution time: " << gs_result.execution_seconds << "\n";
                    double gs_error = relative_error(x_exact, gs_result.solVector);
                    cout << "Gauss-Seidel solver error: " << gs_error << endl;

                    SimpleGradientSolver sg_solver(tol, maxIter);
                    SolverResult sg_result = sg_solver.solve(coeff_mat, b);      
                    // stampa attributi struct result
                    cout << "Gradient solver: " << "\n";
                    cout << "converged: " << sg_result.converged << "\n";
                    cout << "iterations: " << sg_result.iterations << "\n";
                    cout << "execution time: " << sg_result.execution_seconds << "\n";
                    double sg_error = relative_error(x_exact, sg_result.solVector);
                    cout << "Simple Gradient solver error: " << sg_error << endl;
                    
                    ConjugateGradientSolver cg_solver(tol, maxIter);
                    SolverResult cg_result = cg_solver.solve(coeff_mat, b);
                    // stampa attributi struct result
                    cout << "Conjugate Gradient solver: " << "\n";
                    cout << "converged: " << cg_result.converged << "\n";
                    cout << "iterations: " << cg_result.iterations << "\n";
                    cout << "execution time: " << cg_result.execution_seconds << "\n";
                    double cg_error = relative_error(x_exact, cg_result.solVector);
                    cout << "Conjugate Gradient solver error: " << cg_error << endl;
        
                    // test opzionali su tutte le altre tols default
        cout << "Vuoi testare i solver anche con le tolleranze di default?" << "\n"; 
        char choice;
        cin >> choice;
        if (choice == 'y' || choice == 'Y') {
            for (double current_tol : tols) {
                    cout << "Testing with tol = " << current_tol << " and maxIter = " << maxIter << "..." << endl;
                    // istanziare e testare i solver con current_tol e maxIter, calcolare errori relativi
                    JacobiSolver jacobi_solver(current_tol, maxIter);
                    SolverResult jacobi_result = jacobi_solver.solve(coeff_mat, b);
                    // stampa attributi struct result
                    cout << "Jacobi solver: " << "\n";
                    cout << "converged: " << jacobi_result.converged << "\n";
                    cout << "iterations: " << jacobi_result.iterations << "\n";
                    cout << "execution time: " << jacobi_result.execution_seconds << "\n";
                    double jacobi_error = relative_error(x_exact, jacobi_result.solVector);
                    cout << "Jacobi solver error: " << jacobi_error << endl;

                    Gauss_SeidelSolver gs_solver(current_tol, maxIter);
                    SolverResult gs_result = gs_solver.solve(coeff_mat, b);
                    // stampa attributi struct result
                    cout << "Gauss-Seidel solver: " << "\n";
                    cout << "converged: " << gs_result.converged << "\n";
                    cout << "iterations: " << gs_result.iterations << "\n";
                    cout << "execution time: " << gs_result.execution_seconds << "\n";
                    double gs_error = relative_error(x_exact, gs_result.solVector);
                    cout << "Gauss-Seidel solver error: " << gs_error << endl;

                    SimpleGradientSolver sg_solver(current_tol, maxIter);
                    SolverResult sg_result = sg_solver.solve(coeff_mat, b);      
                    // stampa attributi struct result
                    cout << "Gradient solver: " << "\n";
                    cout << "converged: " << sg_result.converged << "\n";
                    cout << "iterations: " << sg_result.iterations << "\n";
                    cout << "execution time: " << sg_result.execution_seconds << "\n";
                    double sg_error = relative_error(x_exact, sg_result.solVector);
                    cout << "Simple Gradient solver error: " << sg_error << endl;
                    
                    ConjugateGradientSolver cg_solver(current_tol, maxIter);
                    SolverResult cg_result = cg_solver.solve(coeff_mat, b);
                    // stampa attributi struct result
                    cout << "Conjugate Gradient solver: " << "\n";
                    cout << "converged: " << cg_result.converged << "\n";
                    cout << "iterations: " << cg_result.iterations << "\n";
                    cout << "execution time: " << cg_result.execution_seconds << "\n";
                    double cg_error = relative_error(x_exact, cg_result.solVector);
                    cout << "Conjugate Gradient solver error: " << cg_error << endl;

                    cout << "----------------------------------------" << endl;
                }
        } else {
            cout << "End execution without default test" << endl;
        }
    // malformed input for execution
    } else if (argc < 3 || argc > 4) {  
        cout << "Usage: " << argv[0] << " <file.mtx> <tolleranza> <maxIter [opzionale - default = 20000]>" << endl;
        cout << "Esempio: " << argv[0] << " ../dati/spa1.mtx 1e-6" << endl;
        return 1;
    }
 
    return 0;
}
