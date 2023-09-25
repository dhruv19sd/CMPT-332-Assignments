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
#include <square.h>
#include <stdbool.h>

bool keep_running = true;
CHILD_P *child_thread;

void count_of_square(int thread_id)
{
	int i;
	while(child_thread[i] != NULL)
	{
		if(child_thread[i].thread_id == thread_id)
		{
			child_thread[i].count++;
		}
		i++;
	}
}

void print_info()
{
	int i;
	while(child_thread[i] != NULL)
	{
		printf("Thread ID: %d		Execution Time: %f		Number of Invocations: %d", child_thread[i].thread_id, child_thread[i].exce_time, child_thread[i].count);
		i++;
	}
}

DWORD WINAPI create_child_thread(LPVOID child_void)
{
	/* CTHREAD *cthread = (*CTHREAD) child_void;
	 * calling function Square()
	 * noting time using GetSystemTime() and store into CTREAD->exce_time
	 * terminating child threads 
	 * Using while loop printing all details.

	int answer = Square(2);
	if(answer != 4)
	{
		printf("Square function is not working!");
		return -1;
	}
	*/
	CHILD_T *child_thread = (*CHILD_T) child_void;
	child_thread->thread_id = (int)GetCurrentThreadId();
	int i;
	SYSTEMTIME start_time, end_time;
	GetSystemTime(&start_time);
	
	for(i = 1; i <= (child_thread->square_size); i++)
	{
		if(keep_running)
		{
			Square(i);
		}
	}

	GetSystemTime(&end_time);
	child_thread->exce_time = (double)(end_time.wHour - start_time.wHour) * 3600 +  (double)(end_time.wMinute - end_time.wMinute) * 60 + (double)(end_time.wSecond - start_time.wSecond) + (double)(end_time.wMillisecond - start_time.wMillisecond) * 0.001;

	return 0;
	
}

	/*PTHREAD *pthread = (*PTHREAD) parent_void;
	* Now we are making array of child thread and the size of array is
	* p_thread->thread which is taken from the user.
	* Creating CTHREAD array.
	*Now we can create thread_id using inbuilt function of windows.h GetCurrentThreadId() and assign uniqe thread_id to each child through given CTHREAD array
	*Using for loop we are going to make child thread using CreateThread() function until thread limit reached.
	*Sleep until deadline.		printf("CreateThread function is not able to make thread for parent.");
		return -1;

	*and close the child thread using CloseHandle() function.
	*/

DWORD WINAPI create_parent_thread(LPVOID parent_void)
{
	PARENT_P *parent_thread = (*PARENT_P) parent_void;
	int number_of_thread = parent_thread->threads_arg;
	child_thread = (*CHILD_P) malloc((number_of_thread) * sizeof(CHILD_P));
	HANDLE child[number_of_thread];
	int i;
	for(i = 0; i < number_of_thread; i++)
	{
		child_thread[i].square_size = parent_thread->size_args;
		child_thread[i].count = 0;
		child[i] = CreateThread (NULL, 0, (LPTHREAD_START_ROUTINE)create_child_thread, &child_thread[i], 0, NULL);
		if(child[i] == NULL)
		{
			printf("CreateThread function is not able to make thread for Child.");
			return -1;
		}
	}

	Sleep((parent_thread->deadline_args) * 1000);

	keep_running = false;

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
	child_thread = (*CHILD_T) malloc((number_of_thread) * sizeof(CHILD_T));

	if(threads < 0 || deadline < 0 || size < 0)
	{
		printf("Something wrong with command line perameter. One of the perameter is negative number.");
		return -1;
	}

	PARENT_T dady_thread = {threads, deadline, size};

	HANDLE parent_thread = CreateThread (NULL, 0, (LPTHREAD_START_ROUTINE)create_parent_thread, &dady_thread, 0, NULL);

	if(parent_thread == NULL)
	{
		printf("CreateThread function is not able to make thread for parent.");
		return -1;
	}
	
	print_info();

	return 0;
}

