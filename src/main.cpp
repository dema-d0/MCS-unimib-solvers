#include <iostream>
#include "utils.hpp" 
#include "triangularSolvers.hpp"

using namespace std;


// Test costruzione matrice sparsa da file .mtx
void matrixCreationTest(string inputFile){
    const Eigen::MatrixXd m = getMatrix(inputFile);  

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


int main(int argc, char *argv[]){

    if (argc > 1){
        string file(argv[1]);
        matrixCreationTest(file);   // passiamo il primo argomento da riga di comando, convertito in stringa
        bVectorCalculationTest();
        triangularSolversTest();


        const Eigen::MatrixXd coeff_mat = getMatrix(file);  // estraggo la matrice dei coefficienti dal file dato in input
        
        // costruisco il vettore soluzione esatta
        const Eigen::VectorXd x_exact = Eigen::VectorXd::Ones();

        const Eigen::VectorXd b = coeff_mat * x_exact;

        // da qui istanziare vari solver e result, calcolare errori relativi sulle soluzioni fornite

    }
    else{
        cout << "Inserire path al file della matrice" << endl;
    }
 
    return 0;
}
