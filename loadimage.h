#ifndef LOADIMAGE_H_
#define LOADIMAGE_H_

#include <stdio.h>
#include <png.h>
#include "graphics.h"

Image* bg;
Image* bird[3];
Image* ground;
Image* pipes[100];
Image* restart;
Image* score;

void LoadImage()
{
    char buffer[10][200];
    char birdbf[3][200];
    char pipebf[100][200];
    sprintf(buffer[0], "img\\background.png");

    for (int i = 1; i <= 3; i++)
        sprintf(birdbf[i - 1], "img\\bird%s.png", i);

    sprintf(buffer[2], "img\\ground.png");
    for (int i = 0; i < 100; i++)

        sprintf(pipebf[3], "img\\pipe.png");
    sprintf(buffer[4], "img\\restart.png");
    sprintf(buffer[5], "img\\score.png");

    bg = loadImage(buffer[0]);
    for (int i = 0; i < 3; i++)
        bird[i] = loadImage(birdbf[i]);

    ground = loadImage(buffer[2]);
    for (int i = 0; i < 100; i++)
        pipes[i] = loadImage(pipebf[i]);

    restart = loadImage(buffer[4]);
    score = loadImage(buffer[5]);
}

#endif