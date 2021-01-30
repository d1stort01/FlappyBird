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
#include "pipectrlr.h"

#define print blitAlphaImageToScreen

extern Image *pipe_top[100];
extern Image *pipe_bottom[100];

void ClsPipe::GetXY(int x, int y)
{
    top_x = bottom_x = x;
    top_y = y - distance / 2 - 272;
    bottom_y = y + distance / 2;
}
void ClsPipe::Update()
{
    top_x -= 2;
    bottom_x -= 2;
}

void ClsPipe::PrintPipe(int t, int b)
{
    print(0, 0, 56, 272, pipe_top[t], top_x, top_y);
    print(0, 0, 56, 272, pipe_bottom[b], bottom_x, bottom_y);
}