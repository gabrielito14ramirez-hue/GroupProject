//
// Created by valen on 12/4/2026.
//
#include "maze.h"
#include "graphics.h"
#include <fstream>
#include <iostream>

//Draw Square Function
void drawSquare(int startX, int startY, int size, color c, SDL_Plotter&g) {
    int x, y;

    for (y = startY; y < startY + size; ++y) {
        for (x = startX; x < startX + size; ++x) {
            g.plotPixel(x, y, c);
        }
    }
}

void drawMaze(const int maze[ROWS][COLS], SDL_Plotter& g) {
    int currentRow;
    int currentCol;
    int x;
    int y;
    int centerX;
    int centerY;
    int value;

    for (currentRow =0; currentRow< ROWS; ++currentRow) {
        for (currentCol=0; currentCol < COLS; ++currentCol) {
            x = currentCol * CELL_SIZE;
            y= currentRow * CELL_SIZE;
            centerX = x + CELL_SIZE / 2;
            centerY = y + CELL_SIZE / 2;
            value = maze[currentRow][currentCol];

            if (value == G_WALL) {
                drawSquare(x, y, CELL_SIZE, earthKingdomGreen, g);
            }
            else if  (value == B_WALL) {
                drawSquare(x, y, CELL_SIZE, waterTribeBlue, g);
            }
            else if ( value == Y_WALL) {
                drawSquare(x, y, CELL_SIZE, airGray, g);
            }
            else if (value == R_WALL) {
                drawSquare(x, y, CELL_SIZE, fireNationRed, g);
            }
            else {
                drawSquare(x,y, CELL_SIZE, path, g);

                //Things that sit on the path
                drawItem(value, centerX, centerY, g);
            }
        }
    }
}

void drawItem(int value, int centerX, int centerY, SDL_Plotter& g) {
    if (value == PATH) {
        drawCircle(centerX, centerY, PELLET_RADIUS, PELLET_COLOR, g);
    }
    else if (value == WATER_TOKEN) {
        drawToken(centerX, centerY, BLUE_TOKEN, g);
    }
    else if (value == EARTH_TOKEN) {
        drawToken(centerX, centerY, GREEN_TOKEN, g);
    }
    else if (value == FIRE_TOKEN) {
        drawToken(centerX, centerY, RED_TOKEN, g);
    }
    else if (value == AIR_TOKEN) {
        drawToken(centerX, centerY, GRAY_TOKEN, g);
    }
}

bool isWallValue(int value) {
    return value == G_WALL || value == B_WALL ||
           value == Y_WALL || value == R_WALL;
}

bool isWall(const int maze[ROWS][COLS], int r, int c) {
    return isWallValue(maze[wrapAround(r, ROWS)][wrapAround(c, COLS)]);
}

int wrapAround(int value, int size) {
    return (value % size + size) % size;
}

int nextRow(int r, char direction) {
    if (direction == UP_ARROW) {
        r = r - 1;
    }
    else if (direction == DOWN_ARROW) {
        r = r + 1;
    }
    return wrapAround(r, ROWS);
}

int nextCol(int c, char direction) {
    if (direction == LEFT_ARROW) {
        c = c - 1;
    }
    else if (direction == RIGHT_ARROW) {
        c = c + 1;
    }
    return wrapAround(c, COLS);
}

int smoothPixel(int prevIndex, int curIndex, double progress) {
    int difference = curIndex - prevIndex;
    int pixel = curIndex * CELL_SIZE;

    //Only glide between neighboring squares (not across the tunnel)
    if (difference == 1 || difference == -1) {
        pixel = prevIndex * CELL_SIZE +
                static_cast<int>(difference * CELL_SIZE * progress + (difference > 0 ? 0.5 : -0.5));
    }
    return pixel;
}

char oppositeDirection(char direction) {
    char opposite = NO_DIRECTION;

    if (direction == UP_ARROW) {
        opposite = DOWN_ARROW;
    }
    else if (direction == DOWN_ARROW) {
        opposite = UP_ARROW;
    }
    else if (direction == LEFT_ARROW) {
        opposite = RIGHT_ARROW;
    }
    else if (direction == RIGHT_ARROW) {
        opposite = LEFT_ARROW;
    }
    return opposite;
}

void copyMaze(const int source[ROWS][COLS], int destination[ROWS][COLS]) {
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            destination[i][j] = source[i][j];
        }
    }
}

bool loadLevel(const string& filename, int maze[ROWS][COLS],
               int& playerRow, int& playerCol,
               vector<int>& enemyRows, vector<int>& enemyCols) {
    ifstream inFile;
    int fileMaze[ROWS][COLS];
    int enemyCount;
    int r, c;
    bool valid = true;

    inFile.open(filename.c_str());
    if (!inFile) {
        cout << "Could not open " << filename << endl;
        return false;
    }

    //Maze values
    for (int i = 0; i < ROWS && valid; ++i) {
        for (int j = 0; j < COLS && valid; ++j) {
            if (!(inFile >> fileMaze[i][j]) ||
                fileMaze[i][j] < PATH || fileMaze[i][j] > EMPTY_PATH) {
                cout << filename << ": bad value at row " << i
                     << ", column " << j << endl;
                valid = false;
            }
        }
    }

    //Player start
    if (valid && !(inFile >> playerRow >> playerCol)) {
        cout << filename << ": missing player start" << endl;
        valid = false;
    }

    //Fire soldier starts
    if (valid && !(inFile >> enemyCount)) {
        cout << filename << ": missing number of fire soldiers" << endl;
        valid = false;
    }
    if (valid) {
        enemyRows.clear();
        enemyCols.clear();
        for (int i = 0; i < enemyCount && valid; ++i) {
            if (inFile >> r >> c) {
                enemyRows.push_back(r);
                enemyCols.push_back(c);
            }
            else {
                cout << filename << ": missing fire soldier start" << endl;
                valid = false;
            }
        }
    }
    inFile.close();

    if (valid) {
        copyMaze(fileMaze, maze);
    }
    return valid;
}

int countCollectibles(const int maze[ROWS][COLS]) {
    int count = 0;

    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            if (maze[i][j] == PATH || maze[i][j] == WATER_TOKEN ||
                maze[i][j] == EARTH_TOKEN || maze[i][j] == FIRE_TOKEN ||
                maze[i][j] == AIR_TOKEN) {
                count++;
            }
        }
    }
    return count;
}