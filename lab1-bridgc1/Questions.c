#include "Questions.h"

int Q1_for(int num){
	int sum = 0, i;
	
	for (i = 1; i <= 1000; i++)
	{
		if (i % num == 0) //check if there is any remainder
		{
			sum += i; //increase the sum by a factor of i
		}
	}
	// here, we return the calcualted sum:
	return sum;
}
int Q1_while(int num){
	int sum = 0;
	int i = 1;

	while (i <= 1000)
	{
		if (i % num == 0)
		{
			sum += i;
		}
		i++;
	}
	
	return sum;
}
int Q1_dowhile(int num){
	int sum = 0, i = 1;
	
	do 
	{
		if (i % num == 0)
		{
			sum += i;
		}
		i++;
	} while (i <= 1000);
	
	// here, we return the calcualted sum:
	return sum;
}
//===============================================================================================
int Q2_FPN(float Q2_input, float Q2_threshold){
	
	int result;
	// Determine which range does Q2_input fall into.  Keep in mind the floating point number range.
	// Assign the correct output to the result.

	if (Q2_input >= -2*Q2_threshold && Q2_input < -1*Q2_threshold) //compare the input value to the modified range dependent on the threshold input
	{
		result = 0;
	}
	else if (Q2_input >= -1*Q2_threshold && Q2_input < 0)
	{
		result = 1;
	}
	else if (Q2_input >= 0 && Q2_input < 1*Q2_threshold)
	{
		result = 2;
	}
	else if (Q2_input >= 1*Q2_threshold && Q2_input <= 2*Q2_threshold)
	{
		result = 3;
	}
	else
	{
		result = -999; //default return value if input doesn't fall in any of the above ranges
	}

	// Finally, return the result.
	return result;
}
//===============================================================================================
int Q3(int Q3_input, int perfect[]){
	
	int i, num, sum, counts = 0; //initialization

	for (num = 1; num <= Q3_input; num++) //set forloop to check all numbers > 1 and less than the input number
	{
		sum = 0; //reset the sum to 0 as each number up to the input number is checked
		for (i = 1; i <= num/2; i++) //divide Q3_input by 2 to reduce run time; has to be <= to ensure case num=2 is valid
		{
			if (num % i == 0) //use modulus to check if value i is a factor of num
			{
				sum += i;
			}
		}
		if (sum == num)
		{
			perfect[counts] = num; //append perfect numbers to the array
			counts++; //increase the counts to ensure each perfect number is appended to a new location
		}
	}
	
		/*
		*perfect is an array that you need to add into it any perfect number you find
		*which means at the end of this function, the perfect[] array should hold all the found perfect numbers in the range
		*you do not need to return perfect because as stated in lectures arrays are already passed by reference. so, modifying them will 
		*autmoatically reflect in the main calling function.
		*/

	   return counts;

}
//===============================================================================================
int Q4_Bubble(int array[], int size){
	
	// This variable tracks the number of passes done on the array to sort the array.
	int tries, i, large_num, swap, passes = 0;

	for (tries = 0; tries < (size-1); tries++)
	{
		swap = 0;
		for (i = 0; i < size - 1; i++)
		{
			if (array[i] > array[i+1])
			{
				large_num = array[i]; //save array[i] to a variable so that it does not disappear
				array[i] = array[i+1]; //set the lower-value element at the higher position to the preceding position
				array[i+1] = large_num; //set
				swap = 1; //flag the bubble sort attempt if any swapping occured
			}
		}
		passes++;
		if (swap == 0)
		{
			break; //break the loop and stop the bubble sort if no more swapping occurs, meaning the array is in ascending order
		}
	}
	
	// Pseudocode
	// 	1. Given an array and its size, visit every single element in the array up to size-2 (i.e. up to the second last element, omit the last element)
	//  2. For every visited element (current element), check its subsequent element (next element).  
	//     If the next element is smaller, swap the current element and the next element. 
	//  3. Continue until reaching size-2 element.  This is considered One Pass => increment pass count by one.
	//  4. Repeat 1-3 until encountering a pass in which no swapping was done.
	//   -> Sorting Completed.

	// Finally, return the number of passes used to complete the Bubble Sort
	return passes;	
}