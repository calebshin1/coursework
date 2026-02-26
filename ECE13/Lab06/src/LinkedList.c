/*Author: Caleb Shin (casushin@ucsc.edu)*/
#include "BOARD.h"
#include "LinkedList.h"
#include "stdlib.h"
#include "stdio.h"

ListItem *LinkedListNew(char *data)
{
	ListItem *newItem = (ListItem *)malloc(sizeof(ListItem)); // allocate a ListItem sized memory block onto the heap
	if (newItem == NULL)									  // ensuring that newItem is not NULL in order to continue (since we're gonna dereference it in a sec)
	{
		return NULL;
	}
	newItem->data = data;		  // creation of the singlew item in the list
	newItem->previousItem = NULL; // newItem both head and tail (first item to populate list), set both prevItem and nextItem to NULL
	newItem->nextItem = NULL;
	return newItem; // return item
}

ListItem *LinkedListCreateBefore(ListItem *item, char *data)
{
	ListItem *newItem = (ListItem *)malloc(sizeof(ListItem)); // allocate a ListItem sized memory block onto the heap, same exact beginning statement as LinkedListNew
	if (newItem == NULL)									  // ensuring that newItem is not NULL in order to continue (since we're gonna dereference it in a sec)
	{
		return NULL;
	}
	newItem->data = data;		  // if in the case that item is NULL, set up the new list element this way first because you are inserting at the head
	newItem->previousItem = NULL; // point to NULL at previous item since we're at the very front of the list
	newItem->nextItem = item;	  // point to the list element that will come after this one

	if (item != NULL) // if in the case this is not an empty list and we actually are inserting before something,
	{
		newItem->previousItem = item->previousItem; // set newItem to the previous/old neighbor of item
		item->previousItem = newItem;				// point to newItem at the previousItem of item

		if (newItem->previousItem != NULL) // if in the case that there was also something before newItem,
		{
			newItem->previousItem->nextItem = newItem; // have the old/previous item point to newItem as well
		}
	}
	return newItem;
}
ListItem *LinkedListCreateAfter(ListItem *item, char *data)
{
	ListItem *newItem = (ListItem *)malloc(sizeof(ListItem)); // allocate a ListItem sized memory block onto the heap, same exact beginning statement as LinkedListNew
	if (newItem == NULL)									  // ensuring that newItem is not NULL in order to continue (since we're gonna dereference it in a sec)
	{
		return NULL;
	}
	newItem->data = data;		  // if in the case that item is NULL, set up the new list element this way first because you are inserting at the tail (the following is just opposite logic of LLCreateBefore)
	newItem->previousItem = item; // point to the list element that came before this one
	newItem->nextItem = NULL;	  // point to NULL at mext item since we're at the very tail of the list

	if (item != NULL) // if in the case this is not an empty list and we actually are inserting before something,
	{
		newItem->nextItem = item->nextItem; // set newItem to the next/new neighbor of item
		item->nextItem = newItem;			// point to newItem at the nextItem of item

		if (newItem->nextItem != NULL) // if in the case that there was also something after newItem,
		{
			newItem->nextItem->previousItem = newItem; // have the next/new item point from newItem as well
		}
	}
	return newItem;
}

char *LinkedListRemove(ListItem *item)
{
	if (item == NULL) // signaling an error if passed a pointer to null
	{
		return NULL;
	}

	if (item->previousItem != NULL) // if we're not at the head,
	{
		item->previousItem->nextItem = item->nextItem; // set the previous item's nextItem (which would point to item) to the nextItem of item (we're taking out item)
	}

	if (item->nextItem != NULL) // if we're not at the tail, do the same thing as above but prevItem pointers instead of nextItem pointers.
	{
		item->nextItem->previousItem = item->previousItem;
	}

	char *data = item->data;
	free(item); // free() was mentioned in the lab manual, K&R was kind of unclear about it so i pulled info from this website https://www.geeksforgeeks.org/c/free-function-in-c-library-with-examples/

	return data;
}

int LinkedListSize(ListItem *list)
{
	if (list == NULL) // if we're passed null, just return zero
	{
		return 0;
	}
	int count = 1; // setting count = 1, in the case that there's only one element in the list and there is little need to iterate in the below loops, it will return 1.
	ListItem *step = list;
	while (step->previousItem != NULL) // given that our "step" isn't already at the head (null prevItem), iterate backwards in order to find the null prevItem (head)
	{
		step = step->previousItem;
	}
	while (step->nextItem != NULL) // now iterate all the way through the list until nextItem == NULL (tail). increment int count as we go
	{
		count++;
		step = step->nextItem;
	}
	return count;
}

ListItem *LinkedListGetFirst(ListItem *list)
{
	if (list == NULL) // if we're passed null, just return null
	{
		return NULL;
	}
	while (list->previousItem != NULL) // until the "previousItem" pointer is NULL (aka, until we reach the head),
	{
		list = list->previousItem; // keep iterating backwards until the logic statement is satisfied
	}
	return list; // at the end of it all, return list (which SHOULD be the head.. knock on wood)
}

ListItem *LinkedListGetLast(ListItem *list) // copy pasting LLGetFirst with the pointers adjusted to work forwards
{
	if (list == NULL) // if we're passed null, just return null
	{
		return NULL;
	}
	while (list->nextItem != NULL) // until the "nextItem" pointer is NULL (aka, until we reach the tail),
	{
		list = list->nextItem; // keep iterating forwards until the logic statement is satisfied
	}
	return list; // at the end of it all, return list (which SHOULD be the tail.. knock on wood)
}

int LinkedListSwapData(ListItem *firstItem, ListItem *secondItem)
{
	if (firstItem == NULL || secondItem == NULL) // initial error test to check if either argument is NULL or not
	{
		return STANDARD_ERROR;
	}

	char *temp = firstItem->data;		// store the data pointer of firstItem on hand,
	firstItem->data = secondItem->data; // set firstItem's data pointer to secondItem's data pointer
	secondItem->data = temp;			// finally, set secondItem's data pointer to the original value of firstItem (which is now temp)

	return SUCCESS;
}

int LinkedListPrint(ListItem *list)
{
	if (list == NULL) // initial error test
	{
		return STANDARD_ERROR;
	}
	while (list->previousItem != NULL) // given that our "step" isn't already at the head (null prevItem), iterate backwards in order to find the null prevItem (head)
	{
		list = list->previousItem;
	}
	printf("Printing List: [");
	while (list != NULL)
	{
		if (list->data != NULL) // if there is actually data, print it out
		{
			printf("(%s)", list->data);
		}
		if (list->data == NULL) // avoid dereferencing a null pointer
		{
			printf(" (NULL) ");
		}
		if (list->nextItem != NULL) // if there is more in the list, set up for next item
		{
			printf(" -> ");
		}
		list = list->nextItem; // iterate to next
	}
	printf("]\n"); // close off print statement
	return SUCCESS;
}