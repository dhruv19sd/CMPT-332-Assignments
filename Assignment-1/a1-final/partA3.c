/*
 *
 * Name: Vidhi Dhorajia, Dhruv Dalwadi 
 * NSID: ojk162, pzd905 
 * Student no:11331124, 11356773 
 * Course name: CMPT 332
 *
 */

#include <stdio.h>
#include <stdlib.h> 
#include <pthread.h>
#include "square.h"
#include <stdbool.h>
#include <unistd.h>
#include <time.h>

bool keep_running = true;
CHILD_T *child_thread;

int thread_id()
{
	int thread_id = pthread_self();
	return thread_id;
}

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
	printf("\nThread Successfully executed :)\n");
}
void *create_child_thread(void* child_void)
{
	int i;
	struct timespec start_time, end_time;
	CHILD_T *child_thread;
	child_thread = (CHILD_T*)child_void;
	child_thread->thread_id = pthread_self();
	
	clock_gettime(CLOCK_REALTIME, &start_time);
	
	for(i = 1; i <= (child_thread->square_size); i++)
	{
		if(!keep_running)
		{
			pthread_exit(0);
			child_thread->exce_time = ((double)end_time.tv_sec*1000 + (double)end_time.tv_nsec/1000000) -  ((double)start_time.tv_sec*1000 + (double)start_time.tv_nsec/1000000);
			exit(0);
		}
		
		Square(i);
		
	}

	clock_gettime(CLOCK_REALTIME, &end_time);
	child_thread->exce_time = ((double)end_time.tv_sec*1000 + (double)end_time.tv_nsec/1000000) -  ((double)start_time.tv_sec*1000 + (double)start_time.tv_nsec/1000000);
	pthread_exit(0);
	
}

void *create_parent_thread(void* parent_void)
{
	PARENT_T *parent_thread = (PARENT_T*)parent_void;
	int number_of_thread = parent_thread->threads_arg;
	pthread_t *child;
	int *number_of_child;
	
	int i;
	
	child = (pthread_t*)malloc(number_of_thread * sizeof(pthread_t));
	number_of_child = (int*)malloc(number_of_thread * sizeof(int));
	for(i = 0; i < number_of_thread; i++)
	{
		child_thread[i].square_size = parent_thread->size_args;
		child_thread[i].count = 0;
		child_thread[i].number_of_thread = parent_thread->threads_arg;
		number_of_child[i] = pthread_create(&child[i], NULL, create_child_thread, &child_thread[i]);
		if(number_of_child[i] == -1)
		{
			printf("CreateThread function is not able to make thread for Child.");
			exit(1);
		}
	}

	sleep((parent_thread->threads_arg));

	keep_running = false;

	pthread_exit(0);
}

int main (int argc, char *argv[]) 
{
	int threads;
	int deadline;
	int size;
	int num_parent;
	PARENT_T *dady_thread;	
	pthread_t parent_thread;


       	if(argc != 4) 
	{
	       	printf("Invalid number of argument, it should be 3 argument for threads, deadline and size.");
		exit(1); 
	}

	threads	= atoi(argv[1]);
	deadline = atoi(argv[2]);
	size = atoi(argv[3]);

	child_thread = (CHILD_T*)malloc((threads) * sizeof(CHILD_T));

	if(threads < 0 || deadline < 0 || size < 0)
	{
		printf("Something wrong with command line perameter. One of the perameter is negative number.");
		exit(1);
	}

	dady_thread  = (PARENT_T*)malloc(sizeof(PARENT_T));
	dady_thread->threads_arg = threads;
	dady_thread->deadline_arg = deadline;
	dady_thread->size_args = size;
	

	num_parent = pthread_create( &parent_thread,NULL, create_parent_thread, dady_thread);


	if(num_parent == -1)
	{
		printf("CreateThread function is not able to make thread for parent.");
		exit(1);
	}
	
	sleep(deadline);

	print_info();
			
	return 0;
}
