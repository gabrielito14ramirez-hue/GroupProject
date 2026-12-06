//
// game.h
//
// The Game class holds everything for one play session: the maze,
// the player, the fire soldiers, the score, lives and level, and the
// current screen (title, playing, paused, game over...).
//

#ifndef SDL_PROJECT_GAME_H
#define SDL_PROJECT_GAME_H

#include "game_constants.h"
#include "maze.h"
#include "player.h"
#include "enemy.h"
using namespace std;

//The screen / part of the game that is showing
enum GameState {
    TITLE,          //start screen with instructions
    READY,          //short pause before play starts
    PLAYING,
    PAUSED,
    CAUGHT,         //short pause after a fire soldier catches the player
    LEVEL_CLEAR,    //short pause after every orb is collected
    GAME_OVER,      //no lives left (losing condition)
    VICTORY         //all levels cleared (winning condition)
};

class Game {
private:
    int maze[ROWS][COLS];
    Aang player;
    vector<FireSoldier> soldiers;
    int playerStartRow;
    int playerStartCol;

    GameState state;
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

    int waterTimer;     //frames left for each token effect
    int earthTimer;
    int airTimer;
    int catchChain;     //soldiers caught during one water token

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
    void changeState(GameState newState, int seconds);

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
    // description: checks if the player and a soldier met, either on
    //              the same square or by passing each other *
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
    //              glide while playing or paused, and sit exactly on
    //              their squares on the other screens *
    // return: bool  *
    // precondition:  none*
    // postcondition: returns true during PLAYING or PAUSED *
    // *
    //************************************************************
    bool isGliding() const;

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