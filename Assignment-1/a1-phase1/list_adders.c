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
 * This function makes a new, empty list and returns its reference on success.
 * It returns a NULL pointer on failure, otherwise it return new_list.
 */
LIST *ListCreate ()
{
	LIST *new_list = {NULL, NULL, NULL, 0}

	if (new_list == NULL)
	{
		printf("Error in procedure ListCreate: invalid parameter");
		return NULL;
	}

	printf("Got to procedure ListCreate");
	
	return new_list;
}

/*
 * This function adds the new item to list directly after the current item, 
 * and makes the new item the current item. If the current pointer is at the
 * end of the list, the item is added at the end.
 *
 * Returns 0 on success, -1 on failure.
 */

int ListAdd (LIST *list, void* item)
{
	if (list == NULL || item == NULL)
	{
		printf("Error in procedure ListAdd: invalid parameter list and item");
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
int ListInsert (LIST *list, void* item)
{
        if (list == NULL || item == NULL) 
        {
                printf("Error in procedure ListInsert: invalid parameter list and item");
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
int ListAppend (LIST *list, void* item)
{
        if (list == NULL || item == NULL)
        {
                printf("Error in procedure ListAppend: invalid parameter list and item");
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
int ListPrepend (LIST *list, void* item)
{
        if (list == NULL || item == NULL)
        {
         	printf("Error in procedure ListPrepend: invalid parameter list and item");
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
void ListConcat (LIST *list1, LIST *list2)
{
	if (list1 == NULL || list2 == NULL)
        {
                printf("Error in procedure ListConcat: invalid parameter list");
        }
        else
        {
		printf("Got to ListConcat");
	}
}
