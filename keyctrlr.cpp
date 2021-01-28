#include <pspdisplay.h>
#include <pspctrl.h>
#include <pspkernel.h>
#include <pspdebug.h>
#include <pspgu.h>
#include <pspgum.h>

#include "keyctrlr.h"

extern SceCtrlData Key;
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

int KeyDetection()
{
    sceCtrlReadBufferPositive(&Key, 1);
    if (Key.Buttons != 0)
    {
        if (Key.Buttons & PSP_CTRL_SQUARE)
        {
            return SQUARE;
        }
        if (Key.Buttons & PSP_CTRL_TRIANGLE)
        {
            return TRIANGLE;
        }
        if (Key.Buttons & PSP_CTRL_CIRCLE)
        {
            return CIRCLE;
        }
        if (Key.Buttons & PSP_CTRL_CROSS)
        {
            return CROSS;
        }
        if (Key.Buttons & PSP_CTRL_UP)
        {
            return UP;
        }
        if (Key.Buttons & PSP_CTRL_DOWN)
        {
            return DOWN;
        }
        if (Key.Buttons & PSP_CTRL_LEFT)
        {
            return LEFT;
        }
        if (Key.Buttons & PSP_CTRL_RIGHT)
        {
            return RIGHT;
        }
        if (Key.Buttons & PSP_CTRL_LTRIGGER)
        {
            return LTRIGGER;
        }
        if (Key.Buttons & PSP_CTRL_RTRIGGER)
        {
            return RTRIGGER;
        }
        return 0;
    }
}
