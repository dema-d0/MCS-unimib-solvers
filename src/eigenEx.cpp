// TODO: nome migliore per il file - realisticamente main -

#include <iostream>
#include "mtxRead.hpp"
#include "triangularSolvers.hpp"

using namespace std;


// Test costruzione matrice sparsa da file .mtx
void matrixCreationTest(){
    const Eigen::MatrixXd m = getMatrix("dati/vem2.mtx");  

    cout << "--- TEST COSTRUZIONE MATRICE ---" << endl;
    cout << "Primo elemento della matrice: " << m(143, 91) << endl;   // controllare prima entrata nel file che si usa
    // o beh, qualsiasi altra entrata nel file

    /*
    Eigen::MatrixXd m(3, 3);
    for(unsigned int i = 0; i < 3; ++i){
        for(unsigned int j = 0; j < 3; ++j){
            if(i == j){
                m(i, j) = 3;
            }
            else{
                m(i, j) = -1;
            }
        }
    }

    cout << m << endl;

    Eigen::MatrixXd m2(2, 2);
    m2(0, 0) = 3;
    m2(1, 0) = 2.5;
    m2(0, 1) = -1;
    m2(1, 1) = m2(1, 0) + m2(0, 1);
    cout << "---" << endl << m2 << endl;
    */

    // NOTA: lettura dei valori "approssima".
    // È corretto o i valori nelle matrici devono essere precisi???
}


// Test per costruzione vettore b dei termini noti
void bVectorCalculationTest(){

    const Eigen::VectorXd x = exactSolution(3);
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

    // TODO: scrivere un test per matrice triangolare superiore e uno per inferiore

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


int main(){

    
    matrixCreationTest();
    bVectorCalculationTest();
    triangularSolversTest();
 
    return 0;
}
