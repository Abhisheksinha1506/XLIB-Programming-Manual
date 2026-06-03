
   (C) Copyright Gradient Technologies, Inc.. 1994.  All rights reserved.

   You have a royalty-free right to use, modify, reproduce and
   distribute this Sample Application in any manner you see useful,
   provided that you agree that Gradient has no warranty obligations or
   liability for any files that are modified.
                                                        4-15-94
                Inventory Sample Application for PC-DCE

        This sample application was ported with approval from "O'Reilly &
Associates, Inc." as part of an agreement with Gradient Technologies to
bring the sample programs detailed in the "Guide to Writing DCE Applications"
to the PC-DCE environment.  This and all the other samples available are
fully detailed within that publication.  There are intentionally no changes
in functionality with the port to windows, and with the Inventory Server
application here, a simple Windows modeless dialog box is used to initiate
and termiate the program.  All output is logged to a scrollable box within
the new window.  The Inventory Client application here, the Microsoft QuickWin
Libraries were used to show how true stdio source taken right from the UNIX
environment can be compiled and linked, with only minor changes, to produce
a working application within Windows.  There is no windows front-end source
added to this module, only a few minor PC-DCE changes were made.  Because
of the menu structure used with this application, large chages would have
been required to fit into a standard Windows interface, masking the intention
of demonstrating the base DCE functionality.
        To detail the porting changes, a seperate module (serverw.c) was
created to isolate the majority of the Windows source, but other changes
to the original modules contain comments when needed.

PC-DCE Server Specific Instructions:
        To detail the porting changes, a seperate module (serverw.c) was
created to isolate the majority of the Windows source, but other changes
to the original modules contain comments when needed.
        The server exports to the CDS, so you need to DCE_LOGIN, then start
the local RPCD and the CDSCLERK.  The user is offered the option to select
the specific protocol sequence to register with(ncacn_ip_tcp - connection
based, and ncadg_ip_udp - datagram), or both protocol sequences by default.
When the server comes up it lists the available part numbers in the
inventory database.

PC-DCE Client Specific Instructions:
        The client is split into two subdirectories to match the original
offering from the O'Reilly source.  There is an "explicit" and "implicit"
directory for each of those client implementations.
        When running this client, it uses a simple Window for display, and
the program behavior will emulate that of a text based program.  It will
work as it would when built on any other DCE platform.  This client offers
both an explicit and implicit binding method as specified in the IDL "acf" file.
        This sample is provided "as is", and is intended to serve as
an example only.

Server modules:
invensrv.rc     -    Windows file for GUI 
serverw.c       -    Windows front-end (WinMain)
i_server.c      -    O'Reilly main source
invensrv.exe    -    Windows Server executable
makefile        -    Microsoft C makefile (for nmake)
win.h           -    PC-DCE specfic definitions
util.c          -    PC-DCE specific
dialogs.dlg     -    GUI definitions (from Dialog Editor)
dialogs.h       -    GUI definitions (from Dialog Editor)
invensrv.ico    -    PC-DCE included ICON file
invensrv.def    -    Windows required link file
i_proc.c        -    O'Reilly source
imp_inv.c       -    O'Reilly source
inven.idl       -    O'Reilly IDL file

Explicit Binding Client
chk_stat.h      -    Error handling include file
do_i_bin.c      -    O'Reilly import source
do_int_b.c      -    O'Reilly source
exp_icli.c      -    Explicit Client source 
exp_icli.def    -    Windows required linker file
exp_icli.exe    -    Windows Explicit Client executable
exp_icli.ico    -    New WIndows icon
exp_icli.rc     -    New Windows Resource file
inven.acf       -    O'Reilly acf file for the IDL
inven.idl       -    O'Reilly IDL file
makefile        -    Microsoft C makefile (for nmake) 

Implicit Binding Client Files:
chk_stat.h      -    Error handling include file
do_i_bin.c      -    O'Reilly import source
do_int_b.c      -    O'Reilly source
imp_icli.c      -    O'Reilly main source
imp_icli.def    -    Windows required linker file
imp_icli.exe    -    Windows Implicit Client executable
imp_icli.ico    -    New WIndows icon
imp_icli.rc     -    New Windows Resource file
inven.acf       -    O'Reilly acf file for the IDL
inven.idl       -    O'Reilly IDL file
makefile        -    Microsoft C makefile (for nmake) 

