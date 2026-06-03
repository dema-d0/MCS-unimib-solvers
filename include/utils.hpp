#ifndef UTILS
#define UTILS
#endif

#include <fstream>
#include <Eigen/Sparse>
#include <string>
#include <vector>
#include <stdexcept>

using namespace std;

/**
 * @brief Funzionalità di supporto
    * getSparseMatrix: legge una matrice da un file .mtx e la restituisce come matrice sparsa di Eigen
    * relative_error: calcola l'errore relativo tra due vettori, utile per valutare la qualità della soluzione approssimata rispetto a una soluzione esatta (se disponibile)
 */


/**
 * @param filePath stringa corrispondente alla posizione del file di input
 * @return una matrice sparsa di valori double
 */
const Eigen::SparseMatrix<double> getSparseMatrix(string filePath) {

    // checking file type
    if(filePath.substr(filePath.length() - 4) != ".mtx"){
        throw std::invalid_argument("Invalid file: must be a .mtx file");
    }

    ifstream inputMatrix;

    inputMatrix.open(filePath);

    // checking if matrix is sparse through .mtx file format
    string header;
    getline(inputMatrix, header);

    // Header format: "%%MatrixMarket matrix [format] [type] [symmetry]"
    // We need to check if format is "coordinate" (sparse) or "array" (dense)
    
    std::istringstream iss(header);
    std::string token;
    
    // take first token in the line: if it's the file's header, it should be "%%MatrixMarket"
    iss >> token;
    if(token != "%MatrixMarket"){
        throw std::runtime_error(filePath + "file header is not correctly formatted according to .mtx standard");
    }
    
    iss >> token;   // skip "matrix"
    
    // Read the format field
    iss >> token;

    if(token != "coordinate"){
        throw std::runtime_error("Matrix in file is not sparse");
    }


    int rows, columns, entries;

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
 * @brief calcolo errore relativo con norma di vettori
 */
double relative_error(Eigen::VectorXd& exact, Eigen::VectorXd& approx){

    return (exact - approx).norm() / exact.norm();

}




