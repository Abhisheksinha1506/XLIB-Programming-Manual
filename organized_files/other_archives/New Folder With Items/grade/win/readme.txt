
   (C) Copyright Gradient Technologies, Inc.. 1994.  All rights reserved.

   You have a royalty-free right to use, modify, reproduce and
   distribute this Sample Application in any manner you see useful,
   provided that you agree that Gradient has no warranty obligations or
   liability for any files that are modified.
                                                        4-15-94
                Grade Sample Application for PC-DCE

        This sample application was ported with approval from "O'Reilly &
Associates, Inc." as part of an agreement with Gradient Technologies to
bring the sample programs detailed in the "Guide to Writing DCE Applications"
to the PC-DCE environment.  This and all the other samples available are
fully detailed within that publication.  There are intentionally no changes
in functionality with the port to windows, and with the Grade Server
application here, a simple Windows modeless dialog box is used to initiate
and termiate the program.  All output is logged to a scrollable box within
the new window.
Note:
        When running this application, you'll need to read the complete
administration details outlined in the PC-DCE RunTime Guide, or refer to
the appropriate chapter in the O'Reilly Guide.

PC-DCE Client Specific Instuctions:
        Walk through the administration section of the Runtime Guide
for establishing the needed registry entries to run this application
(that can be done on the PC if needed).  The only entry that must be done
on the PC, (if you're going to run the Server), is the rgy_edit command
to create a local keytab entry:
     rgy_edit ktadd -p grade_server_1 -pw -dce- -f \tmp\gradetab
This is important as the server expects to find the keytab in
that directory location. (note the name change because of DOS limitations)
        The client allows you to change the name of the student, but
the application will only allow you to look at all students grades
when you login as "teacher_1".   When you login as "student_1", you
can only view the grade for "student_1".  The other student names
include:
        Ruth
        Howard
        Peter
        Fran

PC-DCE Server Specific Instructions:
        To detail the porting changes, a seperate module (serverw.c) was
created to isolate the majority of the Windows source, but other changes
to the original modules contain comments when needed.
        Now start up the local RPCD and CDSClerk.  Bring up this
application and press "Start".  The program will register its interface,
and then establish it's own identity based on the registry configuration
detailed above, and in the PC-DCE Runtime Guide.  When complete it reports,
"Server ready".
        This sample is provided "as is", and is intended to
serve as an example only.

readme.txt      -    This file
gradecli.exe    -    The Windows client executable
gradesvr.exe    -    The Windows server executable
gradecli.rc     -    Windows file for GUI 
clientw.c       -    Windows front-end (WinMain)
client.c        -    O'Reilly main source
makefile        -    Microsoft C makefile (for nmake)
win.h           -    PC-DCE specfic definitions
util.c          -    PC-DCE specific
dialogs.dlg     -    GUI definitions (from Dialog Editor)
dialogs.h       -    GUI definitions (from Dialog Editor)
gpa.idl         -    O'Reilly included IDL
grade.ico       -    PC-DCE included ICON file
gradecli.def    -    Windows required link file
chk_stat.h      -    O'Reilly included source
gradesvr.rc     -    Windows file for GUI 
serverw.c       -    Windows front-end (WinMain)
server.c        -    O'Reilly main source
gpa_mgr.c       -    O'Reilly included source
gradesvr.def    -    Windows required link file

