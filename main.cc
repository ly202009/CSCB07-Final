#include "TextDisplay.h"
#include "Board.h"
#include "Player.h"
#include <vector>
#include <memory>

using namespace std;

int main(){
  Board board{};
  vector<unique_ptr<Player>> players = {};
  TextDisplay txt(board, players);
  return 0;
}