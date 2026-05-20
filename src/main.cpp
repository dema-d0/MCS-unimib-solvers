#include <iostream>
#include "utils.hpp" 
#include "triangularSolvers.hpp"

using namespace std;


// Test costruzione matrice sparsa da file .mtx
void matrixCreationTest(string inputFile){

    try {
        const Eigen::MatrixXd m = getSparseMatrix(inputFile);  

        cout << "--- TEST COSTRUZIONE MATRICE ---" << endl;
        cout << "ultimo elemento della matrice: " << m(m.rows() - 1, m.cols() - 1) << endl;   // controllare prima entrata nel file che si usa
        // o beh, qualsiasi altra entrata nel file
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
    }

}


// Test per costruzione vettore b dei termini noti
void bVectorCalculationTest(){

    const Eigen::VectorXd x = Eigen::VectorXd::Ones(3);
    Eigen::MatrixXd A(3, 3);
    for(unsigned int i = 0; i < 3; ++i){
        for(unsigned int j = 0; j < 3; ++j){
            if(i == j){
                A(i, j) = 3;
            }
            else{
                A(i, j) = -1;
            }
        }
    }

    cout << "--- TEST COSTRUZIONE VETTORE TERMINI NOTI ---" << endl;
    cout << "Vettore x esatto:" <<  endl << x << endl;
    cout << "Matrice A:" << endl << A << endl;
    cout << "b = Ax:" << endl << A*x << endl;

}


// Test per risoluzione sistemi triangolari
void triangularSolversTest(){

    // matrice triangolare inferiore 3x3
    Eigen::Matrix3d l;
    for(unsigned int i = 0; i < l.rows(); ++i){
        for(unsigned int j = 0; j < l.cols(); ++j){
            if(i == j){
                l(i, j) = 3;
            }
            else{
                l(i, j) = -1;
            }
        }
    }

    Eigen::Vector3d v(1, 2, 3);
    cout << "--- TEST RISOLUTORI TRIANGOLARI ---" << endl;
    cout << "Inferiore:" << endl << lowerTriang(l, v) << endl;

    // matrice triangolare superiore 3x3
    Eigen::Matrix3d u;
    for(unsigned int i = 0; i < u.rows(); ++i){
        for(unsigned int j = i; j < u.cols(); ++j){
            if(i == j){
                u(i, j) = 3;
            }
            else{
                u(i, j) = -1;
            }
        }
    }

    cout << "Superiore:" << endl << upperTriang(u, v) << endl;

}


int main(int argc, char *argv[]){

    if (argc > 1){
        string file(argv[1]);   // converting first command line argument to string

        /*
        matrixCreationTest(file);   
        bVectorCalculationTest();
        triangularSolversTest();
        */

        const Eigen::SparseMatrix<double> coeff_mat;
        
        try {
            getSparseMatrix(file);  // estraggo la matrice dei coefficienti dal file dato in input
        } catch (const std::exception& e) {
            std::cerr << "Error: " << e.what() << "\n";
        }
        
        // costruisco il vettore soluzione esatta
        const Eigen::VectorXd x_exact = Eigen::VectorXd::Ones(coeff_mat.size());

        const Eigen::VectorXd b = coeff_mat * x_exact;

        // da qui istanziare vari solver e result, calcolare errori relativi sulle soluzioni fornite

    }
    else{
        cout << "Insert path to .mtx file" << endl;
    }
 
    return 0;
}
