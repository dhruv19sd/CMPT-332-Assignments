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
#include <stdbool.h>

#include <list.h>
										
/*
 * This function makes a new, empty list and returns its reference on success.
 * It returns a NULL pointer on failure, otherwise it return new_list.
 */

LIST *list_pool;
NODE *node_pool;
bool assigning_list = true; 
int available_list = 0, available_node = 0;

LIST *ListCreate ()
{
	LIST *new_list;
	if(assigning_list)
	{
		list_pool = (LIST*)malloc( MAX_LIST * sizeof(LIST));
		node_pool = (NODE*)malloc( MAX_NODE * sizeof(NODE));
		assigning_list = false;
	}

	
	if ( available_list >= MAX_LIST )
	{
		printf("There is no list available in List pool.");
		return NULL;
	}		

	new_list = list_pool + available_list;
	available_list += 1;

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
									
int ListAdd (LIST *list, void* i)
{
	NODE *new_node;

	/* Check if node is available or not */
	if (available_node >= MAX_NODE)
	{
		printf("List is full, which means we don;t have any free node in list.");
		return -1;
	}

	/* Check if the list is empty */ 
	if (list == NULL) 
	{                                                               										
		printf("Error in procedure ListInsert:invalid parameter list");
		return -1;
	}
	
	new_node = node_pool + available_node;
	available_node += 1;
	new_node->item = i;

	/* Add node when list is empty */ 
	if (list->size == 0)
	{
		list->head = new_node;
		list->tail = new_node;
		new_node->prev_node= NULL;
		new_node->next_node= NULL;	
	}
	/* Insert at the end*/
	else if (list->current_node == list->tail)
	{
		new_node->prev_node = list->current_node;
		new_node->next_node = NULL;
		list->current_node->next_node = new_node;
		list->tail = new_node;
	}
	/* Insert in the middle */
	else
	{
		new_node->prev_node = list->current_node;
		new_node->next_node = list->current_node->next_node;
		new_node->next_node->prev_node = new_node;
		list->current_node->next_node = new_node;
	}

	list->current_node = new_node;
	list->size += 1;

	return 0;
}


/*
 *  This function adds item to list directly before the current item, and makes
 *  the new item the current one. If the current pointer is at the start of the 
 *  list, the item is added at the start.  
 *
 *  Returns 0 on success, -1 on failure.
 */
int ListInsert (LIST *list, void* i)
{
	NODE *new_node;
	
	/* Check if node is available or not */
	if (available_node >= MAX_NODE)
	{
		printf("List is full, which means we don;t have any free node in list.");
		return -1;
	}

	/* Check if the list is empty */ 
	if (list == NULL) 
	{                                                               										
		printf("Error in procedure ListInsert:invalid parameter list");
		return -1;
	}
	
	new_node = node_pool + available_node;
	available_node += 1;
	new_node->item = i;

	/* Add node when list is empty */ 
	if (list->size == 0)
	{
		list->head = new_node;
		list->tail = new_node;	
		new_node->prev_node= NULL;
		new_node->next_node= NULL;
	}

	/* Insert at the start*/
	else if (list->current_node == list->head)
	{
		new_node->prev_node= NULL;
		new_node->next_node= list->current_node;
		list->current_node->prev_node= new_node;
		list->head = new_node;
	}

	/* Insert in the middle */
	else
	{
		new_node->prev_node= list->current_node->prev_node;
		new_node->next_node= list->current_node;
		new_node->prev_node->next_node= new_node;
		list->current_node->prev_node= new_node;
	}

	list->current_node = new_node;
	list->size += 1;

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
	NODE *new_node;

	/* Check if node is available or not */
	if (available_node >= MAX_NODE)
	{
		printf("List is full, which means we don;t have any free node in list.");
		return -1;
	}

	/* Check if the list is empty */ 
	if (list == NULL) 
	{                                                               										
		printf("Error in procedure ListInsert:invalid parameter list");
		return -1;
	}

	new_node = node_pool + available_node;
	available_node += 1;
	new_node->item = item;

        /* Add node when list is empty */ 
	if (list->size == 0)
	{
		list->head = new_node;
		list->tail = new_node;	
		new_node->prev_node= NULL;
		new_node->next_node= NULL;	
	}
	/* Insert at the end*/
	else
	{
		new_node->prev_node= list->tail;
		new_node->next_node= NULL;
		list->tail->next_node = new_node;
		list->tail = new_node;
	}
	
	list->current_node = new_node;
	list->size += 1;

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
	NODE *new_node;

	/* Check if node is available or not */
	if (available_node >= MAX_NODE)
	{
		printf("List is full, which means we don;t have any free node in list.");
		return -1;
	}

	/* Check if the list is empty */ 
	if (list == NULL) 
	{                                                               										
		printf("Error in procedure ListInsert:invalid parameter list");
		return -1;
	}

	new_node = node_pool + available_node;
	available_node += 1;
	new_node->item = item;

        /* Add node when list is empty */ 
	if (list->size == 0)
	{
		list->head = new_node;
		list->tail = new_node;	
		new_node->prev_node= NULL;
		new_node->next_node= NULL;	
	}
	/* Insert at the front*/
	else
	{
		new_node->prev_node= NULL;
		new_node->next_node= list->head;
		list->head = new_node;
		list->head->prev_node= new_node;
	}
	
	list->current_node = new_node;
	list->size += 1;

	return 0;
}

