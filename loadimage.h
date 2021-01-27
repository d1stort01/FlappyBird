#ifndef LOADIMAGE_H_
#define LOADIMAGE_H_

#include <stdio.h>
#include <png.h>
#include "graphics.h"

Image* bg[2];
Image* bird[3];
Image* ground;
Image* pipes[100];
Image* restart;
Image* score;

void LoadImage()
{
    char buffer[10][200];
    sprintf(buffer[10], "img\\background.png");
    bg[0] = loadImage(buffer[10]);
    sprintf(buffer[11], "img\\background.png");
    bg[1] = loadImage(buffer[11]);

    sprintf(buffer[1], "img\\ground.png");
    ground = loadImage(buffer[1]);
    sprintf(buffer[2], "img\\restart.png");
    restart = loadImage(buffer[2]);
    sprintf(buffer[3], "img\\score.png");
    score = loadImage(buffer[3]);

    char birdbf[3][200];
    for (int i = 0; i < 3; i++)
    {
        sprintf(birdbf[i], "img\\bird_%d.png", i + 1);
        bird[i] = loadImage(birdbf[i]);
    }


    char pipebf[100][200];
    for (int i = 0; i < 100; i++)
    {
        sprintf(pipebf[i], "img\\pipe.png");
        pipes[i] = loadImage(pipebf[i]);
    }

}


#endif