#include <iostream>
#include <cmath>
#include <exception>    // invalid_argument, runtime_error
#include "utils.h"
#include "triangularSolvers.h"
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

    // la notazione scientifica è supportata nativamente in C++
    // (1e-4 è interpretato come 1 * 10^(-4))
    if (argc > 2 && argc < 5) {
        string file(argv[1]);                   // 1° arg = filepath .mtx
        try {
            double tol = stod(argv[2]);       // 2° arg = tolleranza (strtodouble)
        } catch (const exception& e) {
            cerr << "Error: tol must be a double, sci-notation supported (e.g., 1e-6)" << e.what() << "\n";
            return 1;
        }
        int maxIter = 20000;                      // default maxIter = 20k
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
        
        // tol arr for tests (da guidelines)
        const double tols[] = {1e-4, 1e-6, 1e-8, 1e-10};
        // matrice dei coefficienti del sistema lineare da risolvere
        const Eigen::SparseMatrix<double> coeff_mat;
        try {
            // estraggo la matrice dei coefficienti dal file dato in input
            getSparseMatrix(file);  
        } catch (const exception& e) {
            cerr << "Error: " << e.what() << "\n";
        }
        // costruisco il vettore soluzione esatta
        const Eigen::VectorXd x_exact = Eigen::VectorXd::Ones(coeff_mat.size());
        // vettore dei termini noti
        const Eigen::VectorXd b = coeff_mat * x_exact;
        
        ///// da qui istanziare vari solver e result, 
        ///// calcolare errori relativi sulle soluzioni fornite

        /*
        matrixCreationTest(file);   
        bVectorCalculationTest();
        triangularSolversTest();
        */

    } else if (argc < 3 || argc > 4) {  
        cout << "Usage: " << argv[0] << " <file.mtx> <tolleranza> <maxIter [opzionale - default = 20000]>" << endl;
        cout << "Esempio: " << argv[0] << " ../dati/spa1.mtx 1e-6" << endl;
        return 1;
    }
 
    return 0;
}
