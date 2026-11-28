# Sudoku Game

A graphical Sudoku game written in C++17 with SFML. The project includes 4×4 and 9×9 boards, four difficulty levels, keyboard number entry, hints, undo, pause/restart controls, player registration and login, and a persistent high-score table.

## Features

- Generate and play 4×4 or 9×9 Sudoku puzzles.
- Choose Easy, Medium, Hard, or Master difficulty.
- Enter values with the on-screen number buttons; use hints and undo while playing.
- Pause, restart, and return to the menu during a game.
- Register and log in with a local player account.
- Save completed-game scores and view the leaderboard.
- Use custom data structures for puzzle constraints, move history, hint priority, and score ordering.

## Requirements

- CMake 3.26 or newer
- A C++17 compiler
- SFML 2.6 (Graphics, Window, and System components)
- Windows: the current UI loads Arial from `C:\\Windows\\Fonts\\arial.ttf`. The repository also contains `arial.ttf`, but the current code does not load that bundled copy.

## Build

Configure SFML so that CMake can find its package configuration. From the repository root, run:

```sh
cmake -S . -B build
cmake --build build
```

On Windows with a shared SFML build, CMake copies the SFML graphics, window, and system DLLs next to the executable after the build. Run the resulting `SudokuGame` executable from a directory where the font path above is available.

The checked-in `CMakePresets.json` contains machine-specific Windows paths. Edit those paths for your environment or use the generic commands above.

## Run

Launch the built executable. Register an account or log in, choose a board size and difficulty, then start a game. The interface is rendered in an SFML desktop window.

## Local data

The game creates `users.dat` for account records and `highscores.dat` for completed-game scores in its working directory. These files are local application data and are not part of the source repository.

## Project layout

| File | Purpose |
| --- | --- |
| `main.cpp` | Application entry point |
| `SudokuUI.h` | SFML window, screens, input, and rendering |
| `SudokuGame.h` | Puzzle generation, validation, difficulty, hints, and game state |
| `GameStructures.h` | Shared move, hint, and score types |
| `DynamicArray.h`, `Stack.h`, `HashSet.h`, `PriorityQueue.h` | Core data structures used by the game |
| `HighScoreBST.h`, `HighScoreManager.h` | High-score ordering and persistence |
| `UserManager.h` | Local registration and login records |
| `RoundedButton.h` | Reusable UI button |
| `CMakeLists.txt` | Build configuration |

## Notes

Passwords are stored as a simple hash in a local text file; this is suitable only for a local coursework/demo application, not for protecting sensitive accounts. The project currently has no automated test suite configured in CMake.