// TODO: nome migliore per il file - probabilmente utils - (e cambiare locazione dentro repo?)
#ifndef MTX_READ
#define MTX_READ
#endif

#include <fstream>
#include <Eigen/Sparse>
#include <string>

using namespace std;

/**
 * @brief Funzionalità di supporto
 */

// TODO: controllo sul tipo di file dato?
// TODO: matrici generiche o direttamente sparse? Nel secondo caso, cosa succederebbe se gli venisse dato contenuto "non sparso"?
// (Seconda domanda forse paranoica)

/**
 * @param filePath stringa corrispondente alla posizione di un file
 * @return una matrice sparsa di valori double
 */
const Eigen::MatrixXd getMatrix(string filePath) {

    ifstream inputMatrix;
    int m, n, l;

    inputMatrix.open(filePath);

    Eigen::MatrixXd mat(0, 0);

    if(inputMatrix.is_open()){

        while(inputMatrix.peek() == '%'){
            inputMatrix.ignore(LONG_MAX, '\n');
        }

        inputMatrix >> m >> n >> l;

        mat = Eigen::MatrixXd(m, n);

        for (int entry = 0; entry < l; entry++){    // scorre tutte le entrate specificate
    	    int i, j;
	        double data;
	        inputMatrix >> i >> j >> data;
	        mat((i-1),(j-1)) = data;    // le matrici nei file .mtx partono da (1,1): serve diminuire di 1 gli indici
        }

        inputMatrix.close();
        
    }

    return mat;    // provvisorio, sarebbe opportuno fare gestione errori in lettura
}


/**
 * @param n dimensione del vettore
 * @return un vettore di dimensione n contenente solo 1
 */
const Eigen::VectorXd exactSolution(unsigned int n){

    Eigen::VectorXd v(n);

    for(unsigned int i = 0; i < n; ++i)
        v(i) = 1;

    return v;
}



