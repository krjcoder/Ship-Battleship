#include <iostream>
#include <random>
#include <string>

#include "game.h"

// Usage:
//   ./battleship               normal game
//   ./battleship --debug       show the enemy fleet every turn (for testing)
//   ./battleship --seed 42     reproducible ship placement (for testing)
int main(int argc, char* argv[]) {
    bool debugMode = false;
    bool hasSeed = false;
    unsigned int seed = 0;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--debug") {
            debugMode = true;
        } else if (arg == "--seed" && i + 1 < argc) {
            try {
                seed = static_cast<unsigned int>(std::stoul(argv[++i]));
                hasSeed = true;
            } catch (const std::exception&) {
                std::cerr << "Invalid seed value. Using a random seed.\n";
            }
        } else {
            std::cerr << "Unknown argument: " << arg << '\n';
        }
    }

    // mt19937 is a high-quality random engine; random_device supplies a
    // non-deterministic seed so each game has a different layout.
    std::mt19937 rng(hasSeed ? seed : std::random_device{}());

    do {
        playGame(rng, debugMode);
    } while (askPlayAgain());

    std::cout << "\nThanks for playing!\n";
    return 0;
}
