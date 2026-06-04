cmake_minimum_required(VERSION 3.14)

# nome progetto versione esclusivamente C++
project(MCS-Iterative-Solvers VERSION 1.0 LANGUAGES CXX)

# abilita export dei comandi di compilazione per strumenti esterni (es. clangd)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# C++17 standard e raise error se non supportato
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# se non specificato il build type, builda in release
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# cerca Eigen >= 3.3 raise error se non trovato
find_package(Eigen3 3.3 REQUIRED NO_MODULE)
# cerca Python3 con interpreter, development e numpy raise error se non trovato
#find_package(Python3 REQUIRED COMPONENTS Interpreter Development NumPy)

# cmake compila ogni .cpp in src e li linka in una libreria statica "solvers"
add_library(solvers STATIC
    src/JacobiSolver.cpp
    src/Gauss_SeidelSolver.cpp
    src/SimpleGradientSolver.cpp
    src/ConjugateGradientSolver.cpp
    src/triangularSolvers.cpp
    src/utils.cpp
)

# dice di risolvere le #include nella cartella include
# non devo specificare tutto il path nelle #include
target_include_directories(solvers PUBLIC include)

# linka la libreria solvers con Eigen e Python3 e numpy
target_link_libraries(solvers PUBLIC Eigen3::Eigen
    #Python3::Python Python3::NumPy
)
### OPZIONALE: ottimizzazione compilazione e warning
# # private perché flag di compilazione non ereditati da chi linka la libreria
# # ogni target compila i suoi .cpp con -O3 in release e -Wall -Wextra in debug
# target_compile_options(solvers PRIVATE
#     $<$<CONFIG:Release>:-O3>
#     $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall -Wextra>
# )

# ── Main executable ────────────────────────────────────────────────────────────
add_executable(Iterative_Solvers src/main.cpp)
target_link_libraries(Iterative_Solvers PRIVATE solvers)

### OPZIONALE: ottimizzazione compilazione e warning
# target_compile_options(Iterative_Solvers PRIVATE
#     $<$<CONFIG:Release>:-O3>
#     $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall -Wextra>
# )
