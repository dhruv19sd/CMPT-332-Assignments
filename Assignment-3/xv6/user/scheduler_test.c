#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"


int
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
    long hi, lo, x;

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

int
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

void main()
{
    int i = 0;
    int j =0;
    int pid[5];
    int parent_pid[5];
    printf("");
    for(i = 0; i < 5; i++)
    {
        pid[i] = fork();
        if(pid[i] == 0)
        {
            printf("PID11: %d \n", pid[i]);
        }
        else if(pid[i] > 0)
        {
            parent_pid[j] = pid[i];
            j++;
            wait(&pid[i]);
        }
    }

    printf("Parent Parent PID: %d \n", parent_pid[0]);
    //printfunc(pid);

    // for(i=0; i<5 ; i++)
    // {
    //     printf("CUrrent PID: %d\n", pid[i]);
    // }
    
}