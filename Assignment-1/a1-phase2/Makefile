
#A1-Phase1
#Group 10
#Name: Vidhi Dhorajia, Dhruv Dalwadi
#NSID: ojk162, pzd905
#Student no: 11331124, 11356773
#Course name: CMPT 332

CC=gcc
CFLAG= -std=gnu90 -Wall -Wextra -pedantic -g
OS= $(shell uname -s)
AVAILABLE_FILE=

ifeq ($(OS), Linux)
	AVAILABLE_FILE = mytestlist
else
	AVAILABLE_FILE = partA1
endif

all: $(AVAILABLE_FILE)

mytestlist: main.o liblist.a
	${CC} ${CFLAG} -I. -o mytestlist main.o -L. -l:liblist.a

list_adders.o: list_adders.c list.h
	${CC} ${CFLAG} -I. -o list_adders.o -c list_adders.c


list_removers.o: list_removers.c list.h
	${CC} ${CFLAG} -I. -o list_removers.o -c list_removers.c


list_movers.o: list_movers.c list.h
	${CC} ${CFLAG} -I. -o list_movers.o -c list_movers.c

main.o: mytestlist.c list.h
	${CC} ${CFLAG} -I. -o main.o -c mytestlist.c

liblist.a: list_adders.o list_movers.o list_removers.o
	ar -c -r -s liblist.a list_adders.o list_movers.o list_removers.o



partA1: partA1.o square.o
	${CC} ${CFLAG} -I. -o partA1 partA1.o square.o

partA1.o: partA1.c square.h
<<<<<<< HEAD
	${CC} ${CFLAG} -I. -o partA1.o partA1.c

square.o: square.c square.h
	${CC} ${CFLAG} -I. -o square.o square.c
=======
	${CC} ${CFLAG} -I. -c -o partA1.o partA1.c 

square.o: square.c square.h
	${CC} ${CFLAG} -I. -c -o square.o square.c
>>>>>>> 5196df683910787abc36ff5c873700a36219138d


clean:
	rm -f *.o mytestlist liblist.a partA1
