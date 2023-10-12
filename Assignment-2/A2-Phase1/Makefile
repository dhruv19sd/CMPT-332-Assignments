# Group 10
# Name: Vidhi Dhorajia, Dhruv Dalwadi 
# NSID: ojk162, pzd905 
# Student no:11331124, 11356773 
# Course name: CMPT 332

CC=gcc
CFLAG= -std=gnu90 -Wall -Wextra -pedantic -g
OS= $(shell uname -s)
ARCH= $(shell uname -m)
AVAILABLE_FILE=
FILEPATH= /student/cmpt332/pthreads
LINUX_PATH= /lib/$(OS)$(ARCH)
RTTTHREAD= /student/cmpt332/rtt

all: reader-writer-test s-chat

reader_writer_test: rwm.o rw.o libMoitor.a liblist.a
	${CC} ${CFLAG} -I. -o reader_writer_test rwm.o rw.o -L. -l:libMonitor.a -L. -l:liblist.a

list_adders.o: list_adders.c list.h
	${CC} ${CFLAG} -I. -o list_adders.o -c list_adders.c

list_removers.o: list_removers.c list.h
	${CC} ${CFLAG} -I. -o list_removers.o -c list_removers.c

list_movers.o: list_movers.c list.h
	${CC} ${CFLAG} -I. -o list_movers.o -c list_movers.c

liblist.a: list_adders.o list_movers.o list_removers.o
	ar -c -r -s liblist.a list_adders.o list_movers.o list_removers.o

rwm.o: reader_writer_monitor.c reader_writer_monitor.h
	${CC} ${CFLAG} -I. -I${RTTTHREAD} -o rwm.o -c reader_writer_monitor.c

rw.o: readers_writers.c

Monitor.o: Monitor.c Monitor.h
	${CC} ${CFLAG} -I. -o Monitor.o -c Monitor.c

libMonitor.a: Monitor.o
	ar -c -r -s libMonitor.a Monitor.o
partA1: partA1.o square.o
	${CC} ${CFLAG} -I. -o partA1 partA1.o square.o

partA1.o: partA1.c square.h
	${CC} ${CFLAG} -I. -c -o partA1.o partA1.c

square.o: square.c square.h
	${CC} ${CFLAG} -I. -c -o square.o square.c

partA2: partA2.o square.o
	${CC} ${CFLAG} -I${FILEPATH} -I. -o partA2 partA2.o square.o -L${FILEPATH}${LINUX_PATH} -lpthreads -z noexecstack

partA2.o: partA2.c square.h
	${CC} ${CFLAG} -I${FILEPATH} -I. -c -o partA2.o partA2.c

partA3: partA3.o square.o
	${CC} ${CFLAG} -I${FILEPATH} -I. -o partA3 partA3.o square.o -L${FILEPATH}${LINUX_PATH} -lpthreads -z noexecstack

partA3.o: partA3.c square.h
	${CC} ${CFLAG} -I${FILEPATH} -I. -c -o partA3.o partA3.c

clean:
	rm -f *.o mytestlist liblist.a partA1 partA2 partA3
