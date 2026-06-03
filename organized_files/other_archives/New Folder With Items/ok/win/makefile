#
# Copyright Gradient Technologies, Inc. (1991, 1992, 1993, 1994)
#

# 
# 
# 
# 
# 
#
# Copyright (c) 1991, 1992, 1993 , 1994 by Gradient Technologies, Inc.
# All rights reserved.
#
#
# 
# 
#
# Makefile for the PC-DCE "OK" sample application.
#
# NOTE: Please set up your NLSPATH, INCLUDE, LIB and PATH environment
# variables as shown in the ADK Guide.
#


all: okclient.exe okserver.exe

OPTS            = -nologo -AL -Aw -Gw -G2 -W2 -Zi -Od
DEFS            = -D__MSC__ -DMSW3 -D_WINDOWS -D__STDC__
INCS            = -I.
CFLAGS          = $(OPTS) $(DEFS) $(INCS)
IDLFLAGS        = -v -keep c_source -I$(DCEDIR)\include
LFLAGS          = /map /co
LLIBS           = dce llibcew libw
QLLIBS          = dce llibcewq libw

SRCS            = okclient.c okimport.c okserver.c serverw.c util.c ok_mgr.c svr_sup.c
SOBJECTS        = serverw.obj ok_mgr.obj okserver.obj banks.obj util.obj svr_sup.obj
COBJECTS	= okclient.obj okimport.obj bankc.obj

$(SRCS): win.h bank.h svr_sup.h dialogs.h chk_stat.h

bank.h: bank.idl
        idl $(IDLFLAGS) $?

okserver.exe: $(SOBJECTS) ok.lkr $*.res
        link /map /co /nod @ok.lkr, $*.exe,,$(LLIBS),$*.def
        rc -30 -k $*.res

okclient.exe: $(COBJECTS) $*.res
        link /map /co $(COBJECTS), $*.exe,,$(QLLIBS),$*.def
        rc -30 -k $*.res

ok.lkr: makefile
        echo >NUL @<<ok.lkr
serverw.obj+
ok_mgr.obj+
svr_sup.obj+
okserver.obj+
banks.obj+
util.obj
<<keep

okserver.res okclient.res: $*.rc dialogs.h
        rc -r $*.rc

clean:
        del *.exe
        del *.res
        del *.map
        del *.obj
        del *.lkr
        del bank.h
        del banks.c
