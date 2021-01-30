#ifndef PIPECTRLR_H_
#define PIPECTRLR_H_

#include <stdio.h>

class ClsPipe
{
private:
    int pt = 0;
    int distance = 80;
public:
    int top_x;
    int top_y;
    int bottom_x;
    int bottom_y;
    void GetXY(int x, int y);
    void Update();
    void PrintPipe(int t, int b);
};

#endif