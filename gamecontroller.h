#ifndef GAMECONTROLLER_H_
#define GAMECONTROLLER_H_

#include <pspdisplay.h>
#include <pspctrl.h>
#include <pspkernel.h>
#include <pspdebug.h>
#include <pspgu.h>
#include <pspgum.h>
#include <png.h>
#include "framebuffer.h"
#include "graphics.h"
#include "number.h"
#include "callback.h"
#include "spritedino.h"

#define print blitAlphaImageToScreen

// PSP Key constants
const int SQUARE = 1;
const int TRIANGLE = 2;
const int CIRCLE = 3;
const int CROSS = 4;
const int UP = 5;
const int DOWN = 6;
const int LEFT = 7;
const int RIGHT = 8;
const int START = 9;
const int SELECT = 10;
const int LTRIGGER = 11;
const int RTRIGGER = 12;

float game_speed = 7;

// Game Controller
class GameControl
{
private:
    // Score
    static int hi_score;
    static int score;

    // Type of Ground
    int ground_type = 0;
    int ground_type1 = 0;
    int ground_type2 = 0;
    int ground_type3 = 0;

    // Ground position
    int ground_x = 0;
    int ground_y = 215;

    // Game running time
    int time = 0;

    // Images
    Image *background;
    Image *ground[5];
    static Image *game_over;
    static Image *retry;
    Image *H;
    Image *I;
    Image *scoreback;

    // Get key information
    static SceCtrlData Key;

    //cloud
    Image *icloud[50];

public:
    void ReadKey();
    // Game over
    static void GameOver();

    // cloud
    void CreateCloud();
    void PrintCloud();
    void LoadCloud();

    void LoadObstacle();   // Load obstacle images
    void LoadBackGround(); // Load background images

    void PrintBackGround(); // Print background
    void ScreenPrint();     // Print PSP screen

    int GetTime(); // Return game running time
    int GetX();    // Return X position

    // Running the game
    void RunGame();

    // Key judgment
    static int KeyDetection();

    // Managing obstacles
    void PrintObstacle();  // Print obstacles
    void CreateObstacle(); // Create obstacles and destroy obstacles

    // Print score
    void PrintScore();
};
SceCtrlData GameControl::Key;
Image *GameControl::game_over;
Image *GameControl::retry;
int GameControl::hi_score = 0;
int GameControl::score = 0;

#endif
