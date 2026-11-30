#ifndef RANDOM_UTILS_HPP
#define RANDOM_UTILS_HPP

// set the starting point of the random sequence (same seed = same game)
void seedRandom(unsigned int seed);
// random whole number from min to max, both included
int rollRange(int min, int max);
// true roughly percent times out of 100
bool rollChance(int percent);

#endif
