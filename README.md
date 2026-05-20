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
<img width="643" height="475" alt="image" src="https://github.com/user-attachments/assets/122cc991-e9bf-4ee6-a58f-7d1c49857150" />
<img width="646" height="481" alt="image" src="https://github.com/user-attachments/assets/74b19870-26bd-449b-8652-7530b60687df" />
<img width="642" height="476" alt="image" src="https://github.com/user-attachments/assets/84d1a3f6-387e-419d-9700-5ac8f74c91ad" />
<img width="648" height="484" alt="image" src="https://github.com/user-attachments/assets/e24ba3da-5e70-49e3-bb80-f39ebc886e67" />


## Report
See:
`docs/RoyalChess_Report_FINAL.pdf`

## Author
Anuradha Srivastav
CMPE 202 — Software Systems Engineering
