#ifndef LATTICE_UTILS_HPP
#define LATTICE_UTILS_HPP

#include <string>
#include <random>
#include <vector>


const int LATTICE_SIZE = 100;
const int NO_OF_ITERATIONS = 100000;
const float EXTERNAL_B = 0.2f;
const float BETA_J = 0.34f;


typedef std::array<std::array<int, LATTICE_SIZE>, LATTICE_SIZE> lattice2d;


const std::string GIVEN_PARAMS_FILE = "./data/parameters.dat";

const std::string FINAL_METRO_LATTICE_FILE = "./data/final_metropolis_lattice.dat";
const std::string ENERGY_METRO_FILE = "./data/metropolis_Energy.dat";
const std::string MAGNETIZATION_METRO_FILE = "./data/metropolis_Magnetization.dat";


const std::string FINAL_WOLFF_LATTICE_FILE = "./data/final_wolff_lattice.dat";
const std::string ENERGY_WOLFF_FILE = "./data/wolff_Energy.dat";
const std::string MAGNETIZATION_WOLFF_FILE = "./data/wolff_Magnetization.dat";


extern std::random_device rd;
extern std::mt19937 generator;
extern std::uniform_int_distribution<> distribForPoles;
extern std::uniform_int_distribution<> distribForLatticePoints;
extern std::uniform_real_distribution<> probabilityGen;

// defining types for better readable code
lattice2d createLattice(int size);

void saveLattice(lattice2d &lattice, int size, const std::string &fileName);

float totalEnergy(lattice2d &lattice, int size);

int sumOfAllLattices(lattice2d &lattice, int size);

void showLattice(lattice2d &lattice, int size);

void GivenParameters();

lattice2d createCopyOfLattice(lattice2d &lattice);

int totalMagnetization(lattice2d &lattice, int size);

#endif
