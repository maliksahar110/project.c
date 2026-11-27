#include<stdio.h>
#include<stdlib.h>
#include<conio.h>
#include<time.h>
#include <windows.h>
int height=30,width=50, x, y, fruitx, fruity, flag, gameover, score;
int tailx[100],taily[100];
int piece;
void makelogic()
{
    int prevx, prevy, prev2x, prev2y;
    prevx=tailx[0];
    prevy=taily[0];
    tailx[0]=x;
    taily[0]=y;
    for (int i = 1; i < piece; i++)
    {
        prev2x=tailx[i];
        prev2y=taily[i];
        tailx[i]=prevx;
        taily[i]=prevy;
        prevx=prev2x;
        prevy=prev2y;
    }
    
    switch(flag)
    {
        case 1:
        {
            x--;
            break;
        }
        case 2:
        {
            x++;
            break;
        }
        case 3:
        {
            y--;
            break;
        }
        case 4:
        {
            y++;
            break;
        }
    }
    if(x==0 || x==height || y==0 || y==width)
    {
        gameover = 1;
    }
    for (int i = 0; i < piece; i++)
    {
        if (x == tailx[i] && y == taily[i])
        {
            gameover = 1;
        } 
    }
    if(x==fruitx && y==fruity)
    {
        score += 20;
        piece++;
        piece++;

        label3  :
        fruitx = rand()% height;
        if(fruitx == 0)
        goto label3;
        // do
        // {
        //     fruitx = rand()% height;
        // } while (fruitx == 0);
        

        label4 :
        fruity = rand()% width;
        if(fruity == 0)
        goto label4;
        // do
        // {
        //     fruity = rand()% width;
        // } while (fruity == 0);
        
    }
}
void input ()
{
    if (kbhit())
    {
        switch(getch())
        {
            case 'w' :
            {
                flag =  1;
                break;
            }
            case 's':
            {
                flag =  2;
                break;
            }
            case 'a':
            {
                flag =  3;
                break;
            }
            case 'd':
            {
                flag =  4;
                break;
            }
        }
    }
}
void setup()
{
    x = height /2;
    y = width /2;
    // label1  :
    // fruitx = rand()%height;
    // if(fruitx == 0)
    // goto label1;

    do
    {
        fruitx = rand()%height;
    } while (fruitx == 0);

    // label2 :
    // fruity = rand()%width;
    // if(fruity == 0)
    // goto label2;

    do
    {
        fruity = rand()%width;
    } while (fruity == 0);
    
    gameover=0;
    score=0;
    piece=0;

}
void gotoxy(int x, int y)
{
    COORD c;
    c.X = x;
    c.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}
void draw()
{
    gotoxy(0, 0);
    printf("\n \n");
    printf("\tSnake Game");
    printf("\t\t  Score = %d\t\n",score);
    int i,j,k, ch;
    for ( i = 0; i <= height; i++)
    {
        for ( j = 0; j <= width; j++)
        {
        if (i == 0 || i == height || j == 0 || j == width)
        {
           printf("*"); 
        }
        else 
        {
            if (i == x && j == y)
            {
                printf("0");
            }
            else if ( i == fruitx && j == fruity)
            {
                printf("@");
            }
            else
            {
                ch=0;
                for (k = 0; k < piece; k++)
                {
                    if (i == tailx[k] && j == taily[k])
                    {
                        printf("o");
                        ch=1;
                    } 
                }
                
                if(ch == 0)
                printf(" ");
            }
            }
        }
    printf("\n");
    }
}
void hideCursor()
{
    CONSOLE_CURSOR_INFO cursor;

    cursor.dwSize = 100;
    cursor.bVisible = FALSE;

    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursor);
}
int main()
{
    
    srand(time(NULL));
    hideCursor();
    setup();
    

    while(gameover != 1)
    {
        input();
        draw();
        makelogic();
    }

    printf("\n\t  ----------GAME OVER-----------\n");
    printf("   -------------MADE BY SAHAIR----------\n");

    for (int i = 0; i < 50; i++)
    {
        printf("|");
    }
    
    return 0;
}