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

Image* bg[2];
Image* bird[3];
Image* ground[100];
Image* pipes[100];
Image* restart;
Image* score;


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
        gametime++;

        sprite.GetTime(gametime);
        sprite.BirdAnim();

        // Print background
        PrintSky(bg_anim);
        PrintGround(gametime);
        

        sprite.UI();

        if (bg_anim == 0)
            bg_anim = 480;

        sceDisplayWaitVblankStart();
        flipScreen();
    }

    sceKernelSleepThread();
    return 0;
}
