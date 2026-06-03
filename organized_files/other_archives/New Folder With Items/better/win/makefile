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
# Makefile for the PC-DCE "Better Banking" server sample application.
#
# NOTE: Please set up your NLSPATH, INCLUDE, LIB and PATH environment
# variables as shown in the ADK Guide.
#


all: btr_cli.exe btr_svr.exe

OPTS            = -nologo -AL -Aw -Gw -G2 -W2 -Zi -Od
DEFS            = -D__MSC__ -DMSW3 -D_WINDOWS -D__STDC__
INCS            = -I.
CFLAGS          = $(OPTS) $(DEFS) $(INCS)
IDLFLAGS        = -v -keep c_source -I$(DCEDIR)\include
LFLAGS          = /map /co
LLIBS           = dce llibcew libw
QLLIBS           = dce llibcewq libw

SRCS            = btr_svr.c btr_cli.c btr_imp.c serverw.c util.c btr_mgr.c svr_sup.c
SOBJECTS        = serverw.obj btr_mgr.obj btr_svr.obj banks.obj util.obj svr_sup.obj
COBJECTS	= btr_cli.obj btr_imp.obj bankc.obj

$(SRCS): win.h bank.h chk_stat.h svr_sup.h dialogs.h

bank.h: bank.idl
        idl $(IDLFLAGS) $?

btr_svr.exe: $(SOBJECTS) btr.lkr $*.res
        link /map /co /nod @btr.lkr, $*.exe,,$(LLIBS),$*.def
        rc -30 -k $*.res

btr_cli.exe: $(COBJECTS) $*.res
        link /map /co $(COBJECTS) , $*.exe,,$(QLLIBS),$*.def
        rc -30 -k $*.res


btr.lkr: makefile
        echo >NUL @<<btr.lkr
serverw.obj+
btr_mgr.obj+
svr_sup.obj+
btr_svr.obj+
banks.obj+
util.obj
<<keep


btr_svr.res btr_cli.res: $*.rc dialogs.h
        rc -r $*.rc

clean:
        del *.exe
        del *.res
        del *.map
        del *.obj
        del *.lkr
        del bank.h
        del banks.c
        del bankc.c
