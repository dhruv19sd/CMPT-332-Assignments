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

int flag, node_index, list_index;
LIST *list_pool = NULL;
NODE *node_pool = NULL;
LIST *new_list = NULL;
NODE *new_node = NULL;
flag = 1;

LIST *ListCreate ()
{
	if (flag == 1)
	{
		node_index = 1;
		list_index = 1;
		flag = 0;
	}
	
	if(list_pool == NULL)
	{
		list_pool = (LIST*)malloc(MAX_LIST * sizeof(LIST));
		if (list_pool == NULL)
		{
			return NULL;
		}
	}
	
	
	
	if(node_pool == NULL)
	{
		node_pool = (NODE*)malloc(MAX_NODE * sizeof(NODE));
		if (node_pool == NULL)
		{
			return NULL;
		}
	}

	int i = 0;
	while (&list_pool[i] != NULL)
	{
		i++;
	}
	
	new_list = &list_pool[i];
	i = 0;

	while (&node_pool[i] != NULL)
	{
		i++;
	}

	new_node = &node_pool[i];

	new_list->head = NULL;
	new_list->tail = NULL;
	new_list->current_node = NULL;
	new_list->size = 0;
	list_index += 1;
	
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
	//NODE *new_node = node + sizeof(NODE)*node_index;
	NODE *new_node = &node_pool;
	new_node->item = item;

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
	node_index += 1;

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
	//NODE *new_node = node + sizeof(NODE)*node_index;
	NODE *new_node = &node_pool;
	new_node->item = item;

	/* Check if the list is empty */ 
	if (list == NULL) 
	{                                                               										
		printf("Error in procedure ListInsert:invalid parameter list");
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
	node_index += 1;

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
	//NODE *new_node = node + sizeof(NODE)*node_index
	NODE *new_node = &node_pool;
	new_node->item = item;

	/* Check if the list is empty */
        if (list == NULL)
        {
                printf("Error in procedure ListAppend:invalid parameter list");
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
	node_index += 1;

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
	NODE node;

        //NODE *new_node = node + sizeof(NODE)*node_index;
	NODE *new_node = &node_pool;
	new_node->item = item;

	/* Check if the list is empty */
        if (list == NULL)
        {	
                printf("Error in procedur ListPrepend:invalid parameter list");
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
	node_index += 1;

	return 0;
}

