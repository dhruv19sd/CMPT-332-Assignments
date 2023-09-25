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
		printf("Error in procedure ListRemove: list is empty\n\n");
		return NULL;
	}
	else
	{
		printf("Got to procedure ListRemove\n\n");
		return list->current_node->item;
	}
}

/*
 * This function deletes the list. itemFree is a pointer to a routine that frees 
 * an item.
 */
void ListFree (LIST *list, void (*itemFree))
{
       if (list == NULL && itemFree == NULL)
	{	
		printf("Error in procedure ListFree: list and itemFree are empty\n\n");
	}
	else
	{
		printf("Got to procedure ListFree\n\n");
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
		printf("Error in procedure ListTrim: list is empty\n\n");
		return NULL;
	}
	else
	{
		printf("Got to procedure ListTrim\n\n");
		return list->tail->item;
	}
}


/*
 * This function adds list2 to the end of list1. The current pointer is set to 
 * the current pointer of list1. List2 no longer exists after the operation.
 */
void ListConcat (LIST *list1, LIST *list2)
{
	if (list1 == NULL || list2 == NULL)
        {
                printf("Error in procedure ListConcat: invalid parameter list\n\n");
        }
        else
        {
		printf("Got to procedure ListConcat\n\n");
	}
}

