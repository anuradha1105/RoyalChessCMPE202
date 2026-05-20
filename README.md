# Royal Chess ♛

Royal Chess is a feature-rich desktop chess application built using C++17 and Qt6 for CMPE 202 Software Systems Engineering.

## Features
- Full chess engine
- AI opponent using Minimax + Alpha-Beta pruning
- Multiplayer via TCP sockets
- Player profiles and ELO system
- Match history and leaderboard
- Undo system
- Dual chess clocks
- Medieval-themed Qt6 GUI

## Technologies
- C++17
- Qt 6
- CMake
- TCP Networking
- JSON Persistence

## Design Patterns
- Singleton
- Strategy
- Observer
- Command
- Facade
- Factory
- Template Method
- Decorator
- MVC

## Build Instructions

### macOS

```bash
cmake -S . -B build -DCMAKE_PREFIX_PATH="$(brew --prefix qt)"
cmake --build build
./build/RoyalChess
```

## Project Structure

```text
include/
src/
CMakeLists.txt
```

## Screenshots

(Add your screenshots here)

## Report
See:
`docs/RoyalChess_Report_FINAL.pdf`

## Author
Anuradha Srivastav
CMPE 202 — Software Systems Engineering
