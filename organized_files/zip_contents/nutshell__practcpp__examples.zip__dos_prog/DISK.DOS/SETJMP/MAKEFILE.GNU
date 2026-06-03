#
# Makefile for the Free Software Foundations g++ compiler
#
CC=g++
CFLAGS=-g -Wall
setjmp: setjmp.cc
	$(CC) -Wall -g -o setjmp setjmp.cc

clean:
	rm setjmp
