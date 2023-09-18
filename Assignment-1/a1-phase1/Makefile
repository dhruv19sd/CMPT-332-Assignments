
#A1-Phase1
#Group 10
#Name: Vidhi Dhorajia, Dhruv Dalwadi
#NSID: ojk162, pzd905
#Student no: 11331124, 11356773
#Course name: CMPT 332

CC=gcc
CFLAG= -std=gnu90 -Wall -Wextra -pedantic -g

mytestlist: liblist.a list_adders.o list_movers.o list_removers.o
	${CC} ${CFLAG} -I. -o mytestlist list_adders.o list_movers.o list_removers.o -L. -l:liblist.a

partA1: partA1.o square.o
	${CC} ${CFLAG} -I. -o partA1 partA1.o square.o

partA1.o: partA1.c square.h
	${CC} ${CFLAG} -I. -o partA1.o partA1.c

square.o: square.c square.h
	${CC} ${CFLAG} -I. -o square.o square.c


list_adders.o: list_adders.c list.h
	${CC} ${CFLAG} -I. -o list_adders.o -c list_adders.c


list_removers.o: list_removers.c list.h
	${CC} ${CFLAG} -I. -o list_removers.o -c list_removers.c


list_movers.o: list_movers.c list.h
	${CC} ${CFLAG} -I. -o list_movers.o -c list_movers.c

main.o: mytestlist.c list.h
	${CC} ${CFLAG} -I. -o main.o -c mytestlist.c

liblist.a: main.o
	ar -c -r -s liblist.a main.o

clean:
	rm -f *.o mytestlist liblist.a partA1
