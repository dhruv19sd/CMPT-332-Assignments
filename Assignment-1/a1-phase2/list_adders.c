/*
 * A1-Phase2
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

#include <list.h>
										
/*
 * This function makes a new, empty list and returns its reference on success.
 * It returns a NULL pointer on failure, otherwise it return new_list.
 */
LIST *ListCreate ()
{
	LIST new_list = {NULL,NULL,NULL,0};
	LIST *new_list = &list;

	if (new_list == NULL)
	{
		printf("Error in procedure ListCreate: invalid parameter\n\n");
		return NULL;
	}

	printf("Got to procedure ListCreate\n\n");
	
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
		printf("Error in procedure ListAdd: invalid parameter list and item\n\n");
		return -1;
	}
	/* Check if list is empty */ 
	else if (list->head == NULL)
	{
		/* If list is empty, create new list and make it the head */ 
		list->head = item;
		list->tail = list->head;
		list->current_node = list->head;
		return 0;
	}
	/* If the current pointer is at the end of the list,add it to the end*/
	else if (list->current_node == list->tail)
	{
		list->tail->next = item;
		item->prev = list->tail;
		list->current_node->next = item;
		item->next = NULL;
		return 0;
	}
	else
	{
		item->prev = list->current_node;
		item->next = list->current_node->next;
		list->current_node->next = item;
		item->next->prev = item;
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
                printf("Error in procedure ListInsert: invalid parameter list and item\n\n");
		return -1;
        }
        else
        {
		printf("Got to procedure ListInsert\n\n");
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
                printf("Error in procedure ListAppend: invalid parameter list and item\n\n");
		return -1;
        }
        else
        {
		printf("Got to procedure ListAppend\n\n");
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
         	printf("Error in procedure ListPrepend: invalid parameter list and item\n\n");
		return -1;
        }
        else
        {
		printf("Got to procedure ListPrepend\n\n");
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
                printf("Error in procedure ListConcat: invalid parameter list\n\n");
        }
        else
        {
		printf("Got to procedure ListConcat\n\n");
	}
}
