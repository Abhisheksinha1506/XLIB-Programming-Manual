# FILE NAME: Makefile
#
# Employee database application.
# Name-based authorization.

APPL=emp_db

# IDL compiler
IDLCMD = /bin/idl -cpp_opt "-D_BSD_COMPAT" -cc_opt "-DDCE_SOURCES -g"

# libraries
LIBS = -ldce

# CC flags
CFLAGS = -g -fullwarn -DDCE_SOURCES -D_BSD_COMPAT

all: interface server client

#
# INTERFACE BUILD
#
interface: $(APPL).h $(APPL)_cstub.o $(APPL)_sstub.o
$(APPL).h $(APPL)_cstub.o $(APPL)_sstub.o: $(APPL).idl
	$(IDLCMD) $(APPL).idl

#
# CLIENT BUILD
#
client: client.o $(APPL)_cstub.o
	$(CC) -g $(CFLAG) -o client client.o $(APPL)_cstub.o $(LIBS)

#
# SERVER BUILD
#
server: server.o $(APPL)_sstub.o emp_mgr.o ref_mon.o
	$(CC) -g $(CFLAG) -o server server.o $(APPL)_sstub.o emp_mgr.o \
	ref_mon.o $(LIBS)
