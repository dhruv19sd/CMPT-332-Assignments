CC=gcc
CFLAG= -std=gnu90 -Wall -Wextra -pedantic -g

myList: main.o list_adders.o list_movers.o list_removers.o
	${CC} ${CFLAG} -I. -o myList main.o list_adders.o list_movers.o list_removers.o


list_adders.o: list_adders.c list.h
	${CC} ${CFLAG} -I. -o list_adders.o -c list_adders.c


list_removers.o: list_removers.c list.h
	${CC} ${CFLAG} -I. -o list_removers.o -c list_removers.c


list_movers.o: list_movers.c list.h
	${CC} ${CFLAG} -I. -o list_movers.o -c list_movers.c

main.o: mytestlist.c list.h
	${CC} ${CFLAG} -I. -o main.o -c mytestlist.c

clean:
	rm -f *.o myList
