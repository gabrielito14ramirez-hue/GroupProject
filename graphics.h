//
// graphics.h
//
// Shape and text drawing built from SDL_Plotter's plotPixel.
//

#ifndef SDL_PROJECT_GRAPHICS_H
#define SDL_PROJECT_GRAPHICS_H

#include "SDL_Plotter.h"
#include "game_constants.h"
#include "game_settings.h"
using namespace std;

//************************************************************
// description: draws a filled rectangle
// return: void
// precondition: (x, y) is the top-left corner
// postcondition: a width x height rectangle is drawn
//************************************************************
void drawRectangle(int x, int y, int width, int height, color c,
                   SDL_Plotter& g);

//************************************************************
// description: draws a rectangle outline
// return: void
// precondition: (x, y) is the top-left corner, thickness > 0
// postcondition: the border of the rectangle is drawn
//************************************************************
void drawFrame(int x, int y, int width, int height, int thickness,
               color c, SDL_Plotter& g);

//************************************************************
// description: draws a filled circle
// return: void
// precondition: radius >= 0
// postcondition: a circle centered on (centerX, centerY) is drawn
//************************************************************
void drawCircle(int centerX, int centerY, int radius, color c,
                SDL_Plotter& g);

//************************************************************
// description: draws a filled triangle with corners (x1,y1),
//              (x2,y2) and (x3,y3)
// return: void
// precondition: none
// postcondition: the triangle is drawn
//************************************************************
void drawTriangle(int x1, int y1, int x2, int y2, int x3, int y3,
                  color c, SDL_Plotter& g);

//************************************************************
// description: draws an element token: a light ring with the
//              token's color inside and a small shine
// return: void
// precondition: (centerX, centerY) is the center of a path square
// postcondition: the token is drawn
//************************************************************
void drawToken(int centerX, int centerY, color c, SDL_Plotter& g);

//************************************************************
// description: draws text with a 3x5 pixel font. Each font pixel
//              is a scale x scale square. Supports A-Z, 0-9,
//              space and : ! - . /
// return: void
// precondition: (x, y) is the top-left corner of the text
// postcondition: the text is drawn
//************************************************************
void drawText(const string& text, int x, int y, int scale, color c,
              SDL_Plotter& g);

//************************************************************
// description: finds how wide some text will be
// return: int (pixels)
// precondition: scale > 0
// postcondition: returns the width drawText would use
//************************************************************
int textWidth(const string& text, int scale);

//************************************************************
// description: draws text centered left-to-right in the window
// return: void
// precondition: y is the top of the text
// postcondition: the text is drawn in the middle of the window
//************************************************************
void drawCenteredText(const string& text, int y, int scale, color c,
                      SDL_Plotter& g);

//************************************************************
// description: turns a whole number into text
// return: string
// precondition: none
// postcondition: returns the number as a string
//************************************************************
string numberToText(int number);

#endif //SDL_PROJECT_GRAPHICS_H
