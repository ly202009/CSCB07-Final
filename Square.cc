#include "Square.h"
#include <string>
#include "Player.h"
#include "GameController.h"

using namespace std;

Square::Square(const string& name, int index):name{name}, index{index}{}
const string& Square::getName() const{
  return name;
}

int Square::getIndex() const{
  return index;
}