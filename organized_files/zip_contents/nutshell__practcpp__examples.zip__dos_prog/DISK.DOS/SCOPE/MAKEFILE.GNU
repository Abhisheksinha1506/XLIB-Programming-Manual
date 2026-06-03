#
# Makefile for the Free Software Foundations g++ compiler
#
CC=g++
CFLAGS=-g -Wall
scope: scope.cc
	$(CC) -Wall -g -o scope scope.cc

clean:
	rm scope
