# FILE NAME: Makefile
# Makefile for the inventory application explicit client
#
# definitions for this make file
#
APPL=inv
IDLCMD=midl
NTRPCLIBS=rpcrt4.lib rpcns4.lib libcmt.lib kernel32.lib

!include <ntwin32.mak>


## NT c flags
cflags = -c -W0 -Gz -D_X86_=1 -DWIN32 -DMT /nologo

## NT nmake inference rules
.c.obj:
   $(cc) $(cdebug) $(cflags) $(cvarsmt) /I. /I.. $<
   $(cvtomf)


#
# COMPLETE BUILD of the application
#
all:    local interface client server

#
# INTERFACE BUILD
#
interface: $(APPL).h $(APPL)_c.obj $(APPL)_s.obj $(APPL)_x.obj

#
# LOCAL BUILD of the client application to test locally
#
local:       lclient.exe
lclient.exe: lclient.obj manager.obj invntry.obj
    $(link) $(linkdebug) $(conflags) -out:lclient.exe -map:lclient.map \
      lclient.obj manager.obj invntry.obj \
      $(NTRPCLIBS)

#
# CLIENT BUILD
#
client:     client.exe
client.exe: client.obj getbind.obj intbind.obj $(APPL)_c.obj $(APPL)_x.obj
    $(link) $(linkdebug) $(conflags) -out:client.exe -map:client.map \
      client.obj getbind.obj intbind.obj $(APPL)_c.obj $(APPL)_x.obj \
      $(NTRPCLIBS)

#
# SERVER BUILD
#
server:     server.exe
server.exe: server.obj manager.obj invntry.obj $(APPL)_s.obj $(APPL)_x.obj
    $(link) $(linkdebug) $(conflags) -out:server.exe -map:server.map \
      server.obj manager.obj invntry.obj $(APPL)_s.obj $(APPL)_x.obj\
      $(NTRPCLIBS)


# client and server sources
client.obj:  client.c $(APPL).h
manager.obj: manager.c $(APPL).h
server.obj: ..\server.c $(APPL).h
	     $(cc) $(cdebug) $(cflags) $(cvarsmt) /I. /I.. \
		/Foserver.obj ..\server.c
getbind.obj: ..\implicit\getbind.c
	     $(cc) $(cdebug) $(cflags) $(cvarsmt) /I. /I.. \
		/Fogetbind.obj ..\implicit\getbind.c
intbind.obj: ..\implicit\intbind.c
	     $(cc) $(cdebug) $(cflags) $(cvarsmt) /I. /I.. \
		/Fointbind.obj ..\implicit\intbind.c
invntry.obj: ..\invntry.c
	     $(cc) $(cdebug) $(cflags) $(cvarsmt) /I. /I.. \
		/Foinvntry.obj ..\invntry.c

# Local client sources
lclient.obj: client.c $(APPL).h
	     $(cc) $(cdebug) $(cflags) $(cvarsmt) /DLOCAL /I. /I.. \
		/Folclient.obj client.c

# client stubs
$(APPL)_c.obj: $(APPL)_c.c
$(APPL)_x.obj: $(APPL)_x.c

# compile the server stub only on NT
!if "$(CPU)" == "i386"
$(APPL)_s.obj : $(APPL)_s.c
!endif

# generate stubs, auxiliary and header file from the IDL file
$(APPL).h $(APPL)_c.c $(APPL)_x.c $(APPL)_s.c: $(APPL).idl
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

