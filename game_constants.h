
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

//------------------------------------------------------------
// Added for the full game
//------------------------------------------------------------
//Path with no orb left on it (orb already collected)
const int EMPTY_PATH = 9;

//Directions use the arrow key values from SDL_Plotter.h
const char NO_DIRECTION = 0;

//Score bar under the maze
const int HUD_HEIGHT = 60;
const int SCREEN_HEIGHT = WINDOW_HEIGHT + HUD_HEIGHT;

//Timing (about 60 frames per second)
const int FPS = 60;
const int FRAME_DELAY = 1000 / FPS;

//Levels and lives
const int NUM_LEVELS = 3;
const int START_LIVES = 3;
const int MAX_LIVES = 5;

//Movement speed: number of frames between steps (smaller = faster)
const int PLAYER_MOVE_DELAY = 11;
const int PLAYER_FAST_DELAY = 7;     //while the air token is active
const int ENEMY_MOVE_DELAY = 17;     //level 1, gets 2 smaller every level
const int ENEMY_DELAY_DECREASE = 2;
const int ENEMY_SLOW_DELAY = 26;     //while doused by the water token

//How long each token effect lasts (in frames)
const int WATER_EFFECT_FRAMES = 7 * FPS;   //soldiers are doused
const int EARTH_EFFECT_FRAMES = 3 * FPS;   //soldiers are frozen
const int AIR_EFFECT_FRAMES = 6 * FPS;     //player moves faster
const int BLINK_FRAMES = 2 * FPS;          //doused soldiers blink at the end

//Fire soldiers leave their start one at a time
const int RELEASE_DELAY = 3 * FPS;
const int RESPAWN_DELAY = 3 * FPS;

//Enemy personalities
const int CHASER = 0;     //goes straight for the player
const int AMBUSHER = 1;   //aims a few tiles ahead of the player
const int WANDERER = 2;   //chases half of the time

//Points
const int PELLET_POINTS = 10;
const int ENEMY_POINTS = 200;       //doubles for each soldier in a row
const int LEVEL_BONUS = 500;

//Sizes
const int PELLET_RADIUS = CELL_SIZE / 12;
const int ENEMY_RADIUS = CELL_SIZE / 3;   //same size as the player

//Files
const string HIGH_SCORE_FILE = "highscore.txt";
const string LEVEL_FILE_START = "levels/level";
const string LEVEL_FILE_END = ".txt";

//More colors (the main colors are the four nation colors above)
const color PELLET_COLOR(255, 255, 255);
const color TEXT_COLOR(255, 255, 255);
const color EYE_WHITE(255, 255, 255);
const color EYE_BLACK(0, 0, 0);

#endif //SDL_PROJECT_GAME_CONSTANTS_H
