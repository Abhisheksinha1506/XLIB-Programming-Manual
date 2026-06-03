
   (C) Copyright Gradient Technologies, Inc.. 1994.  All rights reserved.

   You have a royalty-free right to use, modify, reproduce and
   distribute this Sample Application in any manner you see useful,
   provided that you agree that Gradient has no warranty obligations or
   liability for any files that are modified.
                                                        4-15-94
                Arithmetic Sample Application for PC-DCE

        This sample application was ported with approval from "O'Reilly &
Associates, Inc." as part of an agreement with Gradient Technologies to
bring the sample programs detailed in the "Guide to Writing DCE Applications"
to the PC-DCE environment.  This and all the other samples available are
fully detailed within that publication.  There are intentionally no changes
in functionality with the port to windows, and with the Arithmetic Client
application here, a simple Windows modeless dialog box is used to initiate
and termiate the program.  All output and returns from the server are logged
to a scrollable box within the new window.

PC-DCE Client specific instructions:
        To detail the porting changes, a seperate module (clientw.c) was
created to isolate the majority of the Windows source, but other changes
to the original modules contain comments when needed.
        This client uses the auto-binding method, and therefore you'll
need to set the "Default Namespace Entry" field within the "Advanced"
form with PCDCECFG.exe, to match the object name exported from the Server.
        After making that important change under PCDCECFG, start the
CDSClerk, and press start.  The client will call the server, and print a
canned string of values to the screen.  Press call again to repeat the
RPC.

PC-DCE Server Specific Instructions:
        To detail the porting changes, a seperate module (serverw.c) was
created to isolate the majority of the Windows source, but other changes
to the original modules contain comments when needed.
        You can export to the default namespace entry (be sure the
CDS directory "/.:/sample" already exists, or change it to anything you
want.  If not done already, login to the cell with enough privileges
to write to the namespace.  Start RPCD and the CDSClerk.  Start the
application and press "Start".  The server will register its interface,
export to the namespace, and if successful print "Listening for remote
procedure calls".
        This sample is provided "as is", and is intended to serve
as an example only.

readme.txt      -    This file
arithcli.exe    -    Windows client executable
arithsvr.exe    -    Windows server executable
arithsvr.rc     -    Windows file for GUI 
serverw.c       -    Windows front-end (WinMain)
server.c        -    O'Reilly main source
makefile        -    Microsoft C makefile (for nmake)
win.h           -    PC-DCE specfic definitions
util.c          -    PC-DCE specific
dialogs.dlg     -    GUI definitions (from Dialog Editor)
proc.c          -    O'Reilly included source
dialogs.h       -    GUI definitions (from Dialog Editor)
arith.idl       -    O'Reilly included IDL
arithmet.ico    -    PC-DCE included ICON file
arithsvr.def    -    Windows required link file
arithcli.rc     -    Windows file for GUI 
clientw.c       -    Windows front-end (WinMain)
client.c        -    O'Reilly main source
arithcli.def    -    Windows required linker file

