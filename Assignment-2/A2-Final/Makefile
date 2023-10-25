# Group 10
# Name: Vidhi Dhorajia, Dhruv Dalwadi 
# NSID: ojk162, pzd905 
# Student no:11331124, 11356773 
# Course name: CMPT 332

CC=gcc
CFLAG= -std=gnu90 -Wall -Wextra -pedantic -g -I.
OS= $(shell uname -s)
ARCH= $(shell uname -m)
FILEPATH = /student/cmpt332/pthreads
RTTTHREAD= /student/cmpt332/rtt
LINUX_PATH= /lib/$(OS)$(ARCH)


all: reader_writer_test s-chat

list_adders.o: list_adders.c list.h
	${CC} ${CFLAG} -o list_adders.o -c list_adders.c

list_removers.o: list_removers.c list.h
	${CC} ${CFLAG} -o list_removers.o -c list_removers.c

list_movers.o: list_movers.c list.h
	${CC} ${CFLAG} -o list_movers.o -c list_movers.c

liblist.a: list_adders.o list_movers.o list_removers.o
	ar -c -r -s liblist.a list_adders.o list_movers.o list_removers.o

rwm.o: reader_writer_monitor.c reader_writer_monitor.h Monitor.h
	${CC} ${CFLAG} -I${RTTTHREAD}/include -I/usr/include/tirpc -o rwm.o \
	-c reader_writer_monitor.c

rw.o: readers_writers.c reader_writer_monitor.h
	${CC} ${CFLAG} -I${RTTTHREAD}/include -I/usr/include/tirpc \
	-o rw.o -c readers_writers.c

Monitor.o: Monitor.c Monitor.h list.h
	${CC} ${CFLAG} -I${RTTTHREAD}/include -I/usr/include/tirpc \
	-o Monitor.o -c Monitor.c

libMonitor.a: Monitor.o rwm.o
	ar -c -r -s libMonitor.a Monitor.o rwm.o
	
reader_writer_test: rw.o libMonitor.a liblist.a
	${CC} -o reader_writer_test rw.o \
	-L. -l:libMonitor.a -l:liblist.a \
	-L${RTTTHREAD}${LINUX_PATH} -lRtt -lRttUtils -ltirpc \
	-z noexecstack

s-chat: s-chat.o
	${CC} -I${FILEPATH} -o s-chat s-chat.o -L${FILEPATH}${LINUX_PATH} \
	-lpthreads -z noexecstack

s-chat.o: s-chat.c
	${CC} ${CFLAG} -I${FILEPATH} -o s-chat.o -c s-chat.c 


clean:
	rm -f *.o reader_writer_test liblist.a libMonitor.a s-chat
