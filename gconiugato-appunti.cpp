// DA USARE SOLO PER CONFRONTO METODO GRADIENTE CONIUGATO
    
    
    ///// INIT strutture e var /////
    const int n = static_cast<int>(b.size());           // Dimensione del sistema
    Eigen::VectorXd x = Eigen::VectorXd::Zero(n); // Inizializza x^(0) = 0
    const double b_norm = b.norm();                    // Norma di b

    Eigen::VectorXd r = b;        // r^(0) = b - A*0 = b  (residuo)
    Eigen::VectorXd p = r;        // p^(0) = r^(0)        (direzione di discesa)
    double rr = r.squaredNorm();  // ||r^(k)||²

    SolverResult result;
    int iter = 0;
    // Tempo di inizio esecuzione
    const auto t_start = std::chrono::high_resolution_clock::now();

    // ciclo iterativo del Gradient Coniugato
    while (true) {
        // Check tol
        if (std::sqrt(rr) / b_norm < tol_) {
            result.converged  = true;
            result.iterations = iter;
            result.solVector = x;
            break;
        }
        // Check maxIter
        if (iter >= maxIter_) {
            result.converged  = false;
            result.iterations = iter;
            result.solVector = x;
            break;
        }

        const Eigen::VectorXd Ap = A * p;
        const double alpha = p.dot(r) / p.dot(Ap);  // passo ottimale lungo p^(k)
        x += alpha * p;                         // spostamento di alpha passi lungo p^(k)
        r = b - A * x;                        // aggiornamento residuo senza ricalcolarlo

        const double rr_new = r.squaredNorm(); // ||r^(k+1)||²
        const double beta = p.dot(A * r) / p.dot(A * p);       // scala il contributo della direzione precedente
        p = r - beta * p;                      // nuova direzione coniugata a tutte le precedenti
        rr = rr_new;                           // aggiorno rr

        ++iter;
    }
