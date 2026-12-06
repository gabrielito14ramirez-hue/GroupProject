#include <iostream>
#include <cstdlib>
#include <ctime>
#include "maze.h"
#include "player.h"
#include "game.h"

using namespace std;


int main(int argc, char* argv[]) {
    //Data Abstraction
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
            key= g.getKey();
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




    return 0;
}