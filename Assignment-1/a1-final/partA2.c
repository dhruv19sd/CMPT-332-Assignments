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
#include <sys/time.h>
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
PROCESS create_child_thread(void* child_void)
{
	int i;
	CHILD_T *child_thread = (CHILD_T*)child_void;
	child_thread->thread_id = (int)MyPid();

	double start_time, end_time;
	
	start_time = Time();
	
	for(i = 1; i <= (child_thread->square_size); i++)
	{
		if(keep_running)
		{
			Square(i);
		}
	}

	end_time = Time();
	child_thread->exce_time = (end_time - start_time);
	
}

PROCESS create_parent_thread(void* parent_void)
{
	PARENT_T *parent_thread = (PARENT_T*)parent_void;
	int number_of_thread = parent_thread->threads_arg;
	PID child[number_of_thread];
	int i;
	for(i = 0; i < number_of_thread; i++)
	{
		child_thread[i].square_size = parent_thread->size_args;
		child_thread[i].count = 0;
		child_thread[i].number_of_thread = parent_thread->threads_arg;
		child[i] = Create((void(*)())create_child_thread, 10000,"child_thread", (void *)&child_thread[i], NORM, USR);
		if(child[i] == PNUL)
		{
			printf("CreateThread function is not able to make thread for Child.");
			return -1;
		}
	}

	Sleep((parent_thread->deadline_arg));

	keep_running = false;

	return 0;
}

int mainp (int argc, char *argv[]) 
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

	PARENT_T dady_thread = {threads, deadline,size};

	PID parent_thread = Create((void(*)())create_parent_thread, 10000, "parent_thread", (void *)&dady_thread, HIGH, USR);

	if(Sleep(deadline) == -1)
	{
		printf("Out of Range!");
		return -1;
	}

	keep_running = false;

	if(parent_thread == PNUL)
	{
		printf("CreateThread function is not able to make thread for parent.");
		return -1;
	}
	print_info();
	return 0;
}
