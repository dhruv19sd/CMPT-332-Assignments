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
#include<stdio.h>
#include<stdlib.h>

#include "list.h"

int main( int argc, char *argv[] )
{
	LIST* my_list = ListCreate();

	if (my_list != NULL) 
	{
		printf("ListCreate succeeded\n");
	}
	else 
	{
		printf("ListCreate failed\n");
	}

	/*************************************************************************/

	/* ListAdd Testing */

	int data1 = 1;
	int data2 = 2;
	int data3 = 3;

	ListAdd(my_list, &data1);
	ListAdd(my_list, &data3); 
	ListAdd(my_list, &data2); 

	if (my_list->size == 3 &&
		my_list->head->item == 1 &&
		my_list->head->next->item == 2 &&
		my_list->tail->item == 3) 
	{
		printf("ListAdd succeeded\n");
	} 
	else 
	{
		printf("ListAdd failed\n");
	}

	/*************************************************************************/

	/* ListInsert Testing */
	int data4 = 4;

	my_list->current_node = list->head;
	ListInsert(my_list,&data4);

	/* Item is added to the start*/
	if (my_list->size == 4 &&
        	my_list->head->item == 4 && 
		my_list->head->next->item == 1 &&
		my_list->head->next->next->item == 2 &&
		my_list->tail->item == 3) 
	{
        	printf("ListInsert succeeded\n");
    	}
	else
	{
        	printf("ListInsert failed\n");
    	}

	/*************************************************************************/	

	/* ListAppend Testing */
	int data5 = 5;

	ListAppend(my_list,&data4);

	/* Item is added to the end*/
	if (my_list->size == 5 &&
        	my_list->head->item == 4 && 
		my_list->head->next->item == 1 &&
		my_list->head->next->next->item == 2 &&
		my_list->head->next->next->next->item == 3 &&
		my_list->tail->item == 5) 
	{
        	printf("ListAppend succeeded\n");
    	}
	else
	{
        	printf("ListAppend failed\n");
    	}

	/*************************************************************************/
	
	/* ListPrepend Testing */
	int data6 = 6;

	ListPrepend(my_list,&data6);

	/* Item is added to the start*/
	if (my_list->size == 6 &&
        	my_list->head->item == 6 && 
		my_list->head->next->item == 4 &&
		my_list->head->next->next->item == 1 &&
		my_list->head->next->next->next->item == 2 &&
		my_list->head->next->next->next->next->item == 3 &&
		my_list->tail->item == 5) 
	{
        	printf("ListPrepend succeeded\n");
    	}
	else
	{
        	printf("ListPrepend failed\n");
    	}


        /*LIST *list1 = ListCreate();
	LIST *list2 = ListCreate();
	struct node *head_value;	
	head_value = &(list1->head);
	void *item_value;
	item_value = &(head_value->item);
	ListAdd (list1, (void *)0);
	ListAdd (list1, item_value); 
	ListInsert (list1, item_value); 
	ListAppend (list1, item_value); 
	ListPrepend (list1, item_value); 
	ListConcat (list1, list2);
	ListCount(list1);
	ListFirst(list1);
	ListLast(list1);
	ListNext(list1);
	ListPrev(list1);
	ListCurr(list1);
	ListSearch(list1, 0, item_value);
	ListRemove(list1);
	ListFree(list1, item_value);
	ListTrim(list1);*/
	
	return 0;
}
