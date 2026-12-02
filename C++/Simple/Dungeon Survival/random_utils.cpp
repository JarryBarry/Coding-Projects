#include "random_utils.hpp"

#include <random>

// the one generator the whole game shares; only this file can see it
static std::mt19937 generator;

void seedRandom([[maybe_unused]] unsigned int seed) {
    // reseed the generator
    generator.seed(seed);
}

int rollRange([[maybe_unused]] int min, [[maybe_unused]] int max) {
    // std::uniform_int_distribution<int> with the generator
    std::uniform_int_distribution<int> distribution(min, max);
    return distribution(generator);
}

bool rollChance([[maybe_unused]] int percent) {
    // roll 1 to 100, compare with percent
    std::uniform_int_distribution<int> distribution(1, 100);
    return distribution(generator) <= percent;
}
