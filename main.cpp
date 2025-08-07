//
// Created by PAndA on 07-08-2025.
//

#include "main_metropolis.hpp"
#include "main_wolff.hpp"
#include "lattice_utils.hpp"
#include <array>

int main() {
    lattice2d lattice_metro = createLattice(LATTICE_SIZE);
    lattice2d lattice_wolff = createCopyOfLattice(lattice_metro);
    saveLattice(lattice_metro, LATTICE_SIZE, "./data/initial_lattice.dat");

    main_metropolis(lattice_metro);
    main_wolff(lattice_wolff);
    return 0;
}
