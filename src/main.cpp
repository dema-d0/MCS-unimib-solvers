#include <fstream>
#include <iostream>
// #include <cmath> // matematica da eigen
#include "utils.h"
#include <exception>
// #include "triangularSolvers.h" // triangularSolversTets
#include "ConjugateGradientSolver.h"
#include "Gauss_SeidelSolver.h"
#include "JacobiSolver.h"
#include "SimpleGradientSolver.h"

using namespace std;

// // Test costruzione matrice sparsa da file .mtx
// void matrixCreationTest(string inputFile){

//     try {
//         const Eigen::MatrixXd m = getSparseMatrix(inputFile);

//         cout << "--- TEST COSTRUZIONE MATRICE ---" << endl;
//         cout << "ultimo elemento della matrice: " << m(m.rows() - 1, m.cols()
//         - 1) << endl;   // controllare prima entrata nel file che si usa
//         // o beh, qualsiasi altra entrata nel file
//     } catch (const exception& e) {
//         cerr << "Error: " << e.what() << "\n";
//     }

// }

// // Test per costruzione vettore b dei termini noti
// void bVectorCalculationTest(){

//     const Eigen::VectorXd x = Eigen::VectorXd::Ones(3);
//     Eigen::MatrixXd A(3, 3);
//     for(unsigned int i = 0; i < 3; ++i){
//         for(unsigned int j = 0; j < 3; ++j){
//             if(i == j){
//                 A(i, j) = 3;
//             }
//             else{
//                 A(i, j) = -1;
//             }
//         }
//     }

//     cout << "--- TEST COSTRUZIONE VETTORE TERMINI NOTI ---" << endl;
//     cout << "Vettore x esatto:" <<  endl << x << endl;
//     cout << "Matrice A:" << endl << A << endl;
//     cout << "b = Ax:" << endl << A*x << endl;

// }

// // Test per risoluzione sistemi triangolari
// void triangularSolversTest(){

//     // matrice triangolare inferiore 3x3
//     Eigen::Matrix3d l;
//     for(unsigned int i = 0; i < l.rows(); ++i){
//         for(unsigned int j = 0; j < l.cols(); ++j){
//             if(i == j){
//                 l(i, j) = 3;
//             }
//             else{
//                 l(i, j) = -1;
//             }
//         }
//     }

//     Eigen::Vector3d v(1, 2, 3);
//     cout << "--- TEST RISOLUTORI TRIANGOLARI ---" << endl;
//     cout << "Inferiore:" << endl << lowerTriang(l, v) << endl;

//     // matrice triangolare superiore 3x3
//     Eigen::Matrix3d u;
//     for(unsigned int i = 0; i < u.rows(); ++i){
//         for(unsigned int j = i; j < u.cols(); ++j){
//             if(i == j){
//                 u(i, j) = 3;
//             }
//             else{
//                 u(i, j) = -1;
//             }
//         }
//     }

//     cout << "Superiore:" << endl << upperTriang(u, v) << endl;

// }

/**
 * @brief salva in formato csv i risultati dei 4 solver
     "matrix, solver, tol, converged, iter, time, error"
 *
 * @param csv file su cui scrive
 * @param matrixName nome matrice
 * @param tol tolleranza
 * @param maxIter maxIter
 * @param b vettore termini noti (Ax = b)
 * @param coeff_mat matrice estratta dal file .tx
 * @param x_exact vettore soluzione
 */
void testCSV(ofstream &csv, const string &matrixName, double tol, int maxIter,
             const Eigen::VectorXd &b,
             const Eigen::SparseMatrix<double> &coeff_mat,
             const Eigen::VectorXd &x_exact) {

  // polimorfismo - puntatore classe base a qualsiasi classe figlia
  IterativeSolver *solvers[] = {new JacobiSolver(tol, maxIter),
                                new Gauss_SeidelSolver(tol, maxIter),
                                new SimpleGradientSolver(tol, maxIter),
                                new ConjugateGradientSolver(tol, maxIter)};

  for (IterativeSolver *solver : solvers) {
    // creo struct result (accesso a metodo tramite puntatore)
    SolverResult result = solver->solve(coeff_mat, b);
    double error = relative_error(x_exact, result.solVector);
    // come "cout <<" però stampa su file invece che schermo
    // matrix, solver, tol, converged, iter, time, error
    csv << matrixName << "," << solver->name()
        << "," // -> sempre tramite puntatore
        << tol << "," << result.converged << "," << result.iterations << ","
        << result.execution_seconds << "," << error << "\n";
    // clean memoria da oggetto solver creato
    delete solver;
  }
}


/**
 * @brief esegue i 4 solver sulla matrice data e stampa i risultati
 * 
 * @param tol tolleranza
 * @param maxIter maxIter
 * @param b vettore termini noti (Ax = b)
 * @param coeff_mat matrice estratta da .mtx
 * @param x_exact vettore soluzione
 */
void test(double tol, int maxIter, const Eigen::VectorXd &b,
          const Eigen::SparseMatrix<double> &coeff_mat,
          const Eigen::VectorXd &x_exact) {

  ///// da qui istanziare vari solver e result,
  cout << boolalpha; // stampa "true/false" invece che "1/0"
  cout << "Testing with tol = " << tol << " and maxIter = " << maxIter << "..."
       << endl;
  // istanziare e testare i solver con tol e maxIter, calcolare errori relativi
  JacobiSolver jacobi_solver(tol, maxIter);
  SolverResult jacobi_result = jacobi_solver.solve(coeff_mat, b);
  // stampa attributi struct result
  cout << "Jacobi solver: " << "\n";
  cout << "converged: " << jacobi_result.converged << "\n";
  cout << "iterations: " << jacobi_result.iterations << "\n";
  cout << "execution time: " << jacobi_result.execution_seconds << "\n";
  double jacobi_error = relative_error(x_exact, jacobi_result.solVector);
  cout << "Jacobi solver error: " << jacobi_error << endl;

  Gauss_SeidelSolver gs_solver(tol, maxIter);
  SolverResult gs_result = gs_solver.solve(coeff_mat, b);
  // stampa attributi struct result
  cout << "Gauss-Seidel solver: " << "\n";
  cout << "converged: " << gs_result.converged << "\n";
  cout << "iterations: " << gs_result.iterations << "\n";
  cout << "execution time: " << gs_result.execution_seconds << "\n";
  double gs_error = relative_error(x_exact, gs_result.solVector);
  cout << "Gauss-Seidel solver error: " << gs_error << endl;

  SimpleGradientSolver sg_solver(tol, maxIter);
  SolverResult sg_result = sg_solver.solve(coeff_mat, b);
  // stampa attributi struct result
  cout << "Gradient solver: " << "\n";
  cout << "converged: " << sg_result.converged << "\n";
  cout << "iterations: " << sg_result.iterations << "\n";
  cout << "execution time: " << sg_result.execution_seconds << "\n";
  double sg_error = relative_error(x_exact, sg_result.solVector);
  cout << "Simple Gradient solver error: " << sg_error << endl;

  ConjugateGradientSolver cg_solver(tol, maxIter);
  SolverResult cg_result = cg_solver.solve(coeff_mat, b);
  // stampa attributi struct result
  cout << "Conjugate Gradient solver: " << "\n";
  cout << "converged: " << cg_result.converged << "\n";
  cout << "iterations: " << cg_result.iterations << "\n";
  cout << "execution time: " << cg_result.execution_seconds << "\n";
  double cg_error = relative_error(x_exact, cg_result.solVector);
  cout << "Conjugate Gradient solver error: " << cg_error << endl;
}


int main(int argc, char *argv[]) {
  double tol = 1e-6;    // default tol = 1e-6
  const double tols[] = // tol arr for tests (da guidelines)
      {1e-4, 1e-6, 1e-8, 1e-10};
  int maxIter = 20000; // default maxIter = 20k

  // la notazione scientifica è supportata nativamente in C++
  // (1e-4 è interpretato come 1 * 10^(-4))
  if (argc > 2 && argc < 5) {
    string file(argv[1]); // 1° arg = filepath .mtx
    try {
      tol = stod(argv[2]); // 2° arg = tolleranza (strtodouble)
    } catch (const exception &e) {
      cerr << "Error: tol must be a double, sci-notation supported (e.g., 1e-6)"
           << e.what() << "\n";
      return 1;
    }
    if (argc == 4) { // maxIter custom from file input
      try {
        maxIter = stoi(argv[3]); // optional 3° arg = maxIter (strtoint)
                                 // if(maxIter < 20000){
        //     cerr << "Warning: maxIter is set to a value lower than the
        //     default (20000), this may lead to non-convergence of the
        //     solvers." << "\n";
        // }
      } catch (const exception &e) {
        cerr << "Error: maxIter must be an integer" << e.what() << "\n";
        return 1;
      }
    }

    // matrice dei coefficienti del sistema lineare da risolvere
    Eigen::SparseMatrix<double> coeff_mat;
    try {
      // estraggo la matrice dei coefficienti dal file dato in input
      coeff_mat = getSparseMatrix(file);
    } catch (const exception &e) {
      cerr << "Error: " << e.what() << "\n";
      return 1;
    }
    // verifica SPD tramite fattorizzazione di Cholesky (una sola volta per
    // tutti i solver)
    try {
      Eigen::SimplicialLLT<Eigen::SparseMatrix<double>> chol(coeff_mat);
      if (chol.info() != Eigen::Success)
        throw runtime_error("Matrix is not symmetric or positive definite");
    } catch (const exception &e) {
      cerr << "Error: " << e.what() << "\n";
      return 1;
    }

    // costruisco il vettore soluzione esatta
    const Eigen::VectorXd x_exact = Eigen::VectorXd::Ones(coeff_mat.rows());
    // vettore dei termini noti
    const Eigen::VectorXd b = coeff_mat * x_exact;

    //-------------------TESTS---------------------------
    // test con param scelti e strutture appena costruite
    test(tol, maxIter, b, coeff_mat, x_exact);
    // test opzionali su tutte le altre tols default
    cout << "Vuoi testare i solver anche con le tolleranze di default?" << "\n";
    char choice;
    cin >> choice;
    if (choice == 'y' || choice == 'Y') {
      for (double current_tol : tols) {
        test(current_tol, maxIter, b, coeff_mat, x_exact);
        cout << "----------------------------------------" << endl;
      }
    } else {
      cout << "End execution without default test" << endl;
    }

    // malformed input
  } else if (argc < 3 || argc > 4) {
    // se argc == 2 e argv[1] == --csv modalità csv
    if(argc == 2 && string(argv[1]) != "--csv"){
      cerr << "Error: invalid argument. Use --csv for CSV mode." << endl;
    }
    cout << "Usage: " << argv[0]
         << " <file.mtx> <tolleranza> <maxIter [opzionale - default = 20000]>"
         << endl;
    cout << "Esempio: " << argv[0] << " ../dati/spa1.mtx 1e-6" << endl;
    cout << "Oppure: " << argv[0]
         << " --csv  (genera risultati.csv con tutte le matrici e tolleranze)"
         << endl;
    return 1;
  }

  // modalita' CSV: genera risultati per tutte le matrici e tolleranze
  if (argc == 2 && string(argv[1]) == "--csv") {
    const string matrices[] = {// path hardcoded x test progetto
                               "../dati/spa1.mtx", "../dati/spa2.mtx",
                               "../dati/vem1.mtx", "../dati/vem2.mtx"};
    // x scrivere i nomi matrici nel csv
    const string names[] = {"spa1", "spa2", "vem1", "vem2"};
    // arr tolleranze x progetto
    const double tols[] = {1e-4, 1e-6, 1e-8, 1e-10};
    // crea file da passare a testCSV (se esiste sovrascrive)
    ofstream csv("../results/results.csv");
    // scrive prima riga - nomi colonne
    csv << "matrix,solver,tol,converged,iterations,time,error\n";
    // matrices[m] e names[m]
    for (int m = 0; m < 4; ++m) {
      cout << "Processing " << names[m] << "..." << endl;
      Eigen::SparseMatrix<double> A;
      try {
        // fetcha la matrice dal file .mtx in A
        A = getSparseMatrix(matrices[m]);
      } catch (const exception &e) {
        cerr << "Error loading " << matrices[m] << ": " << e.what() << "\n";
        continue;
      }
      // creo le strutture
      const Eigen::VectorXd x_exact = Eigen::VectorXd::Ones(A.rows());
      const Eigen::VectorXd b = A * x_exact;

      for (double tol : tols) {
        cout << "  tol = " << tol << endl;
        // fa gli effettivi test, e scrive i risultati nel csv
        // tol da array, def maxIter 20k, mat da file
        testCSV(csv, names[m], tol, 20000, b, A, x_exact);
      }
    }
    csv.close();
    cout << "Risultati salvati in risultati.csv" << endl;
  }

  return 0;
}
