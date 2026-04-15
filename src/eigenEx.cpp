#include <iostream>
#include <fstream>
#include <Eigen/Sparse>

using namespace std;

int main(){

    ifstream inputMatrix;
    int m, n, l;

    inputMatrix.open("dati/spa1.mtx");

    //const Eigen::MatrixXd *m = getMatrix();  

    if(inputMatrix.is_open()){

        while(inputMatrix.peek() == '%'){
            inputMatrix.ignore(LONG_MAX, '\n');
        }

        inputMatrix >> m >> n >> l;

        Eigen::MatrixXd mat(m, n);

        for (int entry = 0; entry < l; entry++){    // scorre tutte le entrate specificate
    	    int i, j;
	        double data;
	        inputMatrix >> i >> j >> data;
	        mat((i-1),(j-1)) = data;    // le matrici nei file .mtx partono da (1,1): serve diminuire di 1 gli indici
        }

        inputMatrix.close();
        cout << "Primo elemento della matrice: " << mat(0,0) << endl;   // controllare prima entrata nel file che si usa
        // o beh, qualsiasi altra entrata nel file
    }

    //cout << m << endl;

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
