#include "Dice.h"
#include <random>

// Generate a random number between 1 and 6
int roll() {
    static std::random_device rd;
    static std::mt19937 generator(rd());
    static std::uniform_int_distribution<int> distribution(1, 6);

    return distribution(generator);
}

int rollTesting(int d1, int d2){;
    // Testing implementation depends on
    // the required testing input format.
    return roll();
}
