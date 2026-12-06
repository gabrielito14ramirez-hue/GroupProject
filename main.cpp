#include <iostream>
#include "maze.h"
#include "player.h"

using namespace std;

int main() {
    //Data Abstraction
    SDL_Plotter g(WINDOW_HEIGHT, WINDOW_WIDTH, false);
    Aang aang(1,1);
    char key;
    int maze[ROWS][COLS];


    //Input

    //Process
    for (int i=0; i<ROWS; ++i) {
        for (int j=0; j<COLS; ++j) {
            maze[i][j] = INITIAL_MAZE[i][j];
        }
    }
    drawMaze(maze, g);
    aang.drawPlayer(g);



    //Output
    g.update();

  /*  while (!g.getQuit()) {
        if (g.kbhit()) {
            key= g.getKey();
            aang.movePlayer(maze, key);
            drawMaze(maze, g);
            aang.drawPlayer(g);
            g.update();

        }
        g.Sleep(10);
    } */
    while (!g.getQuit()) {
        if (g.kbhit()) {
            key = g.getKey();
            cout << static_cast<int>(key) << endl;
        }
        g.Sleep(10);
    }


    //Assumptions



    return 0;
}

