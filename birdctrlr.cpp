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
#include "collision.h"

#define print blitAlphaImageToScreen

extern Image *bird[3];

void ClsBird::UI()
{
    bird_y = 104 + 5 * sin(0.12 * bird_t);
}

void ClsBird::BirdAnim()
{
    if (isFlying)
    {
        if (bird_t % 4 == 0)
            anim++;
    }
    else if (bird_t % 10 == 0)
        anim++;
    anim %= 3;
    print(0, 0, 34, 24, bird[anim], bird_x, bird_y);
}

void ClsBird::StartGame()
{
    if (bird_x > 60)
    {
        bird_y = 104 + 5 * sin(0.12 * bird_t);
        bird_x -= 1;
    }
    else
    {
        isStart = false;
        isWaiting = true;
        isUI = true;
    }
}

void ClsBird::Flying()
{
    bird_y = bird_y - g * flyTime;
    if (bird_y > 272)
        isFlying = false;
    flyTime++;
}

void ClsBird::GetTime(int t)
{
    bird_t = t;
}

void ClsBird::Jump()
{
    float tmp = jumpForce - 2 * flyTime;
    if (tmp <= 0)
    {
        tmp = 0;
        isJumping = false;
        flyTime = 0;
    }
    bird_y -= tmp;
    flyTime++;
}

bool ClsBird::CollisionD(int x, int y, int w, int h)
{
    //print(0, 0, 34, 24, bird[0], x, y);
    //print(0, 0, 34, 24, bird[0], x + w, y + h);
    int bx = bird_x, by = bird_y, bw = 34, bh = 24;
    if (RectColl(x, y, w, h, bx, by, bw, bh))
    {
        if (CircleColl(bx + bw / 2, by + bh / 2, bh / 2, x, y, w, h) || RectColl(bx + 1, by + 5, 16, 7, x, y, w, h))
            return true;
    }
    return false;
}

void ClsBird::Initialization()
{
    flyTime = 0;
    isStart = false;
    isFlying = false;
    isUI = true;
    isWaiting = false;
    isJumping = false;
}