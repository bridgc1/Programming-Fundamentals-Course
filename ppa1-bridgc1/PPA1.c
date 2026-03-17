#include <stdio.h>
#include "MacUILib.h"


// PREPROCESSOR DIRECTIVE CONSTANTS
// ================================
#define SIZE 24


// GLOBAL VARIABLES
// ================================
int exitFlag;   // Program Exiting Flag, used to determine whether to leave the program loop and shutdown the program
char cmd;
int start;
int toggle;
char contents[SIZE];


// FUNCTION PROTOTYPES
// ================================
void Initialize(void);
void GetInput(void);
void RunLogic(void);
void DrawScreen(void);
void LoopDelay(void);
void CleanUp(void);


// MAIN PROGRAM
// ===============================
int main(void)
{

    // Start-Up
    Initialize();
    // Program Loop
    while(!exitFlag)  
    {
        GetInput();

        RunLogic();

        DrawScreen();

        LoopDelay();
    }

    // Tear-Down
    CleanUp();

    return 0;

}


// INITIALIZATION ROUTINE
// ===============================

void Initialize(void)
{
    MacUILib_init();
    
    exitFlag = 0;
    cmd = 0;
    start = 0;
    toggle = 1;

    contents[0] = '>'; //initialize values of contents[] to display ">><<"
    contents[1] = '>';
    contents[2] = '<';
    contents[3] = '<';

    int i;
    for (i = 0; i < 20; i++) //keep 1 character for null termination
    {
        contents[i+4] = ' '; //fill the rest of contests with whitespace
    }
}


// INPUT COLLECTION ROUTINE - "Observe"
// ===============================

void GetInput(void)
{

    if (MacUILib_hasChar()==1)
    {
        cmd = MacUILib_getChar(); //input detected replaces initialized null value
    }
}

// MAIN LOGIC ROUTINE - "Think"
// ===============================

void RunLogic(void)
{

    static int i = 2; //create a static variable to track the indexing position of new input

    if (cmd == 27)
    {
        exitFlag = 1; //if the ESC key is pressed, set exitFlag to true so the while loop in main terminates
    }
   
    else if (cmd >= 48 && cmd <= 122) //check to ensure the input character is a letter, number, or character using ASCII values
    //I excluded characters of decimal ASCII value from 33 to 47 since I chose value 46 '.' as the toggle command
    {
        while (i < 20 && cmd != 0) //accepts 18 inputs from index position 2 to 19
        {
            contents[i] = cmd; //set the character input to the position after '>>' in contents
            contents[i + 1] = '<'; //set the following '<<' after adding the input to the array
            contents[i + 2] = '<';
            i++; //increment i to ensure the value of i is always increasing so new input is not overwritten
            cmd = 0;
        }
    }
    
    if (cmd == '.') //toggle rolling direction when key '.' is pressed
    {
        toggle *= -1; //set toggle to multiply by -1 each time to differentiate both toggle directions
        cmd = 0;
    }

    if (toggle == -1)
    {
        start--; //decrement the start value
        if (start <= 0) //ensure the start position does not become negative as this may lead to an index out of bounds 
        {
            start = SIZE; //reset the start position to SIZE
        }
    }

    if (toggle == 1)
    {
        start++; //increment the start value to print characters from left to right in DrawScreen()
    }

}


// DRAW ROUTINE - "Act"
// ===============================

void DrawScreen(void)
{
    //initialize SIZE
    int i;

    MacUILib_clearScreen(); //clear the screen before each new frame

    MacUILib_printf("McMaster Marquee Display"); //print the static display
    MacUILib_printf("\n====================\n");

    for (i = 0; i < SIZE; i++) //print each item in contents in a dynamic display
    {
        MacUILib_printf("%c", contents[(start + i) % (SIZE)]); //sum the increment and starting position to provide the illusion of a moving string
        // use the modulus to ensure the index number does not exceed the bounds (ensure wrap-around) with an increasing start value
    }

    MacUILib_printf("\n====================\n");

}



// DELAY ROUTINE - "Wait"
// ===============================

void LoopDelay(void)
{
    MacUILib_Delay(100000); //delay the frame by 0.1 seconds
}



// TEAR-DOWN ROUTINE
// ===============================

void CleanUp(void)
{
    MacUILib_uninit(); //shut down the program and McMaster library
}