/**
 * @file    stack_test_template.c
 *
 * @author
 *
 * @date
 */
// **** Include libraries here ****
// Standard libraries.
#include <stdio.h>

// Course library.
#include "BOARD.h"

// User libraries.
#include "stack.h"

int main()
{
    BOARD_Init();

    printf("\n###### Beginning Caleb's stack test harness: ####\n\n");

    // What follows is starter code. You will need to modify it!

    printf("Testing StackInit()\n");
    struct Stack stack = {};
    struct Stack nonInitializedStack = {};
    struct Stack emptyStack = {};
    double value = 1.0;
    double popped = 0.0;
    /** Test harness subharness for testing StackInit.
     * Checking: Does StackInit() correctly initialize a new struct with currentItemIndex equal to -1 (no elements)?
     * Checking: Does StackInit() correctly update the struct's .initialized to TRUE?
     */
    StackInit(&stack);
    StackInit(&emptyStack);
    if (stack.currentItemIndex == -1)
    {
        printf("ItemIndex set correctly.\n");
    }
    else
    {
        printf("!!FAIL ItemIndex set incorrectly.\n");
    }
    if (stack.initialized == TRUE)
    {
        printf("Initialized set correctly.\n");
    }
    else
    {
        printf("!!FAIL Initialized set incorrectly.\n");
    }
    /** Test harness subharness for testing StackPush.
     * Checking: Does StackPush() increment currentItemIndex correctly?
     * Checking: Does StackPush() correctly input the given value into the struct?
     * Checking: Does StackPush() reject a non-initialized stack?
     */
    StackPush(&stack, value);
    printf("---------------\nTesting StackPush()\n");
    if (stack.currentItemIndex != -1)
    {
        printf("ItemIndex updated correctly.\n");
    }
    else
    {
        printf("!!FAIL ItemIndex not updated\n");
    }
    if (stack.stackItems[stack.currentItemIndex] == value)
    {
        printf("Value pushed.\n");
    }
    else
    {
        printf("!!FAIL Value not pushed.\n");
    }
    if (StackPush(&nonInitializedStack, value) == STANDARD_ERROR)
    {
        printf("Correctly denied a non-initialized stack.\n");
    }
    else
    {
        printf("!! FAIL Did not deny a non-initialized stack.\n");
    }
    /** Test harness subharness for testing StackPop.
     * Checking: Does StackPop() update *value correctly?
     * Checking: Does StackPop() decrement currentItemIndex correctly?
     * Checking: Does StackPop() reject a non-initialized stack?
     */
    StackPop(&stack, &popped);
    printf("---------------\nTesting StackPop()\n");
    if (popped == value)
    {
        printf("Popped value stored.\n");
    }
    else
    {
        printf("!!FAIL Popped value not stored.\n");
    }
    if (stack.currentItemIndex == -1)
    {
        printf("ItemIndex updated correctly.\n");
    }
    else
    {
        printf("!!FAIL ItemIndex not updated.\n");
    }
    if (StackPop(&nonInitializedStack, &popped) == STANDARD_ERROR)
    {
        printf("Correctly denied a non-initialized stack.\n");
    }
    else
    {
        printf("!! FAIL Did not deny a non-initialized stack.\n");
    }

    printf("---------------\nTesting StackIsEmpty()\n");
    /**Test harness subharness for testing StackIsEmpty.
     * Checking: Does StackIE() correctly identify that the given struct is empty?
     * Checking: Does StackIE() correctly identify that the given struct is NOT empty?
     * Checking: Does StackIE() correctly reject a non-initialized stack?
     */
    if (StackIsEmpty(&emptyStack) == TRUE)
    {
        printf("Correctly identified an empty stack.\n");
    }
    else
    {
        printf("!!FAIL Did not identify an empty stack.\n");
    }
    StackPush(&stack, value);
    if (StackIsEmpty(&stack) == FALSE)
    {
        printf("Correctly identified a non-empty stack.\n");
    }
    else
    {
        printf("!!FAIL Did not identify a non-empty stack.\n");
    }
    if (StackIsEmpty(&nonInitializedStack) == STANDARD_ERROR)
    {
        printf("Correctly denied a non-initialized stack.\n");
    }
    else
    {
        printf("!! FAIL Did not deny a non-initialized stack.\n");
    }
    /**Test harness subharness for StackIsFull.
     * Setup: Use a for loop to create a full stack, all the way up to STACK_SIZE. Use this to see if StackIsFull works
     * Checking: Does StackIF() correctly identify a full stack?
     * Checking: Does StackIF() correctly identify an incomplete stack?
     * Checking: Does StackIF() correctly identify a non-initialized stack?
     */
    printf("---------------\nTesting StackIsFull()\n");
    for (int i = stack.currentItemIndex; i < STACK_SIZE; i++)
    {
        StackPush(&stack, value);
    }
    if (StackIsFull(&stack) == TRUE)
    {
        printf("Correctly sees that stack is full: Stack has size %d.\n", stack.currentItemIndex);
    }
    if (StackIsFull(&emptyStack) == FALSE)
    {
        printf("Correctly sees that stack is not full: Stack has size %d.\n", emptyStack.currentItemIndex);
    }
    if (StackIsFull(&nonInitializedStack) == STANDARD_ERROR)
    {
        printf("Correctly denied a non-initialized stack.\n");
    }
    else
    {
        printf("!! FAIL Did not deny a non-initialized stack.\n");
    }
    printf("---------------\nTesting StackGetSize()\n");
    printf("Stack has %d elements, StackGetSize() returns %d.\n", stack.currentItemIndex + 1, StackGetSize(&stack));
    if (StackGetSize(&nonInitializedStack) == SIZE_ERROR)
    {
        printf("Correctly denied a non-initialized stack.\n");
    }
    else
    {
        printf("!! FAIL Did not deny a non-initialized stack.\n");
    }

    BOARD_End();
    return 0;
}
