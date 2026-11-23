#ifndef GENERIC_PROP_H
#define GENERIC_PROP_H

#include <string>
#include "MonopolyBlock.h"
#include "OwnableProperty.h"

class Player;
class GameController;

class GenericProp : public OwnableProperty {
  public:
    GenericProp(const std::string& name, int index)
    : OwnableProperty{name, index, 0, {}} {}
    
    void landOn(Player& /*p*/, GameController& /*game*/) override {}

    int calculateTuition(int diceRoll, const Board& board) const override {
      return 0;
    }
};

#endif