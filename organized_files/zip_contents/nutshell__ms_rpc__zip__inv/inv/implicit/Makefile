# FILE NAME: Makefile
# Makefile for the inventory application implicit client
#
# definitions for this make file
#
APPL=inv
IDLCMD=midl
NTRPCLIBS=rpcrt4.lib rpcns4.lib libcmt.lib kernel32.lib

!include <ntwin32.mak>


## NT c flags
cflags = -c -W0 -Gz -D_X86_=1 -DWIN32 -DMT /I. /I.. /nologo

## NT nmake inference rules
.c.obj:
   $(cc) $(cdebug) $(cflags) $(cvarsmt) $<
   $(cvtomf)

#
# COMPLETE BUILD of the application
#
all:    lclient.exe interface client.exe

#
# INTERFACE BUILD
#
interface: $(APPL).h $(APPL)_c.obj

#
# LOCAL BUILD of the client application to test locally
#
local:       lclient.exe
lclient.exe: lclient.obj lmanager.obj invntry.obj
    $(link) $(linkdebug) $(conflags) -out:lclient.exe -map:lclient.map \
      lclient.obj lmanager.obj invntry.obj \
      $(NTRPCLIBS)

#
# CLIENT BUILD
#
client:     client.exe
client.exe: client.obj getbind.obj intbind.obj $(APPL)_c.obj
    $(link) $(linkdebug) $(conflags) -out:client.exe -map:client.map \
      client.obj getbind.obj intbind.obj $(APPL)_c.obj  \
      $(NTRPCLIBS)


# client and server sources
client.obj:  client.c     $(APPL).h
getbind.obj: getbind.c
intbind.obj: intbind.c

# Local client sources
invntry.obj: ..\invntry.c
	     $(cc) $(cdebug) $(cflags) $(cvarsmt) /DLOCAL /I. /I.. \
		/Foinvntry.obj ..\invntry.c
lclient.obj: client.c $(APPL).h
	     $(cc) $(cdebug) $(cflags) $(cvarsmt) /DLOCAL /I. /I.. \
		/Folclient.obj client.c
lmanager.obj: ..\manager.c $(APPL).h
	     $(cc) $(cdebug) $(cflags) $(cvarsmt) /DLOCAL /I. /I.. \
		/Folmanager.obj ..\manager.c

# client stubs
$(APPL)_c.obj: $(APPL)_c.c
$(APPL)_x.obj: $(APPL)_x.c

# generate stubs, auxiliary and header file from the IDL file
$(APPL).h $(APPL)_i.acf $(APPL)_c.c $(APPL)_x.c : ..\$(APPL).idl
    $(IDLCMD) ..\$(APPL).idl /acf $(APPL)_i.acf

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
