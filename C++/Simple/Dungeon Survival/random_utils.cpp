#include "random_utils.hpp"

#include <random>

// the one generator the whole game shares; only this file can see it
static std::mt19937 generator;

void seedRandom([[maybe_unused]] unsigned int seed) {
    // TODO: reseed the generator
}

int rollRange([[maybe_unused]] int min, [[maybe_unused]] int max) {
    // TODO: std::uniform_int_distribution<int> with the generator
    return -1;
}

bool rollChance([[maybe_unused]] int percent) {
    // TODO: roll 1 to 100, compare with percent
    return false;
}
