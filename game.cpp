//============================================================================
// Name        : Abdullah Ilyas
// Author      : Sibt ul Hussain
// Version     :
// Copyright   : (c) Reserved
// Description : Basic 2D game of Centipede...
//============================================================================

#ifndef CENTIPEDE_CPP_
#define CENTIPEDE_CPP_
#include "util.h"
#include <iostream>
#include <string>
#include <cmath>
#include <fstream>
#include <istream>
using namespace std;

// seed the random numbers generator by current time (see the documentation of srand for further help)...

/* Function sets canvas size (drawing area) in pixels...
 *  that is what dimensions (x and y) your game will have
 *  Note that the bottom-left coordinate has value (0,0) and top-right coordinate has value (width-1,height-1)
 * */
void SetCanvasSize(int width, int height)
{
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, width, 0, height, -1, 1); // set the screen size to given width and height.
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}
// brick claas
class brickproperties
{
public:
    int x;
    int y;
    int brickw;
    int brickh;
    ColorNames color;
    bool destroyed;
    int count;

public:
    brickproperties() {}
    brickproperties(int x1, int y1, int w, int h, ColorNames col)
    {
        x = x1;
        y = y1;
        brickw = w;
        brickh = h;
        color = col;
        destroyed = false;
        count = 0;
    }

    void drawBrick()
    {
        if (destroyed == false)
            DrawRectangle(x, y, brickw, brickh, colors[color]);
    }

    bool destroy()
    {
        return destroyed;
    }

    void set_destroy(bool value)
    {
        destroyed = value;
    }

    void increase_count()
    {
        count++;
    }

    int get_count()
    {
        return count;
    }
    ColorNames getcolor()
    {
        return color;
    }
    void setcolor(ColorNames c)
    {
        color = c;
    }
};
struct PowerUp
{
    int x;
    int y;
    ColorNames colorofbrick;
};
class Brick
{
    int row;
    int col;
    brickproperties **arr;
    int score = 0;
    int bar = 30;
    bool active;
    PowerUp powerup[77];
    int numpowerup;
    int level;

public:
    Brick()
    {
        numpowerup = 0;
    }
    Brick(int r, int c, int l)
    {
        level = l;
        row = r;
        col = c;
        arr = new brickproperties *[row];
        for (int i = 0; i < row; i++)
        {
            arr[i] = new brickproperties[col];
        }
        initilaizebrick();
    }

    void initilaizebrick()
    {

        for (int i = 0; i < row; i++)
        {
            delete[] arr[i];
        }
        delete[] arr;

        if (level == 3)
        {

            arr = new brickproperties *[row];
            for (int i = 0; i < row; i++)
            {
                arr[i] = new brickproperties[col];
            }
            recurrsivefucntionforlevel3(0, 0, row, col, arr);
        }

        else if (level == 2)
        {

            arr = new brickproperties *[row];
            for (int i = 0; i < row; i++)
            {
                arr[i] = new brickproperties[col];
            }
            for (int i = 0; i < row; i++)
            {
                for (int j = 0; j < col; j++)
                {

                    if (j >= 0 && j <= 3 && i < 3 || j >= 4 && j <= 7 && i > 3 && i < 7 || j >= 0 && j <= 3 && i > 7 && i < 11 || j >= 4 && j <= 7 && i > 11 && i <= 14)
                    {
                        int x = 0 + j * 92;
                        int y = 750 - i * 30;

                        ColorNames color;
                        switch (rand() % 5)
                        {
                        case 0:
                            color = GREEN;
                            break;
                        case 1:
                            color = DEEP_PINK;
                            break;
                        case 2:
                            color = YELLOW;
                            break;
                        case 3:
                            color = BLUE;
                            break;
                        case 4:
                            color = RED;
                            break;
                        }
                        arr[i][j] = brickproperties(x, y, 92, 30, color);
                    }
                }
            }
        }
        else if (level == 1)
        {
            arr = new brickproperties *[row];
            for (int i = 0; i < row; i++)
            {
                arr[i] = new brickproperties[col];
            }
            for (int i = 0; i < row; i++)
            {
                for (int j = 0; j < col; j++)
                {

                    int x = 0 + j * 92;
                    int y = 750 - i * 30;

                    ColorNames color;
                    switch (rand() % 5)
                    {
                    case 0:
                        color = GREEN;
                        break;
                    case 1:
                        color = DEEP_PINK;
                        break;
                    case 2:
                        color = YELLOW;
                        break;
                    case 3:
                        color = BLUE;
                        break;
                    case 4:
                        color = RED;
                        break;
                    }
                    arr[i][j] = brickproperties(x, y, 92, 30, color);
                }
            }
        }
    }

    void recurrsivefucntionforlevel3(int i, int j, int row, int col, brickproperties **arr)
    {

        if (i >= row)
            return;

        if (j < col)
        {

            if (((i >= 0 && i < 4 && j >= 0 && j < 11) || i == 5 && j == 5 || (i == 6 && (j == 4 || j == 5 || j == 6)) || (i == 7 && (j == 3 || j == 4 || j == 5 || j == 6 || j == 7)) ||
                 (i == 8 && (j == 2 || j == 3 || j == 4 || j == 5 || j == 6 || j == 7 || j == 8)) || (i == 9 && (j == 1 || j == 2 || j == 3 || j == 4 || j == 5 || j == 6 || j == 7 || j == 8 || j == 9)) ||
                 (i == 10 && (j == 0 || j == 1 || j == 2 || j == 3 || j == 4 || j == 5 || j == 6 || j == 7 || j == 8 || j == 9 || j == 10)) || (i == 15 && j == 5) || (i == 14 && (j == 4 || j == 5 || j == 6)) ||
                 (i == 13 && (j == 3 || j == 4 || j == 5 || j == 6 || j == 7)) || (i == 13 && (j == 2 || j == 3 || j == 4 || j == 5 || j == 6 || j == 7 || j == 8)) ||
                 (i == 12 && (j == 1 || j == 2 || j == 3 || j == 4 || j == 5 || j == 6 || j == 7 || j == 8 || j == 9)) || (i == 11 && (j == 0 || j == 1 || j == 2 || j == 3 || j == 4 || j == 5 || j == 6 || j == 7 || j == 8 || j == 9 || j == 10))))
            {
            }
            else
            {

                int x = 0 + j * 92;
                int y = 750 - i * 30;

                ColorNames color;
                switch (rand() % 5)
                {
                case 0:
                    color = BLUE;
                    break;
                case 1:
                    color = DEEP_PINK;
                    break;
                case 2:
                    color = YELLOW;
                    break;
                case 3:
                    color = GREEN;
                    break;
                case 4:
                    color = RED;
                    break;
                }
                arr[i][j] = brickproperties(x, y, 92, 30, color);
            }

            recurrsivefucntionforlevel3(i, j + 1, row, col, arr);
        }
        else
        {

            recurrsivefucntionforlevel3(i + 1, 0, row, col, arr);
        }
    }

    bool brickcollision(int xball, int yball)
    {
        for (int i = 0; i < row; i++)
        {
            for (int j = 0; j < col; j++)
            {
                if (arr[i][j].destroy() == false)
                {
                    if (xball >= arr[i][j].x && xball <= arr[i][j].x + arr[i][j].brickw &&
                        yball >= arr[i][j].y && yball <= arr[i][j].y + arr[i][j].brickh)
                    {
                        arr[i][j].increase_count();
                        if ((arr[i][j].getcolor() == GREEN && arr[i][j].get_count() == 1) ||
                            (arr[i][j].getcolor() == DEEP_PINK && arr[i][j].get_count() == 2) ||
                            (arr[i][j].getcolor() == BLUE && arr[i][j].get_count() == 3) ||
                            (arr[i][j].getcolor() == RED && arr[i][j].get_count() == 3) ||
                            (arr[i][j].getcolor() == YELLOW && arr[i][j].get_count() == 2))
                        {
                            arr[i][j].set_destroy(true);
                            score++;
                            bar = bar + 10;
                            active = true;
                            if (numpowerup < 77)
                            {
                                powerup[numpowerup].x = arr[i][j].x;
                                powerup[numpowerup].y = arr[i][j].y;
                                powerup[numpowerup].colorofbrick = arr[i][j].color;
                                numpowerup++;
                            }
                        }
                        return true;
                    }
                }
            }
        }
        return false;
    }

    int getScore()
    {
        return score;
    }

    bool get_active()
    {
        return active;
    }

    int getBar()
    {
        return bar;
    }
    void set_level(int a)
    {
        level = a;
    }
    void drawBricks()
    {
        for (int i = 0; i < row; i++)
        {
            for (int j = 0; j < col; j++)
            {
                arr[i][j].drawBrick();
            }
        }
    }

    void drawPowerUPS()
    {
        if (active)
        {
            for (int i = 0; i < numpowerup; ++i)
            {
                if (powerup[i].colorofbrick == GREEN)
                {
                    DrawTriangle(powerup[i].x - 35, powerup[i].y,
                                 powerup[i].x + 35, powerup[i].y,
                                 powerup[i].x, powerup[i].y + 50, colors[GREEN]);
                }
                else if (powerup[i].colorofbrick == RED && powerup[i].x != -1 && powerup[i].y != -1)
                {
                    DrawSquare(powerup[i].x, powerup[i].y, 35, colors[RED]);
                }
                else if (powerup[i].colorofbrick == BLUE)
                {
                    DrawRectangle(powerup[i].x, powerup[i].y, 45, 25, colors[BLUE]);
                }
                else if (powerup[i].colorofbrick == YELLOW)
                {
                    DrawCircle(powerup[i].x, powerup[i].y, 20, colors[YELLOW]);
                }
                else if (powerup[i].colorofbrick == DEEP_PINK)
                {
                    DrawCircle(powerup[i].x, powerup[i].y, 20, colors[DEEP_PINK]);
                }
            }
        }
    }

    void updatePowerUPS()
    {
        if (active)
        {
            for (int i = 0; i < numpowerup; ++i)
            {
                powerup[i].y -= 5;
            }
        }
    }

    void set_active(bool he)
    {
        active = he;
    }

    PowerUp *getshapes()
    {
        return powerup;
    }
    void setr(int r)
    {
        row = r;
    }
    void setc(int c)
    {
        col = c;
    }

    ~Brick()
    {
        for (int i = 0; i < row; i++)
        {
            delete[] arr[i];
        }
        delete[] arr;
    }
};

// pedal
class Pedal
{

    int x;
    int y;
    int size = 110;
    ColorNames color;

public:
    Pedal() {}
    Pedal(int x1, int y1)
    {
        x = x1;
        y = y1;
        color = LIME_GREEN;
    }

    void setX(int newX)
    {
        x = newX;
    }

    void drawpedal()
    {
        DrawRoundRect(x, y, size, 25, colors[color], 20);
    }

    int getX()
    {
        return x;
    }
    void set_size(int s)
    {
        size = s;
    }
    void set_color(ColorNames c)
    {
        color = c;
    }

    int get_size()
    {
        return size;
    }
    friend class Level1;
    friend class Level2;
};

// ball
class Ball
{

    int x;
    int y;
    int radius;
    int xspeed;
    int yspeed;
    int lives = 3;
    ColorNames col;
    int balltimer = 0;

public:
    Ball() {}
    Ball(int x1, int y1, int r1, int sx, int sy)
    {
        x = x1;
        y = y1;
        radius = r1;
        xspeed = sx;
        yspeed = sy;
        col = BLUE;
    }

    void drawBall()
    {
        DrawCircle(x, y, radius, colors[col]);
    }

    void moveball(Brick &Brick, Pedal &pedal)
    {

        x = x + xspeed;
        y = y + yspeed;

        if (x <= 0 || x >= 1020)
        {
            xspeed = -xspeed;
        }
        if (y >= 840)
        {
            yspeed = -yspeed;
        }

        if (x <= pedal.getX() + pedal.get_size() && x >= pedal.getX() &&
            y <= 125 && y >= 100)
        {
            yspeed = -yspeed;
            pedal.set_color(col);
        }

        if (Brick.brickcollision(x, y))
        {
            yspeed = -yspeed;
        }

        if (balltimer > 0)
        {
            balltimer--;
            return;
        }
        if (y <= 0)
        {
            lives--;
            x = 400;
            y = 400;
            if (lives == 0)
                exit(0);
        }
        else
        {
            balltimer = 50;
        }
    }
    void moveball2(Brick &Brick, Pedal &pedal, Pedal &pedal1)
    {

        x = x + xspeed;
        y = y + yspeed;

        if (x <= 0 || x >= 1020)
        {
            xspeed = -xspeed;
        }
        if (y >= 840)
        {
            yspeed = -yspeed;
        }

        if (x <= pedal.getX() + pedal.get_size() && x >= pedal.getX() &&
            y <= 125 && y >= 100)
        {
            yspeed = -yspeed;
            pedal.set_color(col);
        }
        if (x <= pedal1.getX() + pedal1.get_size() && x >= pedal1.getX() &&
            y <= 775 && y >= 750)
        {
            yspeed = -yspeed;
            pedal.set_color(col);
        }

        if (Brick.brickcollision(x, y))
        {
            yspeed = -yspeed;
        }

        if (balltimer > 0)
        {
            balltimer--;
            return;
        }
        if (y <= 0)
        {
            lives--;
            x = 400;
            y = 400;
            if (lives == 0)
                exit(0);
        }
        else
        {
            balltimer = 50;
        }
    }
    void setx(int x1)
    {
        x = x1;
    }
    void sety(int y1)
    {
        y = y1;
    }
    void setradius(int r)
    {
        radius = r;
    }
    void setxspeed(int sx)
    {
        xspeed = sx;
    }
    void setyspped(int sy)
    {
        yspeed = sy;
    }
    int getLives()
    {
        return lives;
    }
    ColorNames get_color()
    {
        return col;
    }
    void set_color(ColorNames c)
    {
        col = c;
    }
    friend class Level1;
    friend class Level2;
    friend class level3;
};
// menu
class Menu
{
    bool check;
    int setlevel;

public:
    Menu() { check = true; }
    bool get_menu()
    {
        return check;
    }
    void set_menu(bool c)
    {
        check = c;
    }
    void drawmenu()
    {
        DrawRectangle(0, 0, 1020, 840, colors[BLACK]);
        DrawString(50, 800, "Breakout Game", colors[WHITE]);
        DrawString(400, 450, "LEVEL 1 (press 1)", colors[WHITE]);
        DrawString(400, 400, "LEVEL 2 (press 2) ", colors[WHITE]);
        DrawString(400, 350, "LEVEL 3 (press 3)", colors[WHITE]);
        DrawString(400, 300, "Exit Game  (press ecs)", colors[WHITE]);
    }
};

// level 1
class Level1 : public Brick, public Ball, public Pedal
{

    Ball ball;
    Pedal pedal;
    Brick brick;
    Menu menu;
    Ball extraBalls[2];
    int a = 0;
    int slowtimer = 0;
    int fasttimer = 0;
    int balltimer = 0;
    int level = 1;

public:
    Level1() : ball(300, 150, 15, 7, 7), pedal(300, 100), brick(7, 11, 1)
    {
    }

    void drawobeject()
    {
        brick.drawPowerUPS();
    }

    void drawGame()
    {
        pedal.drawpedal();
        brick.drawBricks();
        ball.drawBall();
        if (a != 3)
        {
            extraBalls[0].drawBall();
            extraBalls[1].drawBall();
        }
    }

    void moveGame()
    {

        if (!menu.get_menu())
        {
            ball.moveball(brick, pedal);
            if (a != 3)
            {
                extraBalls[0].moveball(brick, pedal);
                extraBalls[1].moveball(brick, pedal);
            }

            brick.updatePowerUPS();

            if (brick.get_active())
            {
                bool check = false;

                PowerUp *shapes = brick.getshapes();

                for (int i = 0; i < 77; ++i)
                {
                    if (shapes[i].y <= 125 && shapes[i].y >= 100 && shapes[i].x >= pedal.getX() && shapes[i].x <= pedal.getX() + pedal.get_size())
                    {

                        check = true;
                        // green
                        if (shapes[i].colorofbrick == GREEN)
                        {
                            pedal.set_size(pedal.get_size() + 40);
                        }
                        // pink
                        else if (shapes[i].colorofbrick == DEEP_PINK)
                        {
                            pedal.set_size(pedal.get_size() - 40);
                        }
                        // blue
                        else if (shapes[i].colorofbrick == BLUE)
                        {

                            ball.xspeed /= 2;
                            ball.yspeed /= 2;
                            slowtimer = 300;
                        }
                        // red
                        else if (shapes[i].colorofbrick == RED)
                        {

                            ball.xspeed *= 2;
                            ball.yspeed *= 2;
                            fasttimer = 300;
                        }
                        // yellow
                        else if (shapes[i].colorofbrick == YELLOW)
                        {
                            if (a != 3)
                            {
                                extraBalls[0] = Ball(300, 150, 15, 7, 7);
                                extraBalls[1] = Ball(400, 250, 15, 7, 7);
                                balltimer = 300;
                            }
                        }
                    }
                }

                if (check == true)
                {
                    for (int i = 0; i < 77; ++i)
                    {
                        if (shapes[i].y <= 125 && shapes[i].y >= 100 && shapes[i].x >= pedal.getX() && shapes[i].x <= pedal.getX() + pedal.get_size())
                        {

                            shapes[i].x = -10;
                            shapes[i].y = -10;
                        }
                    }
                }
            }
        }
        if (slowtimer > 0)
        {
            slowtimer--;
            if (slowtimer == 0)
            {
                ball.xspeed *= 2;
                ball.yspeed *= 2;
            }
        }
        if (fasttimer > 0)
        {
            fasttimer--;
            if (fasttimer == 0)
            {
                ball.xspeed /= 2;
                ball.yspeed /= 2;
            }
        }
        if (balltimer > 0)
        {
            balltimer--;
            if (balltimer == 0)
            {
                a = 3;
            }
        }
    }

    void drwaextraballs()
    {
    }

    // GETTER SETTER

    void set_Pedal_x(int x)
    {
        pedal.setX(x);
    }
    void set_color(ColorNames c)
    {
        ball.set_color(c);
    }

    int getScore()
    {
        return brick.getScore();
    }

    int getBar()
    {
        return brick.getBar();
    }
    int getLives()
    {
        return ball.getLives();
    }

    void drawmenu()
    {
        menu.drawmenu();
    }

    void set_menu_check(bool c)
    {
        menu.set_menu(c);
    }

    bool check_menu()
    {
        return menu.get_menu();
    }
    bool getactive()
    {
        return brick.get_active();
    }
    friend class Game;
};
// level 2
class Level2 : public Brick, public Ball, public Pedal
{

    Ball ball;
    Pedal pedal;
    Brick brick;
    Menu menu;
    Ball extraBalls[2];
    int a = 0;
    int slowtimer = 0;
    int fasttimer = 0;
    int balltimer = 0;
    int level = 1;

public:
    Level2() : ball(300, 150, 15, 7, 7), pedal(300, 100), brick(15, 11, 2)
    {
    }

    void drawobeject()
    {
        brick.drawPowerUPS();
    }

    void drawGame()
    {
        pedal.drawpedal();
        brick.drawBricks();
        ball.drawBall();
        if (a != 3)
        {
            extraBalls[0].drawBall();
            extraBalls[1].drawBall();
        }
    }

    void moveGame()
    {

        if (!menu.get_menu())
        {
            ball.moveball(brick, pedal);
            if (a != 3)
            {
                extraBalls[0].moveball(brick, pedal);
                extraBalls[1].moveball(brick, pedal);
            }

            brick.updatePowerUPS();

            if (brick.get_active())
            {
                bool check = false;

                PowerUp *shapes = brick.getshapes();

                for (int i = 0; i < 77; ++i)
                {
                    if (shapes[i].y <= 125 && shapes[i].y >= 100 && shapes[i].x >= pedal.getX() && shapes[i].x <= pedal.getX() + pedal.get_size())
                    {

                        check = true;
                        // green
                        if (shapes[i].colorofbrick == GREEN)
                        {
                            pedal.set_size(pedal.get_size() + 40);
                        }
                        // pink
                        else if (shapes[i].colorofbrick == DEEP_PINK)
                        {
                            pedal.set_size(pedal.get_size() - 40);
                        }
                        // blue
                        else if (shapes[i].colorofbrick == BLUE)
                        {

                            ball.xspeed /= 2;
                            ball.yspeed /= 2;
                            slowtimer = 300;
                        }
                        // red
                        else if (shapes[i].colorofbrick == RED)
                        {

                            ball.xspeed *= 2;
                            ball.yspeed *= 2;
                            fasttimer = 300;
                        }
                        // yellow
                        else if (shapes[i].colorofbrick == YELLOW)
                        {
                            if (a != 3)
                            {
                                extraBalls[0] = Ball(300, 150, 15, 7, 7);
                                extraBalls[1] = Ball(400, 250, 15, 7, 7);
                                balltimer = 300;
                            }
                        }
                    }
                }

                if (check == true)
                {
                    for (int i = 0; i < 77; ++i)
                    {
                        if (shapes[i].y <= 125 && shapes[i].y >= 100 && shapes[i].x >= pedal.getX() && shapes[i].x <= pedal.getX() + pedal.get_size())
                        {

                            shapes[i].x = -10;
                            shapes[i].y = -10;
                        }
                    }
                }
            }
        }
        if (slowtimer > 0)
        {
            slowtimer--;
            if (slowtimer == 0)
            {
                ball.xspeed *= 2;
                ball.yspeed *= 2;
            }
        }
        if (fasttimer > 0)
        {
            fasttimer--;
            if (fasttimer == 0)
            {
                ball.xspeed /= 2;
                ball.yspeed /= 2;
            }
        }
        if (balltimer > 0)
        {
            balltimer--;
            if (balltimer == 0)
            {
                a = 3;
            }
        }
    }

    void drwaextraballs()
    {
    }

    // GETTER SETTER

    void set_Pedal_x(int x)
    {
        pedal.setX(x);
    }
    void set_color(ColorNames c)
    {
        ball.set_color(c);
    }

    int getScore()
    {
        return brick.getScore();
    }

    int getBar()
    {
        return brick.getBar();
    }
    int getLives()
    {
        return ball.getLives();
    }

    void drawmenu()
    {
        menu.drawmenu();
    }

    void set_menu_check(bool c)
    {
        menu.set_menu(c);
    }

    bool check_menu()
    {
        return menu.get_menu();
    }
    bool getactive()
    {
        return brick.get_active();
    }
    friend class Game;
};
// level 3
class level3 : public Brick, public Ball, public Pedal
{

    Ball ball;
    Pedal pedal;
    Pedal pedal1;
    Brick brick;
    Menu menu;
    Ball extraBalls[2];
    int a = 0;
    int slowtimer = 0;
    int fasttimer = 0;
    int balltimer = 0;
    int level = 1;

public:
    level3() : ball(300, 150, 15, 7, 7), pedal(300, 100), brick(18, 11, 3), pedal1(300, 750)
    {
    }

    void drawobeject()
    {
        brick.drawPowerUPS();
    }

    void drawGame()
    {
        pedal.drawpedal();
        pedal1.drawpedal();
        brick.drawBricks();
        ball.drawBall();
        if (a != 3)
        {
            extraBalls[0].drawBall();
            extraBalls[1].drawBall();
        }
    }

    void moveGame()
    {

        if (!menu.get_menu())
        {
            ball.moveball2(brick, pedal, pedal1);
            if (a != 3)
            {
                extraBalls[0].moveball2(brick, pedal, pedal1);
                extraBalls[1].moveball2(brick, pedal, pedal1);
            }

            brick.updatePowerUPS();

            if (brick.get_active())
            {
                bool check = false;

                PowerUp *shapes = brick.getshapes();

                for (int i = 0; i < 77; ++i)
                {
                    if (shapes[i].y <= 125 && shapes[i].y >= 100 && shapes[i].x >= pedal.getX() && shapes[i].x <= pedal.getX() + pedal.get_size())
                    {

                        check = true;
                        // green
                        if (shapes[i].colorofbrick == GREEN)
                        {
                            pedal.set_size(pedal.get_size() + 40);
                        }
                        // pink
                        else if (shapes[i].colorofbrick == DEEP_PINK)
                        {
                            pedal.set_size(pedal.get_size() - 40);
                        }
                        // blue
                        else if (shapes[i].colorofbrick == BLUE)
                        {

                            ball.xspeed /= 2;
                            ball.yspeed /= 2;
                            slowtimer = 300;
                        }
                        // red
                        else if (shapes[i].colorofbrick == RED)
                        {

                            ball.xspeed *= 2;
                            ball.yspeed *= 2;
                            fasttimer = 300;
                        }
                        // yellow
                        else if (shapes[i].colorofbrick == YELLOW)
                        {
                            if (a != 3)
                            {
                                extraBalls[0] = Ball(300, 150, 15, 7, 7);
                                extraBalls[1] = Ball(400, 250, 15, 7, 7);
                                balltimer = 300;
                            }
                        }
                    }
                }

                if (check == true)
                {
                    for (int i = 0; i < 77; ++i)
                    {
                        if (shapes[i].y <= 125 && shapes[i].y >= 100 && shapes[i].x >= pedal.getX() && shapes[i].x <= pedal.getX() + pedal.get_size())
                        {

                            shapes[i].x = -10;
                            shapes[i].y = -10;
                        }
                    }
                }
            }
        }
        if (slowtimer > 0)
        {
            slowtimer--;
            if (slowtimer == 0)
            {
                ball.xspeed *= 2;
                ball.yspeed *= 2;
            }
        }
        if (fasttimer > 0)
        {
            fasttimer--;
            if (fasttimer == 0)
            {
                ball.xspeed /= 2;
                ball.yspeed /= 2;
            }
        }
        if (balltimer > 0)
        {
            balltimer--;
            if (balltimer == 0)
            {
                a = 3;
            }
        }
    }

    void drwaextraballs()
    {
    }

    // GETTER SETTER

    void set_Pedal_x(int x)
    {
        pedal.setX(x);
    }
    void set_Pedal_x_1(int x)
    {
        pedal1.setX(x);
    }
    void set_color(ColorNames c)
    {
        ball.set_color(c);
    }

    int getScore()
    {
        return brick.getScore();
    }

    int getBar()
    {
        return brick.getBar();
    }
    int getLives()
    {
        return ball.getLives();
    }

    void drawmenu()
    {
        menu.drawmenu();
    }

    void set_menu_check(bool c)
    {
        menu.set_menu(c);
    }

    bool check_menu()
    {
        return menu.get_menu();
    }
    bool getactive()
    {
        return brick.get_active();
    }
    int getx()
    {
        return pedal1.getX();
    }
    friend class Game;
};
// game
class Game : public Brick, public Ball, public Pedal
{

    Level1 a;
    Level2 b;
    int level = 1;

public:
    level3 c;
    Game()
    {
    }
    int get_level()
    {
        return level;
    }
    void set_level(int lev)
    {
        level = lev;
    }
    bool check_menu_a()
    {
        a.check_menu();
    }
    bool check_menu_b()
    {
        b.check_menu();
    }
    bool check_menu_c()
    {
        c.check_menu();
    }
    bool set_menu_a(bool c)
    {
        a.set_menu_check(c);
    }
    bool set_menu_b(bool c)
    {
        b.set_menu_check(c);
    }
    bool set_menu_c(bool c1)
    {
        c.set_menu_check(c1);
    }
    bool set_pedal_x_a(int x)
    {
        a.set_Pedal_x(x);
    }
    bool set_pedal_x_b(int x)
    {
        b.set_Pedal_x(x);
    }
    bool set_pedal_x_c(int x)
    {
        c.set_Pedal_x(x);
    }
    bool draw_menu_a()
    {
        a.drawmenu();
    }
    bool draw_menu_b()
    {
        b.drawmenu();
    }
    bool draw_menu_c()
    {
        c.drawmenu();
    }
    bool get_score_a()
    {
        a.getScore();
    }
    bool get_score_b()
    {
        b.getScore();
    }
    bool get_score_c()
    {
        c.getScore();
    }
    bool get_life_a()
    {
        a.getLives();
    }
    bool get_life_b()
    {
        b.getLives();
    }
    bool get_life_c()
    {
        c.getLives();
    }
    //
    bool move_a()
    {
        a.moveGame();
    }
    bool move_b()
    {
        b.moveGame();
    }
    bool move_c()
    {
        c.moveGame();
    }
    //
    bool get_active_a()
    {
        a.getactive();
    }
    bool get_active_b()
    {
        b.getactive();
    }
    bool get_active_c()
    {
        c.getactive();
    }
    //
    bool draw_a()
    {
        a.drawGame();
    }
    bool draw_b()
    {
        b.drawGame();
    }
    bool drwa_c()
    {
        c.drawGame();
    }
    //
    bool drwa_object_a()
    {
        a.drawobeject();
    }
    bool drwa_object_b()
    {
        b.drawobeject();
    }
    bool drwa_object_c()
    {
        c.drawobeject();
    }
    //
    bool get_bar_a()
    {
        a.getBar();
    }
    bool get_bar_b()
    {
        b.getBar();
    }
    bool get_bar_c()
    {
        c.getBar();
    }
};
Game game;

void MousePressedAndMoved(int x, int y)
{
    cout << x << " " << y << endl;
    glutPostRedisplay();
}
void MouseMoved(int x, int y)
{
    if (game.check_menu_a() == false)
        game.set_pedal_x_a(x);

    if (game.check_menu_b() == false)
        game.set_pedal_x_b(x);
    if (game.check_menu_c() == false)
        game.set_pedal_x_c(x);

    glutPostRedisplay();
}

void GameDisplay()
{
    glClearColor(0, 0, 0, 0);
    glClear(GL_COLOR_BUFFER_BIT);
    int highScore = 0;
    ifstream highScoreFileRead("highscore.txt");
    if (highScoreFileRead.is_open())
    {
        highScoreFileRead >> highScore;
        highScoreFileRead.close();
    }
    if (game.get_level() == 1)
    {
        if (game.check_menu_a() == true)
        {
            game.draw_menu_a();
        }
        else
        {

            DrawString(50, 800, "SCORE: " + to_string(game.get_score_a()), colors[MISTY_ROSE]);
            DrawString(200, 800, "Health: " + to_string(game.get_score_a()), colors[MISTY_ROSE]);
            DrawRectangle(300, 800, game.get_bar_a(), 25, colors[RED]);
            DrawString(900, 800, "Lives: " + to_string(game.get_life_a()), colors[RED]);
            DrawString(50, 50, "level 1: ", colors[WHITE]);
            DrawString(50, 100, "i23-2603 ", colors[WHITE]);

            DrawString(50, 150, "High Score: " + to_string(highScore), colors[MISTY_ROSE]);
            int currentScore = game.get_score_a();
            if (currentScore > highScore)
            {
                ofstream highScoreFileWrite("highscore.txt");
                if (highScoreFileWrite.is_open())
                {
                    highScoreFileWrite << currentScore;
                    highScoreFileWrite.close();
                }
            }
            game.draw_a();
            if (game.get_active_a() == true)
            {
                game.drwa_object_a();
            }
        }
    }
    else if (game.get_level() == 2)
    {
        if (game.check_menu_b() == true)
        {
            game.draw_menu_b();
        }
        else
        {

            DrawString(50, 800, "SCORE: " + to_string(game.get_score_b()), colors[MISTY_ROSE]);
            DrawString(200, 800, "Health: " + to_string(game.get_score_b()), colors[MISTY_ROSE]);
            DrawRectangle(300, 800, game.get_bar_b(), 25, colors[RED]);
            DrawString(900, 800, "Lives: " + to_string(game.get_life_b()), colors[RED]);
            DrawString(50, 50, "level 2: ", colors[WHITE]);
            DrawString(50, 100, "i23-2603 ", colors[WHITE]);
            DrawString(50, 150, "High Score: " + to_string(highScore), colors[MISTY_ROSE]);
            int currentScore = game.get_score_a();
            if (currentScore > highScore)
            {
                ofstream highScoreFileWrite("highscore.txt");
                if (highScoreFileWrite.is_open())
                {
                    highScoreFileWrite << currentScore;
                    highScoreFileWrite.close();
                }
            }
            game.draw_b();
            if (game.get_active_b() == true)
            {
                game.drwa_object_b();
            }
        }
    }
    else if (game.get_level() == 3)

    {
        if (game.check_menu_c() == true)
        {
            game.draw_menu_c();
        }
        else
        {

            DrawString(50, 800, "SCORE: " + to_string(game.get_score_c()), colors[MISTY_ROSE]);
            DrawString(200, 800, "Health: " + to_string(game.get_score_c()), colors[MISTY_ROSE]);
            DrawRectangle(300, 800, game.get_bar_c(), 25, colors[RED]);
            DrawString(900, 800, "Lives: " + to_string(game.get_life_c()), colors[RED]);
            DrawString(50, 50, "level 3: ", colors[WHITE]);
            DrawString(50, 100, "i23-2603 ", colors[WHITE]);
            DrawString(50, 150, "High Score: " + to_string(highScore), colors[MISTY_ROSE]);

            int currentScore = game.get_score_a();
            if (currentScore > highScore)
            {
                ofstream highScoreFileWrite("highscore.txt");
                if (highScoreFileWrite.is_open())
                {
                    highScoreFileWrite << currentScore;
                    highScoreFileWrite.close();
                }
            }

            game.drwa_c();
            if (game.get_active_c() == true)
            {
                game.drwa_object_c();
            }
        }
    }
    glutSwapBuffers();
}

void NonPrintableKeys(int key, int x, int y)
{
    switch (key)
    {
    case GLUT_KEY_LEFT:
        // Move the paddle to the left
        game.c.set_Pedal_x_1((game.c.getx() - 20));
        break;
    case GLUT_KEY_RIGHT:
        // Move the paddle to the right
        game.c.set_Pedal_x_1((game.c.getx() + 20));
        break;
    default:

        break;
    }

    glutPostRedisplay(); // Trigger redisplay after key press
}
void PrintableKeys(unsigned char key, int x, int y)
{
    if (key == 27)
    {            // Escape key ASCII
        exit(1); // Exit the program when escape key is pressed
    }
    if (key == 32)
    {
        game.set_menu_a(true);
        game.set_menu_b(true);
        game.set_menu_c(true);
    }
    else if (key == '1')
    {
        game.set_level(1);
        game.set_menu_a(false);
    }

    else if (key == '2')
    {
        game.set_level(2);
        game.set_menu_b(false);
    }

    else if (key == '3')
    {
        game.set_level(3);
        game.set_menu_c(false);
    }

    glutPostRedisplay();
}

void Timer(int m)
{

    if (game.check_menu_a() == false)
    {
        game.move_a();
    }
    if (game.check_menu_b() == false)
    {
        game.move_b();
    }
    if (game.check_menu_c() == false)
    {
        game.move_c();
    }
    glutPostRedisplay();
    glutTimerFunc(1000.0 / 60, Timer, 0);
}

void MouseClicked(int button, int state, int x, int y)
{
    glutPostRedisplay();
}

int main(int argc, char *argv[])
{

    int width = 1020, height = 840; // i have set my window size to be 800 x 600

    InitRandomizer();                             // seed the random number generator...
    glutInit(&argc, argv);                        // initialize the graphics library...
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA); // we will be using color display mode
    glutInitWindowPosition(50, 50);               // set the initial position of our window
    glutInitWindowSize(width, height);            // set the size of our window
    glutCreateWindow("OOP Project");              // set the title of our game window
    SetCanvasSize(width, height);                 // set the number of pixels..

    glutDisplayFunc(GameDisplay);      // tell library which function to call for drawing Canvas.
    glutSpecialFunc(NonPrintableKeys); // tell library which function to call for non-printable ASCII characters
    glutKeyboardFunc(PrintableKeys);   // tell library which function to call for printable ASCII characters
    // This function tells the library to call our Timer function after 1000.0/FPS milliseconds...
    glutTimerFunc(1000.0, Timer, 0);

    glutMouseFunc(MouseClicked);
    glutPassiveMotionFunc(MouseMoved);    // Mouse
    glutMotionFunc(MousePressedAndMoved); // Mouse

    // now handle the control to library and it will call our registered functions when
    // it deems necessary...
    glutMainLoop();
    return 1;
}
#endif /* AsteroidS_CPP_ */
