#include "collision.h"
#include <math.h>

bool RectColl(int ax, int ay, int aw, int ah, int bx, int by, int bw, int bh)
{
    if (ax < bx + bw &&
        ax + aw > bx &&
        ay < by + bh &&
        ah + ay > by)
        return true;
    else
        return false;
}

bool CircleColl(int cx, int cy, int r, int rx, int ry, int rw, int rh)
{
    int closestx, closesty;
    if (cx < rx)
        closestx = rx - cx;
    else if (cx > rx + rw)
        closestx = cx - rx - rw;
    else
        closestx = 0;

    if (cy < ry)
        closesty = ry - cy;
    else if (cy > ry + rh)
        closesty = cy - ry - rh;
    else
        closesty = 0;

    float distance = sqrt(pow(closestx, 2) + pow(closesty, 2));

    if (distance < r)
        return true;
    else
        return false;
}