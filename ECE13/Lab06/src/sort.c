/**
 * @file    sort_template.c
 *
 * @author
 *
 * @date
 *
 * @note    Heap size of >= 1024 required!
 */
// Standard libraries.
#include <stdio.h>
#include <string.h>

// User libraries.
#include "sort.h"

/**
 * SelectionSort() performs a selection sort on a passed to it. The list is
 * sorted alphabetically, as determined by string.h's strcmp().
 *
 * @param list Any element in a linked list to sort.
 * @return a pointer to the head of the sorted list.
 *
 * SelectionSort() assumes that no list items have a NULL data member. It also
 * assumes that 'list' is a valid, non-NULL pointer to a linked list.
 *
 * This function does not print.
 */
ListItem *SelectionSort(ListItem *list)
{
    if (list == NULL)
    { // ensure we're not dereferencing a null ptr
        return NULL;
    }

    while (list->previousItem != NULL)
    { // go all the way back to the actual head in order to make sure we're sorting the full list
        list = list->previousItem;
    }

    ListItem *FU = list; // first unsorted pointer to first item

    while (FU != NULL && FU->nextItem != NULL)
    {                               // while FU isn't tail
        ListItem *S = FU->nextItem; // set S as a pointer to FU's nextItem

        while (S != NULL)
        { // while S is in the list
            if (FU->data != NULL && S->data != NULL && strcmp(FU->data, S->data) > 0)
            {                              // if FU > S, as per strcmp(),
                LinkedListSwapData(FU, S); // swap FU and S
            }
            S = S->nextItem; // advance S
        }
        FU = FU->nextItem; // advance FU
    }

    return list; // return list
}

/**
 * InsertionSort() performs an insertion sort on a passed to it.  The list is sorted alphabetically,
 * as determined by string.h's strcmp().
 *
 * @param list Any element in a linked list to sort.
 * @return a pointer to the head of the sorted list.
 *
 * SelectionSort() assumes that no list items have a NULL data member.  It also assumes that 'list'
 * is a valid, non-NULL pointer to a linked list.
 *
 * This function does not print.
 */
ListItem *InsertionSort(ListItem *list)
{
    if (list == NULL)
    { // ensure we're not dereferencing a null ptr
        return NULL;
    }

    while (list->nextItem != NULL)
    { // go all the way back to the tail in order to make sure we're sorting the full list
        list = list->nextItem;
    }
    ListItem *FS = list;             // set FS to list (the tail of the list)
    while (FS->previousItem != NULL) // while FS is not the head of the list
    {
        ListItem *LU = FS->previousItem;                                            // last unsorted (LU) is the previousItem of FS
        if (LU->data != NULL && FS->data != NULL && strcmp(LU->data, FS->data) < 0) // if LU < FS (and neither are null)
        {
            FS = LU;
        }
        else
        { // look for the place to insert
            ListItem *S = FS;
            while (S->nextItem != NULL) // while S isn't the tail of the list, and if S->nextItem > LU
            {
                if (LU->data != NULL && S->nextItem->data != NULL && strcmp(S->nextItem->data, LU->data) > 0) // if the nextItem of S > LU, break here
                {
                    break;
                }
                S = S->nextItem; // else, set S equal to the nextItem of S
            }
            char *holdData = LinkedListRemove(LU); // temporarily hold the data and remove LU from the list
            LinkedListCreateAfter(S, holdData);    // reinsert that data after
        }
    }
    while (FS->previousItem != NULL) // return to the head
    {
        FS = FS->previousItem; // keep iterating backwards a pointer at a time until we get to FS->prevItem = NULL
    }
    return FS;
}

/**
 * CreateUnsortedList() uses the functions in the LinkedList library to
 * generate an unsorted list.
 *
 * Students should not modify this function!
 * If an error occurs in this function, there is almost certainly
 * a bug in your implementation of LinkedList.h.
 *
 * @return A pointer to a ListItem which is the head of a new unsorted list.
 */
ListItem *CreateUnsortedList(void)
{
    char *wordList[] = {
        "decide", "toothpaste", "lowly", "robin", "reign", "crowd", "pies",
        "reduce", "tendency", "surround", "finger", "rake", "alleged", "hug",
        "nest", "punishment", "eggnog", "side", "beef", "exuberant", "sort",
        "scream", "zip", "hair", "ragged", "damage", "thought", "jump",
        "frequent", "substance", "head", "step", "faithful", "sidewalk", "pig",
        "raspy", "juggle", "shut", "maddening", "rock", "telephone",
        "selective", NULL};

    int i = 0;
    ListItem *head = LinkedListNew(wordList[i]);
    ListItem *tail = head;
    for (i = 1; wordList[i] != NULL; i++)
    {
        tail = LinkedListCreateAfter(tail, wordList[i]);
        if (tail == NULL)
        {
            // If a NULL pointer is found, return NULL for the calling script to
            // check.
            return NULL;
        }
    }
    return head;
}
