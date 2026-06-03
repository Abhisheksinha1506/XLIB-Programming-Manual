# Microsoft Developer Studio Project File - Name="qkcoordsel" - Package Owner=<4>
# Microsoft Developer Studio Generated Build File, Format Version 5.00
# ** DO NOT EDIT **

# TARGTYPE "Win32 (x86) Application" 0x0101

CFG=qkcoordsel - Win32 Debug
!MESSAGE This is not a valid makefile. To build this project using NMAKE,
!MESSAGE use the Export Makefile command and run
!MESSAGE 
!MESSAGE NMAKE /f "qkcoordsel.mak".
!MESSAGE 
!MESSAGE You can specify a configuration when running NMAKE
!MESSAGE by defining the macro CFG on the command line. For example:
!MESSAGE 
!MESSAGE NMAKE /f "qkcoordsel.mak" CFG="qkcoordsel - Win32 Debug"
!MESSAGE 
!MESSAGE Possible choices for configuration are:
!MESSAGE 
!MESSAGE "qkcoordsel - Win32 Release" (based on "Win32 (x86) Application")
!MESSAGE "qkcoordsel - Win32 Debug" (based on "Win32 (x86) Application")
!MESSAGE 

# Begin Project
# PROP Scc_ProjName ""
# PROP Scc_LocalPath ""
CPP=cl.exe
MTL=midl.exe
RSC=rc.exe

!IF  "$(CFG)" == "qkcoordsel - Win32 Release"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 0
# PROP BASE Output_Dir "Release"
# PROP BASE Intermediate_Dir "Release"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 0
# PROP Output_Dir "Release"
# PROP Intermediate_Dir "Release"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /W3 /GX /O2 /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /YX /FD /c
# ADD CPP /nologo /W3 /GX /O2 /I "$(QTDIR)\include" /D "NDEBUG" /D "WIN32" /D "_WINDOWS" /YX /FD /c
# ADD BASE MTL /nologo /D "NDEBUG" /mktyplib203 /o NUL /win32
# ADD MTL /nologo /D "NDEBUG" /mktyplib203 /o NUL /win32
# ADD BASE RSC /l 0x409 /d "NDEBUG"
# ADD RSC /l 0x409 /d "NDEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /machine:I386
# ADD LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib wsock32.lib $(QTDIR)\lib\qt.lib /nologo /subsystem:windows /machine:I386

!ELSEIF  "$(CFG)" == "qkcoordsel - Win32 Debug"

# PROP BASE Use_MFC 0
# PROP BASE Use_Debug_Libraries 1
# PROP BASE Output_Dir "Debug"
# PROP BASE Intermediate_Dir "Debug"
# PROP BASE Target_Dir ""
# PROP Use_MFC 0
# PROP Use_Debug_Libraries 1
# PROP Output_Dir "Debug"
# PROP Intermediate_Dir "Debug"
# PROP Ignore_Export_Lib 0
# PROP Target_Dir ""
# ADD BASE CPP /nologo /W3 /Gm /GX /Zi /Od /D "_DEBUG" /D "WIN32" /D "_WINDOWS" /YX /FD /c
# ADD CPP /nologo /W3 /Gm /GX /Zi /Od /I "$(QTDIR)\include" /D "_DEBUG" /D "WIN32" /D "_WINDOWS" /YX /FD /c
# ADD BASE MTL /nologo /D "_DEBUG" /mktyplib203 /o NUL /win32
# ADD MTL /nologo /D "_DEBUG" /mktyplib203 /o NUL /win32
# ADD BASE RSC /l 0x409 /d "_DEBUG"
# ADD RSC /l 0x409 /d "_DEBUG"
BSC32=bscmake.exe
# ADD BASE BSC32 /nologo
# ADD BSC32 /nologo
LINK32=link.exe
# ADD BASE LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib /nologo /subsystem:windows /debug /machine:I386 /pdbtype:sept
# ADD LINK32 kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib ole32.lib oleaut32.lib uuid.lib odbc32.lib odbccp32.lib wsock32.lib $(QTDIR)\lib\qt.lib /nologo /subsystem:windows /debug /machine:I386 /pdbtype:sept

!ENDIF 

# Begin Target

# Name "qkcoordsel - Win32 Release"
# Name "qkcoordsel - Win32 Debug"
# Begin Source File

SOURCE=.\moc_qkcoordsel.cpp
# End Source File
# Begin Source File

SOURCE=.\qkcoordsel.cpp
# End Source File
# Begin Source File

SOURCE=.\qkcoordsel.h

!IF  "$(CFG)" == "qkcoordsel - Win32 Release"

# Begin Custom Build - Running moc...
InputPath=.\qkcoordsel.h

"moc_qkcoordsel.cpp" : $(SOURCE) "$(INTDIR)" "$(OUTDIR)"
	moc .\qkcoordsel.h -o moc_qkcoordsel.cpp

# End Custom Build

!ELSEIF  "$(CFG)" == "qkcoordsel - Win32 Debug"

# Begin Custom Build - Running moc...
InputPath=.\qkcoordsel.h

"moc_qkcoordsel.cpp" : $(SOURCE) "$(INTDIR)" "$(OUTDIR)"
	moc .\qkcoordsel.h -o moc_qkcoordsel.cpp

# End Custom Build

!ENDIF 

# End Source File
# Begin Source File

SOURCE=.\testqkcoordsel.cpp
# End Source File
# Begin Source File

SOURCE=.\testqkcoordsel.moc
USERDEP__TESTQKCOORDSEL="testqkcoordsel.cpp"

!IF  "$(CFG)" == "qkcoordsel - Win32 Release"

# Begin Custom Build - Running moc...
InputPath=.\testqkcoordsel.moc

"testqkcoordsel.moc" : $(SOURCE) "$(INTDIR)" "$(OUTDIR)"
	moc testqkcoordsel.cpp -o testqkcoordsel.moc

# End Custom Build

!ELSEIF  "$(CFG)" == "qkcoordsel - Win32 Debug"

# Begin Custom Build - Running moc...
InputPath=.\testqkcoordsel.moc

"testqkcoordsel.moc" : $(SOURCE) "$(INTDIR)" "$(OUTDIR)"
	moc testqkcoordsel.cpp -o testqkcoordsel.moc

# End Custom Build

!ENDIF 

# End Source File
# End Target
# End Project
