########################################################################
# A minimal makefile for programs that embed Python, with the 
# Tkinter and dbm extensions enabled. In general, link:
#
#   - Python's libraries (currently 4) 
#   - Python's config.o and getpath.o (configuration files)
#   - Libraries for extensions outside Python's build-tree
#   - Your "main" function, plus any application modules and libraries.
#
# Here, we need Tk and dbm libraries (since these extensions were 
# enabled in Modules/Setup), plus the "pyembed" wrapper modules.
#
# To see which extension libraries must be linked, check the Makefile
# generated in the "Modules" directory of the Python tree. Your file
# paths will vary, and there are more general ways to code this.
########################################################################


TK = /home/mark/python-1.3
PY = /home/mark/python-1.3/Python-1.3

PLIBS = $(PY)/Modules/libModules.a \
        $(PY)/Python/libPython.a \
        $(PY)/Objects/libObjects.a \
        $(PY)/Parser/libParser.a

POBJS = $(PY)/Modules/config.o $(PY)/Modules/getpath.o

CLIBS = -L/usr/lib \
        -L$(TK)/tcl7.4 \
        -L$(TK)/tk4.0 \
        -L$/usr/X11/lib \
        -ldbm -ltk -ltcl -lX11 -lm

APIMODS = pyembed0.o pyembed1.o pyembed2.o pyembed3.o pyembed4.o

main: main.o $(APIMODS)
	cc -g main.o $(APIMODS) $(POBJS) $(PLIBS) $(CLIBS) -o main

main.o: main.c pyembed.h
	cc main.c -c -g -I$(PY)/Include -I$(PY)/.

pyembed0.o: pyembed0.c pyembed.h
	cc pyembed0.c -g -c -I$(PY)/Include -I$(PY)/.
pyembed1.o: pyembed1.c pyembed.h
	cc pyembed1.c -g -c -I$(PY)/Include -I$(PY)/.
pyembed2.o: pyembed2.c pyembed.h
	cc pyembed2.c -g -c -I$(PY)/Include -I$(PY)/.
pyembed3.o: pyembed3.c pyembed.h
	cc pyembed3.c -g -c -I$(PY)/Include -I$(PY)/.
pyembed4.o: pyembed4.c pyembed.h
	cc pyembed4.c -g -c -I$(PY)/Include -I$(PY)/.

clean: 
	rm *.o *.pyc
