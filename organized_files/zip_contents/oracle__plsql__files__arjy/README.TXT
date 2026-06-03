Arjy
by ArtForms, 312-262-8138

Arjy is an Oracle Forms application which helps developers analyze
(examine, modify and debug) record groups (RGs) in their applications. I
built Arjy initially to debug an Oracle Forms 4.0 application which relied
heavily on record groups with many columns and many rows. The Forms
debugger was of little use (it was, in fact, little improved over the
SQL*Forms debugger). The Oracle Forms 4.5 debugger is much more powerful
and I heartily recommend it. However, this debugger, based on the
Procedure Builder product, still does not give you any access to record
groups in your runtime environment.

In addition to providing access to record groups, Arjy also allows you to
examine and change the value of any bind variable in your form (GLOBAL
variables, SYSTEM variables, Block items and form parameters).

Arjy is made up of the following objects:

a. The Arjy screen: a form which you invoke from within your own
applications. From this screen, you issue commands to analyze your current
application.

b. The Arjy library: an Oracle Forms PL/SQL library which contains the
code used by you to invoke the Arjy screen, and by Arjy to satisfy your
debugging requests.  Note: Arjy Version 2 supports Oracle Forms 4.5 only.

2.	How to Install Arjy

If you are using Arjy for the first time, it is very easy to install. Just
follow these four steps:

Step 1. Set up the Arjy source code in the appropriate directory. Arjy
consists of the following files:

File Name      Description

arjy.pll       The Arjy library file

arjy.fmb, arjy.fmx
               The Arjy screen source code and executable

Copy these files to your directory. While the executables are supplied,
you may want to re-generate the Arjy form and compile all the elements in
the library if you encounter difficulties.

Step 2. Attach the Arjy library (arjy.pll) to any form from which you wish
to call Arjy.

Step 3. Provide a means by which you can call the Arjy form. The easiest
thing to do is create a function key trigger, such as Key-DupRec (F4),
which contains this single line:

arjy;

You can also place a call to Arjy in any PL/SQL block in your form, at the
beginning of a procedure, within a trigger, or even in a PL/SQL library
object, as long as the Arjy library is attached to that library.

Step 4. Regenerate your form(s) and you are ready to go. When your form is
up and running, simply press the appropriate function key and Arjy will
appear. Now you just have to know how to use Arjy.

3.	For more information

Print or view the contents of userguid.doc.
