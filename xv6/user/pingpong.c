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
	int p[2];
	pipe(p);	

	int pid = fork();

	if (pid < 0)	
	{
		printf("Fork creation failed\n");
		exit(0);
	}

	if(pid == 0)	
	{
		char buf[1];

		read(p[0], buf, 1);

		printf("%d: received ping\n", getpid());

		if (buf[0] != 'a')
		{
			printf("Error: received wrong byte\n");
			exit(0);
		}

		buf[0] = 'b';

		write(p[1], buf, 1);
		
		exit(0);

	}
	else
	{
		char buf[1];

		buf[0] = 'a';

		write(p[1], buf, 1);

		wait(0);

		read(p[0], buf, 1);

		if (buf[0] != 'b')
		{
			printf("Error: received wrong byte\n");
			exit(0);
		}
		

		printf("%d: received pong\n", getpid());

		exit(0);
	}
	return 0;
}	


