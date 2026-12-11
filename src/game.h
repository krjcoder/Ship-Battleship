#ifndef GAME_H
#define GAME_H

#include <random>
#include <string>
#include <vector>

#include "board.h"

// Starting ammunition for each difficulty (the fleet has 14 ship cells).
const int EASY_AMMO   = 50;
const int NORMAL_AMMO = 40;
const int HARD_AMMO   = 30;

enum class ShotResult { Miss, Hit, Sunk };

struct GameStats {
    int startingAmmo = 0;
    int ammo         = 0;
    int shotsFired   = 0;
    int hits         = 0;
};

bool chooseDifficulty(int& startingAmmo);
bool getValidTarget(const Grid& playerGrid, int& row, int& col);

ShotResult fireShot(const Grid& secretGrid, Grid& playerGrid,
                    std::vector<Ship>& fleet, int row, int col,
                    std::string& sunkShipName);

int totalShipCells(const std::vector<Ship>& fleet);
int shipsRemaining(const std::vector<Ship>& fleet);

void printStatus(const GameStats& stats, int totalCells, int shipsLeft);
void printFinalStats(const GameStats& stats, bool won);

void playGame(std::mt19937& rng, bool debugMode);
bool askPlayAgain();

#endif // GAME_H
