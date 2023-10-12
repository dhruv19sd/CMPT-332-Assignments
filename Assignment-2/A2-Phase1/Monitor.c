/*
 * Group 10
 *
 * Name: Vidhi Dhorajia, Dhruv Dalwadi 
 * NSID: ojk162, pzd905 
 * Student no:11331124, 11356773 
 * Course name: CMPT 332
 *
 */

#include<stdio.h>
#include<Monitor.h>
#include<stdbool.h>
#include<list.h>
#include<rtthreads.h>

/* Creating semaphores*/
RttSem enterQ;
RttSem urgentQ;
RttSem mutex;

RttSem cv1;
RttSem cv2;
RttSem cv3;
RttSem cv4;

/* Creatring lists*/
LIST *cv1_list;
LIST *cv2_list;
LIST *cv3_list;
LIST *cv4_list;
LIST *enterQ_list;
LIST *urgentQ_list;

bool monitor_occupied = false;

void MonInit()
{
	enterQ_list = ListCreate();
	urgentQ_list = ListCreate();
	cv1_list = ListCreate();
	cv2_list = ListCreate();
	cv3_list = ListCreate();
	cv4_list = ListCreate();

	RttAllocSem(&enterQ, 1, RTTFCFS);
	RttAllocSem(&urgentQ, 0, RTTFCFS);
	RttAllocSem(&mutex, 1, RTTFCFS);
	RttAllocSem(&cv1, 0, RTTFCFS);
	RttAllocSem(&cv2, 0, RTTFCFS);
	RttAllocSem(&cv3, 0, RTTFCFS);
	RttAllocSem(&cv4, 0, RTTFCFS);

}

void MonEnter()
{
	printf("Got to procedure MonEnter()\n");
}

void MonLeave()
{
	printf("Got to procedure MonLeave()\n");
}

void MonWait(int cv)
{
        if(cv > 2 || cv < 0)
	{
		printf("Invalid cv\n");
	}
	else
	{
		printf("Got to procedure MonWait()\n");
	}
}

void MonSignal(int cv)
{
	if(cv > 2 || cv < 0)
	{
		printf("Invalid cv\n");
	}
	else
	{
		printf("Got to procedure MonSignal()\n");
	}
}

