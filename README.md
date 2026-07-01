# MCS-unimib-solvers
 First assignment for Methods of Scientific Computing course, in UniMiB's Computer Science Master Degree. It consists of C++ implementations of four iterative linear solvers: Jacobi, Gauss-Seidel, gradient and conjugated gradient.

## Compilation
The project is compiled and built with [CMake](https://cmake.org/) and [Ninja](https://ninja-build.org/).
On the terminal, run `cmake --build build` from the repo's directory to build the executable `Iterative Solvers` in the `build` folder.

## Execution
The program works from the command line and uses a `.mtx` file, definining a sparse matrix, as input. Therefore, to execute the program you must give the file's location
as a command line argument: run `.build/Iterative_Solvers your-file-path`.
Note that only `.mtx` files that follow [Matrix Market coordinate format](https://math.nist.gov/MatrixMarket/formats.html) are accepted. 
