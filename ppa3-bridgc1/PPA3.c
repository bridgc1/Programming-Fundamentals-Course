#include <stdio.h>
#include "MacUILib.h"
#include "myStringLib.h"
#include <stdlib.h>
#include <time.h>


// PREPROCESSOR DIRECTIVE CONSTANTS
// ================================
#define ROWS 10
#define COLUMNS 20
#define LETTERS 5
#define LENGTH 12





// GLOBAL VARIABLES
// ================================

int exitFlag; // Program Exiting Flag

int exitFlag;
char input;

struct objPos
{
    int x;
    int y;
    char symbol;
};
struct objPos pos;

enum FSMMode {LEFT, RIGHT, UP, DOWN, STOP};   //5 members in enumeration to define the 4 possible directions + stop
enum FSMMode dir;

enum game_speed {VERY_SLOW, SLOW, MODERATE, FAST, VERY_FAST}; //5 members in enum to define 5 increasing speeds. Included for organization and readability
enum game_speed speed;


int won; // determines if the player has won the game and to print the winning message
int fail;
int move; //count how many total moves the player has made
int delay[5] = {200000, 75000, 50000, 20000, 5000}; //create an array containing the 5 different movement speeds
const char word[] = "McMaster-ECE";
int word_len;

char *mys_word = NULL;
struct objPos *food_pos = NULL;





// FUNCTION PROTOTYPES
// ================================
// Declare function prototypes here, so that we can organize the function implementation after the main function for code readability.

void Initialize(void);
void GetInput(void);
void RunLogic(void);
void DrawScreen(void);
void LoopDelay(void);
void CleanUp(void);

void GenerateItems(struct objPos list[], const int listSize, const struct objPos *playerPos, const int xRange, const int yRange, const char* str);


// MAIN PROGRAM
// ===============================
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
// ===============================
void Initialize(void)
{
    MacUILib_init();

    MacUILib_clearScreen();

    input = 0; // NULL
    pos.x = 10; //set initial x and y position to middle of board
    pos.y = 5;
    pos.symbol = '@';
    dir = STOP; //set initial movement direction and speed
    speed = MODERATE;
    
    exitFlag = 0;  // 0 - do not exit, non-zero - exit the program
    
    //NEW VARIABLES!!
    won = 0;
    fail = 0;
    word_len = my_strlen(word);

    // allocate memory on heap
    mys_word = (char*)malloc(word_len+1); //account for null terminator by including +1
    food_pos = (struct objPos*)malloc(LETTERS*sizeof(struct objPos));
    
    int i;
    for (i = 0; i < word_len; i++)
    {
        mys_word[i] = '?';
    }
    mys_word[word_len] = '\0';

    // Seed the random integer generation function with current time.
    srand(time(NULL));


    // Generate the initial random items on the game board at the start of the game.
    GenerateItems(food_pos, 5, &pos, COLUMNS-2, ROWS-2, word);
    
}




// INPUT COLLECTION ROUTINE
// ===============================
void GetInput(void)
{
    if (MacUILib_hasChar() == 1)
    {
        input = MacUILib_getChar();
    }
}




// MAIN LOGIC ROUTINE
// ===============================
void RunLogic(void)
{

    if (dir != STOP)
    {
        move++;
    }

    // VERIFY THAT DMA WORKED
    if (mys_word == NULL)
    {
        printf("Failed to allocate memory");
    }
    if (food_pos == NULL)
    {
        printf("Failed to allocate memory");
    }

    //check if collision happened

    if(input != 0)  // if not null character
    {
        switch(input)
        {                      
            case 'A':
            case 'a':
            default: //if an error occurs, set the default movement of the symbol to the left
                if (dir == UP || dir == DOWN || dir == STOP) //ensure only 90 degree turns are permitted
                {
                    dir = LEFT;
                }
                break;
            case 'D':
            case 'd':
                if (dir == UP || dir == DOWN || dir == STOP)
                    {
                        dir = RIGHT;
                    }
                break; 
            case 'W':
            case 'w':
                if (dir == LEFT || dir == RIGHT || dir == STOP)
                    {
                        dir = UP;
                    }
                break;
            case 'S':
            case 's':
                if (dir == LEFT || dir == RIGHT || dir == STOP)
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
                fail = 1;
                break; //not necessary but included for consistency
        }

       input = 0;

    }


    switch(dir) //depending on the current direction, change the x or y coordinate of the symbol
    {
        case LEFT:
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

    int i, j;
    for (i = 0; i < 5; i++)
    {
        if (food_pos[i].x == pos.x && food_pos[i].y == pos.y) //if true, a collision has occurred
        {
            for (j = 0; j < word_len; j++)
            {
                if (food_pos[i].symbol == word[j] && mys_word[j] == '?')
                {
                    mys_word[j] = food_pos[i].symbol;
                }
            }
            GenerateItems(food_pos, 5, &pos, COLUMNS-2, ROWS-2, word);
        }
    }

    if (my_strcmp(mys_word, word) == 1)
    {
        won = 1;
        exitFlag = 1;
    }
    
}



// DRAW ROUTINE
// ===============================
void DrawScreen(void)
{
       
    int i, j, k, food_location;

    MacUILib_clearScreen(); //clear the screen before drawing each updated frame
    

    for (i = 0; i < ROWS; i++)
    {

        for (j = 0; j < COLUMNS; j++)
        {
            food_location = 0;
            for (k = 0; k < LETTERS; k++)
            {
                //printf("%d, %d", food_pos[k].x, food_pos[k].y);
                if (i == food_pos[k].y && j == food_pos[k].x)
                {
                    food_location = 1;
                    break;
                }
            }
            if (j == 0 || j == (COLUMNS - 1) || i == 0 || i == (ROWS - 1)) //print the '#' symbol when i = 0 or i = 9 and j = 0 or j = 19 to establish the static frame
            {
                printf("#");
            }
            else if (food_location == 1)
            {
                printf("%c", food_pos[k].symbol);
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

    const char* direction[5] = {"LEFT", "RIGHT", "UP", "DOWN", "STOPPED"};
    printf("\n\nPlayer Direction: %s", direction[dir]);
    printf("\nCurrent speed is: %.2f s", (double)delay[speed]/1000);

    printf("\n\nMystery String: %s", mys_word);
    printf("\nMove count: %d", move);

    //debugging message
    printf("\n\n===DEBUGGING MESSAGE===\n");
    printf("Current player coordinates: (%d, %d): ", pos.x, pos.y);

   

    int m;
    for (m = 0; m < LETTERS; m++)
    {
            printf("\nFood item %c at position (%d, %d)", food_pos[m].symbol, food_pos[m].x, food_pos[m].y);
    }
    
    if (won == 1)
    {
        printf("\n\n=== End of Game Message ===");
        printf("\nCongratulations, you've won the game!");
    }
    
    if (fail == 1)
    {
        printf("\n\n=== End of Game Message ===");
        printf("\nYou failed the game! I'm not mad, I'm just disappointed.");
        exitFlag = 1;
    }
    
}



// DELAY ROUTINE
// ===============================
void LoopDelay(void)
{
    MacUILib_Delay(delay[speed]); //index using speed (since an enumeration provides int values starting from 0 for the members sequentially) to access the speed
}


// TEAR-DOWN ROUTINE
// ===============================
void CleanUp(void)
{
    free(mys_word);
    free(food_pos);    

    MacUILib_uninit();
}




// The Item Generation Routine
////////////////////////////////////
void GenerateItems(struct objPos list[], const int listSize, const struct objPos *playerPos, const int xRange, const int yRange, const char* str)
{

    int index, used, used_char, j, k, m, ind;
    int i = 0, count = 0;
    int taken[LENGTH]; //replace with word_len

    for (m = 0; m < LENGTH; m++)//initialize all items in taken[] to 0
    {
        taken[m] = 0;
    }


    while (i < listSize && count < listSize)
    {
        do
        {
            used = 0;
            list[i].x = rand() % xRange + 1; // include + 1 to account for border position at x = 0
            list[i].y = rand() % yRange + 1; // include + 1 to account for border position at y = 0

            for (j = 0; j < i; j++) // only need to compare against previous item locations
            {
                if (list[j].x == list[i].x && list[j].y == list[i].y)
                {
                    used = 1; //flag the generated position if it's already used
                    break;
                }
            }
            if (list[i].x == pos.x && list[i].y == pos.y) //check if randomly generated position matches player's position
            {
                used = 1; // flag the generated position if its already used for the player position
            }

        } while (used);
        
        i++;
        
        if (count <= 1)
        {
            do
            {
                index = rand() % my_strlen(str);
                
            } while (taken[index] != 0);
            
            list[count].symbol = str[index]; 
            taken[index] = 1;
        }
        else if (count >= 2) // if first two random items from goal string are allocated to list[], randomize the next 3 from ASCII chars 33 to 126 excluding previously used chars
        {
            do
            {
                used_char = 0;
                index = (rand() % 94) + 33;
                ind = (char)index;
                for (k = 0; k < 5; k++)
                {
                    if (list[k].symbol == ind)
                    {
                        used_char = 1;
                    }
                }

            } while (used_char && (ind == '@' || ind == '9' || ind == '#' || index < 49 || index > 53));
            
            
            list[count].symbol = ind; 
        }
        
        count++;
        
    }

}
