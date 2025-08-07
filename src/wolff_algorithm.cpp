#include "wolff_algorithm.hpp" // Include its own header first
#include "lattice_utils.hpp"   // To access totalEnergy, random generators (already defined in its .cpp)
#include <fstream>             // For std::ofstream
#include <iostream>            // For std::cerr, std::endl
#include <cmath>               // For std::exp
#include <filesystem>          // For std::filesystem::create_directories (C++17)
#include <array>

lattice2d generateVisitedBoolLattice(int size) {
    lattice2d boolLatticeVisited;
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            boolLatticeVisited[i][j] = 0;
        }
    }
    return boolLatticeVisited;
}

void wolffAlgorithm(lattice2d &lattice, int size, int noIterations) {
    // Ensure the data directory exists
    try {
        std::filesystem::path dir = std::filesystem::path(ENERGY_WOLFF_FILE).parent_path();
        if (!dir.empty()) {
            std::filesystem::create_directories(dir);
        }
    } catch (const std::filesystem::filesystem_error &e) {
        std::cerr << "Error creating directory for " << ENERGY_WOLFF_FILE << ": " << e.what() << std::endl;
        return;
    }

    std::ofstream wolffDatFile(ENERGY_WOLFF_FILE);
    if (!wolffDatFile.is_open()) {
        std::cerr << "Error opening " << ENERGY_WOLFF_FILE << std::endl;
        return;
    }

    for (int i = 0; i < noIterations; i++) {
        // Step 1: Choose a Seed Spin randomly
        int seed_row = distribForLatticePoints(generator);
        int seed_col = distribForLatticePoints(generator);

        // Step 2 & 3: Grow the Cluster
        // growCluster now manages its own 'visited' array internally for each call.
        std::vector<std::pair<int, int> > currentCluster = growCluster(
            lattice,
            size,
            seed_row,
            seed_col
        );

        // Step 4: Flip all spins in the grown cluster
        for (const auto &spin_coords: currentCluster) {
            int r = spin_coords.first;
            int c = spin_coords.second;
            lattice[r][c] *= -1; // Flip the spin
        }

        // Record energy after the cluster flip
        wolffDatFile << i << " " << totalEnergy(lattice, size) << std::endl;
    }

    wolffDatFile.close();
    std::cout << "Wolff simulation data saved to " << ENERGY_WOLFF_FILE << std::endl;
}

std::vector<std::pair<int, int> > growCluster(lattice2d &lattice, int size, int start_row, int start_col) {
    std::vector<std::pair<int, int> > cluster;
    std::vector<std::pair<int, int> > stack; // Using std::vector as a stack for DFS


    lattice2d visitedLattice = generateVisitedBoolLattice(size);
    // std::vector<std::vector<int>> visited(size, std::vector<bool>(size, false));

    // Get the spin value of the seed. Only spins with this orientation can be added to cluster.
    int s_cluster_seed_spin_value = lattice[start_row][start_col];

    // Calculate the Wolff bond probability (P_add)
    // The formula is P_add = 1 - exp(-2 * beta * J)
    double p_add = 1.0 - std::exp(-2.0 * BETA_J); // If beta_times_J is already (beta*J)

    // Alternative: If beta_times_J is just beta, then P_add = 1.0 - std::exp(-2.0 * beta_times_J * J);

    // --- 1. Initialize the Cluster with the Seed Spin ---
    cluster.push_back({start_row, start_col});
    stack.push_back({start_row, start_col});
    visitedLattice[start_row][start_col] = 1;

    // --- 2. Grow the Cluster (Loop while stack is not empty) ---
    while (!stack.empty()) {
        std::pair<int, int> current_spin_coords = stack.back();
        stack.pop_back();

        int r = current_spin_coords.first;
        int c = current_spin_coords.second;

        // Define neighbor offsets (North, South, East, West)
        int dr[] = {-1, 1, 0, 0};
        int dc[] = {0, 0, -1, 1};

        // Loop through each neighbor
        for (int i = 0; i < 4; ++i) {
            int nr = r + dr[i]; // Neighbor row
            int nc = c + dc[i]; // Neighbor column

            // --- 3. Check Neighbor Conditions ---

            // Condition A: Within Lattice Boundaries (Periodic Boundary Conditions could be applied here too)
            if (nr >= 0 && nr < size && nc >= 0 && nc < size) {
                // Condition B: Not Already Visited in this specific cluster growth step
                if (visitedLattice[nr][nc] == 0) {
                    // Condition C: Neighbor's Spin Orientation Matches the Cluster's Original Spin
                    if (lattice[nr][nc] == s_cluster_seed_spin_value) {
                        // Condition D: Pass the Bond Probability Test
                        // If a random number is less than P_add, add the neighbor to the cluster
                        if (probabilityGen(generator) < p_add) {
                            // Use the global random number generator
                            // If all conditions met, add neighbor to cluster
                            cluster.push_back({nr, nc});
                            stack.push_back({nr, nc}); // Add to stack for its neighbors to be checked
                            visitedLattice[nr][nc] = 1; // Mark as visited for this cluster growth
                        }
                    }
                }
            }
        }
    }

    return cluster;
}
