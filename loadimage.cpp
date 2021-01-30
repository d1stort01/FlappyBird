#include <stdio.h>
#include <png.h>
#include "graphics.h"

#include "loadimage.h"

extern Image* bg[2];
extern Image* bird[3];
extern Image* ground[100];
extern Image *pipe_top[100];
extern Image *pipe_bottom[100];
extern Image* restart;
extern Image* score;

void LoadImage()
{
    char buffer[10][200];
    sprintf(buffer[10], "img\\background.png");
    bg[0] = loadImage(buffer[10]);
    sprintf(buffer[11], "img\\background.png");
    bg[1] = loadImage(buffer[11]);

    char birdbf[3][200];
    for (int i = 0; i < 3; i++)
    {
        sprintf(birdbf[i], "img\\bird_%d.png", i + 1);
        bird[i] = loadImage(birdbf[i]);
    }

    char gbf[100][200];
    for (int i = 0; i < 100; i++)
    {
        sprintf(gbf[i], "img\\ground.png");
        ground[i] = loadImage(gbf[i]);
    }

    sprintf(buffer[2], "img\\restart.png");
    restart = loadImage(buffer[2]);
    sprintf(buffer[3], "img\\score.png");
    score = loadImage(buffer[3]);

    char pipetop[100][200],pipebottom[100][200];
    for (int i = 0; i < 100; i++)
    {
        sprintf(pipetop[i], "img\\pipe_top.png");
        pipe_top[i] = loadImage(pipetop[i]);
        sprintf(pipebottom[i], "img\\pipe_bottom.png");
        pipe_bottom[i] = loadImage(pipebottom[i]);
    }

}
