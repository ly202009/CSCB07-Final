#ifndef RACCOON_RAID_H
#define RACCOON_RAID_H
#include "UnownableProperty.h"
#include "Player.h"
#include "GameController.h"
#include <string>

// Very short class so no impl file for this one
class RaccoonRaid : public UnownableProperty{
  public:
    RaccoonRaid(const std::string& name, int index): UnownableProperty{name, index}{}
    // Nothing happens
    void landOn(Player& p, GameController& game) override{
      return;
    }
};

#endif