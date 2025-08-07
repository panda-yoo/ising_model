#include <array>
#include <iostream>
#include "lattice_utils.hpp"   // For createLattice, saveLattice, totalEnergy, deleteLattice, GivenParameters
#include "wolff_algorithm.hpp" // For wolffAlgorithm

void main_wolff(lattice2d lattice) {

    std::cout << "Initial Total Energy (Wolff): " << totalEnergy(lattice, LATTICE_SIZE) << std::endl;
    std::cout << "\nRunning Wolff Monte Carlo simulation...\n";

    wolffAlgorithm(lattice, LATTICE_SIZE, NO_OF_ITERATIONS);


    saveLattice(lattice, LATTICE_SIZE, FINAL_WOLFF_LATTICE_FILE); // Consistent naming
    std::cout << "\nFinal Total Energy (Wolff): " << totalEnergy(lattice, LATTICE_SIZE) << std::endl;
    std::cout << "\nFinal Total Magnetization (Wolff): " << totalMagnetization(lattice, LATTICE_SIZE) << std::endl;

}
