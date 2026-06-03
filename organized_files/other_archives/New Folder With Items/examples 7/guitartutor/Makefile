#
# Makefile for Guitar Tutor
#

# point this to where you installed the V toolkit
VHOME	= /usr/local/v

CC	= g++
LD	= $(CC)

# for debugging
#CFLAGS = -Wall -Wno-unused -g -I$(VHOME)/includex -DvDEBUG
#LDFLAGS = -L$(VHOME)/lib/intel -L/usr/X11/lib
#LDLIBS	= -lV -lXaw -lXmu -lXt -lXext -lX11

# for optimized production code
CFLAGS = -O2 -Wall -Wno-unused -I$(VHOME)/includex
LDFLAGS = -s -L$(VHOME)/lib/intel -L/usr/X11/lib
LDLIBS	= -lV -lXaw -lXmu -lXt -lXext -lX11

gtutor:	tcanvas.o tchord.o tcmdwin.o tutapp.o tutils.o
	$(LD) $^ -o $@ $(LDFLAGS) $(LDLIBS)
	gunzip samples/*.gz

%.o:	%.cpp
	$(CC) -c $(CFLAGS) $<

clean:
	$(RM) gtutor *.o *~ a.out core TAGS
	-gzip samples/*.raw

tags:
	etags *.cpp

install: gtutor
	strip gtutor
	cp gtutor /usr/local/bin/gtutor
