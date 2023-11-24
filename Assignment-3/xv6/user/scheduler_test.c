#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int count;

uint64
do_rand(unsigned long *ctx)
{
/*
 * Compute x = (7^5 * x) mod (2^31 - 1)
 * without overflowing 31 bits:
 *      (2^31 - 1) = 127773 * (7^5) + 2836
 * From "Random number generators: good ones are hard to find",
 * Park and Miller, Communications of the ACM, vol. 31, no. 10,
 * October 1988, p. 1195.
 */
    uint64 hi, lo, x;

    /* Transform to [1, 0x7ffffffe] range. */
    x = (*ctx % 0x7ffffffe) + 1;
    hi = x / 127773;
    lo = x % 127773;
    x = 16807 * lo - 2836 * hi;
    if (x < 0)
        x += 0x7fffffff;
    /* Transform to [0, 0x7ffffffd] range. */
    x--;
    *ctx = x;
    return (x);
}

unsigned long rand_next = 1;

uint64
rand(void)
{
    return (do_rand(&rand_next));
}

void printfunc(int *pid)
{
    int i;
    for(i =0 ; i < 5; i++)
    {
        sleep(0);
        fprintf(1,"PID: %d \n", pid[i]);
        sleep(0);
    }
}

uint64 Square(uint64 N)
{
	
	count++;

	if (N == 0)
	{
		return 0;
	}

	return (Square(N-1) + N + N - 1);
}

void main()
{
    int i = 0;
    // int j =0;
    // int pid[2];
    int temp;
    // int parent_pid[2];
    // int counter[2];
    printf("");
    for(i = 0; i < 4; i++)
    {
        temp = fork();
        if(temp == 0)
        {
            count = 0;
            Square(rand());
            sleep(10);
            printf("Current PID is %d and total number of count is %d\n", getpid(), count);
        }
        else if(temp > 0)
        {
            temp = getpid();
            wait(&temp);
            Square(rand());
            sleep(10);
            printf("Current Parent PID: %d and total numer of count is %d\n", getpid(), count);
        }
    }

    //printfunc(pid);

    // for(i=0; i<5 ; i++)
    // {
    //     printf("CUrrent PID: %d\n", pid[i]);
    // }
    
}