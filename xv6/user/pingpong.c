/*
 * Group 10
 *
 * Name: Vidhi Dhorajia, Dhruv Dalwadi 
 * NSID: ojk162, pzd905 
 * Student no:11331124, 11356773 
 * Course name: CMPT 332
 *
 */


#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main(int argc, char *argv[])
{
	/* Creating pipe */
	int p[2];
	pipe(p);	

	/* Buffer to store byte */
	char buf[1];

	/* Creating child process */
	int pid = fork();

	/* Check if fork failed */
	if (pid < 0)	
	{
		printf("Fork failed\n");
		exit(0);
	}

	/* Child process */
	if(pid == 0)	
	{
		/* Read byte from parent process */
		buf[0] = 'a';
		read(p[0], buf, 1);

		/* Print received ping along with its pid */
		printf("%d: received ping\n", getpid());

		/* Checks if the byte received is correct */
		if (buf[0] != 'a')
		{
			printf("Wrong byte received");
			exit(0);
		}
		
		/* Write byte to parent process */
		write(p[1], buf, 1);
	
		/* Exit child process */
		exit(0);

	}
	/* Parent process */
	else
	{
		/* Write byte to child process */
		buf[0] = 'a';

		/* Send byte to child process */
		write(p[1], buf, 1);

		/* Read byte from child process */
		read(p[0], buf, 1);

		/* Checks if the byte received is correct */
		if (buf[0] != 'a')
		{
			printf("Wrong byte received");
			exit(0);
		}

		/* Print received pong along with its pid */
		printf("%d: received pong\n", getpid());

		/* Exit parent process */
		exit(0);
	}
}	


