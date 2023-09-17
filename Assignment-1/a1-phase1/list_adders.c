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
 * This function adds the new item to list directly after the current item, 
 * and makes the new item the current item. If the current pointer is at the
 * end of the list, the item is added at the end.
 *
 * Returns 0 on success, -1 on failure.
 */	
int ListAdd (List list, void* item)
{
     	printf("Got to ListAdd");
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
        printf("Got to ListInsert");
}
										
/*
 * This function adds item to the end of list, and makes the new item the 
 * current one. 
 *
 * Returns 0 on success, -1 on failure.
 */
int ListAppend (List list, void* item)
{
        printf("Got to ListAppend");
}

/*
 * This function adds item to the front of list, and makes the new item the 
 * current one. 
 *
 * Returns 0 on success, -1 on failure.
 */
int ListPrepend (List list, void* item)
{
        printf("Got to ListPrepend");
}

/*
 * This function adds list2 to the end of list1. The current pointer is set to 
 * the current pointer of list1. List2 no longer exists after the operation.
 */
void ListConcat (List list1, List list)
{
	printf("Got to ListConcat");
}


