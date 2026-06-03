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
# Makefile for the PC-DCE "Inventory" sample application.
#
# NOTE: Please set up your NLSPATH, INCLUDE, LIB and PATH environment
# variables as shown in the ADK Guide.
#


all: imp_icli.exe 

OPTS            = -nologo -AL -Aw -Gw -G2 -W2 -Zi -Od
DEFS            = -D__MSC__ -DMSW3 -D_WINDOWS -D__STDC__
INCS            = -I.
CFLAGS          = $(OPTS) $(DEFS) $(INCS)
IDLFLAGS        = -v -keep c_source -server none -I$(DCEDIR)\include
LFLAGS          = /co
LIBS            = dce llibcewq libw

SRCS            = imp_icli.c do_i_bin.c do_int_b.c invenc.c
COBJECTS        = imp_icli.obj do_i_bin.obj do_int_b.obj invenc.obj

$(SRCS): inven.h 

inven.h: inven.idl
        idl $(IDLFLAGS) $?

imp_icli.exe: $(COBJECTS) $*.res
        link /map /co $(COBJECTS), $*.exe,,$(LIBS), $*.def
        rc -30 -k $*.res

imp_icli.res: $*.rc
        rc -r $*.rc

clean:
        del *.exe
        del *.map
        del *.obj
        del *.res
        del inven.h
        del invenc.c

