#
#
# Build phnbk client and server for Windows NT
#
#
!INCLUDE <ntwin32.mak>

includes =  -I.

all : phnbk.exe phnbkd.exe

#
# Link simple client
#
phnbk.exe: wclient.obj wphnbk.obj phnbk_c.obj
    $(link) $(linkdebug) $(guiflags) -out:phnbk.exe \
      wclient.obj phnbk_c.obj wphnbk.obj \
      rpcrt4.lib rpcns4.lib rpcndr.lib $(guilibs)
      

#
# Link server
#
phnbkd.exe: server.obj manager.obj phnbk_s.obj
    $(link) $(linkdebug) $(conflags) -out:phnbkd.exe \
      server.obj manager.obj phnbk_s.obj \
      rpcrt4.lib rpcns4.lib rpcndr.lib $(conlibs)
#
# .RES
#
wphnbk.obj: wphnbk.rc
  rc -r wphnbk.rc
  cvtres -$(CPU) wphnbk.res
#
# Compile simple client source code
#
wclient.obj: wclient.c phnbk.h
   $(cc) $(cflags) $(cvars) $(scall) $(includes) wclient.c

#
# Compile server source code
#
server.obj: server.c phnbk.h
   $(cc) $(cflags) $(cvars) $(scall) $(includes) server.c

manager.obj: manager.c phnbk.h
   $(cc) $(cflags) $(cvars) $(scall) $(includes) manager.c


#
# Compile client stubs
#
phnbk_c.obj : phnbk_c.c phnbk.h
    $(cc) $(cflags) $(cvars) $(scall) $(includes) phnbk_c.c

##
#    $(cc) $(cflags) $(cvars) $(scall) $(includes) phnbk_x.c

#
# Compile server stubs
#
phnbk_s.obj : phnbk_s.c
    $(cc) $(cflags) $(cvars) $(scall) $(includes) phnbk_s.c

#phnbk_y.obj : phnbk_y.c
#   $(cc) $(cflags) $(cvars) $(scall) $(includes) phnbk_y.c

#
# Generate stubs and header file from interface definition
#
phnbk.h : phnbk.idl phnbk.acf
    midl phnbk.idl


#
# Clean up for fresh build
#
clean :
    del phnbk_*.*
    del *.obj
    del phnbk.h

#
# Clean up all byproducts of build
#
clobber : clean
    del phnbk.exe
    del phnbkd.exe
    del *.res
