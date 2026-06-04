#ifndef UTILS
#define UTILS

#include <Eigen/Sparse>
#include <string>

/**
 * @file utils
 * @brief Funzionalità di supporto
    * getSparseMatrix: legge una matrice da un file .mtx e la restituisce come matrice sparsa di Eigen
    * relative_error: calcola l'errore relativo tra due vettori, utile per valutare la qualità della soluzione approssimata rispetto a una soluzione esatta (se disponibile)
 */

/**
 * @brief method getSparseMatrix:
   legge una matrice da un file .mtx e la restituisce come matrice sparsa di Eigen
 * @param filePath stringa corrispondente alla posizione del file di input
 * @return una matrice sparsa di valori double
 */
const Eigen::SparseMatrix<double> getSparseMatrix(const std::string& filePath);


/**
 * @brief calcolo errore relativo con norma di vettori
 * @param exact vettore soluzione esatta
 * @param approx vettore soluzione approssimata
 * @return errore relativo
 */
double relative_error(const Eigen::VectorXd& exact, const Eigen::VectorXd& approx);

#endif