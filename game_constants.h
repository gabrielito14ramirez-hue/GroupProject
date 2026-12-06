
#ifndef SDL_PROJECT_GAME_CONSTANTS_H
#define SDL_PROJECT_GAME_CONSTANTS_H
#include "SDL_Plotter.h"

//Maze Dimensions
const int ROWS=12;
const int COLS=12;
const int CELL_SIZE=50;
const int WINDOW_HEIGHT = ROWS * CELL_SIZE;
const int WINDOW_WIDTH = COLS * CELL_SIZE;
//Maze Array
 const int INITIAL_MAZE[ROWS][COLS]= {
    {1,1,1,1,1,1,4,4,4,4,4,4},
    {1,0,0,0,0,0,0,0,0,0,0,4},
    {1,0,1,0,0,0,4,4,4,0,0,4},
    {1,0,1,0,1,1,0,0,4,0,0,4},
    {1,0,0,0,0,0,0,0,4,4,0,4},
    {0,0,1,1,0,0,0,0,0,0,0,0},
    {2,0,0,0,0,0,0,0,0,0,0,3},
    {2,0,0,2,2,0,3,0,3,3,0,3},
    {2,0,0,0,2,0,3,0,0,0,0,3},
    {2,0,0,2,2,0,3,0,3,3,0,3},
    {2,0,0,0,0,0,0,0,0,0,0,3},
    {2,2,2,2,2,2,3,3,3,3,3,3}
};
//Game Colors:
const color fireNationRed(175,0,0);
const color waterTribeBlue(0,0,175);
const color earthKingdomGreen(0,75,0);
const color airGray(50,75,80);
const color path(0,0,0);
//Maze values
const int PATH = 0;
const int G_WALL = 1;
const int B_WALL = 2;
const int Y_WALL = 3;
const int R_WALL = 4;

const color aangColor (255, 165, 0);
const color ARROW_COLOR(50, 150, 255);

const int PLAYER_RADIUS = CELL_SIZE / 3;

const int WATER_TOKEN = 5;
const color BLUE_TOKEN (0,0,175);
const int EARTH_TOKEN = 6;
const color GREEN_TOKEN(0,75,0);
const int FIRE_TOKEN = 7;
const color RED_TOKEN(175,0,0);
const int AIR_TOKEN = 8;
const color GRAY_TOKEN(50,75,80);


const int TOKEN_POINTS = 50;
const int TOKEN_RADIUS = CELL_SIZE / 6;

#endif //SDL_PROJECT_GAME_CONSTANTS_H
