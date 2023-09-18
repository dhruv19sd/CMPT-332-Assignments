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

#include "qsort.h"
																			
/*
 * This function return current item and take it out of list. Make the next item 
 * the current one.
 */
void *ListRemove (List list)
{
       if (list == NULL)
	{
		printf("Error in procedure ListRemove: list is empty");
	}
	else
	{
		printf("Got to ListRemove");
	}
}

/*
 * This function deletes the list. itemFree is a pointer to a routine that frees 
 * an item.
 */
void *ListFree (List list, void* itemFree)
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
 */
void *ListTrim (List list)
{
       if (list == NULL)
	{
		printf("Error in procedure ListTrim: list is empty");
	}
	else
	{
		printf("Got to ListTrim");
	}
}
