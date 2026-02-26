/**Author: Caleb Shin (casushin@ucsc.edu) */
#include "BOARD.h"
#include "rpn.h"
#include "string.h"
#include "stdlib.h"
#include "stack.h"
#include "stdio.h"                 //for testing purposes
#define MIN_STRING_SIZE 3          // if the input string for RPN_Evaluate() has less than three tokens, it cannot compute an operation because there is not enough given information.
int canUseToken(const char *token) // helper function to make sure we are getting numbers and valid operators. Will return error if we have letters or weird symbols.
{
    char *end;
    strtod(token, &end);                   // see readme for strtod implementation
    return *token != '\0' && *end == '\0'; // also checking to make sure that we read the complete token
}

int RPN_Evaluate(char *rpn_string, double *result)
{
    struct Stack stack;
    StackInit(&stack);
    char *delimiter = " ";
    char *token = strtok(rpn_string, delimiter); // generate an initial string "token" for the first set of numbers until a math operator is found
    while (token != NULL)
    {
        // StackPush(&stack, atof(token)); //push the numerical token into the stack
        double stackResult = 0.0;
        if (canUseToken(token))
        {
            if (StackGetSize(&stack) < STACK_SIZE)
            {
                StackPush(&stack, atof(token));
            }
            else
            {
                return RPN_ERROR_STACK_OVERFLOW; // I am simply too confused to implement the error case RPN_ERROR_TOO_FEW_ITEMS_REMAIN separately from underflow, so it'll also be grouped in with stack underflow.
            }
        }
        else if ((strlen(token) == 1) && (token[0] == '+' || token[0] == '-' || token[0] == '*' || token[0] == '/')) // if the token is now an operator, do some operations
        {
            double pop1, pop2; // initializing some values for StackPop() so we can push a result of (pop1 <operator> pop2) into the stack
            if (StackPop(&stack, &pop1) == STANDARD_ERROR || StackPop(&stack, &pop2) == STANDARD_ERROR)
            {
                return RPN_ERROR_STACK_UNDERFLOW;
            }
            if (token[0] == '+')
            {
                stackResult = pop1 + pop2;
            }
            if (token[0] == '-')
            {
                stackResult = pop2 - pop1;
            }
            if (token[0] == '*')
            {
                stackResult = pop1 * pop2;
            }
            if (token[0] == '/')
            {
                if (pop2 != 0)
                {
                    stackResult = pop2 / pop1;
                }
                else
                {
                    return RPN_ERROR_DIVIDE_BY_ZERO;
                }
            }
            StackPush(&stack, stackResult);
        }
        else
        {
            return RPN_ERROR_INVALID_TOKEN; // if we can't find a numerical token, or a mathematical operator, output this error.
        }
        token = strtok(NULL, delimiter); // create new token starting from the end of the last token
    }
    if (StackGetSize(&stack) > 1) // adding to make sure there isn't any leftover things in the stack (since, at the end, there should only be one result)
    {
        return RPN_ERROR_TOO_MANY_ITEMS_REMAIN;
    }
    StackPop(&stack, result);
    return RPN_NO_ERROR;
}
int ProcessBackspaces(char *rpn_sentence)
{
    int length = strlen(rpn_sentence); // I wonder if having this here might cause issues later (when we want to return the length of rpn_sent)
    int newStep = 0;
    /**What the idea for this loop is, is to basically write two strings in parallel.
     * If and when a backspace char is encountered in a round of the incrementation of step, decrease newStep by one.
     * What this does is effectively "skipping" that part of the original string, and we'll re-write the following char to rpn_sentence.
     * As every iteration of the while loop completes, step is automatically incremented by one. However, newStep has to play a bit of a rat race around step, and will only be incrementing if a non-backspace char is found.
     * By re-writing to rpn_sentence (as opposed to a new string), I believe we should be able to avoid issues when we get back to back \b's.
     */
    for (int step = 0; step < length; step++)
    {
        if (rpn_sentence[step] == '\b')
        {
            if (newStep > 0)
            {
                newStep--;
            }
        }
        else
        {
            // newStep++;
            rpn_sentence[newStep] = rpn_sentence[step];
            newStep++;
        }
    }
    rpn_sentence[newStep] = '\0'; // strings are terminated by null characters in C!
    return newStep;
}
