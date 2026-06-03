
   (C) Copyright Gradient Technologies, Inc.. 1994.  All rights reserved.

   You have a royalty-free right to use, modify, reproduce and
   distribute this Sample Application in any manner you see useful,
   provided that you agree that Gradient has no warranty obligations or
   liability for any files that are modified.
                                                        4-15-94
        Better Banking Sample  Application for PC-DCE

        This sample application was ported with approval from "O'Reilly &
Associates, Inc." as part of an agreement with Gradient Technologies to
bring the sample programs detailed in the "Guide to Writing DCE Applications"
to the PC-DCE environment.  This and all the other samples available are
fully detailed within that publication.  There are intentionally no changes
in functionality with the port to windows, and with the Better Banking Client
application here, the Microsoft QuickWin Libraries were used to show how
true stdio source taken right from the UNIX environment can be compiled and
linked, with only minor changes, to produce a working application within
Windows.   The server uses the same dialog box practices as seen with Greet
and other samples available with PC-DCE

PC-DCE Server Specific Instructions:
        The server exports to the CDS, so you'll need to DCE_LOGIN, then
start the local RPCD and CDSCLERK.  Bring up the server and press START
to begin.  If successful, it will report the following:
">>> Registered interface in endpoint map".  It's now ready to server
the client.

PC-DCE Client Specific Instructions:
        When running this client, it uses a simple Window for display; but
the program behavior will emulate that of a text based program.  It will
work as it would when built on any other DCE platform.  Start the program
and wait for the command prompt to appear.

        This sample is provided "as is", and is intended to serve as
an example only.

readme.txt      -    This file
btr_cli.exe     -    Windows client executable
btr_svr.exe     -    Windows server executable
btr_svr.rc      -    Windows file for GUI 
serverw.c       -    Windows front-end (WinMain)
btr_svr.c       -    O'Reilly main source
svr_sup.h       -    O'Reilly main source
btr_mgr.c       -    O'Reilly main source
makefile        -    Microsoft C makefile (for nmake)
win.h           -    PC-DCE specfic definitions
chk_stat.h      -    O'reilly main error checking include file
util.c          -    PC-DCE specific
dialogs.dlg     -    GUI definitions (from Dialog Editor)
svr_sup.c       -    O'Reilly included source
dialogs.h       -    GUI definitions (from Dialog Editor)
bank.idl        -    O'Reilly included IDL
bank.acf        -    O'Reilly included IDL auxillary file
better.ico      -    PC-DCE included ICON file
btr_svr.def     -    Windows required link file
btr_cli.rc      -    Windows resource file
btr_cli.c       -    O'Reilly main source
btr_imp.c       -    O'Reilly import source
btr_cli.def     -    Windows required linker file

