#
# Copyright Gradient Technologies, Inc. (1991, 1992, 1993, 1994)
#

# 
# 
# 
# 
# 
#
# Copyright (c) 1991, 1992, 1993 by Gradient Technologies, Inc.
# All rights reserved.
#
#
# 
# 
#
# Makefile for the PC-DCE "Remote File" sample application.
#
# NOTE: Please set up your NLSPATH, INCLUDE, LIB and PATH environment
# variables as shown in the ADK Guide.
#

all: remotcli.exe remotsvr.exe

OPTS            = -nologo -AL -Aw -Gw -G2 -W2 -Zi -Od
DEFS            = -D__MSC__ -DMSW3 -D_WINDOWS -D__STDC__
INCS            = -I.
CFLAGS          = $(OPTS) $(DEFS) $(INCS)
IDLFLAGS        = -v -keep c_source -I$(DCEDIR)\include
LFLAGS          = /map /co
LLIBS           = dce llibcew libw

SRCS            = r_server.c serverw.c clientw.c r_client.c d_str_bn.c r_proc.c contx_rd.c r_files.c util.c
COBJECTS	= r_client.obj clientw.obj d_str_bn.obj r_filec.obj util.obj
SOBJECTS        = r_server.obj serverw.obj r_files.obj r_proc.obj contx_rd.obj util.obj

$(SRCS): r_file.h win.h dialogs.h

r_file.h: r_file.idl
        idl $(IDLFLAGS) $?

remotcli.exe: $(COBJECTS) $*.res
        link /map /co $(COBJECTS), $*.exe,,$(LLIBS),$*.def
        rc -30 -k $*.res

remotsvr.exe: $(SOBJECTS) rfs.lkr $*.res
        link /map /co /nod @rfs.lkr, $*.exe,,$(LLIBS),$*.def
        rc -30 -k $*.res

rfs.lkr: makefile
        echo >NUL @<<rfs.lkr
r_server.obj+
serverw.obj+
util.obj+
r_files.obj+
r_proc.obj+
contx_rd.obj
<<keep

remotsvr.res remotcli.res: $*.rc dialogs.h
        rc -r $*.rc

clean:
        del *.exe
        del *.res
        del *.map
        del *.obj
        del *.lkr
        del r_file.h
        del r_files.c
        del r_filec.c
