cmake_minimum_required(VERSION 3.10) # Specify a minimum required CMake version
project(IsingSimulation CXX)         # Define your project name and specify it's a C++ project

# Set the C++ standard to C++17 (recommended for modern C++ features)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON) # Enforce the use of C++17
set(CMAKE_CXX_EXTENSIONS OFF)       # Prefer standard-compliant code, avoid GNU extensions

add_compile_options(-Wall -Wextra -Wpedantic)


include_directories(include)


add_executable(metropolis_sim

        main.cpp
        src/main_metropolis.cpp
        src/main_wolff.cpp
        src/metropolis_algorithm.cpp
        src/wolff_algorithm.cpp
        src/lattice_utils.cpp
        # Metropolis algorithm implementation
)

