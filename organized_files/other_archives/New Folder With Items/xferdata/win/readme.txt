
   (C) Copyright Gradient Technologies, Inc.. 1994.  All rights reserved.

   You have a royalty-free right to use, modify, reproduce and
   distribute this Sample Application in any manner you see useful,
   provided that you agree that Gradient has no warranty obligations or
   liability for any files that are modified.
                                                        4-15-94
                Transfer Data Sample Application for PC-DCE

        This sample application was ported with approval from "O'Reilly &
Associates, Inc." as part of an agreement with Gradient Technologies to
bring the sample programs detailed in the "Guide to Writing DCE Applications"
to the PC-DCE environment.  This and all the other samples available are
fully detailed within that publication.  There are intentionally no changes
in functionality with the port to windows, and with the Transfer Data Server
and both the Send and Receive Client applications here, a simple Windows
modeless dialog box is used to initiate and termiate the program.  All
output is logged to a scrollable box within the new window.

PC-DCE Server Specific Instructions:
        To detail the porting changes, a seperate module (serverw.c) was
created to isolate the majority of the Windows source, but other changes
to the original modules contain comments when needed.
        This server does not require use of the namespace, and therefore
needs only the local RPCD to register endpoints.  Start the server and after
it prompts with "Listening", it's ready to go.

PC-DCE Receive Client Specific Instructions:
        The "Source File Name" field defaults to a simple included
file (datafile), and the 2 other fields "Node Name" (optional if
you're testing locally), and "(local)Target File" match the command line
argument definitions that the base UNIX samples detail.  NOTE:  When you
receive the file, specify a simple name only for the "(local)Target File" field
as it puts the file in that client directory by default.  No drive/machine
qualifications are needed.   If you leave the "Node Name" field blank,
it defaults to the local machine.

PC-DCE Send Client Specific Instructions:
        The "Local File to Send" field defaults to a simple included
file (datafile), and the 2 other fields "Target Node Name" (optional if
you're testing locally), and "Target File Name" match the command line
argument definitions that the base UNIX samples detail.  NOTE:  When you
send the file, specify a simple name only for the "Target File Name" field
as it puts the file in the server directory by default.  No drive/machine
qualifications are needed.   If you leave the "Target Node Name" field blank,
it defaults to the local machine.

        This directory also builds both the local and remote versions of the
client as detailed in the book.
        This sample is provided "as is", and is intended to serve as
an example only.

readme.txt      -    This file
cli_send.c      -    O'Reilly Send Client main source
clialloc.c      -    O'Reilly main source
sclientw.c       -   Windows front-end for Send Client (WinMain)
d_str_bn.c      -    O'Reilly main source
in_pull.c       -    O'Reilly main source
ls_xferc.def    -    Windows required link file for local send
ls_xferc.rc     -    Windows file for GUI 
snd_flts.c      -    O'Reilly main source
s_xferc.def     -    Windows required link file
s_xferc.rc      -    Windows file for GUI 
binding.c       -    O'Reilly included source
chk_stat.h      -    O'Reilly included source
cli_rx.c        -    O'Reilly Receive client main source
rclientw.c      -    Windows Receive Client front-end (WinMain)
lr_xferc.def    -    Windows required link file
lr_xferc.exe    -    Local Receive executable
lr_xferc.rc     -    Windows file for GUI 
out_push.c      -    O'Reilly included source
pc_file.h       -    O'Reilly included source
pipe_sta.h      -    O'Reilly included source
r_xferc.def     -    Windows required link file
r_xferc.exe     -    Remote Receive executable
r_xferc.rc      -    Windows file for GUI 
datafile        -    sample data file for testing
dialogs.dlg     -    GUI definitions (from Dialog Editor)
dialogs.h       -    GUI definitions (from Dialog Editor)
makefile        -    Microsoft C makefile (for nmake)
rx_flts.c       -    O'Reilly included source
serverw.c       -    Windows front-end (WinMain)
t_server.c      -    O'Reilly included source
util.c          -    PC-DCE specific wrappers
win.h           -    PC-DCE specfic definitions
x_data.idl      -    O'Reilly included IDL
xfer_srv.def    -    Windows required Server link file
xfer_srv.exe    -    Final Windows Server executable
xfer_srv.rc     -    Windows file for GUI 
xferdata.ico    -    PC-DCE included ICON file
