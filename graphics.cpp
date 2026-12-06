//
// graphics.cpp
//
// Shape and text drawing built from SDL_Plotter's plotPixel.
//
#include "graphics.h"
#include <algorithm>
#include <cctype>
#include <sstream>

//------------------------------------------------------------
// 3x5 pixel font. FONT_CHARS[i] is drawn with FONT_GLYPHS[i]:
// five rows of three '0'/'1' characters each.
//------------------------------------------------------------
const string FONT_CHARS = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ:!-./";
const int GLYPH_ROWS = 5;
const int GLYPH_COLS = 3;

const char* const FONT_GLYPHS[][GLYPH_ROWS] = {
    {"111","101","101","101","111"}, // 0
    {"010","110","010","010","111"}, // 1
    {"111","001","111","100","111"}, // 2
    {"111","001","111","001","111"}, // 3
    {"101","101","111","001","001"}, // 4
    {"111","100","111","001","111"}, // 5
    {"111","100","111","101","111"}, // 6
    {"111","001","001","001","001"}, // 7
    {"111","101","111","101","111"}, // 8
    {"111","101","111","001","111"}, // 9
    {"010","101","111","101","101"}, // A
    {"110","101","110","101","110"}, // B
    {"011","100","100","100","011"}, // C
    {"110","101","101","101","110"}, // D
    {"111","100","110","100","111"}, // E
    {"111","100","110","100","100"}, // F
    {"011","100","101","101","011"}, // G
    {"101","101","111","101","101"}, // H
    {"111","010","010","010","111"}, // I
    {"001","001","001","101","010"}, // J
    {"101","101","110","101","101"}, // K
    {"100","100","100","100","111"}, // L
    {"101","111","111","101","101"}, // M
    {"110","101","101","101","101"}, // N
    {"010","101","101","101","010"}, // O
    {"110","101","110","100","100"}, // P
    {"010","101","101","110","011"}, // Q
    {"110","101","110","101","101"}, // R
    {"011","100","010","001","110"}, // S
    {"111","010","010","010","010"}, // T
    {"101","101","101","101","111"}, // U
    {"101","101","101","101","010"}, // V
    {"101","101","111","111","101"}, // W
    {"101","101","010","101","101"}, // X
    {"101","101","010","010","010"}, // Y
    {"111","001","010","100","111"}, // Z
    {"000","010","000","010","000"}, // :
    {"010","010","010","000","010"}, // !
    {"000","000","111","000","000"}, // -
    {"000","000","000","000","010"}, // .
    {"001","001","010","100","100"}  // /
};

void drawRectangle(int x, int y, int width, int height, color c,
                   SDL_Plotter& g) {
    for (int row = y; row < y + height; ++row) {
        for (int col = x; col < x + width; ++col) {
            g.plotPixel(col, row, c);
        }
    }
}

void drawFrame(int x, int y, int width, int height, int thickness,
               color c, SDL_Plotter& g) {
    drawRectangle(x, y, width, thickness, c, g);                      //top
    drawRectangle(x, y + height - thickness, width, thickness, c, g); //bottom
    drawRectangle(x, y, thickness, height, c, g);                     //left
    drawRectangle(x + width - thickness, y, thickness, height, c, g); //right
}

void drawCircle(int centerX, int centerY, int radius, color c,
                SDL_Plotter& g) {
    int x, y;

    for (y = -radius; y <= radius; ++y) {
        for (x = -radius; x <= radius; ++x) {
            if (x*x + y*y <= radius*radius) {
                g.plotPixel(centerX + x, centerY + y, c);
            }
        }
    }
}

//Which side of the line from (ax,ay) to (bx,by) the point (px,py) is on
static int sideOfLine(int ax, int ay, int bx, int by, int px, int py) {
    return (bx - ax) * (py - ay) - (by - ay) * (px - ax);
}

void drawTriangle(int x1, int y1, int x2, int y2, int x3, int y3,
                  color c, SDL_Plotter& g) {
    int minX = min(x1, min(x2, x3));
    int maxX = max(x1, max(x2, x3));
    int minY = min(y1, min(y2, y3));
    int maxY = max(y1, max(y2, y3));
    int side1, side2, side3;
    bool hasNegative, hasPositive;

    //A pixel is inside if it is on the same side of all three edges
    for (int y = minY; y <= maxY; ++y) {
        for (int x = minX; x <= maxX; ++x) {
            side1 = sideOfLine(x1, y1, x2, y2, x, y);
            side2 = sideOfLine(x2, y2, x3, y3, x, y);
            side3 = sideOfLine(x3, y3, x1, y1, x, y);
            hasNegative = side1 < 0 || side2 < 0 || side3 < 0;
            hasPositive = side1 > 0 || side2 > 0 || side3 > 0;
            if (!(hasNegative && hasPositive)) {
                g.plotPixel(x, y, c);
            }
        }
    }
}

void drawToken(int centerX, int centerY, color c, SDL_Plotter& g) {
    //Lighter version of the token color for the ring
    color ring(min(255, static_cast<int>(c.R) + 110),
               min(255, static_cast<int>(c.G) + 110),
               min(255, static_cast<int>(c.B) + 110));

    drawCircle(centerX, centerY, TOKEN_RADIUS + 4, ring, g);
    drawCircle(centerX, centerY, TOKEN_RADIUS + 1, c, g);
    drawCircle(centerX - 3, centerY - 3, 2, EYE_WHITE, g);
}

void drawText(const string& text, int x, int y, int scale, color c,
              SDL_Plotter& g) {
    int cursorX = x;
    char letter;
    size_t index;

    for (size_t i = 0; i < text.size(); ++i) {
        letter = static_cast<char>(toupper(static_cast<unsigned char>(text[i])));
        index = FONT_CHARS.find(letter);

        //Characters not in the font (like spaces) are left blank
        if (index != string::npos) {
            for (int row = 0; row < GLYPH_ROWS; ++row) {
                for (int col = 0; col < GLYPH_COLS; ++col) {
                    if (FONT_GLYPHS[index][row][col] == '1') {
                        drawRectangle(cursorX + col * scale, y + row * scale,
                                      scale, scale, c, g);
                    }
                }
            }
        }
        cursorX += (GLYPH_COLS + 1) * scale;
    }
}

int textWidth(const string& text, int scale) {
    int width = 0;

    if (!text.empty()) {
        width = static_cast<int>(text.size()) * (GLYPH_COLS + 1) * scale - scale;
    }
    return width;
}

void drawCenteredText(const string& text, int y, int scale, color c,
                      SDL_Plotter& g) {
    drawText(text, (WINDOW_WIDTH - textWidth(text, scale)) / 2, y, scale, c, g);
}

string numberToText(int number) {
    ostringstream out;
    out << number;
    return out.str();
}
