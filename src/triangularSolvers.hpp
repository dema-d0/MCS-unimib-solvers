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
Eigen::VectorXd lowerTriang(const Eigen::MatrixXd& L, const Eigen::VectorXd& b){

    unsigned int n = b.size();
    Eigen::VectorXd x(n);   // inizializzo vettore di dimensione n

    x(0) = b(1) / L(0, 0);
    for(unsigned int j = 1; j < n; ++j){
        
        double sum = 0;

        for(unsigned int k = 0; k < j; ++k)
            sum += (L(j, k) / L(j, j)) * x(k);

        x(j) = (b(j) / L(j, j)) - sum;

    }

    return x;
}


/**
 * @brief risolutore di sistemi triangolari superiori
 * @param U matrice triangolare superiore
 * @param b vettore dei termini noti
 * @return vettore soluzione
 */
Eigen::VectorXd upperTriang(const Eigen::MatrixXd& U, const Eigen::VectorXd& b){

    unsigned int n = b.size();
    Eigen::VectorXd x(n);   // inizializzo vettore di dimensione n

    x(n-1) = b(1) / U(n-1, n-1);
    for(unsigned int j = n-2; j > 0; --j){
        
        double sum = 0;

        for(unsigned int k = j; k < n; --k)
            sum += (U(j, k) / U(j, j)) * x(k);

        x(j) = (b(j) / U(j, j)) - sum;

    }

    return x;
}