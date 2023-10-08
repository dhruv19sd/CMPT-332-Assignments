/*
 * Group 10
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
#include <time.h>

bool keep_running = true;
CHILD_T *child_thread;

/* This function returns the thread id */
int thread_id()
{
	int thread_id = MyPid();
	return thread_id;
}

/* This functions count the number of invocation of square function */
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

/* This function prints the information of all the threads */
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
	printf("\nThread Successfully executed :) \n");
}

/* This function creates the child thread */
PROCESS create_child_thread(void* child_void)
{
	int i;
	struct timespec start_time, end_time;
	CHILD_T *child_thread;

	/* Returns the current thread id */
	child_thread = (CHILD_T*)child_void;
	child_thread->thread_id = (int)MyPid();
	
	/* Returns the start time */
	clock_gettime(CLOCK_REALTIME, &start_time);
	
	/* This loop calls the square function */
	for(i = 1; i <= (child_thread->square_size); i++)
	{
		if(keep_running)
		{
			Square(i);
		}
	}

	/* Returns the end time */
	clock_gettime(CLOCK_REALTIME, &end_time);

	/* Returns the execution time */
	child_thread->exce_time = ((double)end_time.tv_sec*1000 + (double)end_time.tv_nsec/1000000) -  ((double)start_time.tv_sec*1000 + (double)start_time.tv_nsec/1000000);	
}

/* This function creates the parent thread */
PROCESS create_parent_thread(void* parent_void)
{
	PARENT_T *parent_thread = (PARENT_T*)parent_void;
	int number_of_thread = parent_thread->threads_arg;
	PID *child;
	int i;
	
	/* Allocate the memory for child thread */ 
	child = (PID*)malloc(number_of_thread * sizeof(PID));

	/* This loop creates the child thread */
	for(i = 0; i < number_of_thread; i++)
	{
		child_thread[i].square_size = parent_thread->size_args;
		child_thread[i].count = 0;
		child_thread[i].number_of_thread = parent_thread->threads_arg;
		child[i] = Create((void(*)())create_child_thread, 10000,"child_thread", &child_thread[i], NORM, USR);
		if(child[i] == PNUL)
		{
			printf("CreateThread function is not able to make thread for Child.");
			exit(1);
		}
	}

	/* Sleeps the parent thread for given deadline */
	Sleep((parent_thread->threads_arg)*100);

	/* Terminate the child thread */
	keep_running = false;
	print_info();

	/* This loop kills the child thread */
	for (i = 2; i <= number_of_thread+1 ; i++)
	{
		if(PExists(i))
		{
			if (Kill(i) == PNUL)
			{
				printf("There is some problemm with killing threads.");
				exit(1);
			}
		}
	}
	free(child);
	free(child_thread);
	printf("All memory are cleaned up and also all threads are killed :)");
}

void mainp (int argc, char *argv[]) 
{
	/* Three command line parameters */
	int threads;
	int deadline;
	int size;

	/* This is the structure for parent thread */
	PARENT_T *dady_thread;	
	PID parent_thread;

	/* Check the number of command line parameters */
       	if(argc != 4) 
	{
	       	printf("Invalid number of argument, it should be 3 argument for threads, deadline and size.");
		exit(1); 
	}

	/* Convert the command line parameters into integer */
	threads	= atoi(argv[1]);
	deadline = atoi(argv[2]);
	size = atoi(argv[3]);

	/* Allocate the memory for child thread */
	child_thread = (CHILD_T*)malloc((threads) * sizeof(CHILD_T));

	/* Check the command line parameters */
	if(threads < 0 || deadline < 0 || size < 0)
	{
		printf("Something wrong with command line perameter. One of the perameter is negative number.");
		exit(1);
	}

	/* Allocate the memory for parent thread */ 
	dady_thread  = (PARENT_T*)malloc(sizeof(PARENT_T));
	dady_thread->threads_arg = threads;
	dady_thread->deadline_arg = deadline;
	dady_thread->size_args = size;

	/* Create the parent thread */
	parent_thread = Create((void(*)())create_parent_thread, 16000, "parent_thread", dady_thread, HIGH, USR);

	/* Check the parent thread */
	if(parent_thread == PNUL)
	{
		printf("CreateThread function is not able to make thread for parent.");
		exit(1);
	}
}
