#ifndef TRIANG
#define TRIANG
#endif

#include <Eigen/Sparse>

/**
 * @brief risolutore di sistemi triangolari inferiori
 * @param L matrice triangolare inferiore
 * @param b vettore dei termini noti
 * @return vettore soluzione
 */
Eigen::VectorXd lowerTriang(const Eigen::SparseMatrix<double>& L, const Eigen::VectorXd& b){

    unsigned int n = b.size();
    Eigen::VectorXd x(n);   // inizializzo vettore di dimensione n

    x(0) = b(0) / L.coeff(0, 0);
    for(unsigned int j = 1; j < n; ++j){

        double sum = 0;

        for(unsigned int k = 0; k < j; ++k)
            sum += (L.coeff(j, k) / L.coeff(j, j)) * x(k);

        x(j) = (b(j) / L.coeff(j, j)) - sum;

    }

    return x;
}


/**
 * @brief risolutore di sistemi triangolari superiori
 * @param U matrice triangolare superiore
 * @param b vettore dei termini noti
 * @return vettore soluzione
 */
Eigen::VectorXd upperTriang(const Eigen::SparseMatrix<double>& U, const Eigen::VectorXd& b){

    unsigned int n = b.size();
    Eigen::VectorXd x(n);   // inizializzo vettore di dimensione n

    x(n-1) = b(n-1) / U.coeff(n-1, n-1);
    for(int j = n-2; j >= 0; --j){
        
        double sum = 0;

        for(unsigned int k = j+1; k < n; ++k)
            sum += (U.coeff(j, k) / U.coeff(j, j)) * x(k);

        x(j) = (b(j) / U.coeff(j, j)) - sum;

    }

    return x;
}