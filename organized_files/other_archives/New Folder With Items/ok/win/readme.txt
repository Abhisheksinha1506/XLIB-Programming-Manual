
   (C) Copyright Gradient Technologies, Inc.. 1994.  All rights reserved.

   You have a royalty-free right to use, modify, reproduce and
   distribute this Sample Application in any manner you see useful,
   provided that you agree that Gradient has no warranty obligations or
   liability for any files that are modified.
                                                        4-15-94
                OK Banking Sample Application for PC-DCE

        This sample application was ported with approval from "O'Reilly &
Associates, Inc." as part of an agreement with Gradient Technologies to
bring the sample programs detailed in the "Guide to Writing DCE Applications"
to the PC-DCE environment.  This and all the other samples available are
fully detailed within that publication.  There are intentionally no changes
in functionality with the port to windows, and with the OK Banking Server
application here, a simple Windows modeless dialog box is used to initiate
and termiate the program.  All output is logged to a scrollable box within
the new window.  With the OK Banking Client application here, the Microsoft
QuickWin Libraries were used to show how true stdio source taken right from
the UNIX environment can be compiled and linked, with only minor changes,
to produce a working application within Windows.

PC-DCE Server Specific Instructions:
        To detail the porting changes, a seperate module (serverw.c) was
created to isolate the majority of the Windows source, but other changes
to the original modules contain comments when needed.
        The server exports to the CDS, so you'll need DCE_LOGIN, then
start the local RPCD and CDSCLERK.  Now start the application by pressing
the START button.  The server will register its interface, then export
to the namespace as the entry /.:/banking_gnomad.

PC-DCE Client Specific Instructions:
        When running this client you'll notice that it uses a simple
Window for display and the program behavior will emulate that of a text
based program.  It will work as it would when built on any other non-
Windows platform, so follow those instructions for program execution.
        This sample is provided "as is", and is intended to serve as
an example only.

readme.txt      -    This file
okserver.rc     -    Windows file for GUI
okclient.exe    -    Windows OK client executable
okserver.exe    -    Windows OK server executable
serverw.c       -    Windows server front-end (WinMain)
okserver.c      -    O'Reilly main server source
makefile        -    Microsoft C makefile (for nmake)
win.h           -    PC-DCE specfic definitions
util.c          -    PC-DCE specific
dialogs.dlg     -    GUI definitions (from Dialog Editor)
bank.acf        -    IDL acf file
bank.idl        -    O'Reilly IDL file
ok_mgr.c        -    O'Reilly source file
ok.ico          -    PC-DCE included ICON file
okserver.def    -    Windows required link file
svr_sup.c       -    O'Reilly source file
svr_sup.h       -    O'Reilly header file
chk_stat.h      -    O'Reilly error handling header file
okclient.c      -    O'Reilly main client source
okclient.def    -    Windows required linker file
okclient.rc     -    Windows resource file
okimport.c      -    O'Reilly import source

