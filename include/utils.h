#ifndef UTILS
#define UTILS

#include <fstream>
#include <Eigen/Sparse>
#include <string>
#include <vector>
#include <stdexcept>

using namespace std;

/**
 * @file utils
 * @brief Funzionalità di supporto
    * getSparseMatrix: legge una matrice da un file .mtx e la restituisce come matrice sparsa di Eigen
    * relative_error: calcola l'errore relativo tra due vettori, utile per valutare la qualità della soluzione approssimata rispetto a una soluzione esatta (se disponibile)
 */

/**
 * @brief legge una matrice da un file .mtx e la restituisce come matrice sparsa di Eigen
 * @param filePath stringa corrispondente alla posizione del file di input
 * @return una matrice sparsa di valori double
 */
const Eigen::SparseMatrix<double> getSparseMatrix(string filePath);


/**
 * @brief calcolo errore relativo con norma di vettori
 * @param exact vettore soluzione esatta
 * @param approx vettore soluzione approssimata
 * @return errore relativo
 */
double relative_error(Eigen::VectorXd& exact, Eigen::VectorXd& approx);

#endif