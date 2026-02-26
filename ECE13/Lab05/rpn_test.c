/**
 * @file    rpn_test_template.c
 *
 * @author
 *
 * @date
 */
// **** Include libraries here ****
// Standard libraries.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Course library.
#include "BOARD.h"

// User libraries.
#include "rpn.h"

int main()
{
    BOARD_Init();
    // int error;

    printf("\n###### Beginning Caleb's rpn test harness: ####\n\n");

    // What follows is starter code. You will need to modify it!
    double result0;

    char test0[] = "1 1 +";
    char test1[] = "4 7 -";
    char test2[] = "a 1 +";
    char test3[] = "0 1 /";
    char test4[] = "2 4 /";
    char test5[] = "-4 3 -";
    char test6[] = "3 -4 -";
    // hardcoded expected RPN results
    double expected0 = 2;                              // tests 2 and 4 should result in this.
    double expected1 = -3;                             // test1 should result in this.
    double expected2 = -7;                             // test5 should result in this.
    double expected3 = 7;                              // test6 should result in this.
    printf("Testing addition with \"%s\" \n ", test0); // checking to see if RPN can add (normally)
    RPN_Evaluate(test0, &result0);
    if (result0 != expected0)
    {
        printf("   Failed, expected = %f , result = %f\n", expected0, result0);
    }
    else
    {
        printf("   Success!\n");
    }

    printf("Testing subtraction with \"%s\" \n ", test1); // checking to see if RPN can subtract (normally)
    RPN_Evaluate(test1, &result0);
    if (result0 != expected1)
    {
        printf("   Failed, expected = %f , result = %f\n", expected1, result0);
    }
    else
    {
        printf("   Success!\n");
    }

    printf("Testing an invalid token \"%s\" \n ", test2); // checking to see if RPN will error/success an invalid token.
    if (RPN_Evaluate(test2, &result0) == SUCCESS)
    {
        printf("   Failed, should be an ERROR due to invalid token. Anyways the result is %f\n", result0);
    }
    else
    {
        printf("   Success!\n");
    }

    printf("Testing division with a denominator of zero \"%s\" \n ", test3); // checking to see if RPN will error/success a divide by zero.
    if (RPN_Evaluate(test3, &result0) == RPN_ERROR_DIVIDE_BY_ZERO)
    {
        printf("   Success!\n");
    }
    else
    {
        printf("   Failed, no error or incorrect error detected.\n");
    }

    printf("Testing division with \"%s\" \n ", test4); // checking to see if RPN can divide normally
    RPN_Evaluate(test4, &result0);
    if (result0 != expected0)
    {
        printf("   Failed, expected = %f , result = %f\n", expected0, result0);
    }
    else
    {
        printf("   Success!\n");
    }

    printf("Testing arithmetic with negative numbers \"%s\"\n ", test5); // checking to see if RPN can handle negative numbers (seeing if the order of operations is correct)
    RPN_Evaluate(test5, &result0);
    if (result0 != expected2)
    {
        printf("   Failed, expected = %f , result = %f\n", expected2, result0);
    }
    else
    {
        printf("   Success!\n");
    }

    printf("Testing arithmetic with negative numbers \"%s\" \n ", test6); // same as above.
    RPN_Evaluate(test6, &result0);
    if (result0 != expected3)
    {
        printf("   Failed, expected = %f , result = %f\n", expected3, result0);
    }
    else
    {
        printf("   Success!\n");
    }
    char test7[] = "1 +";
    printf("Testing stack underflow with \"%s\"\n ", test7); // checking to see if RPN can correctly identify that stack underflow is occuring with a string that is too short
    if (RPN_Evaluate(test7, &result0) == RPN_ERROR_STACK_UNDERFLOW)
    {
        printf("   Success!\n");
    }
    else
    {
        printf("   Failed, no error or incorrect error detected.\n");
    }
    char test10[] = "1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20 21 22";
    printf("Testing stack overflow with \"%s\"\n ", test10); // checking to see if RPN can correctly identify that stack overflow is occuring with a string that is too long
    if (RPN_Evaluate(test10, &result0) == RPN_ERROR_STACK_OVERFLOW)
    {
        printf("   Success!\n");
    }
    else
    {
        printf("   Failed, no error or incorrect error detected.\n");
    }
    char test8[] = "+";
    printf("Testing a string that has too little numbers \"%s\"\n ", test8); // checking to see if RPN can correctly identify that a string has too few items to perform an operation
    if (RPN_Evaluate(test8, &result0) == RPN_ERROR_TOO_FEW_ITEMS_REMAIN)
    {
        printf("   Success!\n");
    }
    else
    {
        printf("   Failed, no error or incorrect error detected.\n");
    }
    char test9[] = "1 2 3 +";
    printf("Testing a string that has too many numbers with \"%s\"\n ", test9); // checking to see if PRN can correctly identify that a string has too many items to finish an operation
    if (RPN_Evaluate(test9, &result0) == RPN_ERROR_TOO_MANY_ITEMS_REMAIN)
    {
        printf("   Success!\n");
    }
    else
    {
        printf("   Failed, no error or incorrect error detected.\n");
    }

    printf("Testing ProcessBackspaces:\n");
    char test_pb1[] = "123\b34";
    char test_pb2[] = "142\b\b534\b61111111111\b\b\b\b\b\b";
    char test_pb3[] = "\b\b\b12345";
    ProcessBackspaces(test_pb1);
    ProcessBackspaces(test_pb2);
    ProcessBackspaces(test_pb3);
    printf("result    : %s\n", test_pb1);
    printf("should be : 1234\n");
    printf("result    : %s\n", test_pb2);
    printf("should be : 15361111\n");
    printf("result    : %s\n", test_pb3);
    printf("should be : 12345\n");
    char FullRPNTest1[] = "5 1 2 + 4 * + 3 -";
    char FullRPNTest2[] = "10 2 8 * + 3 -";
    char FullRPNTest3[] = "-5 -3 * 2 /";
    double result;
    RPN_Evaluate(FullRPNTest1, &result);
    printf("RPN Result is %f, should be 14.0\n", result);
    RPN_Evaluate(FullRPNTest2, &result);
    printf("RPN Result is %f, should be 23.0\n", result);
    RPN_Evaluate(FullRPNTest3, &result);
    printf("RPN Result is %f, should be 7.5\n", result);
    char FullRPNTest4[] = "15 7 1 1 + - / 3 * 2 1 1 + + -";
    RPN_Evaluate(FullRPNTest4, &result);
    printf("RPN Result is %f, should be 5.0\n", result);
    BOARD_End();
}
