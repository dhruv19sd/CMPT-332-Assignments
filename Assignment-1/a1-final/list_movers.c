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
 * This function returns the number of items in list
 *
 * Returns 0 on succes and -1 on failure.
 */
int ListCount (LIST *list)
{
        if (list == NULL)
        {
		printf("Error in procedure ListCount: invalid parameter list\n\n");
		return -1;
        }
        else
        {
		return (list->size);
        }
}

/*
 * This function returns a pointer to the first item in list and makes the first
 * item the current item.
 * Returns list->head->item succes and NULL on failure.
 */
void *ListFirst (LIST *list)
{
	if (list == NULL)
	{
		printf("Error in procedure ListFirst: invalid parameter list\n\n");
		return NULL;
	}
	else if(list->size == 0)
	{
		printf("List is empty. \n\n");
		return NULL;
	}
	else
	{
		list->current_node = list->head;
		return list->head->item;
	}
}

/* 
 * This function returns a pointer to the last item in list and makes the last 
 * item the current one.
 * Returns list->tail->item on succes and NULL on failure.
 */
void *ListLast (LIST *list)
{
        if (list == NULL)
	{
		printf("Error in procedure ListLast: invalid parameter list\n\n");
		return NULL;
	}
	else if(list->size == 0)
	{
		printf("List is empty. \n\n");
		return NULL;
	}

	list->current_node = list->tail;
	return list->tail->item;
}

/*
 * This function advances the list's current node by one, and returns a pointer 
 * to the new current item. If this operation attempts to advances the current 
 * item beyond the end of the list, a NULL pointer is returned.
 * Returns list->current_node->next->item on succes and NULL on failure.
 */
void *ListNext (LIST *list)
{
	if (list == NULL)
	{
		printf("Error in procedure ListNext: invalid parameter list\n\n");
		return NULL;
	}
	else if(list->size == 0)
	{
		printf("List is empty. \n\n");
		return NULL;
	}
	else if(list->current_node == list->tail)
	{
		printf("Current node is at the end of the list so I cannot procede next.");
		return NULL;
	}
	else
	{
		list->current_node = list->current_node->next_node;
		return list->current_node->item;
	}
}
										
/*
 * This function backs up the list's current node by one, and returns a pointer 
 * to the new current item. If this operation attempts to back up the current 
 * item beyond the start of the list, a NULL pointer is returned.
 * Returns list->current_node->prev->item on succes and NULL on failure.
 *
 */
void *ListPrev (LIST *list)
{
	if (list == NULL)
	{
		printf("Error in procedure ListPrev: invalid parameter list\n\n");
		return NULL;

	}
	else if(list->size == 0)
	{
		printf("List is empty. \n\n");
		return NULL;
	}
	else if(list->current_node == list->head)
	{
		printf("List is at the biggining of list so I cannot procede Previous.");
		return NULL;
	}
	else
	{
		list->current_node = list->current_node->prev_node;
		return list->current_node->item;
	}        
}

/*
 * This function returns a pointer to the current item in list.
 *
 * Returns list->current_node->item on succes and NULL on failure.
 */
void *ListCurr (LIST *list)
{
	if (list == NULL)
	{
		printf("Error in procedure ListCurr: invalid parameter list\n\n");
		return NULL;
	}
	else if(list->size == 0)
	{
		printf("List is empty. \n\n");
		return NULL;
	}
	else
	{
		return list->current_node->item;
	}
}
																			
/*
 * This function searches the list from the current item onward until either a
 * match is found or the end of the list is reached. 
 * Returns list->current_node->item on succes and NULL on failure.
 */
void *ListSearch (LIST *list, int (*comparator)(void*, void*), void* comparisonArg)
{
	if (list == NULL)
	{
		printf("Error in procedure ListSearch: invalid parameter list\n\n");
		return NULL;
	}
	else if(list->size == 0)
	{
		printf("List is empty");
		return NULL;
	}
	
	while((comparator(comparisonArg, list->current_node->item) != 1) && (list->current_node != NULL))
	{
		list->current_node = list->current_node->next_node;
	}
	
	if(list->current_node == NULL)
	{
		printf("No item found");
		return NULL;
	}
	
	return list->current_node->item;
}

