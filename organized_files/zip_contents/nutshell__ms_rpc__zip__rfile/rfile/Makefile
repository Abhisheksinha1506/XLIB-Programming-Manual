# FILE NAME: Makefile
# Makefile for the remote file  application
#
# definitions for this make file
#
APPL=rfile
IDLCMD=midl
NTRPCLIBS=rpcrt4.lib rpcns4.lib libcmt.lib kernel32.lib

# Include Windows NT macros
!include <ntwin32.mak>


# NT c flags
cflags = -c -W0 -Gz -D_X86_=1 -DWIN32 -DMT /nologo


# NT nmake inference rules
.c.obj:
   $(cc) $(cdebug) $(cflags) $(cvarsmt) $<
   $(cvtomf)

#
# COMPLETE BUILD of the application
#
all:    interface client.exe server.exe

#
# INTERFACE BUILD
#
interface: $(APPL).h $(APPL)_c.obj $(APPL)_s.obj $(APPL)_x.obj

#
# CLIENT BUILD
#
client:     client.exe
client.exe: client.obj getargs.obj strbind.obj $(APPL)_c.obj $(APPL)_x.obj
    $(link) $(linkdebug) $(conflags) -out:client.exe -map:client.map \
      client.obj getargs.obj strbind.obj $(APPL)_c.obj $(APPL)_x.obj \
      $(NTRPCLIBS)

#
# SERVER BUILD
#
server:     server.exe
server.exe: server.obj manager.obj crndwn.obj $(APPL)_s.obj $(APPL)_x.obj
    $(link) $(linkdebug) $(conflags) -out:server.exe -map:server.map \
      server.obj manager.obj crndwn.obj $(APPL)_s.obj $(APPL)_x.obj\
      $(NTRPCLIBS)


# client and server sources
client.obj:  client.c  $(APPL).h
manager.obj: manager.c $(APPL).h
server.obj:  server.c  $(APPL).h
crndwn.obj:  crndwn.c  $(APPL).h
getargs.obj: getargs.c
strbind.obj: strbind.c


# Local client sources
lclient.obj: client.c $(APPL).h
	     $(cc) $(cdebug) $(cflags) $(cvarsmt) /DLOCAL \
		/Folclient.obj client.c
lmanager.obj: manager.c $(APPL).h
	     $(cc) $(cdebug) $(cflags) $(cvarsmt) /DLOCAL \
		/Folmanager.obj manager.c

# client stubs
$(APPL)_c.obj: $(APPL)_c.c
$(APPL)_x.obj: $(APPL)_x.c

# compile the server stub
$(APPL)_s.obj : $(APPL)_s.c

# generate stubs, auxiliary and header file from the IDL file
$(APPL).h $(APPL)_c.c $(APPL)_x.c : $(APPL).idl
    $(IDLCMD) $(APPL).idl

# clean up for fresh build
clean:
    del $(APPL)_?.c
    del *.obj
    del $(APPL).h
    del *.map
    del *.pdb


clobber: clean
    if exist client.exe  del client.exe
    if exist lclient.exe del lclient.exe
    if exist server.exe  del server.exe

