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

LIST *entryq;
LIST *urgentq;
LIST *cv_wait;
LIST *cv_signal;
int monBusy = 0;


void MonInit(int numCond)
{
	entryq = ListCreate();
	urgentq = ListCreate();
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

