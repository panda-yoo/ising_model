#ifndef WOLFF_ALGORITHM_HPP
#define WOLFF_ALGORITHM_HPP

#include "lattice_utils.hpp"
#include <vector>
#include <utility>

lattice2d generateVisitedBoolLattice(int size);

void wolffAlgorithm(lattice2d &lattice, int size, int noIterations);


void showVisitedLattice(lattice2d &lattice, int size);

std::vector<std::pair<int, int> > growCluster(lattice2d &lattice, int size, int start_row, int start_col);


#endif
