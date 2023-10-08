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
 * This function return current item and take it out of list. Make the next item 
 * the current one.
 * Returns list->current_node->item succes and NULL on failure.
 */
void *ListRemove (LIST *list)
{
	NODE *removed_node;	

       if (list == NULL)
	{
		printf("Error in procedure ListRemove: list is empty\n\n");
		return NULL;
	}
	else if(list->size == 0)
	{
		printf("List is empty so we can remove any item.\n\n");
		return NULL;
	}
	
	removed_node = list->current_node;
	
	
	if (list->size == 1)
	{
		list->head = NULL;
		list->tail = NULL;
		list->current_node = NULL;
	}
	else if (removed_node == list->head)
	{
		list->head = removed_node->next_node;
		list->current_node = list->head;
		list->head->prev_node = NULL;
		
	}
	else if (removed_node == list->tail)
	{
		list->tail = removed_node->prev_node;
		list->current_node = list->tail;
		list->tail->next_node = NULL;
		
	}
	else
	{
		list->current_node->prev_node->next_node = removed_node->next_node;
		list->current_node = removed_node->next_node;
		list->current_node->prev_node = removed_node->next_node;
		 
	}
	
	list->size -= 1;
	
	return removed_node->item;
}

/*
 * This function deletes the list. itemFree is a pointer to a routine that frees 
 * an item.
 */
void ListFree (LIST *list, void(* itemFree)(void* ))
{
	
       	if (list == NULL && itemFree == NULL)
	{	
		printf("Error in procedure ListFree: list and itemFree are empty\n\n");
		return;
	}
	else if(list->size == 0)
	{
		printf("List is already empty.");
		return;
	}
	
	list->current_node = list->head;
	
	while(list->current_node->next_node != NULL)
	{
		(*itemFree)(list->current_node->item);
		list->current_node = list->current_node->next_node;
	}
	
	list->head = NULL;
	list->tail = NULL;
	list->current_node = NULL;
	list->size = 0;
	printf("List is free now.");
}

/*
 * This function returns last item and take it out of list. The current pointer 
 * shall be the new last item in the list.
 * Returns list->tail->item succes and NULL on failure.
 */
void *ListTrim (LIST *list)
{
	NODE *last_node;

       	if (list == NULL)
	{
		printf("Error in procedure ListTrim: list is empty\n\n");
		return NULL;
	}
	else if (list->size == 0)
	{
		printf("List is empty.");
		return NULL;
	}

	last_node = list->tail;
		
	if (list->size == 1)
	{
		list->current_node = NULL;
		list->head = NULL;
		list->tail = NULL;
	}
	else
	{
		list->tail = list->tail->prev_node;
		list->tail->next_node = NULL;
		list->current_node = list->tail;
	}
	list->size -= 1;
	return (last_node->item);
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
		return;
        }
	else if ((list1->size == 0 && list2->size == 0) || (list2->size == 0))
	{
		printf("both list is empty. so we cannot do concatination.");
		return;
	}
	
	if(list1->size == 0)
	{
		list1->head = list2->head;
		list1->tail = list2->tail;
		list1->current_node = list1->head;
	}
        else
        {
		list1->tail->next_node = list2->head;
		list2->head->prev_node = list1->tail;
		list1->tail = list2->tail;
	}
	
	list1->size += list2->size;
	ListFree(list2, free);
}

