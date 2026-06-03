dbCompare 1.10
(C) Copyright AZ Databases, Inc. 1996 
Authors:      Katrin Zanevsky, Andrew Zanevsky
Contact Info: AZ Databases, Inc.
              tel. 708-609-8783, fax 847-419-0190
              e-mail 71232.3446@compuserve.com
Release Date: version 1.00 - June 1996
              version 1.10 - July 1996


DESCRIPTION
dbCompare is a command-line utility that compares database
schema of two databases on the same or different servers.

SYSTEM REQUIREMENTS
- Windows NT (dbCompare will apparently work under Windows 
  95 and 3.1x, but we don't guarantee full compatibility),
- SQL Server 6.X on both compared servers
  (also see note below about SQL Server 4.2x),
- disk space to store files with database schema description
  (typically does not exceed 1 MB for databases with several 
  hundred objects),
- free database space in tempdb database of compared servers
  (typically does not exceed 2 MB for databases with several 
  hundred objects),
- ISQL and BCP client utilities located in a directory that
  is visible in the PATH,
- Notepad progran is used by default to display dbCompare
  report. It should be located in a directory that is 
  visible in the PATH. It's possible to suppress Notepad
  usage (flag -n on the dbCompare command line) and save 
  results in a file (see USAGE section).


INSTALLATION
No special installation is required. Simply copy this whole 
directory to a SQL Server or client machine. Run the tool
from that directory.

SPECIAL NOTE FOR SQL SERVER 4.2X USERS
It may be possible to use the tool with SQL Server 4.2x. 
Several modifications are necessary. dbCompare cannot use 
database tempdb on SQL Server 4.2x. Another database found 
on both compared servers (it may be the compared database
itself) should be substituted instead. Substitution should 
be made in every .SQL and .CMD file of dbCompare utility. 
Simply replace every occurrence of string "tempdb" with the 
name of the chosen database. Working tables will be 
created in the substituted database. When dbCompare 
completes it's work it drops all working tables. In case 
of an abnormal execution working tables may remain in the 
database and may need to be cleaned out manually. Another 
way to clean them is to re-execute dbCompare and make sure 
that it finishes.

USAGE
Make the directory where you copied dbCompare file current. 
Then execute from the command prompt:

dbcompar db1 db2 srvr1 srvr2 pswd1 pswd2 [-n] [-s] [FILE]
pswd1 and pswd2 should be either sa passwords or one of the 
following two special characters:
   - (dash) indicates that corresponding sa password is null,
   ? (question mark) causes dbCompare to prompt for sa 
     password every time it needs to connect to the 
     corresponding server (about a dozen times per 
     execution).
-n suppresses opening report file in Notepad. By default
   generated report is brought up in Notepad.
-s suppresses objects source code comparison (syscomments
   table). You may want to utilize this option if full
   comparison takes too long and you know that objects
   should be the same, or are not interested in it for
   some other reason.
FILE specifies output file name. Default - dbcompar.rpt.

The first six parameters are mandatory, and the last three
are optional (you may use them in any combination or not at 
all).

Database comparison report is stored in file dbcompar.rpt
and may optionally be copied into another file. The default
file dbcompar.rpt is kept in the same directory and 
overwritten every time dbCompare is executed. If you want 
to preserve the output, be sure to use the FILE parameter.

It matters which server/database you specify first on the 
command line, because most of the work is done in the
second one. If you want to minimize impact of dbCompare
on one of the two compared servers, specify it first.

REPORT
dbCompare report includes the following sections:
- Objects from the 1st db that do not exist in the 2nd db
- Objects from the 2nd db that do not exist in the 1st db
- Objects that have differently named or missing triggers
- Columns/parameters of an object from the 1st db that do 
  not exist in the 2nd db
- Columns/parameters of an object from the 2nd db that do 
  not exist in the 1st db
- Objects with different order of columns/parameters
- Objects with different columns/parameters attributes
- Indexes from the 1st db that do not exist in the 2nd db
- Indexes from the 2nd db that do not exist in the 1st db
- Indexes with different index keys or order of key columns
- Indexes with different types
- Indexes with different indid values in sysindexes table
- Objects with different source code
- Total differences encountered 

LICENSE AGREEMENT, REGISTRATION, AND SUPPORT
Please see file LICENSE.TXT for information about software 
license, registration, and support. We encourage you to 
register your shareware product to receive future upgrades.
