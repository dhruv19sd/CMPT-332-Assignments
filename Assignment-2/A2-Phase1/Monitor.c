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

RttSem enterQ;
RttSem urgentQ;
RttSem mutex;

RttSem cv1;
RttSem cv2;
RttSem cv3;
RttSem cv4;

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

}

void MonLeave()
{
        if(ListCount(entryq) > 0)
        {
                ListTrim(entryq);
        }
        else if(ListCount(urgentq) > 0)
        {
                ListTrim(urgentq);
        }
        else
        {       
               monBusy = 0; 
        }
}

void MonWait(int cv)
{
        
}

void MonSignal(int cv)
{
}

