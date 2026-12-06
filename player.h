//
// Created by valen on 12/5/2026.
//

#ifndef SDL_PROJECT_PLAYER_H
#define SDL_PROJECT_PLAYER_H
#include "game_constants.h"
#include "maze.h"
using namespace std;

class Aang {
private:
    int row;
    int col;
    int prevRow;     //square before the last move (for crossing checks)
    int prevCol;
    int radius;
    color player_Color;


public:
    Aang();

    Aang(int r, int c);

    //************************************************************
    // description: returns the current row*
    // return: int  *
    // precondition:  there must be a valid row value*
    // postcondition: returns the row value *
    // *
    //************************************************************
    int getRow() const;

    //************************************************************
    // description: returns the current column*
    // return: int  *
    // precondition:  there must be a valid column value*
    // postcondition: returns the column value *
    // *
    //************************************************************
    int getCol() const;

    //************************************************************
    // description: sets the row value*
    // return: void *
    // precondition:  there must be a valid r value
    // postcondition: sets the row variable with value r *
    // *
    //************************************************************
    void setRow(int r);

    //************************************************************
    // description: sets the column value *
    // return: void  *
    // precondition:  there must be a valid c value*
    // postcondition: sets the column variable with value c *
    // *
    //************************************************************
    void setCol(int c);

    //************************************************************
    // * Description: draws the player inside the window
    // * Return: none
    //* Precondition: player has a valid input variable and maze exists
    //* Postcondition: returns a circle to represent the player
    //************************************************************
    void drawPlayer(SDL_Plotter& g) const;

    //************************************************************
    // * Description: draws the player gliding from its previous
    //                square to its current square
    // * Return: none
    //* Precondition: 0.0 <= progress <= 1.0 (how far along the step is)
    //* Postcondition: a circle is drawn between the two squares
    //************************************************************
    void drawPlayer(SDL_Plotter& g, double progress) const;

    //************************************************************
    // description:  moves the player based on which arrow key is pressed*
    // return: void  *
    // precondition:  a key must be hit*
    // postcondition: moves the player across the maze *
    // *
    //************************************************************
    void movePlayer(const int maze[ROWS][COLS], char key);

    //************************************************************
    // description: checks if the player could move in a direction *
    // return: bool  *
    // precondition:  key is an arrow key value*
    // postcondition: returns true if the next square is not a wall *
    // *
    //************************************************************
    bool canMove(const int maze[ROWS][COLS], char key) const;

    //************************************************************
    // description: returns the square the player was on before the
    //              last move *
    // return: int  *
    // precondition:  none*
    // postcondition: returns the previous row / column *
    // *
    //************************************************************
    int getPrevRow() const;
    int getPrevCol() const;

    //************************************************************
    // description: puts the player on a square (used at the start
    //              of a level and after being caught) *
    // return: void  *
    // precondition:  r and c are a path square*
    // postcondition: row, col, prevRow and prevCol are all set *
    // *
    //************************************************************
    void placePlayer(int r, int c);

    //************************************************************
    // description: draws a small player icon anywhere on the screen
    //              (used for the lives on the score bar) *
    // return: void  *
    // precondition:  none*
    // postcondition: a small circle in the player's color is drawn *
    // *
    //************************************************************
    static void drawIcon(int centerX, int centerY, int size, SDL_Plotter& g);

};
#endif //SDL_PROJECT_PLAYER_H