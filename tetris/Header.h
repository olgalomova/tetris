//Tento zdrojovy kod jsem vypracoval zcela samostatne bez cizi pomoci 
//Neokopiroval jsem ani neopsal jsem cizi zdrojove kody
//Nikdo me pri vypracovavani neradil 
//Pokud nektery radek porusuje toto pravidlo je oznacek koment NENI MOJE TVORBA
//Poruseni techto pravidel se povazuje za podvod, ktery lze potrestat VYLOUCENIM ZE STUDIA
//Olga Lomova 38601
#pragma once
#ifndef HEADER_H
#define HEADER_H

#include <iostream>
#include "windows.h"
#include <conio.h>
#include <vector>
#include <math.h>

using namespace std;

const int WIDTH = 10 + 2;
const int HEIGHT = 21 + 1;

const int EMPTY = 0;
const int BORDER = 1;
const int FIGURE = 2;

const int BLOCKS_IN_LINE = 10;

const float PI = 3.1415;

const int SLEEP_MAIN_LOOP = 50;
const int COUNTER_FOR_MOVING = 10;

enum Color
{
    BLACK = 0,
    BLUE = 1,
    GREEN = 2,
    CYAN = 3,
    RED = 4,
    MAGENTA = 5,
    LIGHT_GREY = 7,
    LIGHT_RED = 12,
    YELLOW = 14,
    WHITE = 15
};

void setColor(int background, int text);
void gotoxy(int x, int y);

struct Point
{
    int x;
    int y;
};

class Figure
{
private:
    vector<Point> vec;
    vector<Point> backupVec;
    int counter = 0;
    int kind = 0;

public:
    int getX(int i);
    int getY(int i);
    int getSize();
    void save();
    void undo();
    void push(int x, int y);
    void show();
    void hide();
    void moveDown();
    void moveLeft();
    void moveRight();
    void moveUp();
    bool allowMove();
    void rotateU();
    void rotateS();
    void spawn();
};

class Map
{
private:
    vector<vector<int>> vect;

public:
    void initVect(int width, int height);
    void showField();
    int deleteLines(int width);
    void animDeleteLines(vector<int>& lines);
    bool isCollision(Figure& fig);
    bool isCollision2(Figure& fig);
    void fixed(Figure& fig);
    bool shiftLeftFig(Figure& fig);
    bool shiftRightFig(Figure& fig);
};

class Game
{
private:
    int score = 0;
public:
    Game();
    void gameOver();
    void incScore(int lines);
    void hideCursor();
    void showScore();
    int run();
};

#endif