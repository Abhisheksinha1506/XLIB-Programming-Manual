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
# Makefile for the PC-DCE "Transfer Data" sample application.
#
# NOTE: Please set up your NLSPATH, INCLUDE, LIB and PATH environment
# variables as shown in the ADK Guide.
#
#  You can additionally build the local versions of the Receive and
# Send clients by specifying "nmake lr_xferc.exe" and
# "nmake ls_xferc.exe" as well.  Those are not built by default
# here.

all: xfer_srv.exe r_xferc.exe lr_xferc.exe s_xferc.exe ls_xferc.exe flt_util.exe

OPTS            = -nologo -AL -Aw -Gw -G2 -W2 -Zi -Od
DEFS            = -D__MSC__ -DMSW3 -D_WINDOWS -D__STDC__
INCS            = -I.
CFLAGS          = $(OPTS) $(DEFS) $(INCS)
IDLFLAGS        = -v -keep c_source -I$(DCEDIR)\include
LFLAGS          = /co /map
LLIBS           = dce llibcew libw
QLIBS           = dce llibcewq libw


SRCS            = serverw.c sclientw.c rclientw.c util.c cli_rx.c cli_send.c clialloc.c out_push.c binding.c d_str_bn.c x_datac.c in_pull.c rx_flts.c snd_flts.c t_server.c x_datas.c flt_util.c

SOBJECTS        = serverw.obj rx_flts.obj snd_flts.obj t_server.obj x_datas.obj x_datasa.obj util.obj

LR_COBJECTS     = rclientw.obj util.obj cli_rx.obj clialloc.obj out_push.obj rx_flts.obj
R_COBJECTS      = rclientw.obj util.obj cli_rx.obj clialloc.obj out_push.obj binding.obj d_str_bn.obj x_datac.obj

LS_COBJECTS     = sclientw.obj util.obj cli_send.obj clialloc.obj in_pull.obj snd_flts.obj
S_COBJECTS      = sclientw.obj util.obj cli_send.obj clialloc.obj in_pull.obj binding.obj d_str_bn.obj x_datac.obj

F_OBJECTS       = flt_util.obj


$(SRCS): x_data.h pipe_sta.h win.h dialogs.h

x_data.h: x_data.idl
        idl $(IDLFLAGS) $?

# executable for the server
xfer_srv.exe: $(SOBJECTS) xfer.lkr $*.res
        link /map /co /nod @xfer.lkr, $*.exe,,$(LLIBS),$*.def
        rc -30 -k $*.res

# executable for the Receive client
r_xferc.exe: $(R_COBJECTS) r_xfer.lkr $*.res
        link /map /co /nod @r_xfer.lkr, $*.exe,,$(LLIBS), $*.def
        rc -30 -k $*.res

# executable for the local Receive client
lr_xferc.exe: $(LR_COBJECTS) lr_xfer.lkr $*.res
        link /map /co /nod @lr_xfer.lkr, $*.exe,,$(LLIBS), $*.def
        rc -30 -k $*.res

#  executable for the Send client
s_xferc.exe: $(S_COBJECTS) s_xfer.lkr $*.res
        link /map /co @s_xfer.lkr, $*.exe,,$(LLIBS), $*.def
        rc -30 -k $*.res

#executable for the local Send client
ls_xferc.exe: $(LS_COBJECTS) ls_xfer.lkr $*.res
        link /map /co /nod @ls_xfer.lkr, $*.exe,,$(LLIBS), $*.def
        rc -30 -k $*.res

# executable for the float utilty
flt_util.exe: $(F_OBJECTS) $*.res
        link /map /co $(F_OBJECTS), $*.exe,,$(QLIBS), $*.def
        rc -30 -k $*.res


s_xfer.lkr: makefile
        echo >NUL @<<s_xfer.lkr
sclientw.obj+
cli_send.obj+
clialloc.obj+
in_pull.obj+
binding.obj+
d_str_bn.obj+
util.obj+
x_datac.obj
<<keep

ls_xfer.lkr: makefile
        echo >NUL @<<ls_xfer.lkr
sclientw.obj+
util.obj+
cli_send.obj+
clialloc.obj+
in_pull.obj+
snd_flts.obj
<<keep

r_xfer.lkr: makefile
        echo >NUL @<<r_xfer.lkr
rclientw.obj+
util.obj+
cli_rx.obj+
clialloc.obj+
out_push.obj+
binding.obj+
d_str_bn.obj+
x_datac.obj
<<keep

lr_xfer.lkr: makefile
        echo >NUL @<<lr_xfer.lkr
rclientw.obj+
util.obj+
cli_rx.obj+
clialloc.obj+
out_push.obj+
rx_flts.obj
<<keep

xfer.lkr: makefile
        echo >NUL @<<xfer.lkr
t_server.obj+
serverw.obj+
util.obj+
rx_flts.obj+
snd_flts.obj+
x_datas.obj+
x_datasa.obj
<<keep

xfer_srv.res r_xferc.res lr_xferc.res s_xferc.res ls_xferc.res: $*.rc dialogs.h
        rc -r $*.rc

flt_util.res: $*.rc
        rc -r $*.rc

clean:
        del *.exe
        del *.map
        del *.res
        del *.obj
        del *.lkr
        del x_data.h
        del x_datas.c
        del x_datasa.c
        del x_datac.c

