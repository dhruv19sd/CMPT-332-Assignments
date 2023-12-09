/*# Dwight Makaroff   */
/*# student number    */
/*# nsid              */
/*# November 7, 2008  */
/* modified to use RT-Threads October 2018 */
/* No part of this program may be used for any profit or example for any
   purpose other than for help in A2 for CMPT 332 at the University
   of Saskatchewan in the fall term of 2018-19 without the expressed
   written consent of the author.

   Modified for fall term 2022-23

   *********** reader-writer.c ***********
*/

#include <stdio.h>

#include <rtthreads.h>
#include <RttCommon.h>

#include <reader-writer-monitor.h>

#define SLEEPMAX 20
#define STKSIZE 65536
#define NUM_PAGES 100    
#define NUM_THREADS 5    
#define PAGE_SIZE 1024   


struct page {
    int number; /* number == -1 means unused */
    bool reference;
    bool dirty;
};

int npages;
int next_slot;
int nslots;
struct page *slots;
struct page *current_page;    /*I am making track of first in page.*/ 

int convert_into_page(unsigned int address)
{
    return (address / PAGE_SIZE);
}

RTTTHREAD reader(unsigned int address, int size)
{
  int i;
  int page_number;

  for (i = 0; i < size; i++)
  {
    page_number = convert_into_page(address + i);
    printf("%d start read\n", page_number);
    StartRead();
    printf("%d Reading\n", page_number);   
    RttSleep((int) (rand() % SLEEPMAX));
    StopRead();
    printf("%ld stop read\n", myId);
    RttSleep((int) (rand() % SLEEPMAX));
  }

}

RTTTHREAD writer(unsigned int address, int size)
{
  
  int i;
  int page_number;

  for (i = 0; i < size; i++)
  {
    page_number = convert_into_page(address + i);
    printf("%ld start write\n", myId);
    StartWrite();
    printf("%ld writing\n", myId);
    RttSleep((int) (rand() % SLEEPMAX*5));
    StopWrite();
    printf("%ld stop write\n", myId);
    RttSleep((int) (rand() % SLEEPMAX*6));
  }

}

int mainp()
{
  int temp, temp2, temp3;
  RttSchAttr 	attr;
  RttThreadId	reader1Pid, reader2Pid, reader3Pid;
  RttThreadId	writer1Pid, writer2Pid;

  attr.startingtime = RTTZEROTIME;
  attr.priority = RTTNORM;
  attr.deadline = RTTNODEADLINE;

  setbuf(stdout, 0);

  srand(71);
  Initialize();
  temp = RttCreate(&reader1Pid, (void(*)()) reader,STKSIZE,"R1", (void *) 1000, 
		      attr, RTTUSR );
  if (temp == RTTFAILED) perror("RttCreate");

  temp2 = RttCreate(&writer1Pid, (void(*)()) writer,STKSIZE,"W1", (void *) 500,
		    attr, RTTUSR );
  if (temp2 == RTTFAILED) perror("RttCreate");
  temp3 = RttCreate(&reader2Pid, (void(*)()) reader,STKSIZE,"R2", (void *) 1001,
		       attr, RTTUSR );
  if (temp3 == RTTFAILED) perror("RttCreate");
  temp3 = RttCreate(&reader3Pid, (void(*)()) reader,STKSIZE,"R3", (void *) 1002,
		    attr, RTTUSR );
  if (temp3 == RTTFAILED) perror("RttCreate");
  temp3 = RttCreate(&writer2Pid, (void(*)()) writer,STKSIZE,"W2", (void *) 501, 
		    attr, RTTUSR );
  if (temp3 == RTTFAILED) perror("RttCreate");
  
  printf("Reader and Writer processes created\n");
    
  return(0);
}
