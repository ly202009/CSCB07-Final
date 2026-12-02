#ifndef TEXT_DISPLAY_H
#define TEXT_DISPLAY_H
#include <memory>
#include <vector>
#include <string>
#include <iostream>
#include "Observer.h"

class Board;
class Player;
class Subject;

class TextDisplay : public Observer{
  const Board& board;
  const std::vector<std::unique_ptr<Player>>& players;
  std::vector<std::string> grid = {}; // Maintains the full string rep of grid
  
  // Refresh only single cell in grid with new state
  void updateSquareCell(int squareIndex);
  // Return a string with the number of improvements
  std::string formatImprovements(int count) const;
  // Return string of all player chars on current square
  std::string formatPlayersOnSquare(int squareIndex) const;
  // Return string of the owner of the property
  std::string formatOwner(int squareIndex) const;

  public:
    // Initialize display data with board and player data
    explicit TextDisplay(Board& board, std::vector<std::unique_ptr<Player>>& players);
    // Update display when called by Subject
    void notify(const Subject& whoNotified) override;
    // Output current board
    void printBoard(std::ostream& out) const;
    // Print status or game message to cout
    void printMessage(std::ostream& out, const std::string& msg) const;
};

#endif