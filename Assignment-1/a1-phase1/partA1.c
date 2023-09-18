/*
 *
 * Name: Vidhi Dhorajia, Dhruv Dalwadi 
 * NSID: ojk162, pzd905 
 * Student no:11331124, 11356773 
 * Course name: CMPT 332
 *
 */

#include <stdio.h> 
#include <windows.h> 
#include <ctype.h>
#include "square.h"

DWORD WINAPI create_child_thread(LPVOID child_void)
{
	/* CTHREAD *cthread = (*CTHREAD) child_void;
	 * calling function Square()
	 * noting time using GetSystemTime() and store into CTREAD->exce_time
	 * terminating child threads 
	 * Using while loop printing all details.
	 */
	int answer = Square(2);
	if(answer != 4)
	{
		printf("Square function is not working!");
		return -1;
	}

	return 0;
	
}

DWORD WINAPI create_parent_thread(LPVOID parent_void)
{
	/*PTHREAD *pthread = (*PTHREAD) parent_void;
	* Now we are making array of child thread and the size of array is
	* p_thread->thread which is taken from the user.
	* Creating CTHREAD array.
	*Now we can create thread_id using inbuilt function of windows.h GetCurrentThreadId() and assign uniqe thread_id to each child through given CTHREAD array
	*Using for loop we are going to make child thread using CreateThread() function until thread limit reached.
	*Sleep until deadline.
	*and close the child thread using CloseHandle() function.
	*/

	return 0;
}



int main (int argc, char *argv[]) 
{
       	if(argc != 4) 
	{
	       	printf("Invalid number of
		argument, it should be 3 argument for threads, deadline and
		size.");
		return -1; 
	}

	int threads = atoi(argv[1]);
	int deadline = atoi(argv[2]);
	int size = atoi(argv[3]);

	if(!isDigit(threads) || !isDigit(deadline) || !isDigit(size) || threads < 0 || deadline < 0 || size < 0)
	{
		printf("Something wrong with command line perameter. One of the perameter is not digit or is negative number.");
		return -1;
	}

	PTHREAD p_thread = {threads, deadline, size};

	HANDLE parent_thread = CreateThread (NULL, 0, (LPTHREAD_START_ROUTINE)create_parent_thread, &p_thread, 0, NULL);

	if(parent_thread == NULL)
	{
		printf("CreateThread function is not able to make thread for parent.");
		return -1;
	}
	return 0;
}

