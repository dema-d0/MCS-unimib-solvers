#include "utils.h"
#include <fstream>   // ifstream
#include <sstream>   // istringstream
#include <climits>   // LONG_MAX
#include <vector>    // vector<Eigen::Triplet<double>>
#include <stdexcept> // runtime_error, invalid_argument

using namespace std;

const Eigen::SparseMatrix<double> getSparseMatrix(const string& filePath) {
    // check file type
    if(filePath.substr(filePath.length() - 4) != ".mtx"){
        throw invalid_argument("Invalid file: must be a .mtx file");
    }

    int rows;           // righe matrice
    int columns;        // colonne matrice
    int entries;        // # x !=0 nella matrice
   
    // vettore di triplets (struct Eigen)
    // x costruire matrix sparsa da file
    vector<Eigen::Triplet<double>> triplets;

    ifstream inputMatrix;          // init file reader
    inputMatrix.open(filePath); // open file reader
    
    // check apertura file
    if(!inputMatrix.is_open()){
        throw runtime_error("Cannot open file: " + filePath);
    } else{
        
        //// CHECKs su FILE HEADER ////
        string header;
        getline(inputMatrix, header); // rw first file line 
        istringstream iss(header);         // stream che legge da stringa header
        string token;                          // placeholder words as tokens from header
        
        // primo token, should be "%%MatrixMarket"
        iss >> token;
        if(token != "%%MatrixMarket" && token != "%MatrixMarket"){
            throw runtime_error(filePath + "file header is not correctly formatted according to .mtx standard");
        }
        // 2° token - "matrix" o "vector" 
        iss >> token;
        if(token != "matrix"){
            throw runtime_error("File is not a matrix");
        }
        // 3° token - format field
        iss >> token;
        // coordinate = sparse, array = dense
        if(token != "coordinate"){
            throw runtime_error("Matrix in file is not sparse");
        }
        // 4° token - data type (real, complex, integer, pattern) — skip
        iss >> token;
        // 5° token - mat simmetrica (general, symmetric)
        bool isSymmetric = false;
        // se c'è un 5° token
        if(iss >> token){
            // valore bool, true se il token è == a symmetric
            isSymmetric = (token == "symmetric");
        }
        //// fine check header ////

        // skip comment lines (start %)
        while(inputMatrix.peek() == '%'){
            inputMatrix.ignore(LONG_MAX, '\n');
        }
        // se ci fossero problemi nella costruzione di queste strutture
        // (valori del file, costruzione matrice) mantengo uno stato coerente
        // devo abilitare eccezioni su stream, altrimenti fail silenzioso di default
        inputMatrix.exceptions(ifstream::failbit | ifstream::badbit);
        try {
            // legge righe, colonne, x != 0
            // (prima riga non commento dopo header)
            inputMatrix >> rows >> columns >> entries;
            // riserva posti nel vettore per ogni elemento !=0
            // se symmetric, ogni entry off-diagonal genera 2 triplets
            triplets.reserve(isSymmetric ? 2 * entries : entries);
            // riempie la matrice
            for (int entry = 0; entry < entries; entry++){    // scorre tutte le entrate specificate
                int i;       // indice riga el
                int j;       // indice colonna el
                double data; // valore el
                // riempie le variabili per la tripletta
                inputMatrix >> i >> j >> data;
                // crea la triplet --> insert in vettore di triplet
                // INDICI MTX: 1-based --> file .mtx start da (1,1):
                // serve diminuire di 1 gli indici --> converte in 0-based
                triplets.push_back(Eigen::Triplet<double>((i-1),(j-1), data));
                // formato symmetric: specchia l'entry (i,j) in (j,i)
                if(isSymmetric && i != j){
                    triplets.push_back(Eigen::Triplet<double>((j-1),(i-1), data));
                }
            }
            // chiude reader file
            inputMatrix.close();
        } catch (const exception& e) {
            throw runtime_error("Error reading matrix dimensions: " + string(e.what()));
        }  
    }
    // matrice da riempire con i dati del file
    Eigen::SparseMatrix<double> mat(rows, columns);
    // metodo eigen per costruire matrice sparsa da vettore di triplet
    try {
        mat.setFromTriplets(triplets.begin(), triplets.end());
    } catch (const exception& e) {
        throw runtime_error("Error constructing sparse matrix: " + string(e.what()));
    }
    
    return mat;  
}

double relative_error(const Eigen::VectorXd& exact, const Eigen::VectorXd& approx){
    return (exact - approx).norm() / exact.norm();
}