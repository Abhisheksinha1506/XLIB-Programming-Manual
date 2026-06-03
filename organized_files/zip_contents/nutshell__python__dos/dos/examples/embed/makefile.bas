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

basic4: basic4.o
	cc -g basic4.o $(POBJS) $(PLIBS) $(CLIBS) -o basic4

basic4.o: basic4.c
	cc basic4.c -c -g -I$(PY)/Include -I$(PY)/.
