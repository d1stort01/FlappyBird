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

#include "callback.h"
#include "loadimage.h"

#define print blitAlphaImageToScreen

using namespace std;

PSP_MODULE_INFO("FlappyBird", 0, 1, 1);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER | THREAD_ATTR_VFPU);


int main(int argc, char *argv[])
{
    SetupCallbacks();
    initGraphics();
    pspDebugScreenInit();

    LoadImage();

    int time = 0;
    int intBird = 0;

    for (float i = 480; i >= 0; i -= 0.5)
    {
        time++;
        if (time % 10 == 0)
            intBird++;
        print(0, 0, 480, 272, bg[0], i, 0);
        print(0, 0, 480, 272, bg[1], i - 480, 0);
        print(0, 0, 34, 24, bird[intBird % 3], 200, 100 + 5 * sin(0.12*time));
        if (i <= 0)
            i = 480;
        sceDisplayWaitVblankStart();
        flipScreen();
    }

    sceKernelSleepThread();
    return 0;
}
