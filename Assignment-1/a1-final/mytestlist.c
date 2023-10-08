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
	int dataaa;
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
	int data4 = 4;
	int data5 = 5;
	int data6 = 6;

	ListAdd(my_list, data1);
	printf("%d \n", my_list->head->item);
	dataaa = my_list->head->item;
	if(dataaa == 1)
	{
		printf("Successfully Added :)");
	}
	ListAdd(my_list, data3); 
	ListAdd(my_list, data2); 
	
	
	if (my_list->size == 3 &&
		((int)my_list->head->item) == 1 &&
		(int)my_list->head->next_node->item == 3 &&
		(int)my_list->tail->item == 2) 
	{
		printf("ListAdd succeeded\n");
	} 
	else 
	{
		printf("ListAdd failed\n");
	}

	/*************************************************************************/

	/* ListInsert Testing */

	my_list->current_node = my_list->head;
	ListInsert(my_list,&data4);

	/* Item is added to the start*/
	if (my_list->size == 4 &&
        	my_list->head->item == 4 && 
		my_list->head->next_node->item == 1 &&
		my_list->head->next_node->next_node->item == 3 &&
		my_list->tail->item == 2) 
	{
        	printf("ListInsert succeeded\n");
    	}
	else
	{
        	printf("ListInsert failed\n");
    	}

	/*************************************************************************/	

	/* ListAppend Testing */

	ListAppend(my_list,&data5);

	/* Item is added to the end*/
	if (my_list->size == 5 &&
        	my_list->head->item == 4 && 
		my_list->head->next_node->item == 1 &&
		my_list->head->next_node->next_node->item == 2 &&
		my_list->head->next_node->next_node->next_node->item == 3 &&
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

	ListPrepend(my_list,&data6);

	/* Item is added to the start*/
	if (my_list->size == 6 &&
        	my_list->head->item == 6 && 
		my_list->head->next_node->item == 4 &&
		my_list->head->next_node->next_node->item == 1 &&
		my_list->head->next_node->next_node->next_node->item == 2 &&
		my_list->head->next_node->next_node->next_node->next_node->item == 3 &&
		my_list->tail->item == 5) 
	{
        	printf("ListPrepend succeeded\n");
    	}
	else
	{
        	printf("ListPrepend failed\n");
    	}


        //LIST *list1 = ListCreate();
	//LIST *list2 = ListCreate();	 
	//ListConcat (list1, list2);
	//ListCount(list1);
	//ListFirst(list1);
	//ListLast(list1);
	//ListNext(list1);
	//ListPrev(list1);
	//ListCurr(list1);
	//ListRemove(list1);
	//ListTrim(list1);
	
	return 0;
}
