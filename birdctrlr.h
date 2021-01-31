#ifndef BIRDCTRLR_H_
#define BIRDCTRLR_H_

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

class ClsBird
{
private:
    int anim = 0;
    int bird_x = 183;
    int bird_y = 104;
    int bird_t = 0;
    float g = -0.25;
    int jumpForce = 5;

public:
    int flyTime = 0;
    bool isStart = false;
    bool isFlying = false;
    bool isUI = true;
    bool isWaiting = false;
    bool isJumping = false;

    void UI();
    void BirdAnim();
    void StartGame();
    void Flying();
    void GetTime(int t);
    void Jump();
    bool CollisionD(int x, int y, int w, int h);
    void Initialization();
};

#endif