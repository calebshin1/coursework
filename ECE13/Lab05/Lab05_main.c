/**
 * @file    Lab05_main_template.c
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
#include "stack.h"

// **** Set macros and preprocessor directives ****
// The lab calls for 60 characters of user input.
#define MAX_INPUT_LENGTH 60

int main()
{
    BOARD_Init();

    // What follows is starter code. You will need to modify it!
    char rpn_sentence[MAX_INPUT_LENGTH + 2];
    double result;

    printf("Welcome to Caleb's RPN Calculator.\n");
    while (1)
    {
        printf("Enter floats and + - / * in RPN format, with operators and numbers separated by spaces:\n");
        fgets(rpn_sentence, sizeof(rpn_sentence), stdin);

        if (strchr(rpn_sentence, '\n') == NULL)
        {
            printf("ERROR! Your input is too long.\n");
            char flush_buffer[256]; // large buffer size to parse through the filled string, where 256 = 255 characters (RPN_Evaluate is supposed to handle a max of 255 characters), plus the null terminator (if there is one). Either way, if the input is >256 chars, the loop will re-iterate.
            while (fgets(flush_buffer, sizeof(flush_buffer), stdin))
            {
                if (strchr(flush_buffer, '\n')) // when \n is found in the string, end this loop.
                    break;
            }
            for (int i = 0; i < sizeof(rpn_sentence); i++)
            {
                rpn_sentence[i] = '\0';
            }
            continue;
        }
        rpn_sentence[strcspn(rpn_sentence, "\n")] = '\0'; // fgets() leaves a newline character at the end of the input string, and it was causing my program to not crash. I searched up this error on Stack Overflow, and this way of changing the string termination to null fixed my issues.
        if (rpn_sentence[0] == '\0')
        {
            printf("ERROR! No input.\n");
            continue;
        }

        int errorCode = RPN_Evaluate(rpn_sentence, &result);

        if (errorCode != RPN_NO_ERROR)
        {
            if (errorCode == RPN_ERROR_STACK_OVERFLOW)
            {
                printf("ERROR! Stack Overflow.\n");
                continue;
            }
            if (errorCode == RPN_ERROR_STACK_UNDERFLOW)
            {
                printf("ERROR! Stack Underflow.\n");
                continue;
            }
            if (errorCode == RPN_ERROR_INVALID_TOKEN)
            {
                printf("ERROR! There's an invalid character in your input.\n");
                continue;
            }
            if (errorCode == RPN_ERROR_DIVIDE_BY_ZERO)
            {
                printf("ERROR! Dividing by zero.\n");
                continue;
            }
            if (errorCode == RPN_ERROR_TOO_FEW_ITEMS_REMAIN)
            {
                printf("ERROR! You do not have enough items to complete an operation.\n");
                continue;
            }
            if (errorCode == RPN_ERROR_TOO_MANY_ITEMS_REMAIN)
            {
                printf("ERROR! You have too many items left to complete an operation.\n");
                continue;
            }
        }
        else
        {
            printf("Result: = %f\n", result);
        }
    }
    while (1);
    BOARD_End();
}
