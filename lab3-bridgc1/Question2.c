#include <stdio.h>
#include <stdlib.h>
#include "Questions.h"




char **read_words(const char *input_filename, int *nPtr){
	
    char **word_list;
    int i,j;        

    // Step 1:  Open file "input_filename" in ASCII read mode
    FILE* myfile = fopen(input_filename, "r");
    if (myfile == NULL)
    {
        printf("File cannot be opened.");
    }

    // Step 2:  Read the first line of the text file as an integer into nPtr
    //          This is the number of valid lines in the text file containing words to be sorted
    fscanf(myfile, "%d", nPtr);

    // Step 3:  Allocate an array of nPtr number of char pointer under word_list
    word_list = (char**)malloc((*nPtr)*sizeof(char*));
    

    // Step 4:  Allocate an array of characters for each word under word_list; 
    //          Read each line from the input file and save it in the allocated array.  
    for (i = 0; i < *nPtr; i++)
    {
        char buffer[12]; //choose buffer of size 12 since words in file don't exceed this size
        fscanf(myfile, "%s", buffer);
        word_list[i] = (char*)calloc((my_strlen(buffer)),sizeof(char)); // account for length of word plus null terminator
        for (j = 0; j < my_strlen(buffer); j++)
        {
            word_list[i][j] = buffer[j];
        }
    }

    // Step 5:  Close the file handle
    fclose(myfile);

    return word_list;

    delete_wordlist(word_list, *nPtr);

}

void swap(char **str1, char **str2)
{    
    char* temp = *str1;
    *str1 = *str2;
    *str2 = temp;
}

void delete_wordlist(char **word_list, int size)
{
    int i;
    for (i = 0; i < size; i++)
    {
        if (word_list[i] != NULL)
        {
            free(word_list[i]);
        }
    }
    
    free(word_list);
}

void sort_words_Bubble(char **words, int size)
{   
    int i, inOrder;
    int flag = 1;

    while (flag)
    {
        flag = 0;
        for (i = 0; i < size-1; i++)
        {
            inOrder = my_strcmpOrder(words[i], words[i+1]);
            if (inOrder == 1)
            {
                swap(&words[i], &words[i+1]);
                flag = 1;
            }
        }
    }    
}



void sort_words_Selection(char **words, int size){

    int i, j;    
    int min, minIndex;
    
    for(i = 0; i < size; i++)
    {
        minIndex = i;

        for(j = i + 1; j < size; j++) 
        {
            if(my_strcmpOrder(words[minIndex], words[j]) == 1)
            {
                minIndex = j;
            }                        
        }
       
        if(minIndex != i)
        {
            swap(&words[i], &words[minIndex]); //essentially will swap content at [i] with [i] (no effect)
        }

    }
    
}