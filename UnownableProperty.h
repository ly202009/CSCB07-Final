#ifndef UNOWNABLE_PROPERTY_H
#define UNOWNABLE_PROPERTY_H

class Player;
class GameController;
#include "Square.h"
#include <string>

class UnownableProperty: public Square{
  public:
    // Ctor since this is abstract class
    UnownableProperty(const std::string& name, int index): Square{name, index} {}
    // Virtual f'n to define what happens when this square is landed on
    virtual void landOn(Player& p, GameController& game) = 0;
};

#endif