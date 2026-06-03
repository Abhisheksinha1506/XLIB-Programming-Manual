CC	= gcc
LD	= gcc

# for debug
#CFLAGS	= -Wall -g
#LDFLAGS = -N

# for production code
CFLAGS	= -Wall -O3
LDFLAGS = -s -N

eject:	eject.o
	$(LD) $(LDFLAGS) -o eject eject.o

eject.o: eject.c
	$(CC) $(CFLAGS) -c eject.c

# you may prefer to install program in /usr/bin or /usr/local/bin or
# even /sbin
install: eject
	install -m 555 eject /usr/local/bin/eject
	install -m 444 eject.1 /usr/man/man1/eject.1

clean:
	$(RM) eject eject.o core *~

dist:	eject.c Makefile eject.1 README
	$(RM) eject eject.o core eject-1.2.tar.gz *~
	cd .. ; tar -czvf eject-1.2.tar.gz eject-1.2
