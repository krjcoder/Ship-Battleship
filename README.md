# Battleship (C++ Console Game)

![Build](https://github.com/YOUR-USERNAME/battleship-cpp/actions/workflows/build.yml/badge.svg)

A single-player, text-based Battleship game written in modern C++17. The computer hides a fleet of four ships on a 10×10 grid; you have limited ammunition to find and sink every ship.

## Features

- 10×10 secret grid with randomly placed ships, plus a player tracking grid
- Four ships: Carrier (5), Battleship (4), Submarine (3), Destroyer (2)
- Horizontal and vertical placement with no overlaps and no out-of-bounds ships
- Hit/miss detection with "You sunk the ___!" messages
- Three difficulty levels: Easy (50 shots), Normal (40), Hard (30)
- Robust input validation: non-numeric input, out-of-range coordinates, extra tokens, and repeated shots are all rejected
- End-of-game fleet reveal and statistics (shots, hits, misses, accuracy, ammo left)
- Play-again loop
- `--debug` mode to show the enemy fleet and `--seed N` for reproducible layouts
- Unit tests for placement logic (10,000 randomized layouts verified)

## Grid Legend

| Symbol | Meaning |
|---|---|
| `~` | Unknown water |
| `X` | Hit |
| `O` | Miss |
| `C` `B` `S` `D` | Unhit ship cells (shown only at game end / debug mode) |

## Build and Run

Requires a C++17 compiler (g++, clang++, or MSVC).

```bash
g++ -std=c++17 -Wall -Wextra src/*.cpp -o battleship
./battleship
```

On Windows (MinGW), run `battleship.exe`.

Options:

```bash
./battleship --debug        # show enemy ships every turn
./battleship --seed 42      # same ship layout every run
```

## Run the Tests

```bash
g++ -std=c++17 -Wall -Wextra tests/test_board.cpp src/board.cpp -o test_board
./test_board
```

## How to Play

1. Choose a difficulty.
2. Enter a target as `row col` (for example `3 7`).
3. Sink all 14 ship cells before your ammunition runs out.

Tip: once you score a hit, fire at the neighbouring cells to finish the ship.

## Project Structure

```
battleship-cpp/
├── src/
│   ├── main.cpp      # Entry point, command-line options, play-again loop
│   ├── board.h/.cpp  # Grid creation, display, ship placement
│   └── game.h/.cpp   # Input handling, shooting, game loop, statistics
├── tests/
│   └── test_board.cpp
├── .github/workflows/
│   └── build.yml     # CI: builds and runs tests on every push
├── README.md
└── .gitignore
```

## Design Notes

- **Two grids.** The secret grid stores ships; the player grid stores shots. The player grid also answers "have I fired here already?" in O(1).
- **Validate, then place.** `canPlaceShip()` checks every cell before `placeShip()` writes anything, so a rejected attempt never leaves a partial ship.
- **Rejection sampling.** Random positions are retried until valid. The start range is limited so ships always fit, leaving only overlaps to reject.
- **Unique ship symbols** let the game identify which ship was hit and when it sinks.
- **Line-based input** (`getline` + `istringstream`) avoids `cin` fail-state bugs.

## Complexity

| Operation | Time |
|---|---|
| Create / print grid | O(N²) for an N×N board |
| Placement check for a ship of length L | O(L) |
| Fire a shot | O(1) grid access + O(S) to find the ship (S = 4) |
| Repeated-shot check | O(1) |

## Concepts Used

2D vectors, structs, enums (`enum class`), functions with pass-by-reference, header/source separation, `<random>` (`mt19937`, `uniform_int_distribution`), string streams, input validation, and assertion-based unit tests.

## Future Improvements

- Letter-based coordinates (e.g. `B7`)
- Smarter computer opponent with a hunt-and-target algorithm (two-player mode)
- Colored terminal output
- High-score saving with file I/O
- CMake build
