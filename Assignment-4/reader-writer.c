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
#include <stdbool.h>
#include <math.h>
#include <assert.h>  
#include <unistd.h>
#include <rtthreads.h>
#include <RttCommon.h>

#include <reader-writer-monitor.h>


#define CODE_START 0x1000
#define DATA_START 0x4000
#define HEAP_START 0x8000

#define SLEEPMAX 20
#define STKSIZE 65536
#define NUM_PAGES 100    
#define NUM_THREADS 5    
#define PAGE_SIZE 1024   
#define ADDRESSES 100 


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

double rand_val(int seed);
int zipf(double alpha, int n);


unsigned int zipf_address(unsigned int start, unsigned int end, double alpha)
{
    double z;
    double sum_prob = 0;
    unsigned int i;

     z = (rand() / (double) RAND_MAX);
    for (i = start; i <= end; i += PAGE_SIZE)
    {
        sum_prob += 1 / pow(i, alpha);
        if (sum_prob >= z)
        {
            return i;
        }
    }
    return start;
}

int zipf(double alpha, int n)
{
  static int first = TRUE;
  static double c = 0;
  double z;                
  double sum_prob;          
  double zipf_value;            
  int    i;            

  printf("My alpha is : %f \n my N is :%d\n", alpha, n);
  if (first == TRUE)
  {
    
    for (i=1; i<=n; i++)
      c = c + (1.0 / pow((double) i, alpha));
    c = 1.0 / c;
    first = FALSE;
  }

  do
  {
    z = rand_val(rand_val(n));
    printf("Random shit is: %f for alpha: %f \n", z, alpha);
    printf("Z value : %f \n", z);
  }
  while ((z == 0) || (z == 1));


  sum_prob = 0;
  for (i=1; i<=n; i++)
  {
    sum_prob = sum_prob + c / pow((double) i, alpha);
    if (sum_prob >= z)
    {
      zipf_value = i;
      break;
    }
  }

 
  //assert((zipf_value >=1) && (zipf_value <= n));

  return(zipf_value);
}

double rand_val(int seed)
{
  const long  a =      16807;  
  const long  m = 2147483647; 
  const long  q =     127773; 
  const long  r =       2836;  
  static long x;             
  long        x_div_q;       
  long        x_mod_q;       
  long        x_new;        


  if (seed > 0)
  {
    x = seed;
    return(0.0);
  }

  x_div_q = x / q;
  x_mod_q = x % q;
  x_new = (a * x_mod_q) - (r * x_div_q);
  if (x_new > 0)
    x = x_new;
  else
    x = x_new + m;

  return((double) x / m);
}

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
    printf("%d start read\n", address+i);
    StartRead();
    printf("%d Reading\n", address+i);   
    RttSleep((int) (rand() % SLEEPMAX));
    StopRead();
    printf("%d stop read\n", address+i);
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
    printf("%d start write\n", address+i);
    StartWrite();
    printf("%d writing\n", address+i);
    RttSleep((int) (rand() % SLEEPMAX*5));
    StopWrite();
    printf("%d stop write\n", address+i);
    RttSleep((int) (rand() % SLEEPMAX*6));
  }

}

RTTTHREAD thread_init(void *args)
{
  
  int i;
  int segment_choice;
  unsigned int address;
  for (i = 0; i < ADDRESSES; i++) 
  {
    segment_choice = rand() % 3;
    address = 0;

    switch (segment_choice) 
    {
        case 0: /* For Code segment */
            printf("Hii %d\n", segment_choice);
            address = zipf_address(CODE_START, DATA_START - 1, (rand() / (double) RAND_MAX));
            break;
        case 1: /* For Data segment */
            printf("Hii %d\n", segment_choice);
            address = zipf_address(DATA_START, HEAP_START - 1, (rand() / (double) RAND_MAX));
            break;
        case 2: /* For Heap segment */
            printf("Hii %d\n", segment_choice);
            address = zipf_address(HEAP_START, HEAP_START + 0x4000, (rand() / (double) RAND_MAX));
            break;
    }
    reader(address, 5);
    writer(address, 5);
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
  temp = RttCreate(&reader1Pid, (void(*)()) thread_init,STKSIZE,"R1", (void *) 1000, 
		      attr, RTTUSR );
  if (temp == RTTFAILED) perror("RttCreate");

  // temp2 = RttCreate(&writer1Pid, (void(*)()) thread_init,STKSIZE,"W1", (void *) 500,
	// 	    attr, RTTUSR );
  // if (temp2 == RTTFAILED) perror("RttCreate");
  // temp3 = RttCreate(&reader2Pid, (void(*)()) thread_init,STKSIZE,"R2", (void *) 1001,
	// 	       attr, RTTUSR );
  // if (temp3 == RTTFAILED) perror("RttCreate");
  // temp3 = RttCreate(&reader3Pid, (void(*)()) thread_init,STKSIZE,"R3", (void *) 1002,
	// 	    attr, RTTUSR );
  // if (temp3 == RTTFAILED) perror("RttCreate");
  // temp3 = RttCreate(&writer2Pid, (void(*)()) thread_init,STKSIZE,"W2", (void *) 501, 
	// 	    attr, RTTUSR );
  // if (temp3 == RTTFAILED) perror("RttCreate");
  
  printf("Reader and Writer processes created\n");
    
  return(0);
}
