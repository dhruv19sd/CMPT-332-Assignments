/*
Write a program that uses UNIX system calls to ''ping-pong'' a byte between two processes over a pair of pipes, one for each direction. 
The parent should send a byte to the child; the child should print "<pid>: received ping", where <pid> is its process ID, write the byte
on the pipe to the parent, and exit; the parent should read the byte from the child, print "<pid>: received pong"
*/



#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/users.h"

int main(int argc, char *argv[])
{
	int p1[2];	// pipe 1 (parent write, child read)(parent to child)
	int p2[2];	// pipe 2 (child write, parent read)(child to parent)
	int pid;	// process id
	char buf[1];	// buffer

	// create pipes	
	pipe(p1);	
	pipe(p2);

	// fork
	pid = fork();

	// check if fork failed
	if (pid < 0)	
	{
		printf("Fork creation failed\n");
		exit(0);
	}

	// In this case, the child process is the one that will reading a byte from 
	// the parent and printing received ping along with its pid. It will then
	// write the byte to the parent and exit.
	if(pid == 0)	
	{
		close(p1[1]);	// close write end of pipe 1
		close(p2[0]);	// close read end of pipe 2

		// child reads from parent
		if (read(p1[0], buf, 1))	
		{
			printf("%d: received ping\n", getpid());

			if (write(p2[1], buf, 1))	// write to parent through child
			{
				printf("Write succeeded\n");
				exit(0);
			}
			else
			{
				printf("Write failed\n");
				exit(0);
			}

			exit(0);
		}
		// In this case, the parent process is the one that will be reading a byte
		// from the child and printing received pong and exit.
		else
		{
			//close(p1[0]);	// close read end of pipe 1
			//close(p2[1]);	// close write end of pipe 2

			// parent reads from child
			if (read (p2[0], buf, 1))  //
			{
				printf("%d: received pong\n");
			}
			else
			{
				printf("Read failed\n");
			}

			exit(0);
		}
		}
}	


