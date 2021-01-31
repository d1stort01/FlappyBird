#ifndef COLLISION_H_
#define COLLISION_H_

#include <stdio.h>
#include <stdbool.h>

bool RectColl(int ax, int ay, int aw, int ah, int bx, int by, int bw, int bh);
bool CircleColl(int cx, int cy, int r, int rx, int ry, int rw, int rh);

#endif