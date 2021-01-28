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
#include "backctrlr.h"

#define print blitAlphaImageToScreen

extern Image* bg[2];
extern Image* ground[100];

void PrintSky(int t)
{
    print(0, 0, 480, 272, bg[0], t, 0);
    print(0, 0, 480, 272, bg[1], t - 480, 0);
}

void PrintGround(int t)
{
    int n = 480 - t % 14;
    for (int i = 0; n > -15; i++)
    {
        print(0, 0, 14, 52, ground[i], n, 250);
        n -= 14;
    }

}