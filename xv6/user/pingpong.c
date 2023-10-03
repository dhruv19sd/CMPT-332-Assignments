/*
Write a program that uses UNIX system calls to ''ping-pong'' a byte between two processes over a pair of pipes, one for each direction. 
The parent should send a byte to the child; the child should print "<pid>: received ping", where <pid> is its process ID, write the byte
on the pipe to the parent, and exit; the parent should read the byte from the child, print "<pid>: received pong"
*/



#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main(int argc, char *argv[])
{
	int p[2];	// pipe array
	int pid;	// process id
	char buf[1];	// buffer

	pipe(p);	

	// fork
	pid = fork();

	// check if fork failed
	if (pid < 0)	
	{
		printf("Fork creation failed\n");
		exit(0);
	}

	if(pid == 0)	
	{
		// child reads from parent
		if (read(p[0], buf, 1))	
		{
			printf("%d: received ping\n", getpid());

			if (write(p[1], "a", 1))	// write to parent through child
			{
				printf("Write succeeded\n");
			}
			else
			{
				printf("Write failed\n");
			}

			exit(0);
		}
	}
	else
	{
		//close(p1[0]);	// close read end of pipe 1
		//close(p2[1]);	// close write end of pipe 2

		// parent reads from child
		if (read (p[0], buf, 1))  //
		{
			printf("%d: received pong\n, getpid()");
		}
		else
		{
			printf("Read failed\n");
		}

		exit(0);
	}
	return 0;
}	


