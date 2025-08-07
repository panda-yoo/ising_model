#include "metropolis_algorithm.hpp"
#include "lattice_utils.hpp"

#include <fstream>
#include <iostream>
#include <cmath>
#include <filesystem>
#include <array>

void metropolisAlgorithm(lattice2d &lattice, int size, int noIterations) {
    float currentTotalEnergy = totalEnergy(lattice, size);
    int currentTotalMagnetization = totalMagnetization(lattice, size);

    std::ofstream fileEnergy(ENERGY_METRO_FILE);
    std::ofstream fileMagne(MAGNETIZATION_METRO_FILE);

    try {
        std::filesystem::path dir = std::filesystem::path(ENERGY_METRO_FILE).parent_path();
        if (!dir.empty()) {
            std::filesystem::create_directories(dir);
        }
    } catch (const std::filesystem::filesystem_error &e) {
        std::cerr << "Error creating directory for " << ENERGY_METRO_FILE << ':' << e.what() << '\n';
        return;
    }

    if (!fileEnergy.is_open()) {
        std::cerr << "File cannot be opened :" << ENERGY_METRO_FILE << std::endl;
        return;
    }
    fileEnergy << 0 << " " << currentTotalEnergy << std::endl;
    // here total magnetization/no of all lattice points
    fileMagne << 0 << " " << currentTotalMagnetization << std::endl;

    for (int i = 1; i < noIterations; i++) {
        int row = distribForLatticePoints(generator);
        int col = distribForLatticePoints(generator);

        int originalSpin = lattice[row][col];
        int flippedSpin = -originalSpin; // The spin if it were flipped

        float deltaE_interaction = 0.0f;
        // Sum contributions from neighbors in all 4 directions
        if (col > 0) {
            // Left neighbor
            deltaE_interaction = deltaE_interaction - 2.0f * flippedSpin * lattice[row][col - 1];
        }
        if (col < size - 1) {
            // Right neighbor
            deltaE_interaction = deltaE_interaction - 2.0f * flippedSpin * lattice[row][col + 1];
        }
        if (row > 0) {
            // Top neighbor
            deltaE_interaction = deltaE_interaction - 2.0f * flippedSpin * lattice[row - 1][col];
        }
        if (row < size - 1) {
            // Bottom neighbor
            deltaE_interaction = deltaE_interaction - 2.0f * flippedSpin * lattice[row + 1][col];
        }

        // Change in energy due to external magnetic field
        float deltaE_magnetic = 2.0f * originalSpin * EXTERNAL_B;

        float totalDeltaE = deltaE_interaction + deltaE_magnetic; // Total change in energy

        // Metropolis acceptance criteria
        bool acceptFlip = false;
        if (totalDeltaE <= 0) {
            // Energy decreases or stays same: always accept
            acceptFlip = true;
        } else {
            double probability = std::exp(-totalDeltaE * BETA_J);
            if (probability > probabilityGen(generator)) {
                // monterCarlo(gen) is in [0,1)
                acceptFlip = true;
            }
        }

        // Apply flip if accepted
        if (acceptFlip) {
            lattice[row][col] = flippedSpin; // Flip the spin
            currentTotalEnergy = currentTotalEnergy + totalDeltaE; // Update total energy
            currentTotalMagnetization = currentTotalMagnetization + flippedSpin; //update total Magnetization
        }

        // Write to file (iteration and current total energy)
        fileEnergy << i << " " << currentTotalEnergy << std::endl;
        // here total magnetization/no of all lattice points
        fileMagne << i << " " << currentTotalMagnetization << std::endl;
    }

    fileEnergy.close();
    fileMagne.close();
    std::cout << "Metropolis simulation data saved to ./data" << std::endl;
}
