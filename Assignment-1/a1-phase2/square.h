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
#include <stdio.h>
#include <windows.h>
#include <stdbool.h> 

typedef struct parent_thread_info
{
	int threads_arg;
	int deadline_arg;
	int size_args;
}PARENT_T;

typedef struct child_thread_info
{
	int thread_id;
	int number_of_thread;
	double exce_time;
	int square_size;
	int count;
}CHILD_T;

int Square (int N);

void count_of_square(int thread_id);
