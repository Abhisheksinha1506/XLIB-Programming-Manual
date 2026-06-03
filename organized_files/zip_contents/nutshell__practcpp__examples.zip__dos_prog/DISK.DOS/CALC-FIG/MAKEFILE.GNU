#
# Makefile for the Free Software Foundations g++ compiler
#
CC=g++
CFLAGS=-g -Wall
calc: calc.cc
	$(CC) -Wall -g -o calc calc.cc

clean:
	rm calc
