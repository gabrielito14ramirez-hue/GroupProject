//
// enemy.h
//
// FireSoldier: an enemy that chases the player through the maze.
// Drawn as a circle in fireNationRed, like the player's circle.
//

#ifndef SDL_PROJECT_ENEMY_H
#define SDL_PROJECT_ENEMY_H

#include "game_constants.h"
#include "maze.h"
using namespace std;

class FireSoldier {
private:
    int row;
    int col;
    int prevRow;        //square before the last move (for crossing checks)
    int prevCol;
    int startRow;       //where the soldier starts and goes back to
    int startCol;
    char direction;     //uses the arrow key values
    int personality;    //CHASER, AMBUSHER or WANDERER
    color bodyColor;
    bool doused;        //true while the water token's effect is on
    int waitTimer;      //frames left before leaving the start square
    int stepTimer;      //frames since the last step (for timing and gliding)


public:
    FireSoldier();

    FireSoldier(int r, int c, int type, color body);

    //************************************************************
    // description: returns the current row / column *
    // return: int  *
    // precondition:  none*
    // postcondition: returns the row / column value *
    // *
    //************************************************************
    int getRow() const;
    int getCol() const;

    //************************************************************
    // description: returns the square before the last move *
    // return: int  *
    // precondition:  none*
    // postcondition: returns the previous row / column *
    // *
    //************************************************************
    int getPrevRow() const;
    int getPrevCol() const;

    //************************************************************
    // description: tells if the soldier is doused (can be caught) *
    // return: bool  *
    // precondition:  none*
    // postcondition: returns true while doused *
    // *
    //************************************************************
    bool isDoused() const;

    //************************************************************
    // description: turns the doused effect on or off. A soldier that
    //              becomes doused turns around *
    // return: void  *
    // precondition:  none*
    // postcondition: doused is set to value *
    // *
    //************************************************************
    void setDoused(bool value);

    //************************************************************
    // description: tells if the soldier is still waiting at its start*
    // return: bool  *
    // precondition:  none*
    // postcondition: returns true while waitTimer is above 0 *
    // *
    //************************************************************
    bool isWaiting() const;

    //************************************************************
    // description: sends the soldier back to its start square, where
    //              it waits for waitFrames frames *
    // return: void  *
    // precondition:  waitFrames >= 0*
    // postcondition: soldier is at its start, not doused, waiting *
    // *
    //************************************************************
    void reset(int waitFrames);

    //************************************************************
    // description: counts down the waiting time by one frame *
    // return: void  *
    // precondition:  none*
    // postcondition: waitTimer goes down by 1 if above 0 *
    // *
    //************************************************************
    void countDownWait();

    //************************************************************
    // description: moves the soldier one square. At each square it
    //              picks the open direction (never turning straight
    //              back unless stuck) closest to its target. Doused
    //              soldiers pick a random direction instead *
    // return: void  *
    // precondition:  there must be a valid maze; playerDirection is
    //                the direction the player last moved *
    // postcondition: the soldier has moved one square (if it can) *
    // *
    //************************************************************
    void moveSoldier(const int maze[ROWS][COLS], int playerRow,
                    int playerCol, char playerDirection);

    //************************************************************
    // description: draws the soldier gliding from its previous
    //              square to its current square *
    // return: void  *
    // precondition:  blinking is true near the end of being doused;
    //                0.0 <= progress <= 1.0*
    // postcondition: the soldier is drawn between the two squares *
    // *
    //************************************************************
    void drawSoldier(SDL_Plotter& g, int frame, bool blinking,
                     double progress) const;

    //************************************************************
    // description: counts one frame toward the soldier's next step *
    // return: bool  *
    // precondition:  delay = frames between steps (> 0)*
    // postcondition: returns true (and restarts the count) when it
    //                is time to take a step *
    // *
    //************************************************************
    bool readyToStep(int delay);

    //************************************************************
    // description: how far the soldier is through its current step*
    // return: double  *
    // precondition:  delay = frames between steps (> 0)*
    // postcondition: returns 0.0 (just started) to 1.0 (finished) *
    // *
    //************************************************************
    double getProgress(int delay) const;

    //************************************************************
    // description: draws a fire soldier anywhere on the screen
    //              (used by drawSoldier and the title screen) *
    // return: void  *
    // precondition:  (centerX, centerY) is the center of the soldier*
    // postcondition: the soldier is drawn *
    // *
    //************************************************************
    static void drawLook(int centerX, int centerY, color body,
                         bool isDoused, bool isBlinking, bool isWaiting,
                         char lookDirection, int frame, SDL_Plotter& g);
};

#endif //SDL_PROJECT_ENEMY_H