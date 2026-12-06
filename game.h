//
// game.h
//
// The Game class holds everything for one play session: the maze,
// the player, the fire soldiers, the score, lives and level, and the
// current screen (title, playing, paused, game over...). The screens
// are numbered with the constants TITLE, READY, PLAYING... in
// game_settings.h.
//

#ifndef SDL_PROJECT_GAME_H
#define SDL_PROJECT_GAME_H

#include "game_constants.h"
#include "maze.h"
#include "game_settings.h"
#include "maze_tools.h"
#include "player.h"
#include "enemy.h"
using namespace std;

class Game {
private:
    int maze[ROWS][COLS];
    Aang player;            //the team's player class (used as-is)
    int playerPrevRow;      //square before the player's last step
    int playerPrevCol;      //(for gliding and for passing checks)
    vector<FireSoldier> soldiers;
    int playerStartRow;
    int playerStartCol;

    int state;          //current screen: TITLE, READY, PLAYING... (game_settings.h)
    int score;
    int highScore;
    bool newHighScore;
    int lives;
    int level;
    int frame;          //counts up every frame (animation and timing)
    int stateTimer;     //frames left in READY, CAUGHT and LEVEL_CLEAR

    char currentDirection;  //direction the player is moving
    char wantedDirection;   //last arrow key pressed
    int playerTimer;        //frames until the player's next step
    int playerStepLength;   //frames the current step takes (for gliding)
    int lastItem;           //item just collected (still drawn until the
    int lastItemRow;        //player's circle reaches it)
    int lastItemCol;

    int douseTimer;     //frames left that the soldiers are doused
    int catchChain;     //soldiers caught during one douse

    //************************************************************
    // description: starts a new game from level 1 *
    // return: void  *
    // precondition:  none*
    // postcondition: score, lives and level are reset *
    // *
    //************************************************************
    void startGame();

    //************************************************************
    // description: loads a level from its file. If the file can't
    //              be read, INITIAL_MAZE is used instead *
    // return: void  *
    // precondition:  levelNumber is from 1 to NUM_LEVELS*
    // postcondition: maze, player and soldiers are ready to play *
    // *
    //************************************************************
    void startLevel(int levelNumber);

    //************************************************************
    // description: puts the player and soldiers back at their starts*
    // return: void  *
    // precondition:  a level is loaded*
    // postcondition: everyone is at their start, effects are off *
    // *
    //************************************************************
    void resetPositions();

    //************************************************************
    // description: changes the screen and sets its timer *
    // return: void  *
    // precondition:  seconds >= 0*
    // postcondition: state and stateTimer are set *
    // *
    //************************************************************
    void changeState(int newState, int seconds);

    //************************************************************
    // description: moves the player one square, then collects and
    //              checks for soldiers *
    // return: void  *
    // precondition:  state is PLAYING*
    // postcondition: player has moved if it could *
    // *
    //************************************************************
    void stepPlayer();

    //************************************************************
    // description: moves every soldier whose turn it is *
    // return: void  *
    // precondition:  state is PLAYING*
    // postcondition: soldiers have moved *
    // *
    //************************************************************
    void stepSoldiers();

    //************************************************************
    // description: collects the orb or token on the player's square*
    // return: void  *
    // precondition:  none*
    // postcondition: points are added and token effects start *
    // *
    //************************************************************
    void collectItem();

    //************************************************************
    // description: checks if the player's circle and a soldier's
    //              circle touch where they are drawn on the screen *
    // return: void  *
    // precondition:  none*
    // postcondition: doused soldiers are caught, or the player loses
    //                a life *
    // *
    //************************************************************
    void checkCaught();

    //************************************************************
    // description: adds points and updates the high score *
    // return: void  *
    // precondition:  points >= 0*
    // postcondition: score (and maybe highScore) go up *
    // *
    //************************************************************
    void addPoints(int points);

    //************************************************************
    // description: frames between soldier steps for this level *
    // return: int  *
    // precondition:  level is from 1 to NUM_LEVELS*
    // postcondition: returns a smaller number on later levels *
    // *
    //************************************************************
    int soldierDelay() const;

    //************************************************************
    // description: frames between steps for one soldier (doused
    //              soldiers are slower) *
    // return: int  *
    // precondition:  index is a valid soldier number*
    // postcondition: returns the soldier's step delay *
    // *
    //************************************************************
    int stepDelayFor(size_t index) const;

    //************************************************************
    // description: tells if characters should glide right now. They
    //              glide while playing, paused or just caught, and sit
    //              exactly on their squares on the other screens *
    // return: bool  *
    // precondition:  none*
    // postcondition: returns true during PLAYING, PAUSED or CAUGHT *
    // *
    //************************************************************
    bool isGliding() const;

    //************************************************************
    // description: how far the player / a soldier is through its
    //              current step (used for drawing and catching) *
    // return: double  *
    // precondition:  index is a valid soldier number*
    // postcondition: returns 0.0 (just left the old square) to 1.0
    //                (fully on the new square). Always 1.0 when not
    //                gliding *
    // *
    //************************************************************
    double playerProgress() const;
    double soldierProgress(size_t index) const;

    //************************************************************
    // description: tells if the player could step in a direction *
    // return: bool  *
    // precondition:  direction is an arrow key value*
    // postcondition: returns true if the next square is not a wall *
    // *
    //************************************************************
    bool canPlayerMove(char direction) const;

    //************************************************************
    // description: moves the player one square with Aang's
    //              movePlayer(). Going off the edge through the
    //              tunnel is handled here with setRow/setCol *
    // return: void  *
    // precondition:  direction is an arrow key value*
    // postcondition: player moved (if possible); previous square saved*
    // *
    //************************************************************
    void movePlayerStep(char direction);

    //************************************************************
    // description: puts the player on a square *
    // return: void  *
    // precondition:  r, c is a path square*
    // postcondition: player and previous square are both (r, c) *
    // *
    //************************************************************
    void placePlayer(int r, int c);

    //Drawing helpers (see game.cpp)
    void drawScoreBar(SDL_Plotter& g) const;
    void drawTitleScreen(SDL_Plotter& g) const;
    void drawMessage(const vector<string>& lines, color headingColor,
                     SDL_Plotter& g) const;

public:
    Game();

    //************************************************************
    // description: reacts to one key press *
    // return: void  *
    // precondition:  key comes from g.getKey()*
    // postcondition: the player turns, or the screen changes *
    // *
    //************************************************************
    void handleKey(char key);

    //************************************************************
    // description: runs the game rules for one frame *
    // return: void  *
    // precondition:  called once per frame*
    // postcondition: everything has moved and been checked *
    // *
    //************************************************************
    void update();

    //************************************************************
    // description: draws the current screen *
    // return: void  *
    // precondition:  none*
    // postcondition: the whole window is drawn (call g.update()
    //                afterwards to show it) *
    // *
    //************************************************************
    void draw(SDL_Plotter& g) const;

    //************************************************************
    // description: reads / writes the high score file *
    // return: void  *
    // precondition:  none (a missing file means a high score of 0)*
    // postcondition: highScore is loaded / saved *
    // *
    //************************************************************
    void loadHighScore();
    void saveHighScore() const;
};

#endif //SDL_PROJECT_GAME_H