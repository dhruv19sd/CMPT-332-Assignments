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
#include "square.h"

bool keep_running = true; 

int *counter = NULL; 

int Square(int N)
{
	(*counter++);
	if(keep_running == false)
	{
		return 0;
	}
	if (N == 0)
	{
		return 0;
	}

	return (Square(N-1) + N + N - 1);
}

