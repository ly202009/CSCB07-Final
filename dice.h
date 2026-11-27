#ifndef DICE_H
#define DICE_H

class Dice {
    int die1;
    int die2;
    int doublesStreak;

public:
    int roll();
    int rollTesting(int d1, int d2);
    bool isDoubles();
    int getDoublesStreak();
    void resetStreak();
    int getDie1();
    int getDie2();
};

#endif