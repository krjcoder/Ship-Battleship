// Unit tests for board logic. Build and run from the project root:
//   g++ -std=c++17 -Wall -Wextra tests/test_board.cpp src/board.cpp -o test_board
//   ./test_board

#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>

#include "../src/board.h"

void testBounds() {
    assert(isInBounds(0, 0));
    assert(isInBounds(9, 9));
    assert(!isInBounds(-1, 0));
    assert(!isInBounds(0, -1));
    assert(!isInBounds(10, 5));
    assert(!isInBounds(5, 10));
}

void testPlacementRules() {
    Grid grid = createGrid();

    // Edge fits vs. one past the edge
    assert(canPlaceShip(grid, 0, 5, 5, true));
    assert(!canPlaceShip(grid, 0, 6, 5, true));
    assert(canPlaceShip(grid, 5, 0, 5, false));
    assert(!canPlaceShip(grid, 6, 0, 5, false));

    // Overlap is rejected, adjacency is allowed
    placeShip(grid, 0, 0, 3, true, 'S');
    assert(!canPlaceShip(grid, 0, 2, 2, false));  // crosses (0,2)
    assert(canPlaceShip(grid, 1, 0, 3, true));    // row directly below
}

// Places a full fleet many times and checks every layout is valid:
// each ship has exactly `length` cells, all in one straight, unbroken line.
void testRandomFleetPlacement() {
    std::mt19937 rng(12345);

    for (int trial = 0; trial < 10000; ++trial) {
        Grid grid = createGrid();
        std::vector<Ship> fleet = createFleet();
        placeFleetRandomly(grid, fleet, rng);

        for (const Ship& ship : fleet) {
            int count = 0;
            int minRow = BOARD_SIZE, maxRow = -1, minCol = BOARD_SIZE, maxCol = -1;

            for (int r = 0; r < BOARD_SIZE; ++r) {
                for (int c = 0; c < BOARD_SIZE; ++c) {
                    if (grid[r][c] == ship.symbol) {
                        ++count;
                        minRow = std::min(minRow, r);
                        maxRow = std::max(maxRow, r);
                        minCol = std::min(minCol, c);
                        maxCol = std::max(maxCol, c);
                    }
                }
            }

            assert(count == ship.length);
            bool horizontalLine = minRow == maxRow && maxCol - minCol + 1 == ship.length;
            bool verticalLine   = minCol == maxCol && maxRow - minRow + 1 == ship.length;
            assert(horizontalLine || verticalLine);
        }
    }
}

int main() {
    testBounds();
    testPlacementRules();
    testRandomFleetPlacement();
    std::cout << "All board tests passed.\n";
    return 0;
}
