#ifndef LOADIMAGE_H_
#define LOADIMAGE_H_

#include "graphics.h"
#include <stdio.h>

Image* bg;
Image* bird;
Image* ground;
Image* pipe;
Image* restart;
Image* score;

void LoadImage()
{
    char buffer[10][200];
    sprintf(buffer[0], "img\\background.png");
    sprintf(buffer[1], "img\\bird.png");
    sprintf(buffer[2], "img\\ground.png");
    sprintf(buffer[3], "img\\pipe.png");
    sprintf(buffer[4], "img\\restart.png");
    sprintf(buffer[5], "img\\score.png");

    bg = loadImage(buffer[0]);
    bird = loadImage(buffer[1]);
    ground = loadImage(buffer[2]);
    pipe = loadImage(buffer[3]);
    restart = loadImage(buffer[4]);
    score = loadImage(buffer[5]);
}

#endif