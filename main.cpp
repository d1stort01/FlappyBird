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
#include "global.h"

#define print blitAlphaImageToScreen

using namespace std;

PSP_MODULE_INFO("FlappyBird", 0, 1, 1);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER | THREAD_ATTR_VFPU);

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

        // Print background  
        print(0, 0, 480, 272, bg[0], bg_anim, 0);
        print(0, 0, 480, 272, bg[1], bg_anim - 480, 0);

        //sprite.UI();

        if (bg_anim == 0)
            bg_anim = 480;

        sceDisplayWaitVblankStart();
        flipScreen();
    }

    sceKernelSleepThread();
    return 0;
}
