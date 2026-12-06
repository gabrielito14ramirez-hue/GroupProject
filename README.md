# Four Nations

A maze-chase game written in **C++11** with **SDL2**, made as a group project for our C++ programming course. It's inspired by the Google PAC-MAN Doodle and set in a maze split into four colored nations.

![Four Nations title screen and gameplay](screenshot.png)

## About the game

Your job is to collect every orb and all four element tokens in the maze while staying away from the fire soldiers. Clear all three floors to win. If you lose all your lives, the game is over.

**Features**
- 3 levels loaded from text files, with the soldiers getting faster on each level
- Four element tokens, each with its own power-up
- Fire soldiers with three different chase behaviors
- Smooth movement between squares
- A side tunnel that wraps to the other side of the maze
- Lives, scoring, and a high score that is saved between games
- Title, pause, game-over and victory screens

## Controls

| Key | Action |
|---|---|
| Arrow keys / W A S D | Move |
| Space | Start / play again |
| P | Pause / resume |
| R | Back to the menu |
| Esc | Quit |

## Scoring and tokens

| Item | Points | Effect |
|---|---|---|
| Orb | 10 | none |
| 🔵 Water token | 50 | Soldiers are doused for 7 s and can be caught for 200, 400 and 800 points |
| 🟢 Earth token | 50 | Soldiers freeze for 3 s |
| ⚪ Air token | 50 | You move faster for 6 s |
| 🔴 Fire token | 50 | Extra life (up to 5) |
| Level clear | 500 | Bonus |

## Building and running (CLion on Windows)

1. Clone the repository and open the folder in CLion.
2. Put the SDL2 and SDL2_mixer MinGW development files (64-bit, `x86_64-w64-mingw32`) in a folder named **`SDL2.0`** inside the project. That folder should contain `bin`, `include` and `lib`.
3. Go to **File → Reload CMake Project**.
4. Select the **GroupProjectDueTDY** configuration and click **Run**.

CMake copies the SDL DLLs and the `levels` folder next to the executable automatically.

## Project structure

| File | Purpose |
|---|---|
| `game_main.cpp` | Entry point: runs the main game loop |
| `game.h/.cpp` | `Game` class: rules, scoring, lives, levels, screens, high score |
| `player.h/.cpp` | Player class: position, movement and drawing |
| `enemy.h/.cpp` | `FireSoldier` class: chase AI, doused state and drawing |
| `maze.h/.cpp` | Draws the maze walls and paths |
| `maze_tools.h/.cpp` | Wall checks, tunnel wraparound, level loading, orb and token drawing |
| `graphics.h/.cpp` | Circles, triangles, rectangles and a 3x5 pixel font |
| `game_constants.h`, `game_settings.h` | Sizes, colors, speeds and points |
| `levels/level1-3.txt` | Level layouts |
| `main.cpp` | Early test program (draws the maze, prints key codes) |
| `SDL_Plotter.h/.cpp` | Provided by the course, unchanged |

## Level file format

Each level file starts with 12 lines of 12 numbers, using these codes:

| Code | Meaning |
|---|---|
| 0 | Path with an orb |
| 1-4 | Walls (one color per nation) |
| 5-8 | Water, earth, fire and air tokens |
| 9 | Empty path |

After the grid comes the player's start (`row col`), then the number of soldiers, then one `row col` line for each soldier.

## C++ concepts used

- **Classes and objects:** player, soldiers, game
- **2D arrays:** the maze
- **Vectors:** the soldiers
- **File streams:** levels and the high score
- **Enums:** game states
- **Functions, loops and branching:** throughout

## Credits

- **Team:** Eric Lopez, Gabriel Ramirez, Katerina Stathatos, Laura Stathatos, Caitlin Valencia
- **SDL_Plotter:** provided by Professor John
- Built with [SDL2](https://www.libsdl.org/) and SDL2_mixer
