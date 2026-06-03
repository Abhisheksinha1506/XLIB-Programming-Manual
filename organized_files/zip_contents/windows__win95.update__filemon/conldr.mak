# Listing 6   Makefile for CONLDR.EXE

SDK = f:\mstools\lib
!IFDEF DEBUG
CFLAGS=/nologo /W3 /GX /Zi /Od /D "WIN32" \
  /D "_DEBUG" /D "_CONSOLE" /c 
LFLAGS=/DEBUG /DEBUGTYPE:MAP
!ELSE
CFLAGS=/nologo /W3 /GX /O2 /D "WIN32" \
  /D "NDEBUG" /D "_CONSOLE" /c 
LFLAGS=
!ENDIF

ALL : conldr.exe

conldr.obj: conldr.c
    $(CPP) $(CFLAGS) conldr.c

conldr.exe: conldr.obj
        link @<<
/MACHINE:i386 /SUBSYSTEM:console 
$(LFLAGS)
/OUT:conldr.exe /MAP:conldr.map
conldr.obj
$(SDK)\kernel32.lib user32.lib 
<<
!IFDEF DEBUG
        mapsym conldr
!ELSE
        if exist filemon.exe del filemon.exe        
        ren conldr.exe filemon.exe
!ENDIF
