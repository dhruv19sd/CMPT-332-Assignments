/*
 *
 * Name: Vidhi Dhorajia, Dhruv Dalwadi 
 * NSID: ojk162, pzd905 
 * Student no:11331124, 11356773 
 * Course name: CMPT 332
 *
 */

#include <stdio.h> 
#include <os.h> 
#include "square.h"
#include <stdbool.h>

bool keep_running = true;
CHILD_T *child_thread;

void count_of_square(int thread_id)
{
	int i;
	int thread = child_thread[0].number_of_thread;
	for(i = 0; i < thread; i++)
	{
		if(child_thread[i].thread_id == thread_id)
		{
			child_thread[i].count++;
			return;
		}
	}
}

void print_info()
{
	int i;
	int thread = child_thread[0].number_of_thread;
	for(i = 0; i < thread; i++)
	{
		printf("%d) \n", i+1);
		printf("Thread ID: %d \n", child_thread[i].thread_id);
		printf("Execution Time: %f \n", child_thread[i].exce_time);
		printf("Number of Invocations: %d \n", child_thread[i].count);
	}

	printf("\nThread Successfully executed :)");
}

DWORD WINAPI create_child_thread(LPVOID child_void)
{
	int i;
<<<<<<< HEAD
	CHILD_T *child_thread = (CHILD_T*)child_void;
=======
	CHILD_T child_thread = (CHILD_T)child_void;
>>>>>>> 388fb5ce8596c4a0f806cf6e0679ccbffc000d9e
	child_thread->thread_id = (int)GetCurrentThreadId();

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
	child_thread->exce_time = (double)(end_time.wHour - start_time.wHour) * 3600 +  (double)(end_time.wMinute - end_time.wMinute) * 60 + (double)(end_time.wSecond - start_time.wSecond) + (double)(end_time.wMilliseconds - start_time.wMilliseconds) * 0.001;

	return 0;
	
}


DWORD WINAPI create_parent_thread(LPVOID parent_void)
{
<<<<<<< HEAD
	PARENT_T *parent_thread = (PARENT_T*)parent_void;
=======
	PARENT_T parent_thread = (PARENT_T)parent_void;
>>>>>>> 388fb5ce8596c4a0f806cf6e0679ccbffc000d9e
	int number_of_thread = parent_thread->threads_arg;
	PID child[number_of_thread];
	int i;
	for(i = 0; i < number_of_thread; i++)
	{
		child_thread[i].square_size = parent_thread->size_args;
		child_thread[i].count = 0;
		child_thread[i].number_of_thread = parent_thread->threads_arg;
		child[i] = Create(create_child_thread,0,"child_thread", &child_thread[i], NORM, USR);
		if(child[i] == NULL)
		{
			printf("CreateThread function is not able to make thread for Child.");
			return -1;
		}
	}

	Sleep((parent_thread->deadline_arg) * 1000);

	keep_running = false;

	return 0;
}



int main (int argc, char *argv[]) 
{
       	if(argc != 4) 
	{
	       	printf("Invalid number of argument, it should be 3 argument for threads, deadline and size.");
		return -1; 
	}

	int threads;
	int deadline;
	int size;

	threads	= atoi(argv[1]);
	deadline = atoi(argv[2]);
	size = atoi(argv[3]);

	child_thread = (CHILD_T*)malloc((threads) * sizeof(CHILD_T));

	if(threads < 0 || deadline < 0 || size < 0)
	{
		printf("Something wrong with command line perameter. One of the perameter is negative number.");
		return -1;
	}

	PARENT_T dady_thread = {threads_arg:threads, deadline_arg:deadline, size_args:size};

	PID parent_thread = Create(create_parent_thread,0,"parent_thread", &dady_thread, HIGH, USR);

	Sleep((deadline) * 1000);

	keep_running = false;

	if(parent_thread == NULL)
	{
		printf("CreateThread function is not able to make thread for parent.");
		return -1;
	}

	print_info();

	return 0;
<<<<<<< HEAD
}
+
=======
}
>>>>>>> 388fb5ce8596c4a0f806cf6e0679ccbffc000d9e
