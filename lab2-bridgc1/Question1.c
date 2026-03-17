#include <stdio.h>
#include <stdlib.h>

#include <math.h>
#include "Questions.h"



void add_vectors(double vector1[],double vector2[],double vector3[],int size)
{
    int i;
	for (i = 0; i < size; i++)
	{
		vector3[i] = vector1[i] + vector2[i];
	}
}

double scalar_prod(double vector1[],double vector2[],int size)
{
	int i;
	// this is the variable holding the scalar product of the two vectors
    double prod=0;

	for (i = 0; i <size; i++)
	{
		prod += vector1[i]*vector2[i];
	}
	
	// return the result
    return prod;
}

double norm2(double vector1[], int size)
{
	//this is the variable holding the L2 norm of the passed vector
    double L2;
	
	L2 = sqrt(scalar_prod(vector1, vector1, size));

	//finally, return the L2 norm 
    return L2;
}
