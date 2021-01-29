#include <pspdisplay.h>
#include <pspctrl.h>
#include <pspkernel.h>
#include <pspdebug.h>
#include <pspgu.h>
#include <pspgum.h>
#include <stdio.h>
#include <png.h>
#include "graphics.h"
#include "framebuffer.h"

#include "callback.h"
#include "loadimage.h"
#include "birdctrlr.h"
#include "keyctrlr.h"
#include "backctrlr.h"

#define print blitAlphaImageToScreen

using namespace std;

PSP_MODULE_INFO("FlappyBird", 0, 1, 1);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER | THREAD_ATTR_VFPU);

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

SceCtrlData Key;

Image *bg[2];
Image *bird[3];
Image *ground[100];
Image *pipes[100];
Image *restart;
Image *score;

int main(int argc, char *argv[])
{
    ClsBird sprite;

    SetupCallbacks();
    initGraphics();
    pspDebugScreenInit();

    LoadImage();

    int gametime = 0;

    for (float bg_anim = 480; bg_anim >= 0; bg_anim -= 0.5)
    {
        sceCtrlReadBufferPositive(&Key, 1);

        gametime++;

        sprite.GetTime(gametime);

        // Print background
        PrintSky(bg_anim);
        PrintGround(gametime);

        /*

        if (KeyDetection() == CIRCLE && sprite.isWaiting)
        {
            sprite.isFlying = true;
            sprite.isUI = false;
            sprite.isWaiting = false;
        }

        if (KeyDetection() == CIRCLE && sprite.isUI)
        {
            sprite.isUI = false;  
            sprite.isStart = true;
        }

        if (sprite.isStart)
            sprite.StartGame();
        */
        if (KeyDetection() == CIRCLE && sprite.isUI)
        {
            sprite.isUI = false;
            sprite.isFlying = true;
        }

        if (sprite.isUI)
            sprite.UI();

        if (sprite.isFlying)
        {

            if (sprite.isJumping)
            {
                sprite.Jump();
            }
            else
            {
                sprite.Flying();
            }
            if (KeyDetection() == CIRCLE)
            {
                sprite.flyTime = 0;
                sprite.isJumping = true;
            }
        }

        if (bg_anim == 0)
            bg_anim = 480;

        sprite.BirdAnim();

        sceDisplayWaitVblankStart();
        flipScreen();
    }

    sceKernelSleepThread();
    return 0;
}
