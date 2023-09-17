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
 * This function returns a pointer to the first item in list and makes the first
 * item the current item.
 */
void *ListFirst (List list)
{
	if (list == NULL)
	{
		printf("Error in procedure ListFirst: invalid parameter list");
	}
	else
	{
		printf("Got to ListFirst");
	}
}

/* 
 * This function returns a pointer to the last item in list and makes the last 
 * item the current one.
 */
void *ListLast (List list)
{
        if (list == NULL)
	{
		printf("Error in procedure ListLast: invalid parameter list");
	}
	else
	{
		printf("Got to ListLast");
	}
}

/*
 * This function advances the list's current node by one, and returns a pointer 
 * to the new current item. If this operation attempts to advances the current 
 * item beyond the end of the list, a NULL pointer is returned.
 */
void *ListNext (List list)
{
	if (list == NULL)
	{
		printf("Error in procedure ListNext: invalid parameter list");
	}
	else
	{
		printf("Got to ListNext");
	}
}
										
/*
 * This function backs up the list's current node by one, and returns a pointer 
 * to the new current item. If this operation attempts to back up the current 
 * item beyond the start of the list, a NULL pointer is returned.
 */
void *ListPrev (List list)
{
	if (list == NULL)
	{
		printf("Error in procedure ListPrev: invalid parameter list");
	}
	else
	{
		printf("Got to ListPrev");
	}        
}

/*
 * This function returns a pointer to the current item in list.
 */
void *ListCurr (List list)
{
	if (list == NULL)
	{
		printf("Error in procedure ListCurr: invalid parameter list");
	}
	else
	{
		printf("Got to ListCurr");
	}
}
																			
/*
 * This function searches the list from the current item onward until either a
 * match is found or the end of the list is reached. 
 */
void *ListSearch (List list, int comparator, void* comparisonArg)
{
	if (list == NULL)
	{
		printf("Error in procedure ListSearch: invalid parameter list");
	}
	else
	{
		printf("Got to ListSearch");
	}
}

