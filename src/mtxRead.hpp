#ifndef MTX_READ
#define MTX_READ
#endif

#include <fstream>
#include <Eigen/Sparse>

using namespace std;

const Eigen::MatrixXd* getMatrix() {

    ifstream inputMatrix;
    int m, n, l;

    inputMatrix.open("spa1.mtx");

    Eigen::MatrixXd *mat_pointer = nullptr;

    if(inputMatrix.is_open()){

        while(inputMatrix.peek() == '%'){
            inputMatrix.ignore(LONG_MAX, '\n');
        }

        inputMatrix >> m >> n >> l;

        Eigen::MatrixXd mat(m, n);
        *mat_pointer = mat;

        for (int entry = 0; entry < l; entry++){    // scorre tutte le entrate specificate
    	    int i, j;
	        double data;
	        inputMatrix >> i >> j >> data;
	        mat((i-1),(j-1)) = data;    // le matrici nei file .mtx partono da (1,1): serve diminuire di 1 gli indici
        }

        inputMatrix.close();
        return mat_pointer;
    }

    return nullptr;    // provvisorio, sarebbe opportuno fare gestione errori in lettura
}
