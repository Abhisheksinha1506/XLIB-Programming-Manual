$!
$! This is file MAKEFILE.COM to build the
$! PHNBK example application.
$!
$!
$! Enable the universal IDL command interface
$  idl		:= $sys$system:dce$idl.exe
$
$! Compile the interface definition
$! -keep all is used to keep the IDL output for training purposes
$ idl PHNBK.IDL -keep all -trace all -trace log_manager
$
$! Compile the client application files
$ cc CLIENT.C
$
$! Link the client application
$ link /exe=phnbk.exe client, phnbk_cstub, sys$input:/options
	sys$share:dce$lib_shr/share
        sys$share:vaxc2decc.exe/share
$ write sys$output "PHNBK.EXE done."
$
$! Compile the server application files
$ cc server.c, manager.c
$
$! Link the server application
$ link/exe=phnbkd.exe server, manager, phnbk_sstub, sys$input:/options
	sys$share:dce$lib_shr/share
        sys$share:vaxc2decc.exe/share
$ write sys$output "PHNBKD.EXE done."
