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
	//LIST new_list = {NULL,NULL,NULL,0};
	LIST *new_list = &list;

	if (new_list == NULL)
	{
		printf("Error in procedure ListCreate: invalid parameter\n\n");
		return NULL;
	}
	new_list->head = NULL;
	new_list->tail = NULL;
	new_list->current_node = NULL;
	new_list->size = 0;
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
	NODE *new_node = &node;
	new_node->item = item;

	/*NODE *new_node = new_node->item;*/

	/* Check if list is empty */ 
	if (list == NULL)
	{
		printf("Error in procedure ListAdd: invalid parameter list");
		return -1;
	}
	/* Add node when list is empty */ 
	else if (list->size == 0)
	{
		list->head = new_node;
		list->tail = new_node;	
		new_node->prev = NULL;
		new_node->next = NULL;
	}
	/* Insert at the end*/
	else if (list->current_node == list->tail)
	{
		new_node->prev = list->current_node;
		new_node->next = NULL;
		list->current_node->next = new_node;
		list->tail = new_node;
	}
	/* Insert in the middle */
	else
	{
		new_node->prev = list->current_node;
		new_node->next = list->current_node->next;
		new_node->next->prev = new_node;
		list->current_node->next = new_node;
	}

	list->current_node = new_node;
	list->size++;

	return 0;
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
	NODE *new_node = &node;
	new_node->item = item;
	/* Check if the list is empty */ 
	if (list == NULL) 
	{
		printf("Error in procedure ListInsert: invalid parameter list");
		return -1;
	}
	/* Add node when list is empty */ 
	else if (list->size == 0)
	{
		list->head = new_node;
		list->tail = new_node;	
		new_node->prev = NULL;
		new_node->next = NULL;
	}
	/* Insert at the start*/
	else if (list->current_node == list->head)
	{
		new_node->prev = NULL;
		new_node->next = list->current_node;
		list->current_node->prev = new_node;
		list->head = new_node;
	}
	/* Insert in the middle */
	else
	{
		new_node->prev = list->current_node->prev;
		new_node->next = list->current_node;
		new_node->prev->next = new_node;
		list->current_node->prev = new_node;
	}

	list->current_node = new_node;
	list->size++;

	return 0;
}
										
/*
 * This function adds item to the end of list, and makes the new item the 
 * current one. 
 *
 * Returns 0 on success, -1 on failure.
 */
int ListAppend (LIST *list, void* item)
{
	NODE *new_node = &node;
	new_node->item = item;
	/* Check if the list is empty */
        if (list == NULL)
        {
                printf("Error in procedure ListAppend: invalid parameter list and item\n\n");
		return -1;
        }
        /* Add node when list is empty */ 
	else if (list->size == 0)
	{
		list->head = new_node;
		list->tail = new_node;	
		new_node->prev = NULL;
		new_node->next = NULL;	
	}
	/* Insert at the end*/
	else
	{
		new_node->prev = list->tail;
		new_node->next = NULL;
		list->tail = new_node;
		list->tail->next = new_node;
	}
	
	list->current_node = new_node;
	list->size++;

	return 0;
}

/*
 * This function adds item to the front of list, and makes the new item the 
 * current one. 
 *
 * Returns 0 on success, -1 on failure.
 */
int ListPrepend (LIST *list, void* item)
{
        NODE *new_node = &node;
	new_node->item = item;
	/* Check if the list is empty */
        if (list == NULL)
        {
                printf("Error in procedure ListPrepend: invalid parameter list");
		return -1;
        }
        /* Add node when list is empty */ 
	else if (list->size == 0)
	{
		list->head = new_node;
		list->tail = new_node;	
		new_node->prev = NULL;
		new_node->next = NULL;	
	}
	/* Insert at the front*/
	else
	{
		new_node->prev = NULL;
		new_node->next = list->head;
		list->head = new_node;
		list->head->prev = new_node;
	}
	
	list->current_node = new_node;
	list->size++;

	return 0;
}

/*
 * This function adds list2 to the end of list1. The current pointer is set to 
 * the current pointer of list1. List2 no longer exists after the operation.
 */
void ListConcat (LIST *list1, LIST *list2)
{
	/* Check if the list1 is empty */
	if (list1 == NULL)
        {
                printf("Error in procedure ListConcat: invalid parameter list1");
        }
	/* Check if the list2 is empty */
        else if (list2 == NULL)
	{
                printf("Error in procedure ListConcat: invalid parameter list2");
	}
	/* Add list2 to end of lis1*/
	else
        {
		list1->tail->next = list2->head;
		list2->head->prev = list1->tail;
		list1->tail = list2->tail;
	}
}
