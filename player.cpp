#include "player.h"

Aang::Aang() {
    row =1;
    col =1;
    prevRow = row;
    prevCol = col;
    radius = PLAYER_RADIUS;
   player_Color = aangColor;
}

Aang::Aang(int r, int c) {
    row= r;
    col= c;
    prevRow = row;
    prevCol = col;
    radius = PLAYER_RADIUS;
    player_Color = aangColor;
}

int Aang::getRow() const {
    return row;
}
int Aang::getCol() const {
    return col;
}

void Aang::setRow(int r) {
    row= r;
}
void Aang::setCol(int c) {
    col = c;
}

void Aang::drawPlayer(SDL_Plotter& g) const {
    //Fully on the current square
    drawPlayer(g, 1.0);
}

void Aang::drawPlayer(SDL_Plotter& g, double progress) const {

    int centerX;
    int centerY;
    int x, y;

    centerX = smoothPixel(prevCol, col, progress) + CELL_SIZE / 2;
    centerY = smoothPixel(prevRow, row, progress) + CELL_SIZE / 2;

    for (y = -radius; y <= radius; ++y) {

        for (x = -radius; x <= radius; ++x) {

            if (x*x + y*y <= radius*radius) {

                g.plotPixel(centerX + x,
                            centerY + y,
                            player_Color);
            }
        }
    }
    // Draw the vertical part of the arrow
 /*   for (y = -radius + 3; y <= 0; ++y) {
        for (x = -2; x <= 2; ++x) {

            g.plotPixel(centerX + x,
                        centerY + y,
                        ARROW_COLOR);
        }
    }

    // Draw the arrowhead
    for (y = 0; y <= 6; ++y) {
        for (x = -(6 - y); x <= (6 - y); ++x) {

            g.plotPixel(centerX + x,
                        centerY + y,
                        ARROW_COLOR);
        }
    }*/
}


void Aang::movePlayer(const int  maze[ROWS][COLS], char key) {
    int  newRow;
    int  newCol;

    //nextRow/nextCol wrap around the edges, so the player can go
    //through the tunnel to the other side of the maze
    newRow = nextRow(row, key);
    newCol = nextCol(col, key);

    prevRow = row;
    prevCol = col;
    if (!isWall(maze, newRow, newCol)) {
        row= newRow;
        col = newCol;
    }
}

bool Aang::canMove(const int maze[ROWS][COLS], char key) const {
    return key != NO_DIRECTION &&
           !isWall(maze, nextRow(row, key), nextCol(col, key));
}

int Aang::getPrevRow() const {
    return prevRow;
}
int Aang::getPrevCol() const {
    return prevCol;
}

void Aang::placePlayer(int r, int c) {
    row = r;
    col = c;
    prevRow = r;
    prevCol = c;
}

void Aang::drawIcon(int centerX, int centerY, int size, SDL_Plotter& g) {
    int x, y;

    for (y = -size; y <= size; ++y) {
        for (x = -size; x <= size; ++x) {
            if (x*x + y*y <= size*size) {
                g.plotPixel(centerX + x, centerY + y, aangColor);
            }
        }
    }
}