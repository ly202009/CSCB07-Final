#ifndef DICE_H
#define DICE_H
#include "GameSerializer.h"

class Dice {
    friend class GameSerializer; // So GameSerializer can set state
    void setState(int die1, int die2, int doublesStreak);
    int die1;
    int die2;
    int doublesStreak;
    
public:
    int roll();
    int rollTesting(int d1, int d2);
    bool isDoubles();
    int getDoublesStreak();
    void resetStreak();
    int getDie1() const;
    int getDie2() const;
};

#endif