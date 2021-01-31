#include <pspdisplay.h>
#include <pspctrl.h>
#include <pspkernel.h>
#include <pspdebug.h>
#include <pspgu.h>
#include <pspgum.h>
#include <stdio.h>
#include <png.h>
#include <vector>
#include <time.h>
#include "graphics.h"
#include "framebuffer.h"

#include "callback.h"
#include "loadimage.h"
#include "birdctrlr.h"
#include "keyctrlr.h"
#include "backctrlr.h"
#include "pipectrlr.h"
#include "collision.h"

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

bool isPressDown = false;
SceCtrlData Key;

Image *bg[2];
Image *bird[3];
Image *ground[100];
Image *pipe_top[100];
Image *pipe_bottom[100];
Image *restart;
Image *score;

int main(int argc, char *argv[])
{
    ClsBird sprite;
    vector<ClsPipe> p;

    ClsPipe first;
    first.GetXY(480, rand() % (91) + 80);
    //first.GetXY(480, 80);

    p.push_back(first);

    SetupCallbacks();
    initGraphics();
    pspDebugScreenInit();

    LoadImage();

    int gametime = 0;

    srand(time(NULL));

    for (float bg_anim = 480; bg_anim >= 0; bg_anim -= 0.5)
    {
        sceCtrlReadBufferPositive(&Key, 1);

        gametime += 1;

        sprite.GetTime(gametime);

        // Print background
        PrintSky(bg_anim);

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
            if (KeyDetection() == CIRCLE && !isPressDown)
            {
                isPressDown = true;
                sprite.flyTime = 0;

                sprite.isJumping = true;
            }
            else
            {
                isPressDown = false;
            }

            if (p.back().top_x < 320)
            {
                ClsPipe crt;
                crt.GetXY(480, rand() % (91) + 100);
                //crt.GetXY(480, 100);
                p.push_back(crt);
            }

            if (p.front().top_x < -56)
            {
                p.erase(p.begin());
            }

            for (int i = 0; i < p.size(); i++)
            {
                p.at(i).Update();
                p.at(i).PrintPipe(i, i);
            }
        }
        for (int i = 0; i < p.size(); i++)
        {
            if (i >= 3)
                break;
            if (sprite.CollisionD(p.at(i).top_x, 0, 56, 272 + p.at(i).top_y) ||
                sprite.CollisionD(p.at(i).bottom_x, p.at(i).bottom_y, 56, 272 - p.at(i).bottom_y - 50))
            {
                PrintGround(gametime);
                sprite.BirdAnim();
                sceDisplayWaitVblankStart();
                flipScreen();
                for (int i = 0;;)
                {
                    sceCtrlReadBufferPositive(&Key, 1);
                    if (KeyDetection() == CROSS)
                    {
                        p.clear();
                        sprite.Initialization();
                        sprite.isWaiting = true;

                        break;
                    }
                    i++;
                }
            }
        }

        PrintGround(gametime);
        sprite.BirdAnim();

        if (bg_anim == 0)
            bg_anim = 480;

        sceDisplayWaitVblankStart();
        flipScreen();
    }

    sceKernelSleepThread();
    return 0;
}
