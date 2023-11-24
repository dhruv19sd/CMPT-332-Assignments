#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"


int count;
unsigned long rand_next = 1;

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
    int temp;
    int random;
    int rand_square;
    int rand_sleep;

    random = do_rand(&rand_next) %10;
    rand_next += 1;

    for(i = 0; i < 9; i++)
    {
        rand_square = do_rand(&rand_next) %10;
        rand_next += 1;
        rand_sleep = do_rand(&rand_next) %10;
        rand_next += 1;
        
        temp = fork();


        if(temp == 0)
        {
            count = 0;
            sleep(rand_sleep);
            Square(rand_square);
            rand_next ^= 31;
            printf("Current PID is %d and total number of count is %d\n", getpid(), count);
        }
        else if(temp > 0)
        {
            temp = getpid();
            Square(rand_square);
            wait(&temp);
            sleep(10);
            rand_next ^= 7177;
            printf("Current Parent PID: %d and total numer of count is %d\n", getpid(), count);
        }
    }
}