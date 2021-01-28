#include <pspdisplay.h>
#include <pspctrl.h>
#include <pspkernel.h>
#include <pspdebug.h>
#include <pspgu.h>
#include <pspgum.h>
#include <stdio.h>
#include <png.h>
#include <math.h>
#include "graphics.h"
#include "framebuffer.h"

#include "birdctrlr.h"

#define print blitAlphaImageToScreen

extern Image* bird[3];

void ClsBird::UI()
{
    bird_y = 104 + 5 * sin(0.12*bird_t);
    print(0, 0, 34, 24, bird[anim], bird_x, bird_y);
}

void ClsBird::BirdAnim()
{
    if (bird_t % 10 == 0)
        anim++;
    anim %= 3;
}

void ClsBird::StartGame()
{
    if (bird_x > 92)
    {
        bird_y = 104 + 5 * sin(0.12*bird_t);
        bird_x -= 3;
    }
    else
    {
        isFlying = true;
        isStart = false;
    }
}

void ClsBird::Flying()
{
    bird_y -= flytime * flytime*g;
    if (bird_y > 272)
        isFlying = false;
    flytime++;
}

void ClsBird::GetTime(int t)
{
    bird_t = t;
}