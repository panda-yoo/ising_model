#include <array>
#include <iostream>
#include "lattice_utils.hpp"        // For createLattice, saveLattice, totalEnergy, GivenParameters, deleteLattice
#include "metropolis_algorithm.hpp" // For metropolisAlgorithm

void main_metropolis(lattice2d lattice) {
    // Save initial lattice and its energy
    std::cout << "Initial Total Energy (Metropolis): " << totalEnergy(lattice, LATTICE_SIZE) << std::endl;

    std::cout << "\nRunning Metropolis Monte Carlo simulation...\n";

    // Run the Metropolis simulation
    metropolisAlgorithm(lattice, LATTICE_SIZE, NO_OF_ITERATIONS);

    // Save final lattice and its energy
    saveLattice(lattice, LATTICE_SIZE, FINAL_METRO_LATTICE_FILE);
    std::cout << "\nFinal Total Energy (Metropolis): " << totalEnergy(lattice, LATTICE_SIZE) << std::endl;
    std::cout << "\nFinal Total Magnetization (Metropolis): " << totalMagnetization(lattice, LATTICE_SIZE) << std::endl;

    // Save simulation parameters
    GivenParameters();
}
