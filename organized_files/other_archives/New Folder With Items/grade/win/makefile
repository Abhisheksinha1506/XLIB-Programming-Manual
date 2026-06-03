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
# Makefile for the PC-DCE "grade" sample client application.
#
# NOTE: Please set up your NLSPATH, INCLUDE, LIB and PATH environment
# variables as shown in the ADK Guide.
#


all: gradecli.exe gradesvr.exe

OPTS            = -nologo -AL -Aw -Gw -G2 -W2 -Zi -Od
DEFS            = -D__MSC__ -DMSW3 -D_WINDOWS -D__STDC__
INCS            = -I.
CFLAGS          = $(OPTS) $(DEFS) $(INCS)
#               avoid generating the server stub for this application
IDLFLAGS        = -v -keep c_source -I$(DCEDIR)\include
LFLAGS          = /map /co
LLIBS           = dce llibcew libw

SRCS            = client.c clientw.c serverw.c server.c gpa_mgr.c util.c 
COBJECTS        = clientw.obj client.obj gpac.obj util.obj
SOBJECTS	= serverw.obj server.obj gpas.obj util.obj gpa_mgr.obj

$(SRCS): win.h gpa.h dialogs.h

gpa.h: gpa.idl
        idl $(IDLFLAGS) $?

gradecli.exe: $(COBJECTS) $*.res
        link $(LFLAGS) $(COBJECTS),$*.exe,,$(LLIBS),$*.def
        rc -30 -k $*.res

gradesvr.exe: $(SOBJECTS) $*.res
        link $(LFLAGS) $(SOBJECTS),$*.exe,,$(LLIBS),$*.def
        rc -30 -k $*.res

gradecli.res gradesvr.res: $*.rc dialogs.h
        rc -r $*.rc

clean:
        del *.exe
        del *.res
        del *.map
        del *.obj
        del gpa.h
        del gpac.c
        del gpas.c
