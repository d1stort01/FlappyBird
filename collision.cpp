#include "collision.h"

bool CollDete(int ax, int ay, int aw, int ah, int bx, int by, int bw, int bh)
{
    if (ax < bx + bw &&
        ax + aw > bx &&
        ay < by + bh &&
        ah + ay > by)
        return true;
    else
        return false;
}