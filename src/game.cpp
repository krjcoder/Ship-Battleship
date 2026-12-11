#include "game.h"

#include <iomanip>
#include <iostream>
#include <sstream>

namespace {

// All input is read one full line at a time. This avoids the classic
// cin >> problems (leftover newlines, stuck fail state) and lets us reject
// lines like "3 4 5" or "3abc". Returns false on end of input (Ctrl+D / Ctrl+Z).
bool readLine(std::string& line) {
    std::cout << "> ";
    return static_cast<bool>(std::getline(std::cin, line));
}

// Parses exactly two integers from a line. Anything else is invalid.
bool parseCoordinates(const std::string& line, int& row, int& col) {
    std::istringstream input(line);
    int r = 0;
    int c = 0;
    std::string extra;

    if (!(input >> r >> c)) return false;  // not two numbers
    if (input >> extra) return false;      // trailing junk
    row = r;
    col = c;
    return true;
}

void printBanner(const std::string& text) {
    std::cout << "\n========================================\n";
    std::cout << std::setw(20 + static_cast<int>(text.size()) / 2) << text << '\n';
    std::cout << "========================================\n";
}

} // namespace

bool chooseDifficulty(int& startingAmmo) {
    std::cout << "Select difficulty:\n"
              << "  1. Easy   (" << EASY_AMMO   << " shots)\n"
              << "  2. Normal (" << NORMAL_AMMO << " shots)\n"
              << "  3. Hard   (" << HARD_AMMO   << " shots)\n";

    std::string line;
    while (readLine(line)) {
        std::istringstream input(line);
        int choice = 0;
        std::string extra;

        if (input >> choice && !(input >> extra)) {
            switch (choice) {
                case 1: startingAmmo = EASY_AMMO;   return true;
                case 2: startingAmmo = NORMAL_AMMO; return true;
                case 3: startingAmmo = HARD_AMMO;   return true;
                default: break;
            }
        }
        std::cout << "Please enter 1, 2, or 3.\n";
    }
    return false;
}

bool getValidTarget(const Grid& playerGrid, int& row, int& col) {
    std::cout << "Enter target (row col):\n";

    std::string line;
    while (readLine(line)) {
        if (!parseCoordinates(line, row, col)) {
            std::cout << "Invalid input. Enter two numbers, e.g. 3 7\n";
        } else if (!isInBounds(row, col)) {
            std::cout << "Out of range. Row and column must be 0 to "
                      << BOARD_SIZE - 1 << ".\n";
        } else if (playerGrid[row][col] != WATER) {
            // The player grid already records every shot, so it doubles as
            // our "already fired here" lookup in O(1).
            std::cout << "You already fired at (" << row << ", " << col
                      << "). Try another target.\n";
        } else {
            return true;
        }
    }
    return false;
}

ShotResult fireShot(const Grid& secretGrid, Grid& playerGrid,
                    std::vector<Ship>& fleet, int row, int col,
                    std::string& sunkShipName) {
    char target = secretGrid[row][col];

    if (target == WATER) {
        playerGrid[row][col] = MISS;
        return ShotResult::Miss;
    }

    playerGrid[row][col] = HIT;
    for (Ship& ship : fleet) {
        if (ship.symbol == target) {
            ++ship.hitsTaken;
            if (ship.isSunk()) {
                sunkShipName = ship.name;
                return ShotResult::Sunk;
            }
            break;
        }
    }
    return ShotResult::Hit;
}

int totalShipCells(const std::vector<Ship>& fleet) {
    int total = 0;
    for (const Ship& ship : fleet) total += ship.length;
    return total;
}

int shipsRemaining(const std::vector<Ship>& fleet) {
    int remaining = 0;
    for (const Ship& ship : fleet) {
        if (!ship.isSunk()) ++remaining;
    }
    return remaining;
}

void printStatus(const GameStats& stats, int totalCells, int shipsLeft) {
    std::cout << "\nAmmo: " << stats.ammo
              << " | Hits: " << stats.hits << '/' << totalCells
              << " | Ships left: " << shipsLeft << '\n';
}

void printFinalStats(const GameStats& stats, bool won) {
    int misses = stats.shotsFired - stats.hits;
    // Cast to double: hits / shotsFired with ints would truncate to 0.
    double accuracy = stats.shotsFired > 0
                          ? 100.0 * stats.hits / stats.shotsFired
                          : 0.0;

    std::cout << "\n--------------- STATISTICS ---------------\n"
              << "Result      : " << (won ? "Victory" : "Defeat") << '\n'
              << "Shots fired : " << stats.shotsFired << '\n'
              << "Hits        : " << stats.hits << '\n'
              << "Misses      : " << misses << '\n'
              << "Accuracy    : " << std::fixed << std::setprecision(1)
              << accuracy << "%\n"
              << "Ammo left   : " << stats.ammo << " / " << stats.startingAmmo << '\n'
              << "------------------------------------------\n";
}

void playGame(std::mt19937& rng, bool debugMode) {
    printBanner("B A T T L E S H I P");

    int startingAmmo = 0;
    if (!chooseDifficulty(startingAmmo)) return;

    Grid secretGrid = createGrid();
    Grid playerGrid = createGrid();
    std::vector<Ship> fleet = createFleet();
    placeFleetRandomly(secretGrid, fleet, rng);

    const int totalCells = totalShipCells(fleet);

    GameStats stats;
    stats.startingAmmo = startingAmmo;
    stats.ammo = startingAmmo;

    std::cout << "\nThe enemy fleet is hidden: Carrier (5), Battleship (4), "
                 "Submarine (3), Destroyer (2).\n";

    while (stats.ammo > 0 && stats.hits < totalCells) {
        std::cout << '\n';
        printGrid(playerGrid);

        if (debugMode) {
            std::cout << "\n[DEBUG] Enemy fleet:\n";
            printGrid(buildRevealedGrid(secretGrid, playerGrid));
        }

        printStatus(stats, totalCells, shipsRemaining(fleet));

        int row = 0;
        int col = 0;
        if (!getValidTarget(playerGrid, row, col)) return;  // input ended

        std::string sunkShipName;
        ShotResult result = fireShot(secretGrid, playerGrid, fleet, row, col, sunkShipName);

        --stats.ammo;
        ++stats.shotsFired;

        switch (result) {
            case ShotResult::Miss:
                std::cout << "Splash... MISS.\n";
                break;
            case ShotResult::Hit:
                ++stats.hits;
                std::cout << "*** HIT! ***\n";
                break;
            case ShotResult::Sunk:
                ++stats.hits;
                std::cout << "*** HIT! ***\n>>> You sunk the " << sunkShipName << "! <<<\n";
                break;
        }
    }

    bool won = stats.hits == totalCells;
    printBanner(won ? "VICTORY! Fleet destroyed." : "OUT OF AMMO. You lose.");

    std::cout << "\nFinal board (C/B/S/D = ships you did not hit):\n";
    printGrid(buildRevealedGrid(secretGrid, playerGrid));
    printFinalStats(stats, won);
}

bool askPlayAgain() {
    std::cout << "\nPlay again? (y/n)\n";

    std::string line;
    while (readLine(line)) {
        std::istringstream input(line);
        std::string answer;
        if (input >> answer && answer.size() == 1) {
            char choice = answer[0];
            if (choice == 'y' || choice == 'Y') return true;
            if (choice == 'n' || choice == 'N') return false;
        }
        std::cout << "Please enter y or n.\n";
    }
    return false;
}
