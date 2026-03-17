#include <stdio.h>
#include <stdlib.h>

#include "Questions.h"

void diag_scan(int mat [][N3], int arr [])
{
    int i, j, k; //j is vertical direction, k is horizontal direction
    int m = 0;

    for (i = 0; i < N3; i++)
    {
        j = 0;
        k = i;

        while (k >= 0 && j < N3)
        {
            arr[m] = mat[j][k];
            m++;
            j++;
            k--;
        }
    }

    for (i = 1; i < N3; i++)
    {
        j = i;
        k = N3-1;

        while (k >= 0 && j < N3)
        {
            arr[m] = mat[j][k];
            m++;
            j++;
            k--;
        }
    }
}