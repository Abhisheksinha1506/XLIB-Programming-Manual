
   (C) Copyright Gradient Technologies, Inc.. 1994.  All rights reserved.

   You have a royalty-free right to use, modify, reproduce and
   distribute this Sample Application in any manner you see useful,
   provided that you agree that Gradient has no warranty obligations or
   liability for any files that are modified.
                                                        4-15-94
                Inventory Sample Client Application for PC-DCE

        This sample application was ported with approval from "O'Reilly &
Associates, Inc." as part of an agreement with Gradient Technologies to
bring the sample programs detailed in the "Guide to Writing DCE Applications"
to the PC-DCE environment.  This and all the other samples available are
fully detailed within that publication.  There are intentionally no changes
in functionality with the port to windows, and with the Inventory Client
application here, the Microsoft QuickWin Libraries were used to show how
true stdio source taken right from the UNIX environment can be compiled and
linked, with only minor changes, to produce a working application within
Windows.  There is no windows front-end source added to this module, only
a few minor PC-DCE changes were made.  Because of the menu structure used
with this application, large chages would have been required to fit into
a standard Windows interface, masking the intention of demonstrating the
base DCE functionality.

Note:
        When running this client, it uses a simple Window for display, and
the program behavior will emulate that of a text based program.  It will
work as it would when built on any other DCE platform.  This application
uses the explicit binding method as specified in the IDL "acf" file.
        This sample is provided "as is", and is intended to serve as
an example only.



readme.txt      -    This file
chk_stat.h      -    Error handling include file
do_i_bin.c      -    O'Reilly import source
do_int_b.c      -    O'Reilly source
exp_icli.c      -    O'Reilly main source
exp_icli.def    -    Windows required linker file
exp_icli.exe    -    New executable
exp_icli.ico    -    New WIndows icon
exp_icli.rc     -    New Windows Resource file
inven.acf       -    O'Reilly acf file for the IDL
inven.idl       -    O'Reilly IDL file
makefile        -    Microsoft C makefile (for nmake) 

