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

typedef struct Node{
	void* item;
}Node;

LIST *ListCreate();
int ListCount (List list);
void *ListFirs (List list);
void *ListLast (List list);
void *ListNext (List list);
void *ListPrev (List list);
void *ListCurr (List list);
int ListAdd (List list, void* item);
int ListInsert (List list, void* item);
int ListAppend (List list, void* item);
int ListPrepend (List list, void* item);
void *ListRemove (List list);
void ListConcat (List list1, List list2);
void ListFree (List list, void* itemFree);
void *ListTrim (List list);
void *ListSearch (List list, int comparator, void* comparisonArg);

#endif
