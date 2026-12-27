#ifndef DISPLAY_H
#define DISPLAY_H

#include <TFT_eSPI.h>

// Level, score and lives on the built-in screen of the TTGO T-Display.
// The screen pins are set by the build flags in platformio.ini.

#define LEVEL_X 45
#define SCORE_X 165
#define LABEL_Y 18
#define VALUE_Y 65
#define HEARTS_Y 113
#define HEART_SPACING 25   // 9 hearts, the most lives you can set, fit on the screen

TFT_eSPI tft = TFT_eSPI();

// What is on the screen now, -1 means it still has to be drawn
static int shownLevel = -1;
static int shownScore = -1;
static int shownLives = -1;
static int shownMaxLives = -1;
static bool infoShown = false;

void draw_labels() {
    tft.setTextPadding(0);
    tft.setTextColor(TFT_GREEN, TFT_BLACK);
    tft.drawString("LEVEL", LEVEL_X, LABEL_Y, 4);
    tft.setTextColor(TFT_CYAN, TFT_BLACK);
    tft.drawString("SCORE", SCORE_X, LABEL_Y, 4);
    tft.setTextColor(TFT_WHITE, TFT_BLACK);
}

void display_init() {
    pinMode(TFT_BL, OUTPUT);
    digitalWrite(TFT_BL, HIGH);

    tft.init();
    tft.setRotation(3);  // landscape, 1 = rotated 180 degrees
    tft.fillScreen(TFT_BLACK);
    tft.setTextDatum(MC_DATUM);
    draw_labels();
}

void draw_heart(int x, int y) {
    tft.fillCircle(x - 5, y - 4, 5, TFT_RED);
    tft.fillCircle(x + 5, y - 4, 5, TFT_RED);
    tft.fillTriangle(x - 10, y - 2, x + 10, y - 2, x, y + 10, TFT_RED);
}

// How to play, shown instead of the game information. Can be called every frame
void display_info() {
    if (infoShown) return;
    infoShown = true;

    tft.fillScreen(TFT_BLACK);
    tft.setTextPadding(0);
    tft.setTextColor(TFT_WHITE, TFT_BLACK);

    // center the first line together with its heart
    const char* text = "Be gentle";
    int textW = tft.textWidth(text, 4);
    int left = (tft.width() - (textW + 32)) / 2;
    tft.drawString(text, left + textW / 2, 25, 4);
    draw_heart(left + textW + 21, 25);

    tft.drawString("rotate: move", tft.width() / 2, 67, 4);
    tft.drawString("press: fire", tft.width() / 2, 109, 4);
}

// Only draws a value when it has changed, so it can be called every frame
void display_update(int level, int score, int lives, int maxLives) {
    if (infoShown) {
        infoShown = false;
        tft.fillScreen(TFT_BLACK);
        draw_labels();
        shownLevel = shownScore = shownLives = shownMaxLives = -1;
    }

    if (level != shownLevel) {
        tft.setTextPadding(80);   // clears the previous number
        tft.drawNumber(level, LEVEL_X, VALUE_Y, 7);
        shownLevel = level;
    }
    if (score != shownScore) {
        tft.setTextPadding(140);
        tft.drawNumber(score, SCORE_X, VALUE_Y, 7);
        shownScore = score;
    }
    if (lives != shownLives || maxLives != shownMaxLives) {
        // The row is centered for a full set of lives, so hearts stay in place when one is lost
        int firstX = tft.width() / 2 - (max(lives, maxLives) - 1) * HEART_SPACING / 2;
        tft.fillRect(0, HEARTS_Y - 12, tft.width(), 24, TFT_BLACK);
        for (int i = 0; i < lives; i++) draw_heart(firstX + i * HEART_SPACING, HEARTS_Y);
        shownLives = lives;
        shownMaxLives = maxLives;
    }
}

#endif
