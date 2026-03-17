#include <stdio.h>
#include "MacUILib.h"


// PREPROCESSOR CONSTANTS DEFINITION HERE
#define ROWS 10
#define COLUMNS 20


// GLOBAL VARIABLES

int exitFlag;
char input;

struct objPos
{
    int x;
    int y;
    char symbol;
};
struct objPos pos;

enum FSMMode {LEFT, RIGHT, UP, DOWN};   //4 members in enumeration to define the 4 possible directions 
enum FSMMode dir;

enum game_speed {VERY_SLOW, SLOW, MODERATE, FAST, VERY_FAST}; //5 members in enum to define 5 increasing speeds. Included for organization and readability
enum game_speed speed;

// FUNCTION PROTOTYPING DEFINITION HERE

void Initialize(void);
void GetInput(void);
void RunLogic(void);
void DrawScreen(void);
void LoopDelay(void);
void CleanUp(void);

// MAIN PROGRAM LOOP

int main(void)
{

    Initialize();

    while(!exitFlag)  
    {
        GetInput();

        RunLogic();

        DrawScreen();

        LoopDelay();
    }

    CleanUp();

}


// INITIALIZATION ROUTINE

void Initialize(void)
{
    MacUILib_init();
    MacUILib_clearScreen();

    input = 0; // NULL
    exitFlag = 0;  // not exiting
    pos.x = 10; //set initial x and y position to middle of board
    pos.y = 5;
    pos.symbol = '@';
    dir = LEFT; //set initial movement direction and speed
    speed = MODERATE;
}



// INPUT PROCESSING ROUTINE

void GetInput(void)
{
    if (MacUILib_hasChar() == 1)
    {
        input = MacUILib_getChar();
    }
}


// PROGRAM LOGIC ROUTINE

void RunLogic(void)
{

    if(input != 0)  // if not null character
    {
        switch(input)
        {                      
            case 'A':
            case 'a':
            default: //if an error occurs, set the default movement of the symbol to the left
                if (dir == UP || dir == DOWN) //ensure only 90 degree turns are permitted
                {
                    dir = LEFT;
                }
                break;
            case 'D':
            case 'd':
                if (dir == UP || dir == DOWN)
                    {
                        dir = RIGHT;
                    }
                break; 
            case 'W':
            case 'w':
                if (dir == LEFT || dir == RIGHT)
                    {
                        dir = UP;
                    }
                break;
            case 'S':
            case 's':
                if (dir == LEFT || dir == RIGHT)
                    {
                        dir = DOWN;
                    }
                break;
            case '1':
                speed = VERY_SLOW;
                break;
            case '2':
                speed = SLOW;
                break;
            case '3':
                speed = MODERATE;
                break;
            case '4':
                speed = FAST;
                break;
            case '5':
                speed = VERY_FAST;
                break;
            case 32: //if spacebar pressed exit program
                exitFlag = 1;
                break; //not necessary but included for consistency
        }

       input = 0;

    }


    switch(dir) //depending on the current direction, change the x or y coordinate of the symbol
    {
        case LEFT:
        default:
            pos.x--;
            break;
        case RIGHT:
            pos.x++;
            break;
        case UP:
            pos.y--;
            break;
        case DOWN:
            pos.y++;
            break;
    }

    if (pos.x < 1) //if the x position becomes 0, wraparound to the other side of the board by setting x = 18
    {
        pos.x = (COLUMNS - 2);
    }
    else if (pos.x > 18)
    {
        pos.x = 1;
    }
    if (pos.y < 1)
    {
        pos.y = (ROWS - 2);
    }
    else if (pos.y > 8) //if y position becomes greater than 8, wraparound to the top of the board by setting y = 1
    {
        pos.y = 1;
    }   

}



// SCREEN DRAWING ROUTINE

void DrawScreen(void)
{

    int i, j;

    MacUILib_clearScreen(); //clear the screen before drawing each updated frame

    printf("Control direction using keys: 'A' for left, 'D' for right, 'W' for up, and 'S' for down.\n"); //provide user instructions for direction
    printf("Control speed of '%c' by pressing keys 1 to 5 that increases speed from slow to fast, respectively. Starting speed is 3 (moderate).\n\n", pos.symbol); //provide user instructions for speed
    
    switch (speed) //provide the user with the current speed
    {
        case VERY_SLOW:
            printf("Key pressed is 1. Current speed is very slow.");
            break;
        case SLOW:
            printf("Key pressed is 2. Current speed is slow.");
            break;
        case MODERATE:
        default:
            printf("Key pressed is 3. Current speed is moderate.");
            break;
        case FAST:
            printf("Key pressed is 4. Current speed is fast.");
            break;
        case VERY_FAST:
            printf("Key pressed is 5. Current speed is very fast.");
            break;
    }
    printf("\n\n");

    for (i = 0; i < ROWS; i++)
    {

        for (j = 0; j < COLUMNS; j++)
        {
            if (j == 0 || j == (COLUMNS - 1) || i == 0 || i == (ROWS - 1)) //print the '#' symbol when i = 0 or i = 9 and j = 0 or j = 19 to establish the static frame
            {
                printf("#");
            }
            else if (i == pos.y && j == pos.x)
            {
                printf("%c", pos.symbol);
            }
            else
            {
                printf(" ");
            }
        }
        printf("\n");
    }
}


// PROGRAM LOOOP DELAYER ROUTINE

void LoopDelay(void)
{
    int delay[] = {200000, 75000, 50000, 20000, 5000}; //create an array containing the 5 different movement speeds
    MacUILib_Delay(delay[speed]); //index using speed (since an enumeration provides int values starting from 0 for the members sequentially) to access the speed
}


// PROGRAM CLEANUP ROUTINE

void CleanUp(void)
{
    MacUILib_uninit();
}