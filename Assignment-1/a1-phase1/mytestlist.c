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

int main( int argc, char *argv[] )
{
	LIST *list1 = ListCreate();
	LIST *list2 = ListCreate();
	struct node *head_value;	
	head_value = &(list1->head);
	void *item_value;
	item_value = &(head_value->item);
	ListAdd (list1, item_value); /*list1->head->item);*/
	ListInsert (list1, item_value); /*(list1->head)->item);*/
	ListAppend (list1, item_value); /*(list1->head)->item);*/
	ListPrepend (list1, item_value); /*(list1->head)->item);*/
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
	ListTrim(list1);
	
	return 0;
}
