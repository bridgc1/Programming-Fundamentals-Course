#include <stdio.h>
#include <stdlib.h>

#include "Questions.h"


int my_strlen(const char * const str1)
{
	// Returns the length of the string - the number of characters, but IGNORING the terminating NULL character
	int i = 0;
	int num = 0;
	while (*(str1+i) != '\0')
	{
		num++;
		i++;
	}
	return num;
}

int my_strcmp(const char * const str1, const char * const str2)
{
	int k;
	
	int i = my_strlen(str1);
	int j = my_strlen(str2);

	if (i != j)
	{
		return 0;
	}

	for (k = 0; k < i; k++)
	{
		if (str1[k] != str2[k])
		{
			return 0;
		}
	}
	return 1;
}


int my_strcmpOrder(const char * const str1, const char * const str2)
{
	int i, j, max, k;
	
	i = my_strlen(str1);
	j = my_strlen(str2);

	if (i > j)
	{
		max = i;
	}
	else if (i < j)
	{
		max = j;
	}
	else
	{
		max = i; //set maximum number of elements to either i or j
	}
	
	for (k = 0; k < max; k++)
	{
		if (str1[k] > str2[k])
		{
			return 1;
		}
		else if (str1[k] < str2[k])
		{
			return 0;
		}
	}
	return -1;	
}


char *my_strcat(const char * const str1, const char * const str2){

	char *z = NULL;
	
	int i, j, k;
	i = my_strlen(str1);
	j = my_strlen(str2);
 
	z = (char*)malloc((i+j+1)*sizeof(char));
	for (k = 0; k < i; k++)
	{
		z[k] = str1[k];
	}

	for (k = 0; k < j; k++) //reset k = 0 when entering this for loop
	{
		z[k+i] = str2[k]; //set index to k + i to prevent overwriting of previously written values
	}

	z[k + i] = '\0';

	return z;
}