#include <memory>
#include <vector>
#include <string>
#include <iostream>
#include "Observer.h"
#include "Board.h"
#include "Player.h"
#include "Subject.h"
#include "TextDisplay.h"

using namespace std;

// const Board& board;
// const vector<unique_ptr<Player>>& players;
// vector<string> grid;

// Refresh only single cell in grid with new state
void TextDisplay::updateSquareCell(int squareIndex){
  board
}
// Return a string with the number of improvements
string TextDisplay::formatImprovements(int count) const;
// Return string of all player chars on current square
string TextDisplay::formatPlayersOnSquare(int squareIndex) const;
// Initialize display data with board and player data
explicit TextDisplay::TextDisplay(Board& board, vector<unique_ptr<Player>>& players);
// Update display when called by Subject
void TextDisplay::notify(const Subject& whoNotified) override;
// Output current board
void TextDisplay::printBoard() const;
// Print status or game message to cout
void TextDisplay::printMessage(const string& msg) const;