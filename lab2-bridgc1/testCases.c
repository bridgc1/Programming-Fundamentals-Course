#include <stdlib.h>
#include <stdio.h>

#include "Questions.h"
    
int successCount;
int passCount;

int totalTestCases, totalAssertions;

int assert_equal_int(int, int);
int assert_equal_char(char, char);
int assert_equal_double(double, double, double);
void tearDown(int result);
    
    
//=========Question 1==================================
void TestQ1_add() {

    printf("\n=== TestQ1_add() ===\n");
	int result = 1; // true;
	
	int i;
	int n = 5;
	double input1[5] = {3.60, 4.78, 6.00, 10.00, 0.01};
	double input2[5] = {1.50, 2.00, 3.30, 9.90, 1.00};
	double actual[5];
	double expected [5] = {5.10, 6.78, 9.30, 19.90, 1.01};

	add_vectors(input1,input2,actual,n);
	
	for (i=0; i<n; i++)
		result &= assert_equal_double(expected[i], actual[i],0.009);		

    tearDown(result);		
}
    
void TestQ1_scalar_prod() {

    printf("\n=== TestQ1_scalar_prod() ===\n");
	int result = 1; // true;

	int n = 5;
	double input1[5] = {3.60, 4.78, 6.00, 10.00, 0.01};
	double input2[5] = {1.50, 2.00, 3.30, 9.90, 1.00};
	double expected=133.770 ;
	double actual = scalar_prod(input1,input2,n);

	result &= assert_equal_double(expected, actual,0.009);

	tearDown(result);
}

void TestQ1_norm() {

    printf("\n=== TestQ1_norm() ===\n");
	int result = 1; // true;

	int n = 5;
	double input1[5] = {3.60, 4.78, 6.00, 10.00, 0.01};
	double expected=13.108 ;
    double actual = norm2(input1,n);

	result &= assert_equal_double(expected, actual,0.009);

	tearDown(result);
}

void TestQ1_add_Custom1() {

    printf("\n=== TestQ1_add_Custom1() ===\n");
	int result = 1;

	int i;
	int n = 4;
	double input1[4] = {1.00, 3.98, 4.92, 38.19};
	double input2[4] = {1.38, 0.18, 0.17, 4.16};
	double actual[4];
	double expected [4] = {2.38, 4.16, 5.09, 42.35};

	add_vectors(input1,input2,actual,n);
	
	for (i=0; i<n; i++)
		result &= assert_equal_double(expected[i], actual[i],0.009);

    tearDown(result);		
}
void TestQ1_add_Custom2() {

    printf("\n=== TestQ1_add_Custom2() ===\n");
	int result = 1;

	int i;
	int n = 6;
	double input1[6] = {2.00, 4.00, 3.00, 5.00, 8.00, 1.00};
	double input2[6] = {0.03, 0.05, 0.25, 0.93, 0.02, 0.48};
	double actual[6];
	double expected [6] = {2.03, 4.05, 3.25, 5.93, 8.02, 1.48};

	add_vectors(input1,input2,actual,n);
	
	for (i=0; i<n; i++)
		result &= assert_equal_double(expected[i], actual[i],0.009);

    tearDown(result);		
}
void TestQ1_add_Custom3() {

    printf("\n=== TestQ1_add_Custom3() ===\n");
	int result = 1;

	int i;
	int n = 5;
	double input1[5] = {25.01, 39.04, 28.05, 18.15, 52.04};
	double input2[5] = {5.18, 4.96, 5.17, 9.79, 1.92};
	double actual[5];
	double expected [5] = {30.19, 44.00, 33.22, 27.94, 53.96};

	add_vectors(input1,input2,actual,n);
	
	for (i=0; i<n; i++)
		result &= assert_equal_double(expected[i], actual[i],0.009);


    tearDown(result);		
}
    
void TestQ1_scalar_prod_Custom1() {

    printf("\n=== TestQ1_scalar_prod_Custom1() ===\n");
	int result = 1; 

	int n = 4;
	double input1[4] = {1.00, 3.98, 4.92, 38.19};
	double input2[4] = {1.38, 0.18, 0.17, 4.16};
	double expected = 161.8032;
	double actual = scalar_prod(input1,input2,n);

	result &= assert_equal_double(expected, actual,0.009);

	tearDown(result);
}
void TestQ1_scalar_prod_Custom2() {

    printf("\n=== TestQ1_scalar_prod_Custom2() ===\n");
	int result = 1; 

	int n = 6;
	double input1[6] = {2.00, 4.00, 3.00, 5.00, 8.00, 1.00};
	double input2[6] = {0.03, 0.05, 0.25, 0.93, 0.02, 0.48};
	double expected = 6.30;
	double actual = scalar_prod(input1,input2,n);

	result &= assert_equal_double(expected, actual,0.009);

	tearDown(result);
}
void TestQ1_scalar_prod_Custom3() {

    printf("\n=== TestQ1_scalar_prod_Custom3() ===\n");
	int result = 1; 

	int n = 5;
	double input1[5] = {25.01, 39.04, 28.05, 18.15, 52.04};
	double input2[5] = {5.18, 4.96, 5.17, 9.79, 1.92};
	double expected = 745.814;
	double actual = scalar_prod(input1,input2,n);

	result &= assert_equal_double(expected, actual,0.009);

	tearDown(result);
}

void TestQ1_norm_Custom1() {

    printf("\n=== TestQ1_norm_Custom1() ===\n");
	int result = 1; 

	int n = 6;
	double input1[6] = {3.21, 9.92, 6.92, 6.84, 8.17, 5.96};
	double expected = 17.483;
    double actual = norm2(input1,n);

	result &= assert_equal_double(expected, actual,0.009);

	tearDown(result);
}
void TestQ1_norm_Custom2() {

    printf("\n=== TestQ1_norm_Custom2() ===\n");
	int result = 1; 

	int n = 5;
	double input1[5] = {4.82, 3.85, 2.28, 5.18, 0.56};
	double expected = 8.390;
    double actual = norm2(input1,n);

	result &= assert_equal_double(expected, actual,0.009);

	tearDown(result);
}
void TestQ1_norm_Custom3() {

    printf("\n=== TestQ1_norm_Custom3() ===\n");
	int result = 1; 

	int n = 7;
	double input1[7] = {3.20, 5.15, 6.27, 47.81, 42.14, 13.84, 6.14};
	double expected = 66.082;
    double actual = norm2(input1,n);

	result &= assert_equal_double(expected, actual,0.009);	

	tearDown(result);
}

//===========================================================
//=================Question 2================================  

void TestQ2() {

    printf("\n=== TestQ2() ===\n");
	int result = 1; // true;

	int n = 3;
	int input[3][3] = {{1, 2, 3},{ 5, 8, 9},{ 0, 3, 5}};
	int expected[9]= {1, 2, 5, 3, 8, 0, 9, 3, 5};
	int actual[9];
	diag_scan(input,actual);

	int i;
	for (i=0; i<n*n; i++)
        result &= assert_equal_int(expected[i], actual[i]);

	tearDown(result);
}

void TestQ2_Custom1() {

    printf("\n=== TestQ2_Custom1() ===\n");
	int result = 1; 

	int n = 3;
	int input[3][3] = {{1,2,3},{4,5,6},{7,8,9}};
	int expected[9]= {1, 2, 4, 3, 5, 7, 6, 8, 9};
	int actual[9];
	diag_scan(input,actual);

	int i;
	for (i=0; i<n*n; i++)
        result &= assert_equal_int(expected[i], actual[i]);

	tearDown(result);
}
void TestQ2_Custom2() {

    printf("\n=== TestQ2_Custom2() ===\n");
	int result = 1; 

	int n = 3;
	int input[3][3] = {{4, 8, 5},{1, 16, 3},{6, 11, 15}};
	int expected[9]= {4, 8, 1, 5, 16, 6, 3, 11, 15};
	int actual[9];
	diag_scan(input,actual);

	int i;
	for (i=0; i<n*n; i++)
        result &= assert_equal_int(expected[i], actual[i]);

	tearDown(result);
}
void TestQ2_Custom3() {

    printf("\n=== TestQ2_Custom3() ===\n");
	int result = 1; 

	int n = 3;
	int input[3][3] = {{14, 25, 1},{26, 31, 14},{52, 15, 7}};
	int expected[9]= {14, 25, 26, 1, 31, 52, 14, 15, 7};
	int actual[9];
	diag_scan(input,actual);

	int i;
	for (i=0; i<n*n; i++)
        result &= assert_equal_int(expected[i], actual[i]);

	tearDown(result);
}


    
//===========================================================
//=================Question 3================================   
void TestQ3_1() {

    printf("\n=== TestQ3_1() ===\n");
	int result = 1; // true;

	int n=8;
	int input[]={0,0,23,0,-7,0,0,48};
	struct Q3Struct actual[8] = {0};
	struct Q3Struct expected[8] = {{23, 2}, {-7, 4}, {48, 7}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}};
	efficient(input,actual,n);
    
	int i;
	for (i=0; i<n; i++){
        result &= assert_equal_int(expected[i].val, actual[i].val);
		result &= assert_equal_int(expected[i].pos, actual[i].pos);
	}

	tearDown(result);
}

void TestQ3_zeros() {

    printf("\n=== TestQ3_zeros() ===\n");
	int result = 1; // true;

	int n=8;
	int input[]={0,0,0,0,0,0,0,0};
	struct Q3Struct actual[8] = {0};
	struct Q3Struct expected[8] = {0};
	efficient(input,actual,n);
    
	int i;
	for (i=0; i<n; i++){
		result &= assert_equal_int(expected[i].val, actual[i].val);
		result &= assert_equal_int(expected[i].pos, actual[i].pos);
	}

	tearDown(result);
}

void TestQ3_combined() {

    printf("\n=== TestQ3_combined() ===\n");
	int result = 1; // true;

	int n=8;
	int input[]={0,0,23,0,-7,0,0,48};
	struct Q3Struct int_result[8] = {0};
	int expected[8] = {0,0,23,0,-7,0,0,48};
	int actual[8] = {0};
	efficient(input,int_result,n);
	reconstruct(actual, 8, int_result, 3);

	int i;
	for (i=0; i<n; i++){
		result &= assert_equal_int(expected[i], actual[i]);
	}

	tearDown(result);
}

void TestQ3_combined_Custom1() {

    printf("\n=== TestQ3_combined_Custom1() ===\n");
	int result = 1; 

	int n=10;
	int input[]={4,18,-46,0,1,9,0,-14,0,-24};
	struct Q3Struct int_result[10] = {0};
	int expected[10] = {4,18,-46,0,1,9,0,-14,0,-24};
	int actual[10] = {0};
	efficient(input,int_result,n);
	reconstruct(actual, 10, int_result, 7);

	int i;
	for (i=0; i<n; i++){
		result &= assert_equal_int(expected[i], actual[i]);
	}	

	tearDown(result);
}
void TestQ3_combined_Custom2() {

    printf("\n=== TestQ3_combined_Custom2() ===\n");
	int result = 1; 

	int n=6;
	int input[]={0,-1,0,-2,0,-3};
	struct Q3Struct int_result[10] = {0};
	int expected[6] = {0,-1,0,-2,0,-3};
	int actual[6] = {0};
	efficient(input,int_result,n);
	reconstruct(actual, 6, int_result, 3);

	int i;
	for (i=0; i<n; i++){
		result &= assert_equal_int(expected[i], actual[i]);
	}	

	tearDown(result);
}
    

//===========================================================
//=================Question 4================================   
void TestQ4_BubbleSort_1() 
{
    printf("\n=== TestQ4_BubbleSort_1() ===\n");
	int result = 1; // true;

	int n=6;
	struct Q4Struct input[]={{10, 'c'}, {2, 'B'}, {-5, 'k'}, {12, 'z'}, {77, 'a'}, {-42, '?'}};	
	struct Q4Struct expected[]={{-42, '?'}, {-5, 'k'}, {2, 'B'}, {10, 'c'}, {12, 'z'}, {77, 'a'}};		
	
	sortDatabyBubble(input, n);
	
	int i;
	for (i=0; i<n; i++)
	{
		result &= assert_equal_int(expected[i].intData, input[i].intData);
		result &= assert_equal_char(expected[i].charData, input[i].charData);
	}

	tearDown(result);
}

void TestQ4_BubbleSort_2() 
{
    printf("\n=== TestQ4_BubbleSort_2() ===\n");
	int result = 1; // true;

	int n=8;
	struct Q4Struct input[]={{-23, '='}, {78, ' '}, {11, 'Y'}, {-2, '0'}, {41, '+'}, {0, 'm'}, {55, 'T'}, {-9, 'o'}};	
	struct Q4Struct expected[]={{-23, '='}, {-9, 'o'}, {-2, '0'}, {0, 'm'}, {11, 'Y'}, {41, '+'}, {55, 'T'}, {78, ' '}};		
	
	sortDatabyBubble(input, n);
	
	int i;
	for (i=0; i<n; i++)
	{
		result &= assert_equal_int(expected[i].intData, input[i].intData);
		result &= assert_equal_char(expected[i].charData, input[i].charData);
	}

	tearDown(result);
}

void TestQ4_BubbleSort_Custom() 
{
    printf("\n=== TestQ4_BubbleSort_Custom() ===\n");
	int result = 1;

	int n=7;
	struct Q4Struct input[]={{17, 'N'}, {98, '!'}, {-53, 'C'}, {59, 'G'}, {0, 'D'}, {-27, 'O'}, {4, 'I'}};	
	struct Q4Struct expected[]={{-53, 'C'}, {-27, 'O'}, {0, 'D'}, {4, 'I'}, {17, 'N'}, {59, 'G'}, {98, '!'}};		
	
	sortDatabyBubble(input, n);
	
	int i;
	for (i=0; i<n; i++)
	{
		result &= assert_equal_int(expected[i].intData, input[i].intData);
		result &= assert_equal_char(expected[i].charData, input[i].charData);
	}

	tearDown(result);
}

void TestQ4_SelectionSort_1() 
{
    printf("\n=== TestQ4_SelectionSort_1() ===\n");
	int result = 1; // true;

	int n=6;
	struct Q4Struct input[]={{10, 'c'}, {2, 'B'}, {-5, 'k'}, {12, 'z'}, {77, 'a'}, {-42, '?'}};	
	struct Q4Struct expected[]={{-42, '?'}, {-5, 'k'}, {2, 'B'}, {10, 'c'}, {12, 'z'}, {77, 'a'}};		
	
	sortDatabySelection(input, n);
	
	int i;
	for (i=0; i<n; i++)
	{
		result &= assert_equal_int(expected[i].intData, input[i].intData);
		result &= assert_equal_char(expected[i].charData, input[i].charData);
	}

	tearDown(result);
}

void TestQ4_SelectionSort_2() 
{
	printf("\n=== TestQ4_SelectionSort_2() ===\n");
	int result = 1; // true;
	
	int n=8;
	struct Q4Struct input[]={{-23, '='}, {78, ' '}, {11, 'Y'}, {-2, '0'}, {41, '+'}, {0, 'm'}, {55, 'T'}, {-9, 'o'}};	
	struct Q4Struct expected[]={{-23, '='}, {-9, 'o'}, {-2, '0'}, {0, 'm'}, {11, 'Y'}, {41, '+'}, {55, 'T'}, {78, ' '}};			
	
	sortDatabySelection(input, n);
	
	int i;
	for (i=0; i<n; i++)
	{
		result &= assert_equal_int(expected[i].intData, input[i].intData);
		result &= assert_equal_char(expected[i].charData, input[i].charData);
	}

	tearDown(result);
}

void TestQ4_SelectionSort_Custom() 
{
    printf("\n=== TestQ4_SelectionSort_Custom() ===\n");
	int result = 1;

	int n=7;
	struct Q4Struct input[]={{17, 'N'}, {98, '!'}, {-53, 'C'}, {59, 'G'}, {0, 'D'}, {-27, 'O'}, {4, 'I'}};	
	struct Q4Struct expected[]={{-53, 'C'}, {-27, 'O'}, {0, 'D'}, {4, 'I'}, {17, 'N'}, {59, 'G'}, {98, '!'}};		
	
	sortDatabyBubble(input, n);
	
	int i;
	for (i=0; i<n; i++)
	{
		result &= assert_equal_int(expected[i].intData, input[i].intData);
		result &= assert_equal_char(expected[i].charData, input[i].charData);
	}	

	tearDown(result);
}



//===========================================================
	int runAllTests(int argc, char const *argv[]) {
		
		TestQ1_add();
		TestQ1_scalar_prod();
		TestQ1_norm();

		TestQ1_add_Custom1();
		TestQ1_add_Custom2();
		TestQ1_add_Custom3();
		TestQ1_scalar_prod_Custom1();
		TestQ1_scalar_prod_Custom2();
		TestQ1_scalar_prod_Custom3();
		TestQ1_norm_Custom1();
		TestQ1_norm_Custom2();
		TestQ1_norm_Custom3();

		TestQ2();
		TestQ2_Custom1();
		TestQ2_Custom2();
		TestQ2_Custom3();

		TestQ3_1();
		TestQ3_zeros();
		TestQ3_combined();
		TestQ3_combined_Custom1();
		TestQ3_combined_Custom2();

		TestQ4_BubbleSort_1();
		TestQ4_BubbleSort_2();
		TestQ4_BubbleSort_Custom();
		TestQ4_SelectionSort_1();
		TestQ4_SelectionSort_2();
		TestQ4_SelectionSort_Custom();

		return (successCount == totalAssertions);
	}

int main(int argc, char const *argv[]) {
  		
	successCount = 0;
	passCount = 0;
    totalAssertions = 0;
    totalTestCases = 0;
    
	int successCode = runAllTests(argc, argv);

    printf("\n=== Lab Test Report ===");
	if(successCode)	printf("\nPassed All Tests\n"); 
	else			printf("\nFailed Tests, Check Failure\n");

	printf("Test Case Score (Graded): %d / %d\n", passCount, totalTestCases);
    printf("Total Assertion Score (For Reference): %d / %d\n\n", successCount, totalAssertions);

	return successCode? EXIT_SUCCESS : EXIT_FAILURE;
}
    
int assert_equal_int(int a, int b)
{
	int result = (a == b);
	if(result)	
		successCount++;
	else
	{
		printf("\t\t[ASSERTION] Expected: %d, but Actual: %d \n", a, b);	
	}

    totalAssertions++;
	return result;
}

int assert_equal_char(char a, char b)
{
	int result = (a == b);
	if(result)	
		successCount++;
	else
	{
		printf("\t\t[ASSERTION] Expected: %c, but Actual: %c \n", a, b);	
	}

    totalAssertions++;
	return result;
}


int assert_equal_double(double a, double b, double tolRange)
{
	int result = ((a <= (b + tolRange)) && (a >= (b - tolRange)));
	if(result)	
		successCount++;
	else
	{
		printf("\t\t[ASSERTION] Expected: %f, but Actual: %f \n", a, b);	
	}

    totalAssertions++;
	return result;
}

void tearDown(int result)
{
    totalTestCases++;
    
    if(result) 
    {
        passCount++;
        printf("Passed\n");
    }
    else
    {
        printf("!!! FAILED !!!\n");
    }
} 
    
