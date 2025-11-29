/* Snake Game :*/
#include <iostream>
#include <conio.h>
#include <windows.h>
#include <cstdlib>
#include <ctime>
#include <string>
using namespace std;

#define RED "\033[31m"
#define BLUE "\033[34m"
#define GREEN "\033[32m"
#define RESET "\033[0m"
string star = string(BLUE) + "*" + string(RESET);
string head = string(GREEN) + "O" + string(RESET);
string tal = string(GREEN) + "o" + string(RESET);
string fruitc = string(RED) + "+" + string(RESET);

string MAP[20][41];
int x, y;
int fruit;
int fruitx;
int fruity;
bool gameOver;
int tail = 1;
int tailx[10];
int taily[10];
int score;

enum eDirecton
{
    STOP = 0,
    UP,
    DOWN,
    RIGHT,
    LEFT,
};
eDirecton dir;

void input()
{
    char ch;
    if (_kbhit())
    {
        ch = _getch();
        switch (ch)
        {
        case 72:
            dir = UP; // Up arrow key
            break;
        case 80:
            dir = DOWN; // Down arrow key
            break;
        case 75:
            dir = LEFT; // Left arrow key
            break;
        case 77:
            dir = RIGHT; // Right arrow key
            break;
        case 113:
            dir = STOP; // 'q' key
            break;
        }
    }
}

void init()
{
    for (int i = 0; i < 20; i++)
    {
        for (int j = 0; j < 41; j++)
        {
            MAP[i][j] = " ";
        }
    }
    for (int i = 0; i < 41; i++)
    {
        if (i % 2 == 0)
        {
            MAP[19][i] = star;
            MAP[0][i] = star;
        }
    }
    for (int i = 0; i < 20; i++)
    {
        MAP[i][40] = star;
        MAP[i][0] = star;
    }
}

void Draw()
{
    system("cls");
    cout << "----------- WELCOME TO SNAKE GAME -----------" << endl;
    init ();
    for (int i = 0; i < 20; i++)
    {
        for (int j = 0; j < 41; j++)
        {
            if (i == x && j == y)
            {
                MAP[i][j]= head;
            }
            else if (fruitx == i && fruity == j && MAP[i][j] != star)
            {
                MAP[i][j]= fruitc;
            }
            else
            {
                for (int h = 0; h < tail; h++)
                {
                    if (i == tailx[h] && j == taily[h])
                    {
                        MAP[i][j]= tal;
                    }
                }
            }
            cout << MAP [i][j];
        }
        cout << endl;
    }
}

void Setup()
{
    dir = RIGHT;
    gameOver = false;
    score = 0;
    x = 9;
    y = 20;
    do
    {
        srand(time(0));
        fruitx = rand() % 20;
        fruity = rand() % 41;
    } while (fruitx == 0 || fruitx == 19 || fruitx == 40 || fruity == 0 || fruitx == x || fruity == y);
}

void updatemap()
{
    tail++;
    score += 10;
    do
    {
        srand(time(0));
        fruitx = rand() % 20;
        fruity = rand() % 41;
    } while (fruitx == 0 || fruitx == 19 || fruitx == 40 || fruity == 0 || MAP[fruitx][fruity] == head || MAP[fruitx][fruity] == tal);

    fruit = 0;
}

void Logic()
{
    int ptailx = tailx[0];
    int ptaily = taily[0];
    int px, py;
    tailx[0] = x, taily[0] = y;
    for (int i = 1; i < tail; i++)
    {
        px = tailx[i];
        py = taily[i];
        tailx[i] = ptailx;
        taily[i] = ptaily;
        ptailx = px;
        ptaily = py;
    }
    if (dir == UP)
    {
        x--;
    }
    else if (dir == RIGHT)
    {
        y++;
    }
    else if (dir == LEFT)
    {
        y--;
    }
    else if (dir == DOWN)
    {
        x++;
    }
    if (dir == STOP)
    {
        STOP;
    }
    for (int i = 0; i < tail; i++)
    {
        if (x == tailx[i] && y == taily[i])
        {
            gameOver = true;
            system("cls");
            cout << "GAME OVER !" << endl
                 << "YOUR SCORE IS : " << score;
        }
    }
    /*
    */
    if (x <= 0 || y <= 0 || x >= 19 || y >= 40)
    {
        gameOver = true;
        system("cls");
        cout << "GAME OVER !" << endl
             << "YOUR SCORE IS : " << score;
    }
    if (x == fruitx && y == fruity)
    {
        updatemap();
    }
    if (score == 1000) {
    cout <<"YOU WON THIS GAME !" <<endl;
    }
    /*
    */
}

int main()
{
    init();
    Setup();
    do
    {
        Draw();
        input();
        Logic();
        Sleep(100);
    } while (gameOver == false && score<1000);

    return 0;
}
