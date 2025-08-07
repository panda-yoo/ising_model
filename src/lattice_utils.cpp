#include "lattice_utils.hpp"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <array>
std::random_device rd;
std::mt19937 generator(rd());
std::uniform_int_distribution<> distribForPoles(0, 1);
std::uniform_int_distribution<> distribForLatticePoints(0, LATTICE_SIZE - 1);
std::uniform_real_distribution<> probabilityGen(0.0, 1.0);

// Methods

lattice2d createLattice(int size) {
    lattice2d lattice;
    int poles[] = {-1, 1};
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            lattice[i][j] = poles[distribForPoles(generator)];
        }
    }
    return lattice;
}

void saveLattice(lattice2d &lattice, int size, const std::string &fileName) {
    try {
        std::filesystem::path dir = std::filesystem::path(fileName).parent_path();
        if (!dir.empty()) {
            std::filesystem::create_directory(dir);
        }
    } catch (const std::filesystem::filesystem_error &e) {
        std::cerr << "Error Creating Directory for " << fileName << e.what()
                << std::endl;
        return;
    }

    std::ofstream datFile(fileName);

    if (!datFile.is_open()) {
        std::cerr << "Error could not Open file " << fileName << std::endl;
        return;
    }

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            datFile << lattice[i][j] << " ";
        }
        datFile << std::endl;
    }

    datFile.close();
}

int sumOfAllLattices(lattice2d &lattice, int size) {
    int sum = 0;
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            sum = sum + lattice[i][j];
        }
    }
    return sum;
}

float totalEnergy(lattice2d &lattice, int size) {
    float interactionEnergy = 0.0f;
    float magneticEnergy = EXTERNAL_B * sumOfAllLattices(lattice, size);

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            int currentSpin = lattice[i][j];

            if (j < size - 1) {
                interactionEnergy = interactionEnergy +
                                    static_cast<float>(currentSpin * lattice[i][j + 1]);
            }
            if (i < size - 1) {
                interactionEnergy = interactionEnergy +
                                    static_cast<float>(currentSpin * lattice[i + 1][j]);
            }
        }
    }

    return -(interactionEnergy + magneticEnergy);
}

int totalMagnetization(lattice2d &lattice, int size) {
    int magnetizationSum = 0;

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            magnetizationSum = magnetizationSum + lattice[i][j];
        }
    }

    return magnetizationSum;
}

void showLattice(lattice2d &lattice, int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            std::cout << (lattice[i][j] == 1 ? "▲" : "▼") << ' ';
        }
        std::cout << std::endl;
    }
}

void GivenParameters() {
    try {
        std::filesystem::path dir =
                std::filesystem::path(GIVEN_PARAMS_FILE).parent_path();
        if (!dir.empty()) {
            std::filesystem::create_directories(dir);
        }
    } catch (const std::filesystem::filesystem_error &e) {
        std::cerr << "Error creating directory for " << GIVEN_PARAMS_FILE << ": "
                << e.what() << std::endl;
        return;
    }

    std::ofstream paramFile(GIVEN_PARAMS_FILE);
    if (!paramFile.is_open()) {
        std::cerr << "Error: Could not open file " << GIVEN_PARAMS_FILE
                << std::endl;
        return;
    } else {
        paramFile << "Lattice size: " << LATTICE_SIZE << std::endl;
        paramFile << "No of Iterations: " << NO_OF_ITERATIONS << std::endl;
        paramFile << "External Magnetic field (B): " << EXTERNAL_B << std::endl;
        paramFile << "Beta * J (Beta_J): " << BETA_J << std::endl;
    }
    paramFile.close();
    std::cout << "Parameters saved to " << GIVEN_PARAMS_FILE << std::endl;
}

lattice2d createCopyOfLattice(lattice2d &lattice) {
    lattice2d copyOfLattice;

    for (int i = 0; i < copyOfLattice.size(); i++) {
        for (int j = 0; j < copyOfLattice.size(); j++) {
            copyOfLattice[i][j] = lattice[i][j];
        }
    }
    return copyOfLattice;
}
