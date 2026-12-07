//
// game_main.cpp
//
// Starts the full game. (The team's main.cpp is kept unchanged as its
// own small test program; see CMakeLists.txt.)
//
#include <iostream>
#include <cstdlib>
#include <ctime>
#include "SDL_Plotter.h"
#include "game_constants.h"
#include "game_settings.h"
#include "game.h"

using namespace std;
int main() {
    //Data Abstraction
    SDL_SetMainReady();     
    SDL_Plotter g(SCREEN_HEIGHT, WINDOW_WIDTH, false);
    Game game;
    char key;
    Uint32 frameStart;
    Uint32 frameTime;


    //Input
    srand(static_cast<unsigned int>(time(0)));
    game.loadHighScore();

    //Process
    while (!g.getQuit()) {
        frameStart = SDL_GetTicks();

       
        while (g.kbhit()) {
            key = g.getKey();
            game.handleKey(key);
        }

        game.update();

        //Output
        game.draw(g);
        g.update();

        frameTime = SDL_GetTicks() - frameStart;
        if (frameTime < static_cast<Uint32>(FRAME_DELAY)) {
            g.Sleep(FRAME_DELAY - frameTime);
        }
    }

    game.saveHighScore();


    //Assumptions
    //The levels folder (level1.txt - level3.txt) is next to the
    //program. If a level file is missing, INITIAL_MAZE is used.

    return 0;
}
