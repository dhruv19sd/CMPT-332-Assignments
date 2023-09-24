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

extern bool keep_running = false;

typedef struct parent_thread_info
{
	int threads_arg;
	int deadline_arg;
	int size_args;
}PTHREAD;

typedef struct child_thread_info
{
	DWORD thread_id;
	DWORD exce_time;
	int square_size;
}CTHREAD;

int Square (int N);

