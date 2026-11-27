#ifndef SQUARE_H
#define SQUARE_H

#include <string>
class Player;
class GameController;

class Square{
  protected:
    std::string name;
    int index;
  public:
    Square(const std::string& name, int index);
    virtual void landOn(Player& p, GameController& game) = 0;
    const std::string& getName() const;
    int getIndex() const;
    virtual ~Square() = default;
};


#endif