#include "gamecontroller.h"

void GameControl::GameOver()
{
    int wait = 0;
    //NumCtler::PrintNumber(0, 4 * unit_num_y, 1);
    dino.DinoDead();
    print(0, 0, 191, 11, game_over, (480 - 191) / 2, (272 - 11) / 2 - 50);
    print(0, 0, 36, 32, retry, (480 - 36) / 2, (272 - 32) / 2 - 10);
    if (score > hi_score)
        hi_score = score;
    score = 0;
    //NumCtler::PrintNumber(0, unit_num_y, ob.size());
    sceDisplayWaitVblankStart();
    flipScreen();

    while (KeyDetection() != CROSS)
    {
        game.ReadKey();
    }
    while (ob.size())
        ob.erase(ob.begin());
    Obstacle first;
    first.CountX();
    ob.push_back(first);
}
void GameControl::LoadObstacle()
{
    char bf[20][200];
    for (int i = 0; i < 11; i++)
    {
        sprintf(bf[i], "obstacles\\ob%d.png", i + 1);
        obstacle[i] = loadImage(bf[i]);
    }
}
void GameControl::PrintBackGround()
{

    print(0, 0, 480, 272, background, 0, 0);
    ground_x -= game_speed;
    if (ground_x < -480)
    {
        ground_type1++;
        ground_x += 480;
    }
    ground_type1 %= 4;
    ground_type2 = (ground_type1 + 1) % 4;
    ground_type3 = (ground_type2 + 1) % 4;
    print(0, 0, 480, 12, ground[ground_type1], ground_x, ground_y);
    print(0, 0, 480, 12, ground[ground_type2], ground_x + 480, ground_y);
    print(0, 0, 480, 12, ground[ground_type3], ground_x + 480 * 2, ground_y);

    /* print(0, 0, 480, 272, background, 0, 0);
    ground_x = (time * ground_speed) % 480 * -1;
    if (ground_x == 0)
        ++ground_type;
    int j = ground_type % 4;
    int i = (j + 1) % 4;
    print(0, 0, 480, 12, ground[j], ground_x, ground_y);
    print(0, 0, 480, 12, ground[i], ground_x + 480, ground_y);
 */
}
void GameControl::LoadBackGround()
{
    char bf[200];
    sprintf(bf, "background\\score_back.png");
    scoreback = loadImage(bf);

    char hi[2][200];
    sprintf(hi[0], "background\\H.png");
    sprintf(hi[1], "background\\I.png");
    H = loadImage(hi[0]);
    I = loadImage(hi[1]);

    char g[2][200];
    sprintf(g[0], "background\\gameover.png");
    sprintf(g[1], "background\\retry.png");
    game_over = loadImage(g[0]);
    retry = loadImage(g[1]);

    char bg[100];
    sprintf(bg, "background\\back.png");
    background = loadImage(bg);

    char grd[5][100];
    for (int i = 0; i < 5; i++)
    {
        sprintf(grd[i], "background\\ground%d.png", i + 1);
        ground[i] = loadImage(grd[i]);
    }
}
void GameControl::ScreenPrint()
{
    sceDisplayWaitVblankStart();
    flipScreen();
}
int GameControl::GetTime()
{
    return time;
}
void GameControl::RunGame()
{
    time++;
    if (time % 10 == 0)
        score++;
}
void GameControl::ReadKey()
{
    sceCtrlReadBufferPositive(&Key, 1);
}
int GameControl::KeyDetection()
{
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
int GameControl::GetX()
{
    return ground_x;
}
void GameControl::PrintObstacle()
{
    for (int i = 0;; i++)
    {
        if (i >= ob.size())
            break;
        if (ob.at(i).ObDestroy())
        {
            ob.erase(ob.begin());
            i--;
            continue;
        }
        ob.at(i).CountX();
        ob.at(i).ObPrint();
    }
}
void GameControl::CreateObstacle()
{
    if (ob.back().JudgeDistance())
    {
        Obstacle tmp;
        for (int i = 0; i < ob.size(); i++)
        {
            if (ob.at(i).GetType() == tmp.GetType())
            {
                tmp.RandType();
                i = 0;
            }
        }
        ob.push_back(tmp);
    }
}
void GameControl::PrintScore()
{
    int x = 315;
    int y = 5;
    print(0, 0, 9, 11, H, x, y);
    x += unit_num_x;
    print(0, 0, 9, 11, I, x, y);

    x += 2 * unit_num_x;
    int num_tmp = hi_score;
    int num[10];
    memset(num, 0, sizeof(num));
    int num_i = 0;
    while (num_tmp >= 10)
    {
        num[num_i] = num_tmp % 10;
        num_tmp /= 10;
        num_i++;
    }
    num[num_i] = num_tmp;
    for (num_i = 4; num_i >= 0; num_i--)
    {
        print(0, 0, 9, 11, NumCtler::numbers[num[num_i]], x, y);
        x += unit_num_x;
    }

    x += unit_num_x;
    num_tmp = score;
    memset(num, 0, sizeof(num));
    num_i = 0;
    while (num_tmp >= 10)
    {
        num[num_i] = num_tmp % 10;
        num_tmp /= 10;
        num_i++;
    }
    num[num_i] = num_tmp;
    for (num_i = 4; num_i >= 0; num_i--)
    {
        print(0, 0, 9, 11, NumCtler::numbers[num[num_i]], x, y);
        x += unit_num_x;
    }

    print(0, 0, 100, 50, scoreback, 315, y);
}
void GameControl::LoadCloud()
{
    char bf[200];
    sprintf(bf, "background\\cloud.png");
    for (int i = 0; i < 50; i++)
    {
        icloud[i] = loadImage(bf);
    }
}
void GameControl::CreateCloud()
{
    int tx, ty;
    tx = rand() % 300 + 200;
    ty = rand() % 150 + 20;
    if (cl.back().cloud_x + tx < 480 + 46)
    {
        Cloud tmp;
        tmp.cloud_x = cl.back().cloud_x + tx;
        tmp.cloud_y = ty;
        cl.push_back(tmp);
    }
}
void GameControl::PrintCloud()
{
    for (int i = 0; i < cl.size(); ++i)
    {
        //cloud speed
        cl.at(i).cloud_x -= cl.at(i).speed;
        if (cl.at(i).cloud_x < -46)
        {
            cl.erase(cl.begin());
            continue;
        }
        print(0, 0, 46, 13, icloud[i], cl.at(i).cloud_x, cl.at(i).cloud_y);
    }
}
