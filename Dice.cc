#include "Dice.h"
#include <random>
#include <stdexcept>

// Generate a random number between 1 and 6
int Dice::roll() {
    static std::random_device rd;
    static std::mt19937 generator(rd());
    static std::uniform_int_distribution<int> distribution(1, 6);

    die1 = distribution(generator);
    die2 = distribution(generator);

    if (isDoubles()) {
        doublesStreak++;
    } else {
        doublesStreak = 0;
    }

    return die1 + die2;
}

void Dice::setState(int die1, int die2, int doublesStreak){
    this->die1 = die1;
    this->die2 = die2;
    this->doublesStreak = doublesStreak;
}

int Dice::rollTesting(int d1, int d2) {
    if (d1 < 0 || d2 < 0) {
        throw std::invalid_argument("Dice values must be non-negative.");
        // As specified by the project document: "...each is ANY non-negative value and not necessarily between 1 and 6."
        // This includes all natural numbers by proxy.
    }

    die1 = d1;
    die2 = d2;

    if (isDoubles()) {
        doublesStreak++;
    } else {
        doublesStreak = 0;
    }

    return die1 + die2;
}

bool Dice::isDoubles() {
    return die1 == die2;
}

int Dice::getDoublesStreak() {
    return doublesStreak;
}

void Dice::resetStreak() {
    doublesStreak = 0;
}

int Dice::getDie1() const {
    return die1;
}

int Dice::getDie2() const {
    return die2;
}
