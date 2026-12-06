//
// maze_tools.h
//
// Helper functions for the maze, used together with the team's
// drawSquare() and drawMaze() from maze.h (which are not changed).
//

#ifndef SDL_PROJECT_MAZE_TOOLS_H
#define SDL_PROJECT_MAZE_TOOLS_H

#include "SDL_Plotter.h"
#include "game_constants.h"
#include "game_settings.h"
#include <string>
#include <vector>
using namespace std;

//************************************************************
// description: draws the orb or token for a maze value (nothing
//              for walls or empty paths)
// return: void
// precondition: (centerX, centerY) is the center of a square
// postcondition: the item is drawn
//************************************************************
void drawItem(int value, int centerX, int centerY, SDL_Plotter& g);

//************************************************************
// description: draws every orb and token in the maze. Call it
//              right after the team's drawMaze(), which draws the
//              walls and the black paths
// return: void
// precondition: there must be a valid maze array
// postcondition: all orbs and tokens are drawn on their squares
//************************************************************
void drawItems(const int maze[ROWS][COLS], SDL_Plotter& g);

//************************************************************
// description: checks if a maze value is one of the four walls
// return: bool
// precondition: value is a maze array value
// postcondition: returns true for G_WALL, B_WALL, Y_WALL, R_WALL
//************************************************************
bool isWallValue(int value);

//************************************************************
// description: checks if the square at (r, c) is a wall. Rows and
//              columns outside the maze wrap around (tunnel)
// return: bool
// precondition: there must be a valid maze array
// postcondition: returns true if the square is a wall
//************************************************************
bool isWall(const int maze[ROWS][COLS], int r, int c);

//************************************************************
// description: keeps a row or column inside the maze, wrapping
//              around from one side to the other (tunnel)
// return: int
// precondition: size is ROWS or COLS
// postcondition: returns a value from 0 to size - 1
//************************************************************
int wrapAround(int value, int size);

//************************************************************
// description: finds the row/column one step away in a direction
// return: int
// precondition: direction is an arrow key value or NO_DIRECTION
// postcondition: returns the new row/column (wrapped around)
//************************************************************
int nextRow(int r, char direction);
int nextCol(int c, char direction);

//************************************************************
// description: finds the pixel position (left or top edge) of a
//              character gliding from one square to the next.
//              progress 0.0 = still on the old square,
//              1.0 = fully on the new square
// return: int (pixels)
// precondition: prevIndex/curIndex are rows (or columns) next to
//               each other, 0.0 <= progress <= 1.0
// postcondition: returns a pixel position between the two squares.
//                Jumps through the tunnel are not glided.
//************************************************************
int smoothPixel(int prevIndex, int curIndex, double progress);

//************************************************************
// description: gives the direction that points the other way
// return: char
// precondition: direction is an arrow key value or NO_DIRECTION
// postcondition: returns the opposite arrow key value
//************************************************************
char oppositeDirection(char direction);

//************************************************************
// description: copies one maze array into another
// return: void
// precondition: both arrays are ROWS x COLS
// postcondition: destination holds the same values as source
//************************************************************
void copyMaze(const int source[ROWS][COLS], int destination[ROWS][COLS]);

//************************************************************
// description: reads a level file: the maze values, then the
//              player's start, then the number of fire soldiers
//              and each soldier's start
// return: bool (false if the file is missing or has bad values)
// precondition: filename is the path of a level file
// postcondition: maze, player start and soldier starts are filled in
//************************************************************
bool loadLevel(const string& filename, int maze[ROWS][COLS],
               int& playerRow, int& playerCol,
               vector<int>& enemyRows, vector<int>& enemyCols);

//************************************************************
// description: counts the orbs and tokens still in the maze
// return: int
// precondition: there must be a valid maze array
// postcondition: returns how many collectibles are left
//************************************************************
int countCollectibles(const int maze[ROWS][COLS]);

#endif //SDL_PROJECT_MAZE_TOOLS_H
