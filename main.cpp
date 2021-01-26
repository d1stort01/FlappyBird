#include <pspdisplay.h>
#include <pspctrl.h>
#include <pspkernel.h>
#include <pspdebug.h>
#include <pspgu.h>
#include <pspgum.h>
#include <stdio.h>
#include <png.h>
#include "graphics.h"

#include "callback.h"
#include "loadimage.h"

using namespace std;

PSP_MODULE_INFO("Chrome Dinosaur", 0, 1, 1);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER | THREAD_ATTR_VFPU);


int main(int argc, char *argv[])
{
    SetupCallbacks();
    initGraphics();
    pspDebugScreenInit();

    sceKernelSleepThread();

    return 0;
}
