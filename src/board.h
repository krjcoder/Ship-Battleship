#ifndef BOARD_H
#define BOARD_H

#include <random>
#include <string>
#include <vector>

// ---------------------------------------------------------------------------
// Board constants
// ---------------------------------------------------------------------------
const int BOARD_SIZE = 10;

const char WATER = '~';  // Unknown water / empty cell
const char HIT   = 'X';  // Successful hit (player grid)
const char MISS  = 'O';  // Missed shot   (player grid)

// A grid is a 2D vector of characters: grid[row][col]
using Grid = std::vector<std::vector<char>>;

// ---------------------------------------------------------------------------
// Ship data
// ---------------------------------------------------------------------------
// Each ship gets a unique symbol on the secret grid. Storing the symbol
// (instead of a generic 'S') lets us know WHICH ship was hit, so we can
// report "You sunk the Destroyer!".
struct Ship {
    std::string name;
    int length;
    char symbol;
    int hitsTaken = 0;

    bool isSunk() const { return hitsTaken >= length; }
};

// ---------------------------------------------------------------------------
// Grid functions
// ---------------------------------------------------------------------------
Grid createGrid();
std::vector<Ship> createFleet();

bool isInBounds(int row, int col);

bool canPlaceShip(const Grid& grid, int row, int col, int length, bool horizontal);
void placeShip(Grid& grid, int row, int col, int length, bool horizontal, char symbol);
void placeFleetRandomly(Grid& grid, const std::vector<Ship>& fleet, std::mt19937& rng);

// Combines the secret and player grids into one view (used at game end and
// in debug mode): hits/misses from the player grid, remaining ships revealed.
Grid buildRevealedGrid(const Grid& secretGrid, const Grid& playerGrid);

void printGrid(const Grid& grid);

#endif // BOARD_H
