/*
 * A1-Phase1
 * Group 10
 *
 * Name: Vidhi Dhorajia, Dhruv Dalwadi
 * NSID: ojk162, pzd905
 * Student no: 11331124, 11356773
 * Course name: CMPT 332
 *
 */

#include<stdio.h>
#include<stdlib.h>

#include "list.h"
																			
/*
 * This function return current item and take it out of list. Make the next item 
 * the current one.
 * Returns list->current_node->item succes and NULL on failure.
 */
void *ListRemove (LIST *list)
{
       if (list == NULL)
	{
		printf("Error in procedure ListRemove: list is empty");
		return NULL;
	}
	else
	{
		printf("Got to ListRemove");
		return list->current_node->item;
	}
}

/*
 * This function deletes the list. itemFree is a pointer to a routine that frees 
 * an item.
 */
void ListFree (LIST *list, void* itemFree)
{
       if (list == NULL && itemFree == NULL)
	{
		printf("Error in procedure ListFree: list and itemFree are empty");
	}
	else
	{
		printf("Got to ListFree");
	}
}

/*
 * This function returns last item and take it out of list. The current pointer 
 * shall be the new last item in the list.
 * Returns list->tail->item succes and NULL on failure.
 */
void *ListTrim (LIST *list)
{
       if (list == NULL)
	{
		printf("Error in procedure ListTrim: list is empty");
		return NULL;
	}
	else
	{
		printf("Got to ListTrim");
		return list->tail->item;
	}
}
