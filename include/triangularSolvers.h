#ifndef TRIANG
#define TRIANG

#include <Eigen/Sparse>

/**
 * @brief risolutore di sistemi triangolari inferiori
 * @param L matrice triangolare inferiore
 * @param b vettore dei termini noti
 * @return vettore soluzione
 */
Eigen::VectorXd lowerTriang(const Eigen::SparseMatrix<double>& L, const Eigen::VectorXd& b);

/**
 * @brief risolutore di sistemi triangolari superiori
 * @param U matrice triangolare superiore
 * @param b vettore dei termini noti
 * @return vettore soluzione
 */
Eigen::VectorXd upperTriang(const Eigen::SparseMatrix<double>& U, const Eigen::VectorXd& b);

#endif