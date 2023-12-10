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
#include <time.h>

#include <monitor.h>

#include <reader-writer-monitor.h>


#define CODE_START 0x1000
#define DATA_START 0x4000
#define HEAP_START 0x8000

#define SLEEPMAX 20
#define STKSIZE 65536
#define NUM_PAGES 100    
#define NUM_THREADS 5    
#define PAGE_SIZE 1028   
#define ADDRESSES 100
#define PAGE_NUMBER 50
#define PAGE_NUMBER2 70


struct page {
    int number; /* number == -1 means unused */
    bool reference;
    bool dirty;
};

struct argument
{
  unsigned int *addr;
  int page_size;
};

int npages_second;
int next_slot_second;
int nslots_second;
struct page *slots_second;
struct page *current_page_second;    /*I am making track of first in page.*/

int npages_cycle;
int next_slot_cycle;
int nslots_cycle;
struct page *slots_cycle;
struct page *current_page_cycle;    /*I am making track of first in page.*/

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

int convert_into_page(unsigned int address)
{
    return (address / PAGE_SIZE);
}

int reader(unsigned int address, int size)
{
  int i;
  int page_number;

  for (i = 0; i < size; i++)
  {
    page_number = convert_into_page(address + i);
    StartRead();
    StopRead();
  }

  return page_number;

}

int writer(unsigned int address, int size)
{
  
  int i;
  int page_number;

  for (i = 0; i < size; i++)
  {
    page_number = convert_into_page(address + i);
    StartWrite();
    StopWrite();
  }

  return page_number;

}

/* Handles a page fault via the second-chance algorithm.
 * Returns the pointer to the slot the victim is in. */
struct page *find_victim_slot_for_second_chance() {

    /* TODO: implement second chance page replacement algorithm */
    struct page *temp;

     for (temp = slots_second; temp < &slots_second[nslots_second]; temp++)
     {
        if(temp->number == -1)
        {
            return temp;
        }
     }

    temp = current_page_second;

    while(!(temp->reference == false && temp->dirty == false ))
    {
        if(temp->reference == false || temp->dirty == false)
        {
            temp->reference = false;
            temp->dirty = false;
        }
        else if(temp->reference == true && temp->reference == true)
        {
            temp->reference = false;
        }
        temp++;
        if(temp >= &slots_second[nslots_second])
        {
            temp = slots_second;
        }
    }
    current_page_second++;
    if(current_page_second >= &slots_second[nslots_second])
    {
        current_page_second = slots_second;
    }

    return temp;
}

double second_chance(void *args)
{
    int times;
    int page;
    bool fault;
    bool write;
    int total_virtual;
    int total_page_fault;
    struct page *p;
    struct argument *address;
    int i;

    double rate;

    srand(time(NULL));

    total_virtual = 0;
    total_page_fault = 0;
    i = 0;
    address = (struct argument*) args;

    npages_second = rand() % 10 + 5;
    if (npages_second <= 0) {
        printf("npages must be greater than 0\n");
        exit(1);
    }

    nslots_second = rand() % 5 + 5;
    if (nslots_second <= 0) {
        printf("nslots must be greater than 0\n");
        exit(1);
    }
    next_slot_second = 0;
    slots_second = malloc(sizeof(struct page) * nslots_second);
    current_page_second = malloc(sizeof(struct page));

    times = -1;

    for (p = slots_second; p < &slots_second[nslots_second]; p++) {
        p->number = -1;
        p->reference = false;
        p->dirty = false;
    }

    current_page_second = slots_second;

    while (total_virtual < address->page_size)
    {
        total_virtual++;
        write = rand() % 2;

        if (write) 
        {
          page = writer(address->addr[i], rand() % 5 + 1);
        } 
        else
        {
          page = reader(address->addr[i], rand() % 5 + 1);
        }

        i++;

        fault = true;
        for (p = slots_second; p < &slots_second[nslots_second]; p++) {
            if (p->number != page) continue;
            p->reference = true;
            p->dirty |= write;
            fault = false;
            break;
        }

        if (fault) {
            total_page_fault++;
            printf(" This triggered a page fault for for second chance.");
            p = find_victim_slot_for_second_chance();
            if (next_slot_second < nslots_second) {
                printf(" There was a free slot!");
                p = slots_second + next_slot_second++;
            } else {
                printf(" The chosen victim was page %d.", p->number);
            }
            p->number = page;
            p->reference = true;
            p->dirty = write;
        }
        else
        {
            printf("Page fault not happen for second chance: %d", p->number);
        }

        if (times < 0) usleep(100 * 1000);

        putchar('\n');
        RttSleep(1);
    }

  rate = ((double)total_page_fault / (double)total_virtual);
  return rate;
}


/* Handles a page fault via the second-chance algorithm.
 * Returns the pointer to the slot the victim is in. */
struct page *find_victim_slot_cycle() {

    /* TODO: implement second chance page replacement algorithm */
    struct page *temp;

     for (temp = slots_cycle; temp < &slots_cycle[nslots_cycle]; temp++)
     {
        if(temp->number == -1)
        {
            return temp;
        }
     }

    temp = current_page_cycle;

    while(!temp->reference == false)
    {
        if(temp->reference == false)
        {
            temp->reference = false;
            temp->dirty = false;
        }
        else if(temp->reference == true)
        {
            temp->reference = false;
        }
        temp++;
        if(temp >= &slots_cycle[nslots_cycle])
        {
            temp = slots_cycle;
        }
    }
    current_page_cycle++;
    if(current_page_cycle >= &slots_cycle[nslots_cycle])
    {
        current_page_cycle = slots_cycle;
    }

    return temp;
}

double cycle(void *args)
{
    int times;
    int page;
    bool fault;
    bool write;
    int total_page_fault;
    int total_virtual;
    struct page *p;
    struct argument *address;
    int i;
    double rate;

    srand(time(NULL));

    total_virtual = 0;
    total_page_fault = 0;

    i = 0;
    address = (struct argument*) args;

    npages_cycle = rand() % 10 + 5;
    if (npages_cycle <= 0) {
        printf("npages must be greater than 0\n");
        exit(1);
    }

    nslots_cycle = rand() % 10 + 5;
    if (nslots_cycle <= 0) {
        printf("nslots must be greater than 0\n");
        exit(1);
    }
    next_slot_cycle = 0;
    slots_cycle = malloc(sizeof(struct page) * nslots_cycle);
    current_page_cycle = malloc(sizeof(struct page));

    times = -1;

    for (p = slots_cycle; p < &slots_cycle[nslots_cycle]; p++) {
        p->number = -1;
        p->reference = false;
    }

    current_page_cycle = slots_cycle;

    while (total_virtual < address->page_size)
    {

      total_virtual++;
        write = rand() % 2;

        if (write) 
        {
          printf("Address: %d \n", address->addr[i]);
          page = writer(address->addr[i], rand() % 5 + 1);
        } 
        else
        {
          printf("Address: %d \n", address->addr[i]);
          page = reader(address->addr[i], rand() % 5 + 1);
        }

        i++;

        fault = true;
        for (p = slots_cycle; p < &slots_cycle[nslots_cycle]; p++) {
            if (p->number != page) continue;
            p->reference = true;
            p->dirty |= write;
            fault = false;
            break;
        }

        if (fault) {
            total_page_fault++;
            printf(" This triggered a page fault for cycle.");
            p = find_victim_slot_cycle();
            if (next_slot_cycle < nslots_cycle) {
                printf(" There was a free slot!");
                p = slots_cycle + next_slot_cycle++;
            } else {
                printf(" The chosen victim was page %d.", p->number);
            }
            p->number = page;
            p->reference = true;
            p->dirty = write;
        }
        else
        {
            printf("Page fault not happen for cycle: %d", p->number);
        }

        if (times < 0) usleep(100 * 1000);

        putchar('\n');
       RttSleep(2);
    }

    rate = ((double)total_page_fault / (double)total_virtual);
    return(rate);
}

RTTTHREAD thread_create(void *args)
{
  double second_rate;
  double cycle_rate;
  
  srand(time(NULL));

  second_rate = second_chance(args);

  cycle_rate = cycle(args);

  printf("\n\n------------------------------------------------");
  printf("\n\n\nPage fault rate for second chance for page size %d is: %f \n\n\n", ((struct argument*)args)->page_size, second_rate);
  printf("------------------------------------------------\n\n");

  printf("\n\n------------------------------------------------");
  printf("\n\n\nPage fault rate for Cycle for page size %d is: %f \n\n\n", ((struct argument*)args)->page_size, cycle_rate);
  printf("------------------------------------------------\n\n");

}

int mainp()
{
  int temp, temp2;
  int segment_choice;
  unsigned int address;
  struct argument *virtual_address;
  struct argument *virtual_address2;
  int i;
  RttSchAttr 	attr;
  RttThreadId	reader1Pid;
  RttThreadId	writer1Pid;

  attr.startingtime = RTTZEROTIME;
  attr.priority = RTTNORM;
  attr.deadline = RTTNODEADLINE;

  setbuf(stdout, 0);

  srand(time(NULL));

  virtual_address = (struct argument*)malloc(sizeof(struct argument));
  virtual_address2 = (struct argument*)malloc(sizeof(struct argument));

  virtual_address->addr = (unsigned int*)malloc(sizeof(unsigned int) * PAGE_NUMBER);
  virtual_address2->addr = (unsigned int*)malloc(sizeof(unsigned int) * PAGE_NUMBER2);
  virtual_address->page_size = PAGE_NUMBER;
  virtual_address2->page_size = PAGE_NUMBER2;



  for(i = 0; i < PAGE_NUMBER; i++)
  {
    segment_choice = rand() % 3;
    address = 0;
    switch (segment_choice) 
    {
        case 0: /* For Code segment */
            address = zipf_address(CODE_START, DATA_START - 1, (double)rand() / RAND_MAX);
            break;
        case 1: /* For Data segment */
            address = zipf_address(DATA_START, HEAP_START - 1, (double)rand() / RAND_MAX);
            break;
        case 2: /* For Heap segment */
            address = zipf_address(HEAP_START, HEAP_START + 0x4000, (double)rand() / RAND_MAX);
            break;
    }

    /*printf("Random Number: %f and % f", (double)rand() / RAND_MAX, (double)rand() / RAND_MAX);*/
    virtual_address->addr[i] = address;
    /*printf("Virtual address is: %d\n", virtual_address[i]);*/
  }

    for(i = 0; i < PAGE_NUMBER2; i++)
  {
    segment_choice = rand() % 3;
    address = 0;
    switch (segment_choice) 
    {
        case 0: /* For Code segment */
            address = zipf_address(CODE_START, DATA_START - 1, (double)rand() / RAND_MAX);
            break;
        case 1: /* For Data segment */
            address = zipf_address(DATA_START, HEAP_START - 1, (double)rand() / RAND_MAX);
            break;
        case 2: /* For Heap segment */
            address = zipf_address(HEAP_START, HEAP_START + 0x4000, (double)rand() / RAND_MAX);
            break;
    }

    virtual_address2->addr[i] = address;
    /*printf("Virtual address2 is: %d\n", virtual_address2[i]);*/
  }

  Initialize();
  temp = RttCreate(&reader1Pid, (void(*)()) thread_create,STKSIZE,"R1", (void *) virtual_address, 
		      attr, RTTUSR );
  if (temp == RTTFAILED) perror("RttCreate");

  RttSleep(rand() % SLEEPMAX);

  temp2 = RttCreate(&writer1Pid, (void(*)()) thread_create,STKSIZE,"W1", (void *) virtual_address2,
		    attr, RTTUSR );
  if (temp2 == RTTFAILED) perror("RttCreate");

  RttSleep(rand() % SLEEPMAX);
  
  printf("Reader and Writer processes created\n");
    
  return(0);
}
