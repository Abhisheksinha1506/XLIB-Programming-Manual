
   (C) Copyright Gradient Technologies, Inc.. 1994.  All rights reserved.

   You have a royalty-free right to use, modify, reproduce and
   distribute this Sample Application in any manner you see useful,
   provided that you agree that Gradient has no warranty obligations or
   liability for any files that are modified.
                                                        4-15-94
                Remote File Sample Application for PC-DCE

        This sample application was ported with approval from "O'Reilly &
Associates, Inc." as part of an agreement with Gradient Technologies to
bring the sample programs detailed in the "Guide to Writing DCE Applications"
to the PC-DCE environment.  This and all the other samples available are
fully detailed within that publication.  There are intentionally no changes
in functionality with the port to windows, and with the Remote File Server
and clients applications here, a simple Windows modeless dialog box is used
to initiate and termiate the program.  All output is logged to a scrollable
box within the new window.

PC-DCE Server Specific Instructions:
        To detail the porting changes, a seperate module (serverw.c) was
created to isolate the majority of the Windows source, but other changes
to the original modules contain comments when needed.
        This server does not require use of the namespace, and therefore
needs only the local RPCD to register endpoints.  Start the server and after
it prompts with "Listening", it's ready to go.

PC-DCE Client Specific Instructions:
        The "Local File to Send" field defaults to a simple included
file (in.txt), and the 2 other fields "Target Node Name" (optional if
you're testing locally), and "Target File Name" match the command line
argument definitions that the base UNIX samples detail.  NOTE:  When you
send the file, specify a simple name only for the "Target File Name" field,
as it puts the file in the server directory by default.  No drive/machine
qualifications are needed.  If you leave the "Target Node Name" field blank,
it defaults to the local machine.
        This sample is provided "as is", and is intended to serve as
an example only.

readme.txt      -    This file
remotcli.rc     -    Windows client file for GUI 
clientw.c       -    Windows client front-end (WinMain)
r_client.c      -    O'Reilly main client source
remotcli.def    -    Windows required link file
d_str_bn.c      -    O'Reilly source
in.txt          -    Test input file
remotsvr.rc     -    Windows file for GUI 
serverw.c       -    Windows server front-end (WinMain)
r_server.c      -    O'Reilly main server source
makefile        -    Microsoft C makefile (for nmake)
win.h           -    PC-DCE specfic definitions
util.c          -    PC-DCE specific
dialogs.dlg     -    GUI definitions (from Dialog Editor)
r_proc.c        -    O'Reilly included source
contx_rd.c      -    O'Reilly included source
dialogs.h       -    GUI definitions (from Dialog Editor)
r_file.idl      -    O'Reilly included IDL
remote_f.ico    -    PC-DCE included ICON file
remotsvr.def    -    Windows required link file


