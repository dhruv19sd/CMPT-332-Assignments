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

int Square(int N)
{
	count_of_square((int)GetCurrentThreadId());
	
	if (N == 0)
	{
		return 0;
	}

	return (Square(N-1) + N + N - 1);
}

