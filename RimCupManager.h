#ifndef RIM_CUP_MANAGER_H
#define RIM_CUP_MANAGER_H

#include <unordered_map>

class Player;

class RimCupManager{
    int activeCupsTotal;
    int maxActiveCups;
    std::unordered_map<char,int> cupCountsByPlayer;

  public:
    explicit RimCupManager(int maxActiveCups = 4);

    bool tryAwardCup(Player& p);
    bool useCup(Player& p);
    void destroyPlayerCups(Player& p);
    int getActiveCupsTotal() const;
    void setPlayerCups(Player& p, int count);
};

#endif