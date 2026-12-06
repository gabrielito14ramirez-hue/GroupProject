//
// game.cpp
//
#include "game.h"
#include "graphics.h"
#include <cctype>
#include <fstream>

Game::Game() {
    score = 0;
    highScore = 0;
    newHighScore = false;
    lives = START_LIVES;
    level = 1;
    frame = 0;
    stateTimer = 0;
    catchChain = 0;
    state = TITLE;
    startLevel(1);
}

//------------------------------------------------------------
// Input
//------------------------------------------------------------
void Game::handleKey(char key) {
    char upperKey = static_cast<char>(toupper(static_cast<unsigned char>(key)));

    //W A S D work the same as the arrow keys
    if (upperKey == 'W') key = UP_ARROW;
    if (upperKey == 'S') key = DOWN_ARROW;
    if (upperKey == 'A') key = LEFT_ARROW;
    if (upperKey == 'D') key = RIGHT_ARROW;

    bool isArrow = key == UP_ARROW || key == DOWN_ARROW ||
                   key == LEFT_ARROW || key == RIGHT_ARROW;

    if (state == TITLE || state == GAME_OVER || state == VICTORY) {
        if (key == ' ') {
            startGame();
        }
        else if (upperKey == 'R') {
            changeState(TITLE, 0);
        }
    }
    else if (state == PAUSED) {
        if (upperKey == 'P') {
            changeState(PLAYING, 0);
        }
        else if (upperKey == 'R') {
            saveHighScore();
            changeState(TITLE, 0);
        }
    }
    else {  //READY, PLAYING, CAUGHT, LEVEL_CLEAR
        if (isArrow) {
            wantedDirection = key;
        }
        else if (upperKey == 'P' && state == PLAYING) {
            changeState(PAUSED, 0);
        }
        else if (upperKey == 'R') {
            saveHighScore();
            changeState(TITLE, 0);
        }
    }
}

//------------------------------------------------------------
// Game rules
//------------------------------------------------------------
void Game::update() {
    frame++;

    if (state == READY) {
        stateTimer--;
        if (stateTimer <= 0) {
            changeState(PLAYING, 0);
        }
    }
    else if (state == PLAYING) {
        //Token effects count down
        if (waterTimer > 0) {
            waterTimer--;
            if (waterTimer == 0) {
                for (size_t i = 0; i < soldiers.size(); ++i) {
                    soldiers[i].setDoused(false);
                }
            }
        }
        if (earthTimer > 0) {
            earthTimer--;
        }
        if (airTimer > 0) {
            airTimer--;
        }

        //Player moves every few frames (faster with the air token)
        playerTimer--;
        if (playerTimer <= 0) {
            stepPlayer();
            if (airTimer > 0) {
                playerTimer = PLAYER_FAST_DELAY;
            }
            else {
                playerTimer = PLAYER_MOVE_DELAY;
            }
            playerStepLength = playerTimer;
        }

        if (state == PLAYING) {
            stepSoldiers();
        }

        //Winning the level: nothing left to collect
        if (state == PLAYING && countCollectibles(maze) == 0) {
            addPoints(LEVEL_BONUS);
            changeState(LEVEL_CLEAR, 2);
        }
    }
    else if (state == CAUGHT) {
        stateTimer--;
        if (stateTimer <= 0) {
            if (lives <= 0) {
                saveHighScore();
                changeState(GAME_OVER, 0);
            }
            else {
                resetPositions();
                changeState(READY, 2);
            }
        }
    }
    else if (state == LEVEL_CLEAR) {
        stateTimer--;
        if (stateTimer <= 0) {
            if (level >= NUM_LEVELS) {
                saveHighScore();
                changeState(VICTORY, 0);
            }
            else {
                startLevel(level + 1);
                changeState(READY, 2);
            }
        }
    }
}

void Game::stepPlayer() {
    //Turn as soon as the wanted direction is open; otherwise keep going
    if (canPlayerMove(wantedDirection)) {
        currentDirection = wantedDirection;
    }

    if (currentDirection != NO_DIRECTION) {
        movePlayerStep(currentDirection);
        collectItem();
        checkCaught();
    }
}

void Game::stepSoldiers() {
    bool moved = false;

    for (size_t i = 0; i < soldiers.size(); ++i) {
        if (soldiers[i].isWaiting()) {
            soldiers[i].countDownWait();
        }
        else if (earthTimer == 0) {
            //Doused soldiers move slower than normal ones
            if (soldiers[i].readyToStep(stepDelayFor(i))) {
                soldiers[i].moveSoldier(maze, player.getRow(), player.getCol(),
                                      currentDirection);
                moved = true;
            }
        }
    }

    if (moved) {
        checkCaught();
    }
}

void Game::collectItem() {
    int r = player.getRow();
    int c = player.getCol();
    int value = maze[r][c];

    if (value == PATH) {
        addPoints(PELLET_POINTS);
    }
    else if (value == WATER_TOKEN) {
        //Water douses the fire soldiers so they can be caught
        addPoints(TOKEN_POINTS);
        waterTimer = WATER_EFFECT_FRAMES;
        catchChain = 0;
        for (size_t i = 0; i < soldiers.size(); ++i) {
            if (!soldiers[i].isWaiting()) {
                soldiers[i].setDoused(true);
            }
        }
    }
    else if (value == EARTH_TOKEN) {
        //Earth freezes the soldiers in place
        addPoints(TOKEN_POINTS);
        earthTimer = EARTH_EFFECT_FRAMES;
    }
    else if (value == AIR_TOKEN) {
        //Air makes the player faster
        addPoints(TOKEN_POINTS);
        airTimer = AIR_EFFECT_FRAMES;
    }
    else if (value == FIRE_TOKEN) {
        //Fire gives an extra life
        addPoints(TOKEN_POINTS);
        if (lives < MAX_LIVES) {
            lives++;
        }
    }

    if (value == PATH || value == WATER_TOKEN || value == EARTH_TOKEN ||
        value == AIR_TOKEN || value == FIRE_TOKEN) {
        maze[r][c] = EMPTY_PATH;
        lastItem = value;
        lastItemRow = r;
        lastItemCol = c;
    }
}

void Game::checkCaught() {
    for (size_t i = 0; i < soldiers.size(); ++i) {
        if (soldiers[i].isWaiting()) {
            continue;
        }

        bool sameSquare = soldiers[i].getRow() == player.getRow() &&
                          soldiers[i].getCol() == player.getCol();

        //They swapped squares in the same frame (passed each other)
        bool passed = soldiers[i].getRow() == playerPrevRow &&
                      soldiers[i].getCol() == playerPrevCol &&
                      soldiers[i].getPrevRow() == player.getRow() &&
                      soldiers[i].getPrevCol() == player.getCol();

        if (sameSquare || passed) {
            if (soldiers[i].isDoused()) {
                //200, 400, 800... for each soldier in a row
                catchChain++;
                int points = ENEMY_POINTS;
                for (int k = 1; k < catchChain; ++k) {
                    points = points * 2;
                }
                addPoints(points);
                soldiers[i].reset(RESPAWN_DELAY);
            }
            else {
                lives--;
                changeState(CAUGHT, 2);
                return;
            }
        }
    }
}

void Game::addPoints(int points) {
    score += points;
    if (score > highScore) {
        highScore = score;
        newHighScore = true;
    }
}

bool Game::canPlayerMove(char direction) const {
    return direction != NO_DIRECTION &&
           !isWall(maze, nextRow(player.getRow(), direction),
                   nextCol(player.getCol(), direction));
}

void Game::movePlayerStep(char direction) {
    int r = player.getRow();
    int c = player.getCol();
    int newRow = nextRow(r, direction);
    int newCol = nextCol(c, direction);

    playerPrevRow = r;
    playerPrevCol = c;

    if (isWall(maze, newRow, newCol)) {
        return;     //blocked: stay put
    }

    if (newRow - r > 1 || r - newRow > 1 || newCol - c > 1 || c - newCol > 1) {
        //Through the tunnel to the other side of the maze. Aang's
        //movePlayer() keeps the player inside the edges, so the jump
        //is done with setRow/setCol instead.
        player.setRow(newRow);
        player.setCol(newCol);
    }
    else {
        //A normal step: the team's movePlayer() does it
        player.movePlayer(maze, direction);
    }
}

void Game::placePlayer(int r, int c) {
    player.setRow(r);
    player.setCol(c);
    playerPrevRow = r;
    playerPrevCol = c;
}

int Game::stepDelayFor(size_t index) const {
    int delay = soldierDelay();

    if (soldiers[index].isDoused()) {
        delay = ENEMY_SLOW_DELAY;
    }
    return delay;
}

bool Game::isGliding() const {
    return state == PLAYING || state == PAUSED;
}

int Game::soldierDelay() const {
    return ENEMY_MOVE_DELAY - ENEMY_DELAY_DECREASE * (level - 1);
}

//------------------------------------------------------------
// Game flow
//------------------------------------------------------------
void Game::startGame() {
    score = 0;
    lives = START_LIVES;
    newHighScore = false;
    startLevel(1);
    changeState(READY, 2);
}

void Game::startLevel(int levelNumber) {
    vector<int> soldierRows;
    vector<int> soldierCols;
    string filename = LEVEL_FILE_START + numberToText(levelNumber) + LEVEL_FILE_END;

    level = levelNumber;

    if (!loadLevel(filename, maze, playerStartRow, playerStartCol,
                   soldierRows, soldierCols)) {
        //Back-up plan: the team's original maze
        copyMaze(INITIAL_MAZE, maze);
        playerStartRow = 1;
        playerStartCol = 1;
        soldierRows.clear();
        soldierCols.clear();
        soldierRows.push_back(5);  soldierCols.push_back(5);
        soldierRows.push_back(5);  soldierCols.push_back(6);
        soldierRows.push_back(6);  soldierCols.push_back(6);
    }

    //One fire soldier for each start square in the level
    soldiers.clear();
    for (size_t i = 0; i < soldierRows.size(); ++i) {
        int type = static_cast<int>(i) % 3;    //CHASER, AMBUSHER, WANDERER
        soldiers.push_back(FireSoldier(soldierRows[i], soldierCols[i], type,
                                       fireNationRed));
    }
    resetPositions();
}

void Game::resetPositions() {
    placePlayer(playerStartRow, playerStartCol);
    currentDirection = NO_DIRECTION;
    wantedDirection = NO_DIRECTION;
    playerTimer = 0;
    playerStepLength = PLAYER_MOVE_DELAY;
    lastItem = EMPTY_PATH;
    waterTimer = 0;
    earthTimer = 0;
    airTimer = 0;
    catchChain = 0;

    //The soldiers leave their start one at a time
    for (size_t i = 0; i < soldiers.size(); ++i) {
        soldiers[i].reset(static_cast<int>(i) * RELEASE_DELAY);
    }

    //The orb on the start square is collected right away
    collectItem();
}

void Game::changeState(int newState, int seconds) {
    state = newState;
    stateTimer = seconds * FPS;
}

//------------------------------------------------------------
// High score file
//------------------------------------------------------------
void Game::loadHighScore() {
    ifstream inFile;
    int value = 0;

    inFile.open(HIGH_SCORE_FILE.c_str());
    if (inFile >> value && value > 0) {
        highScore = value;
    }
    inFile.close();
}

void Game::saveHighScore() const {
    ofstream outFile;

    outFile.open(HIGH_SCORE_FILE.c_str());
    if (outFile) {
        outFile << highScore << endl;
    }
    outFile.close();
}

//------------------------------------------------------------
// Drawing
//------------------------------------------------------------
void Game::draw(SDL_Plotter& g) const {
    vector<string> lines;
    bool blinking = waterTimer > 0 && waterTimer < BLINK_FRAMES &&
                    (frame / 8) % 2 == 0;

    if (state == TITLE) {
        drawTitleScreen(g);
        return;
    }

    drawMaze(maze, g);      //the team's function: walls and paths
    drawItems(maze, g);     //orbs and tokens on top
    for (size_t i = 0; i < soldiers.size(); ++i) {
        double soldierProgress = 1.0;
        if (isGliding()) {
            soldierProgress = soldiers[i].getProgress(stepDelayFor(i));
        }
        soldiers[i].drawSoldier(g, blinking, soldierProgress);
    }

    //The player flickers after being caught
    if (state != CAUGHT || (frame / 6) % 2 == 0) {
        double playerProgress = 1.0;
        if (isGliding()) {
            playerProgress = 1.0 - static_cast<double>(playerTimer) / playerStepLength;
            if (playerProgress < 0.0) playerProgress = 0.0;
            if (playerProgress > 1.0) playerProgress = 1.0;
        }
        //The item on the square being entered stays visible until the
        //player's circle gets to it
        if (playerProgress < 0.6 && lastItem != EMPTY_PATH &&
            lastItemRow == player.getRow() && lastItemCol == player.getCol()) {
            drawItem(lastItem, lastItemCol * CELL_SIZE + CELL_SIZE / 2,
                     lastItemRow * CELL_SIZE + CELL_SIZE / 2, g);
        }
        if (playerProgress >= 1.0) {
            //Sitting on a square: the team's own drawing function
            player.drawPlayer(g);
        }
        else {
            //Between squares: the same circle, drawn part of the way
            drawCircle(smoothPixel(playerPrevCol, player.getCol(), playerProgress) + CELL_SIZE / 2,
                       smoothPixel(playerPrevRow, player.getRow(), playerProgress) + CELL_SIZE / 2,
                       PLAYER_RADIUS, aangColor, g);
        }
    }

    drawScoreBar(g);

    if (state == READY) {
        lines.push_back("LEVEL " + numberToText(level));
        lines.push_back("READY!");
        drawMessage(lines, aangColor, g);
    }
    else if (state == PAUSED) {
        lines.push_back("PAUSED");
        lines.push_back("P - RESUME");
        lines.push_back("R - MENU");
        drawMessage(lines, aangColor, g);
    }
    else if (state == LEVEL_CLEAR) {
        lines.push_back("LEVEL CLEAR!");
        lines.push_back("BONUS " + numberToText(LEVEL_BONUS));
        drawMessage(lines, aangColor, g);
    }
    else if (state == GAME_OVER || state == VICTORY) {
        if (state == GAME_OVER) {
            lines.push_back("GAME OVER");
        }
        else {
            lines.push_back("YOU WIN!");
        }
        lines.push_back("SCORE " + numberToText(score));
        if (newHighScore) {
            lines.push_back("NEW HIGH SCORE!");
        }
        lines.push_back("SPACE - PLAY AGAIN");
        lines.push_back("R - MENU");
        if (state == GAME_OVER) {
            drawMessage(lines, fireNationRed, g);
        }
        else {
            drawMessage(lines, aangColor, g);
        }
    }
}

void Game::drawScoreBar(SDL_Plotter& g) const {
    const int TOP = WINDOW_HEIGHT;
    const int SCALE = 3;
    int quarter = WINDOW_WIDTH / 4;
    string highText = "HIGH " + numberToText(highScore);
    string effects = "";

    drawRectangle(0, TOP, WINDOW_WIDTH, HUD_HEIGHT, airGray, g);

    //Stripe in the four wall colors
    drawRectangle(0, TOP, quarter, 4, earthKingdomGreen, g);
    drawRectangle(quarter, TOP, quarter, 4, waterTribeBlue, g);
    drawRectangle(2 * quarter, TOP, quarter, 4, aangColor, g);
    drawRectangle(3 * quarter, TOP, quarter, 4, fireNationRed, g);

    drawText("SCORE " + numberToText(score), 12, TOP + 12, SCALE, TEXT_COLOR, g);
    drawText(highText, WINDOW_WIDTH - 12 - textWidth(highText, SCALE),
             TOP + 12, SCALE, aangColor, g);
    drawText("LEVEL " + numberToText(level) + "/" + numberToText(NUM_LEVELS),
             12, TOP + 36, SCALE, TEXT_COLOR, g);

    //Active token effects with seconds left
    if (waterTimer > 0) effects += "DOUSE " + numberToText(waterTimer / FPS + 1) + " ";
    if (earthTimer > 0) effects += "FREEZE " + numberToText(earthTimer / FPS + 1) + " ";
    if (airTimer > 0)   effects += "SWIFT " + numberToText(airTimer / FPS + 1);
    drawCenteredText(effects, TOP + 38, 2, aangColor, g);

    //One small circle for each life
    for (int i = 0; i < lives; ++i) {
        drawCircle(WINDOW_WIDTH - 20 - i * 24, TOP + 42, 8, aangColor, g);
    }
}

void Game::drawTitleScreen(SDL_Plotter& g) const {
    const int ICON_X = 120;
    const int TEXT_X = 160;
    const int GAP = 40;
    int quarter = WINDOW_WIDTH / 4;
    int y = 200;

    drawRectangle(0, 0, WINDOW_WIDTH, SCREEN_HEIGHT, path, g);

    //Four nation colors across the top and bottom, like the maze walls
    drawRectangle(0, 0, quarter, 12, earthKingdomGreen, g);
    drawRectangle(quarter, 0, quarter, 12, waterTribeBlue, g);
    drawRectangle(2 * quarter, 0, quarter, 12, airGray, g);
    drawRectangle(3 * quarter, 0, quarter, 12, fireNationRed, g);
    drawRectangle(0, SCREEN_HEIGHT - 12, quarter, 12, earthKingdomGreen, g);
    drawRectangle(quarter, SCREEN_HEIGHT - 12, quarter, 12, waterTribeBlue, g);
    drawRectangle(2 * quarter, SCREEN_HEIGHT - 12, quarter, 12, airGray, g);
    drawRectangle(3 * quarter, SCREEN_HEIGHT - 12, quarter, 12, fireNationRed, g);

    drawCenteredText("AANGS", 34, 7, aangColor, g);
    drawCenteredText("ESCAPE", 78, 7, aangColor, g);

    //Short description
    drawCenteredText("THE MAZE CROSSES ALL FOUR NATIONS.", 130, 2, TEXT_COLOR, g);
    drawCenteredText("COLLECT EVERY ORB AND ALL FOUR ELEMENT", 147, 2, TEXT_COLOR, g);
    drawCenteredText("TOKENS WHILE ESCAPING THE FIRE SOLDIERS.", 164, 2, TEXT_COLOR, g);

    //Legend
    drawCircle(ICON_X, y, PLAYER_RADIUS, aangColor, g);
    drawText("YOU", TEXT_X, y - 7, 3, aangColor, g);
    y += GAP;
    drawCircle(ICON_X, y, PELLET_RADIUS, PELLET_COLOR, g);
    drawText("ORB  10", TEXT_X, y - 7, 3, PELLET_COLOR, g);
    y += GAP;
    drawToken(ICON_X, y, BLUE_TOKEN, g);
    drawText("WATER  - DOUSES SOLDIERS", TEXT_X, y - 7, 3, TEXT_COLOR, g);
    y += GAP;
    drawToken(ICON_X, y, GREEN_TOKEN, g);
    drawText("EARTH  - FREEZES SOLDIERS", TEXT_X, y - 7, 3, TEXT_COLOR, g);
    y += GAP;
    drawToken(ICON_X, y, GRAY_TOKEN, g);
    drawText("AIR    - MOVE FASTER", TEXT_X, y - 7, 3, TEXT_COLOR, g);
    y += GAP;
    drawToken(ICON_X, y, RED_TOKEN, g);
    drawText("FIRE   - EXTRA LIFE", TEXT_X, y - 7, 3, TEXT_COLOR, g);
    y += GAP;
    drawSoldierLook(ICON_X, y, fireNationRed, false, false, false,
                    LEFT_ARROW, g);
    drawText("FIRE SOLDIER - AVOID!", TEXT_X, y - 7, 3, TEXT_COLOR, g);
    y += GAP;
    drawSoldierLook(ICON_X, y, fireNationRed, true, false, false,
                    NO_DIRECTION, g);
    drawText("DOUSED - 200 400 800", TEXT_X, y - 7, 3, TEXT_COLOR, g);

    drawCenteredText("TOKENS 50   ARROWS OR WASD - MOVE", 530, 2, TEXT_COLOR, g);
    drawCenteredText("P - PAUSE   R - MENU   ESC - QUIT", 548, 2, TEXT_COLOR, g);
    drawCenteredText("HIGH SCORE " + numberToText(highScore), 574, 3, aangColor, g);
    if ((frame / 30) % 2 == 0) {
        drawCenteredText("PRESS SPACE TO START", 610, 3, TEXT_COLOR, g);
    }
}

void Game::drawMessage(const vector<string>& lines, color headingColor,
                       SDL_Plotter& g) const {
    const int HEADING_SCALE = 5;
    const int LINE_SCALE = 3;
    const int LINE_GAP = 26;
    const int PADDING = 22;
    int width = textWidth(lines[0], HEADING_SCALE);
    int height, x, y, textY;

    //Make the box wide enough for the longest line
    for (size_t i = 1; i < lines.size(); ++i) {
        width = max(width, textWidth(lines[i], LINE_SCALE));
    }
    width += 2 * PADDING;
    height = 2 * PADDING + 5 * HEADING_SCALE + 6 +
             static_cast<int>(lines.size() - 1) * LINE_GAP;
    x = (WINDOW_WIDTH - width) / 2;
    y = (WINDOW_HEIGHT - height) / 2;

    drawRectangle(x, y, width, height, path, g);
    drawFrame(x, y, width, height, 4, aangColor, g);

    textY = y + PADDING;
    drawCenteredText(lines[0], textY, HEADING_SCALE, headingColor, g);
    textY += 5 * HEADING_SCALE + 16;
    for (size_t i = 1; i < lines.size(); ++i) {
        drawCenteredText(lines[i], textY, LINE_SCALE, TEXT_COLOR, g);
        textY += LINE_GAP;
    }
}
