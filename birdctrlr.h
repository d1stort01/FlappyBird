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
	int g = 1;
	int flytime = 0;
public:
    bool isStart = false;
    bool isFlying = false;
    bool isUI = true;

    void UI();
    void BirdAnim();
    void StartGame();
    void Flying();
    void GetTime(int t);
};

#endif