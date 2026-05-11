#ifndef UTILS
#define UTILS
#endif

#include <fstream>
#include <Eigen/Sparse>
#include <string>
#include <vector>

using namespace std;

/**
 * @brief Funzionalità di supporto
 */

// TODO: controllo sul tipo di file dato?
// TODO: sistemare precisione di memorizzazione dati? (c'è arrotondamento)

/**
 * @param filePath stringa corrispondente alla posizione di un file
 * @return una matrice sparsa di valori double
 */
const Eigen::SparseMatrix<double> getMatrix(string filePath) {

    ifstream inputMatrix;
    int rows, columns, entries;

    inputMatrix.open(filePath);

    vector<Eigen::Triplet<double>> triplets;

    if(inputMatrix.is_open()){

        while(inputMatrix.peek() == '%'){
            inputMatrix.ignore(LONG_MAX, '\n');
        }

        inputMatrix >> rows >> columns >> entries;

        triplets.reserve(entries);

        for (int entry = 0; entry < entries; entry++){    // scorre tutte le entrate specificate
    	    int i, j;
	        double data;
	        inputMatrix >> i >> j >> data;
            
	        triplets.push_back(Eigen::Triplet<double>((i-1),(j-1), data));    // le matrici nei file .mtx partono da (1,1): serve diminuire di 1 gli indici
        }

        inputMatrix.close();
        
    }

    Eigen::SparseMatrix<double> mat(rows, columns);

    mat.setFromTriplets(triplets.begin(), triplets.end());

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


/**
 * @brief calcolo errore relativo con norma di vettori
 */
double relative_error(Eigen::VectorXd& exact, Eigen::VectorXd& approx){

    return (exact - approx).norm() / exact.norm();

}




