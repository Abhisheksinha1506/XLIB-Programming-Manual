#
# Makefile for example programs from Multimedia on Linux
#

CC	= gcc

# adjust compile flags as desired
CFLAGS	= -Wall -O2 -s -N

PROGRAMS = parrot mixer mixer_info seq_info joystick eject playcd \
	   readaudio subchnl multisess cdtester syscalls dsp_info

all:	$(PROGRAMS)

clean:
	$(RM) $(PROGRAMS) HELLO core a.out tags *~

install:
	cp $(PROGRAMS) /usr/local/bin
