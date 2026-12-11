#include "board.h"

#include <iostream>

Grid createGrid() {
    return Grid(BOARD_SIZE, std::vector<char>(BOARD_SIZE, WATER));
}

std::vector<Ship> createFleet() {
    return {
        {"Carrier",    5, 'C'},
        {"Battleship", 4, 'B'},
        {"Submarine",  3, 'S'},
        {"Destroyer",  2, 'D'},
    };
}

bool isInBounds(int row, int col) {
    return row >= 0 && row < BOARD_SIZE && col >= 0 && col < BOARD_SIZE;
}

// Checks EVERY cell the ship would occupy before anything is written.
// Validating first and writing second means a failed attempt never leaves
// half a ship on the board.
bool canPlaceShip(const Grid& grid, int row, int col, int length, bool horizontal) {
    // Direction vector: horizontal moves along columns, vertical along rows.
    int rowStep = horizontal ? 0 : 1;
    int colStep = horizontal ? 1 : 0;

    for (int i = 0; i < length; ++i) {
        int r = row + i * rowStep;
        int c = col + i * colStep;
        if (!isInBounds(r, c) || grid[r][c] != WATER) {
            return false;
        }
    }
    return true;
}

void placeShip(Grid& grid, int row, int col, int length, bool horizontal, char symbol) {
    int rowStep = horizontal ? 0 : 1;
    int colStep = horizontal ? 1 : 0;

    for (int i = 0; i < length; ++i) {
        grid[row + i * rowStep][col + i * colStep] = symbol;
    }
}

// Rejection sampling: pick a random orientation and start cell, and retry
// until the position is valid. The start range is limited so the ship always
// fits inside the board (a length-5 horizontal ship can start at col 0..5);
// canPlaceShip() then only has to reject overlaps.
// With 14 ship cells on a 100-cell board, a valid spot is found quickly.
void placeFleetRandomly(Grid& grid, const std::vector<Ship>& fleet, std::mt19937& rng) {
    std::uniform_int_distribution<int> coinFlip(0, 1);

    for (const Ship& ship : fleet) {
        bool placed = false;
        while (!placed) {
            bool horizontal = coinFlip(rng) == 1;

            int maxRow = horizontal ? BOARD_SIZE - 1 : BOARD_SIZE - ship.length;
            int maxCol = horizontal ? BOARD_SIZE - ship.length : BOARD_SIZE - 1;

            std::uniform_int_distribution<int> rowDist(0, maxRow);
            std::uniform_int_distribution<int> colDist(0, maxCol);

            int row = rowDist(rng);
            int col = colDist(rng);

            if (canPlaceShip(grid, row, col, ship.length, horizontal)) {
                placeShip(grid, row, col, ship.length, horizontal, ship.symbol);
                placed = true;
            }
        }
    }
}

Grid buildRevealedGrid(const Grid& secretGrid, const Grid& playerGrid) {
    Grid revealed = createGrid();
    for (int r = 0; r < BOARD_SIZE; ++r) {
        for (int c = 0; c < BOARD_SIZE; ++c) {
            if (playerGrid[r][c] != WATER) {
                revealed[r][c] = playerGrid[r][c];   // X or O
            } else {
                revealed[r][c] = secretGrid[r][c];   // ship symbol or ~
            }
        }
    }
    return revealed;
}

void printGrid(const Grid& grid) {
    std::cout << "    ";
    for (int c = 0; c < BOARD_SIZE; ++c) {
        std::cout << c << ' ';
    }
    std::cout << '\n';

    for (int r = 0; r < BOARD_SIZE; ++r) {
        std::cout << ' ' << r << "  ";
        for (int c = 0; c < BOARD_SIZE; ++c) {
            std::cout << grid[r][c] << ' ';
        }
        std::cout << '\n';
    }
}
