# Microsoft Visual C++ generated build script - Do not modify

PROJ = DBLSCAN
DEBUG = 1
PROGTYPE = 0
CALLER = 
ARGS = 
DLLS = 
D_RCDEFINES = -d_DEBUG
R_RCDEFINES = -dNDEBUG
ORIGIN = MSVC
ORIGIN_VER = 1.00
PROJPATH = C:\SOFTRAM\DBLSCAN\GUI\
USEMFC = 0
CC = cl
CPP = cl
CXX = cl
CCREATEPCHFLAG = 
CPPCREATEPCHFLAG = 
CUSEPCHFLAG = 
CPPUSEPCHFLAG = 
FIRSTC =             
FIRSTCPP =             
RC = rc
CFLAGS_D_WEXE = /nologo /W3 /FR /G2 /Zi /D_DEBUG /Od /AM /GA /Fd"DBLSCAN.PDB"
CFLAGS_R_WEXE = /nologo /W3 /FR /O1 /DNDEBUG /AM /GA
LFLAGS_D_WEXE = /NOLOGO /ONERROR:NOEXE /NOD /PACKC:61440 /CO /ALIGN:16 /STACK:10240
LFLAGS_R_WEXE = /NOLOGO /ONERROR:NOEXE /NOD /PACKC:61440 /ALIGN:16 /STACK:10240
LIBS_D_WEXE = oldnames libw commdlg shell olecli olesvr mlibcew
LIBS_R_WEXE = oldnames libw commdlg shell olecli olesvr mlibcew
RCFLAGS = /nologo
RESFLAGS = /nologo
RUNFLAGS = 
DEFFILE = DBLSCAN.DEF
OBJS_EXT = 
LIBS_EXT = CTL3DS.LIB 
!if "$(DEBUG)" == "1"
CFLAGS = $(CFLAGS_D_WEXE)
LFLAGS = $(LFLAGS_D_WEXE)
LIBS = $(LIBS_D_WEXE)
MAPFILE = nul
RCDEFINES = $(D_RCDEFINES)
!else
CFLAGS = $(CFLAGS_R_WEXE)
LFLAGS = $(LFLAGS_R_WEXE)
LIBS = $(LIBS_R_WEXE)
MAPFILE = nul
RCDEFINES = $(R_RCDEFINES)
!endif
!if [if exist MSVC.BND del MSVC.BND]
!endif
SBRS = DBLSCAN.SBR


CTL3DS_DEP = 

DBLSCAN_DEP = c:\softram\dblscan\gui\ctl3d.h \
	c:\softram\dblscan\gui\resource.h


DBLSCAN_RCDEP = c:\softram\dblscan\gui\resource.h \
	c:\softram\dblscan\gui\3dcheck.bmp


all:	$(PROJ).EXE $(PROJ).BSC

DBLSCAN.OBJ:	DBLSCAN.C $(DBLSCAN_DEP)
	$(CC) $(CFLAGS) $(CUSEPCHFLAG) /c DBLSCAN.C

DBLSCAN.RES:	DBLSCAN.RC $(DBLSCAN_RCDEP)
	$(RC) $(RCFLAGS) $(RCDEFINES) -r DBLSCAN.RC


$(PROJ).EXE::	DBLSCAN.RES

$(PROJ).EXE::	DBLSCAN.OBJ $(OBJS_EXT) $(DEFFILE)
	echo >NUL @<<$(PROJ).CRF
DBLSCAN.OBJ +
$(OBJS_EXT)
$(PROJ).EXE
$(MAPFILE)
c:\msvc\lib\+
CTL3DS.LIB+
$(LIBS)
$(DEFFILE);
<<
	link $(LFLAGS) @$(PROJ).CRF
	$(RC) $(RESFLAGS) DBLSCAN.RES $@
	@copy $(PROJ).CRF MSVC.BND

$(PROJ).EXE::	DBLSCAN.RES
	if not exist MSVC.BND 	$(RC) $(RESFLAGS) DBLSCAN.RES $@

run: $(PROJ).EXE
	$(PROJ) $(RUNFLAGS)


$(PROJ).BSC: $(SBRS)
	bscmake @<<
/o$@ $(SBRS)
<<
