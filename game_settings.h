//
// game_settings.h
//
// Constants used by the full game, on top of game_constants.h.
//

#ifndef SDL_PROJECT_GAME_SETTINGS_H
#define SDL_PROJECT_GAME_SETTINGS_H

#include "game_constants.h"
#include <string>
using namespace std;

//------------------------------------------------------------
// Extra settings for the full game (the team's game_constants.h
// is used unchanged; everything new lives here)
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

//Movement speed: number of frames between steps (smaller = faster)
const int PLAYER_MOVE_DELAY = 11;
const int ENEMY_MOVE_DELAY = 19;     //level 1, gets 2 smaller every level
const int ENEMY_DELAY_DECREASE = 2;
const int ENEMY_SLOW_DELAY = 26;     //while doused by a token

//Every token (water, earth, fire or air) douses the soldiers
const int DOUSE_SECONDS = 9;
const int DOUSE_FRAMES = DOUSE_SECONDS * FPS;   //how long it lasts (frames)
const int BLINK_FRAMES = 2 * FPS;               //doused soldiers blink at the end

//A soldier only catches the player when their circles really touch on
//screen: the distance between their centers (in pixels) is less than
//this. Two circles of radius 16 touch at 32, so 28 means they have to
//overlap a little. Make it smaller to make the game easier.
const int CATCH_DISTANCE = 28;

//Fire soldiers leave their start one at a time
const int RELEASE_DELAY = 3 * FPS;
const int RESPAWN_DELAY = 3 * FPS;

//Game screens (which part of the game is showing)
const int TITLE = 0;         //start screen with instructions
const int READY = 1;         //short pause before play starts
const int PLAYING = 2;
const int PAUSED = 3;
const int CAUGHT = 4;        //short pause after a soldier catches the player
const int LEVEL_CLEAR = 5;   //short pause after everything is collected
const int GAME_OVER = 6;     //no lives left (losing condition)
const int VICTORY = 7;       //all levels cleared (winning condition)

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

#endif //SDL_PROJECT_GAME_SETTINGS_H