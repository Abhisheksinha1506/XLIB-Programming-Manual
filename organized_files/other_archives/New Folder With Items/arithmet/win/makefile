#
# Copyright Gradient Technologies, Inc. (1991, 1992, 1993, 1994)
#

# 
# 
# 
# 
# 
#
# Copyright (c) 1991, 1992, 1993, 1994 by Gradient Technologies, Inc.
# All rights reserved.
#
#
# 
# 
#
# Makefile for the PC-DCE "arithmet" sample client application.
#
# NOTE: Please set up your NLSPATH, INCLUDE, LIB and PATH environment
# variables as shown in the ADK Guide.
#

all: arithcli.exe arithsvr.exe

OPTS            = -nologo -AL -Aw -Gw -G2 -W2 -Zi -Od
DEFS            = -D__MSC__ -DMSW3 -D_WINDOWS -D__STDC__
INCS            = -I.
CFLAGS          = $(OPTS) $(DEFS) $(INCS)
IDLFLAGS        = -v -keep c_source -I$(DCEDIR)\include
LFLAGS          = /map /co
LLIBS           = dce llibcew libw

SRCS            = client.c clientw.c server.c serverw.c util.c proc.c
COBJECTS        = clientw.obj client.obj arithc.obj util.obj 
SOBJECTS	= serverw.obj server.obj ariths.obj util.obj proc.obj

$(SRCS): win.h arith.h dialogs.h

arith.h: $*.idl
        idl $(IDLFLAGS) $?

arithcli.exe: $(COBJECTS) $*.res
        link $(LFLAGS) $(COBJECTS),$*.exe,,$(LLIBS),$*.def
        rc -30 -k $*.res

arithsvr.exe: $(SOBJECTS) $*.res
        link $(LFLAGS) $(SOBJECTS),$*.exe,,$(LLIBS),$*.def
        rc -30 -k $*.res

arithcli.res arithsvr.res: $*.rc dialogs.h
        rc -r $*.rc

clean:
        del *.exe
        del *.res
        del *.map
        del *.obj
        del arith.h
        del arithc.c
        del ariths.c
 
