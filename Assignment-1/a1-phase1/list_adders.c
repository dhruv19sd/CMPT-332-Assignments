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

#include <stdio.h>
#include <stdlib.h>

#include "list.h"

/*
 * This function returns the number of items in list
 */
int ListCount (List list)
{
	if (list == NULL)
	{
		printf("Error in procedure ListCount: list is empty");
	}
	else 
	{
		printf("Got to ListCount");
	}
}

		
/*
 * This function adds the new item to list directly after the current item, 
 * and makes the new item the current item. If the current pointer is at the
 * end of the list, the item is added at the end.
 *
 * Returns 0 on success, -1 on failure.
 */	
int ListAdd (List list, void* item)
{
	if (list == NULL && item == NULL)
	{
		printf("Error in procedure ListAdd: list and item are empty");
		return -1;
	}
	else
	{
		printf("Got to ListAdd");
		return 0;
	}
}

/*
 *  This function adds item to list directly before the current item, and makes
 *  the new item the current one. If the current pointer is at the start of the 
 *  list, the item is added at the start.  
 *
 *  Returns 0 on success, -1 on failure.
 */
int ListInsert (List list, void* item)
{
        if (list == NULL && item == NULL) 
        {
                printf("Error in procedure ListInsert: list and item are empty");
		return -1;
        }
        else
        {
		printf("Got to ListInsert");
		return 0;
	}
}
										
/*
 * This function adds item to the end of list, and makes the new item the 
 * current one. 
 *
 * Returns 0 on success, -1 on failure.
 */
int ListAppend (List list, void* item)
{
        if (list == NULL && item == NULL)
        {
                printf("Error in procedure ListAppend: list and item are empty");
		return -1;
        }
        else
        {
		printf("Got to ListAppend");
		return 0;
	}
}

/*
 * This function adds item to the front of list, and makes the new item the 
 * current one. 
 *
 * Returns 0 on success, -1 on failure.
 */
int ListPrepend (List list, void* item)
{
        if (list == NULL && item == NULL)
        {
         	printf("Error in procedure ListPrepend: list and item are empty");
		return -1;
        }
        else
        {
		printf("Got to ListPrepend");
		return 0;
	}
}

/*
 * This function adds list2 to the end of list1. The current pointer is set to 
 * the current pointer of list1. List2 no longer exists after the operation.
 */
void ListConcat (List list1, List list2)
{
	if (list1 == NULL || list2 == NULL)
        {
                printf("Error in procedure ListConcat: list is empty");
		return 0;
        }
        else
        {
		printf("Got to ListConcat");
		return 1;
	}
}


