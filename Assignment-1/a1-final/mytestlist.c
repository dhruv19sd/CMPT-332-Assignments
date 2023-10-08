/*
 * A1-Phase3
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

#include <list.h>

int intComparator(void *first_arg, void* second_arg)
{
	if(*(int*)first_arg == *(int*)second_arg)
	{
		return 0;
	}

	return 1;
}

void freeItem(void *free_any)
{
	free(free_any);
	return;
}


int main()
{
	LIST *test_list;
	LIST *test_list2;
	NODE *current;
	int *result;
	int *test1, *test2, *test3, *test4, *test5, *test6;
	int *test7, *test8, *test9, *test10, *test11, *test12;

	test1 = (int*)malloc(sizeof(int));	
	test2 = (int*)malloc(sizeof(int));	
	test3 = (int*)malloc(sizeof(int));	
	test4 = (int*)malloc(sizeof(int));	
	test5 = (int*)malloc(sizeof(int));	
	test6 = (int*)malloc(sizeof(int));	
	test7 = (int*)malloc(sizeof(int));	
	test8 = (int*)malloc(sizeof(int));	
	test9 = (int*)malloc(sizeof(int));	
	test10 = (int*)malloc(sizeof(int));	
	test11 = (int*)malloc(sizeof(int));	
	test12 = (int*)malloc(sizeof(int));	
	test_list = ListCreate();
	test_list2 = ListCreate();
	if(test_list == NULL && test_list2 == NULL)
	{
		printf("Error has been occur during allocating new list.\n\n");
	}
	else
	{
		printf("List is created successfully.\n\n");
	}


	printf("*******************************************************************");
	printf("\n         Testing For list_adder.c file functions.\n");
	printf("*******************************************************************\n");
	
	*test1 = 19;
	ListAdd(test_list, test1);
	if( (*(int*)ListCurr(test_list)) == *test1)
	{
		printf("Item added successfully trough ListAdd() method.\n\n");
	}
	else
	{
		printf("Item did not added at the right place. Expected item: %d\n\n", *test1);
	}


	*test2 = 3;
	ListAppend(test_list, test2);
	if( (*(int*)ListCurr(test_list)) == *test2)
	{
		printf("Item added successfully through ListAppend() method.\n\n");
	}
	else
	{
		printf("Item did not added at the right place. Expected item: %d\n\n", *test2);
	}


	*test3 = 20;
	ListAdd(test_list, test3);
	if( (*(int*)ListCurr(test_list)) == *test3)
	{
		printf("Item added successfully through ListAdd() method.\n\n");
	}
	else
	{
		printf("Item did not added at the right place. Expected item: %d\n\n", *test3);
	}

	*test4 = 1;
	ListAppend(test_list, test4);
	if( (*(int*)ListCurr(test_list)) == *test4)
	{
		printf("Item added successfully.through ListAppend() method\n\n");
	}
	else
	{
		printf("Item did not added at the right place. Expected item: %d\n\n", *test4);
	}

	*test5 = 28;
	ListPrepend(test_list, test5);
	if( (*(int*)ListCurr(test_list)) == *test5)
	{
		printf("Item added successfullythrough ListPrepend() method.\n\n");
	}
	else
	{
		printf("Item did not added at the right place. Expected item: %d\n\n", *test5);
	}

	*test6 = 12;
	ListInsert(test_list, test6);
	if( (*(int*)ListCurr(test_list)) == *test6)
	{
		printf("Item added successfully through ListInsert() method.\n\n");
	}
	else
	{	
		printf("\nItem did not added at the right place. Expected item: %d\n\n", *test6);
	}


    printf("List contents:\n");
    current = test_list->head;
    while (current != NULL) {
        int *data = (int *)current->item;
        printf("%d \n", *data);
        current = current->next_node;
    }

    printf("\n");
	printf("Total Number of Items: %d\n\n", ListCount(test_list));

	printf("\n    Testing completed for list_adder.c file functions.\n\n");

	printf("*******************************************************************");
	printf("\n         Testing For list_movers.c file functions.\n");
	printf("*******************************************************************\n");

	result = (int*)ListFirst(test_list);
	if(result == (int*)(test_list->head->item))
	{
		printf("Got the expected result for ListFirst() method.\n\n");
	}
	else
	{
		printf("Expected result: %d, Actual Result: %d\n\n", *(int*)(test_list->head->item), *result);
	}

	result = (int*)ListLast(test_list);
	if(result == (int*)(test_list->tail->item))
	{
		printf("Got the expected result for ListLast() method.\n\n");
	}
	else
	{
		printf("Expected result: %d, Actual Result: %d\n\n", *(int*)(test_list->tail->item), *result);
	}

	result = (int*)ListNext(test_list);
	if(result == NULL)
	{
		printf("Got the expected result for ListNext() method.\n\n");
	}
	else
	{
		printf("Expected result: %d, Actual Result: %d\n\n", *(int*)(NULL), *result);
	}

	result = (int*)ListPrev(test_list);
	if(result == (int*)(test_list->tail->prev_node->item))
	{
		printf("Got the expected result for ListPrev() method.\n\n");
	}
	else
	{
		printf("Expected result: %d, Actual Result: %d\n\n", *(int*)(test_list->tail->prev_node->item), *result);
	}

	result = (int*)ListCurr(test_list);
	if(result == (int*)(test_list->current_node->item))
	{/*
 * A1-Phase2
 * Group 10
 *
 * Name: Vidhi Dhorajia, Dhruv Dalwadi
 * NSID: ojk162, pzd905
 * Student no: 11331124, 11356773
 * Course name: CMPT 332
 *
 */
		printf("Got the expected result for ListFirst() method.\n\n");
	}
	else
	{
		printf("Expected result: %d, Actual Result: %d\n\n", *(int*)(test_list->current_node->item), *result);
	}
	
	printf("\n    Testing completed for list_movers.c file functions.\n\n");

	printf("*******************************************************************");
	printf("\n         Testing For list_removers.c file functions.\n");
	printf("*******************************************************************\n");

	result = (int*)ListRemove(test_list);

	if(*result == 20)
	{
		printf("Got the expected result for ListRemove() method.\n\n");
	}

	else
	{
		printf("Expected result: %d, Actual Result: %d\n\n", 20, *result);
	}


	printf("List contents after executing ListRemove() method:\n");
    current = test_list->head;
    while (current != NULL) {
        int *data = (int *)current->item;
        printf("%d \n", *data);
        current = current->next_node;
    }

	result = (int*)ListTrim(test_list);

	if(*result == 1)
	{
		printf("Got the expected result for ListTrim() method.\n\n");
	}

	else
	{
		printf("Expected result: %d, Actual Result: %d\n\n", 1, *result);
	}

	printf("List contents after executing ListTrim() method:\n");
    current = test_list->head;
    while (current != NULL) {
        int *data = (int *)current->item;
        printf("%d \n", *data);
        current = current->next_node;
    }

	*test7 = 34;
	*test8 = 23;
	*test9 = 45;
	*test10 = 64;
	*test11 = 75;
	*test12 = 73;

	ListAdd(test_list2, test7);
	ListAdd(test_list2, test8);
	ListAdd(test_list2, test9);
	ListAdd(test_list2, test10);
	ListAdd(test_list2, test11);
	ListAdd(test_list2, test12);

	ListConcat(test_list, test_list2);

	printf("\nList contents after executing ListConcat() method:\n");
	current = test_list->head;
    while (current != NULL) {
        int *data = (int *)current->item;
        printf("%d \n", *data);
        current = current->next_node;
    }


		printf("\n\n*******************************************************************");
	printf("\n         Testing completed succesfully for all Functions.  :))\n");
	printf("*******************************************************************\n");


	return 0;
}
