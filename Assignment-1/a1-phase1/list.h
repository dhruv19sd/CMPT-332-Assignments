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

#ifndef LIST
#define LIST

#define MAX_LIST 100
#define MAX_NODE 1000

typedef struct LIST
{
	NODE *head;
	NODE *tail;
	NODE *current_node;
	int size;
}LIST;
										

typedef struct NODE
{
	void *item;
	NODE *next;
	NODE *prev;

}NODE;

LIST list[MAX_LIST];
NODE node[MAX_NODE];


LIST *ListCreate ();
int ListCount (LIST *list);
void *ListFirst (LIST *list);
void *ListLast (LIST *list);
void *ListNext (LIST *list);
void *ListPrev (LIST *list);
void *ListCurr (LIST *list);
int ListAdd (LIST *list, void* item);
int ListInsert (LIST *list, void* item);
int ListAppend (LIST *list, void* item);
int ListPrepend (LIST *list, void* item);
void *ListRemove (LIST *list);
void ListConcat (LIST *list1, LIST *list2);
void ListFree (LIST *list, void* itemFree);
void *ListTrim (LIST *list);
void *ListSearch (LIST *list, int comparator, void* comparisonArg);

#endif
