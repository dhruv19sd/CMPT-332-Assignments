# Group 10
# Name: Vidhi Dhorajia, Dhruv Dalwadi 
# NSID: ojk162, pzd905 
# Student no:11331124, 11356773 
# Course name: CMPT 332

CC=gcc
CFLAG= -std=gnu90 -Wall -Wextra -pedantic -g -I.
OS= $(shell uname -s)
ARCH= $(shell uname -m)
RTTTHREAD= /student/cmpt332/rtt
LINUX_PATH= /lib/$(OS)$(ARCH)

all: reader-writer-test

rwm.o: reader-writer-monitor.c reader-writer-monitor.h monitor.h
	${CC} ${CFLAG} -I${RTTTHREAD}/include -I/usr/include/tirpc -o rwm.o \
	-c reader-writer-monitor.c

rw.o: reader-writer.c reader-writer-monitor.h
	${CC} ${CFLAG} -I${RTTTHREAD}/include -I/usr/include/tirpc \
	-o rw.o -c reader-writer.c

monitor.o: monitor.c monitor.h list.h
	${CC} ${CFLAG} -I${RTTTHREAD}/include -I/usr/include/tirpc \
	-o monitor.o -c monitor.c

libMonitor.a: monitor.o rwm.o
	ar -c -r -s libMonitor.a monitor.o rwm.o
	
reader-writer-test: rw.o libMonitor.a liblist.a
	${CC} -o reader-writer-test rw.o \
	-L. -l:libMonitor.a -l:liblist.a \
	-L${RTTTHREAD}${LINUX_PATH} -lRtt -lRttUtils -ltirpc \
	-lm \
	-z noexecstack

clean:
	rm -f *.o reader-writer-test libMonitor.a