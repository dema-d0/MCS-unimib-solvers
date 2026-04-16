#include <iostream>
#include "mtxRead.hpp"

using namespace std;

int main(){

    const Eigen::MatrixXd m = getMatrix();  


    cout << "Primo elemento della matrice: " << m(0,0) << endl;   // controllare prima entrata nel file che si usa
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
 
    return 0;
}
