/**Author: Caleb Shin (casushin@ucsc.edu) */
#include <stdio.h>
#include "BOARD.h"
#include "LinkedList.h"

int main()
{
    while (1)
    {
        BOARD_Init();

        printf("\n###### Beginning Caleb's stack test harness: ####\n\n");
        ListItem *head = LinkedListNew("head");
        ListItem *tail = head;

        tail = LinkedListCreateAfter(tail, "2nd"); // insert "2nd" after head(current tail)
        tail = LinkedListCreateAfter(tail, "3rd"); // insert "3rd" after "2nd"(current tail)

        ListItem *second = head->nextItem;
        LinkedListCreateBefore(second, "before2nd"); // insert "before2nd" before 2nd

        head = LinkedListCreateBefore(head, "newHead"); // insert "newHead" before head(current head)
        tail = LinkedListCreateAfter(tail, "newTail");  // insert "newTail" after tail(current tail)

        ListItem *result1 = LinkedListGetFirst(tail);             // check to see if it's correctly finding the address to the list item newHead
        printf("Received %p, expected %p\n", result1, head);      // print what it finds!
        ListItem *emptyList = LinkedListNew(NULL);                // create an empty list
        ListItem *result2 = LinkedListGetFirst(emptyList);        // run the same test, to see if it correctly outputs the address to the empty list item
        printf("Received %p, expected %p\n", emptyList, result2); // print what it finds!

        int size1 = LinkedListSize(tail); // the one big list we've been using, and start from the end to make sure it can find head correctly
        printf("LLSize() returned %d nodes, should be 6 nodes\n", size1);
        int size2 = LinkedListSize(emptyList); // the empty list
        printf("LLSize() returned %d nodes, should be 1 node\n", size2);
        printf("checking LLPrint()\n-----------------------\n");
        int printCheck = LinkedListPrint(tail);
        if (printCheck == STANDARD_ERROR || printCheck != SUCCESS)
        {
            printf("Error encountered.\n");
        }
        int printCheck2 = LinkedListPrint(emptyList);
        if (printCheck2 == STANDARD_ERROR || printCheck2 != SUCCESS)
        {
            printf("Error encountered.\n");
        }
        printf("checking LLSwapData()\n-----------------------\n");
        ListItem *swap1 = LinkedListNew("head");
        ListItem *middle = LinkedListCreateAfter(swap1, "middle");
        ListItem *swap2 = LinkedListCreateAfter(middle, "tail");
        int swapResult = LinkedListSwapData(swap1, swap2);
        if (swapResult != SUCCESS)
        {
            printf("Error encountered.\n");
        }
        else
        {
            LinkedListPrint(swap1);
            printf("Expected: tail, middle, head\n");
        }
        ListItem *emptyVal = LinkedListCreateAfter(swap2, NULL);
        int swapResult2 = LinkedListSwapData(swap1, emptyVal);
        if (swapResult2 != SUCCESS)
        {
            printf("Error encountered.\n");
        }
        else
        {
            LinkedListPrint(swap2);
            printf("Expected: NULL, middle, head, tail\n");
        }
        printf("checking LLRemove()\n-----------------------\n");
        ListItem *start = LinkedListNew("1"); // set up a list with three random values
        ListItem *removable = LinkedListCreateAfter(start, "2");
        ListItem *finish = LinkedListCreateAfter(removable, "3");

        printf("Before removal:\n");
        LinkedListPrint(start);                      // should be 1, 2, 3
        char *removed = LinkedListRemove(removable); // remove the middle element 2 from list
        printf("After removing %s:\n", removed);
        LinkedListPrint(start); // should be 1, 3

        printf("checking LLRemove() one more time\n-----------------------\n");
        ListItem *removable2 = LinkedListNew("1"); // set up a list with three random values
        ListItem *start2 = LinkedListCreateAfter(removable2, "2");
        ListItem *finish2 = LinkedListCreateAfter(start2, "3");

        printf("Before removal:\n");
        LinkedListPrint(removable2);                   // should be 1, 2, 3
        char *removed2 = LinkedListRemove(removable2); // remove the starting element 1 from list
        printf("After removing %s:\n", removed2);
        LinkedListPrint(finish2); // should be 2, 3

        BOARD_End();
        return (0);
    }
}
