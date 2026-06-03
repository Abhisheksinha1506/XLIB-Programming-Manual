#
# Makefile for Music Machine
#

CC	= gcc
LD	= $(CC)

# for debugging
#CFLAGS = -Wall -g
#LDFLAGS =
#LDLIBS	= -L/usr/X11/lib -lefence -lforms -lXpm -lX11 -lm

# for optimized production code
CFLAGS = -Wall -O2
LDFLAGS = -s
LDLIBS	= -L/usr/X11/lib -lforms -lXpm -lX11 -lm

mm:	mm.o mm_cb.o mm_main.o soundit.o mm_util.o

mm.o:	mm.c

mm_cb.o: mm_cb.c

mm_main.o: mm_main.c

soundit.o: soundit.c

clean:
	$(RM) mm *.o *~ a.out core TAGS
	-gzip samples/*.raw

tags:
	etags *.c

install: mm
	cp mm /usr/local/bin/mm
