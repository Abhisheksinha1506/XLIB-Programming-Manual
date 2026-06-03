@echo off
echo dbCompare 1.10  (C) Copyright AZ Databases, Inc. 1996 
rem  Authors:      Katrin Zanevsky, Andrew Zanevsky
rem  Contact Info: AZ Databases, Inc.
rem                tel. 708-609-8783, fax 847-419-0190
rem                e-mail 71232.3446@compuserve.com
rem  Release Date: version 1.10 - July 1996
if "%1%"=="" goto instr
if "%2%"=="" goto instr
if "%3%"=="" goto instr
set srvr1=/S %3
if "%4%"=="" goto instr
set srvr2=/S %4
if "%5%"=="" goto instr
set pswd1=/P 
if "%5%"=="-" goto pswd1set
set pswd1=
if "%5%"=="?" goto pswd1set
set pswd1=/P %5
:pswd1set
if "%5%"=="" goto instr
set pswd2=/P 
if "%6%"=="-" goto pswd2set
set pswd2=
if "%6%"=="?" goto pswd2set
set pswd2=/P %6
:pswd2set
set OpenNote=N
if "%7%"=="-n" goto noteset
if "%8%"=="-n" goto noteset
if "%9%"=="-n" goto noteset
set OpenNote=Y
:noteset
set ChkCode=N
if "%7%"=="-s" goto codeset
if "%8%"=="-s" goto codeset
if "%9%"=="-s" goto codeset
set ChkCode=Y
:codeset
if "%7%"=="" goto filenot7
if "%7%"=="-n" goto filenot7
if "%7%"=="-s" goto filenot7
set OutFile=%7
:filenot7
if "%8%"=="" goto filenot8
if "%8%"=="-n" goto filenot8
if "%8%"=="-s" goto filenot8
set OutFile=%8
:filenot8
if "%9%"=="" goto filenot9
if "%9%"=="-n" goto filenot9
if "%9%"=="-s" goto filenot9
set OutFile=%9
:filenot9
rem Modify the following line if other users have all the necessary 
rem priviliges and you don't want to use sa account for dbcompare.
set username=sa
set worktab1=N
set worktab2=N
rem Ping to ISQL and BCP
isql /? >nul
if errorlevel 2 goto NOISQL
goto ISQLOK
:NOISQL
echo ISQL utility not found or not in the PATH. Cannot execute.
goto done
:ISQLOK
bcp /? >nul
if errorlevel 2 goto NOBCP
goto BCPOK
:NOBCP
echo BCP utility not found or not in the PATH. Cannot execute.
goto done
:BCPOK
echo Reading schema of %3.%1
if not "%pswd1%"=="" goto cont2
echo Connecting to SQL Server %3
:cont2
set worktab1=Y
isql /U %username% /n /d %1 %pswd1% %srvr1% /i dbcompcr.SQL /o dbcomp.out
if not errorlevel 1 goto noerr1
type dbcomp.out
goto done
:noerr1
if not "%pswd1%"=="" goto cont3
echo Connecting to SQL Server %3
:cont3
bcp tempdb..dbcomp_obj2 out dbcomp1.bcp /c /U %username% %pswd1% %srvr1% /o dbcomp.out
if not errorlevel 1 goto noerr2
type dbcomp.out
goto done
:noerr2
if not "%pswd1%"=="" goto cont4
echo Connecting to SQL Server %3
:cont4
bcp tempdb..dbcomp_col2 out dbcomp2.bcp /c /U %username% %pswd1% %srvr1% /o dbcomp.out
if not errorlevel 1 goto noerr3
type dbcomp.out
goto done
:noerr3
if not "%pswd1%"=="" goto cont5
echo Connecting to SQL Server %3
:cont5
bcp tempdb..dbcomp_ind2 out dbcomp3.bcp /c /U %username% %pswd1% %srvr1% /o dbcomp.out
if not errorlevel 1 goto noerr4
type dbcomp.out
goto done
:noerr4
if not "%pswd1%"=="" goto cont5a
echo Connecting to SQL Server %3
:cont5a
bcp tempdb..dbcomp_key2 out dbcomp4.bcp /c /U %username% %pswd1% %srvr1% /o dbcomp.out
if not errorlevel 1 goto noerr4a
type dbcomp.out
goto done
:noerr4a
if "%ChkCode%"=="N" goto noerr4b
if not "%pswd1%"=="" goto cont5b
echo Connecting to SQL Server %3
:cont5b
bcp %1..syscomments out dbcomp5.bcp /c /t ~`^/t /r ~`^/n /U %username% %pswd1% %srvr1% /o dbcomp.out
if not errorlevel 1 goto noerr4b
type dbcomp.out
goto done
:noerr4b
if not "%pswd1%"=="" goto cont6
echo Connecting to SQL Server %3
:cont6
isql /U %username% /n %pswd1% %srvr1% /i dbcompdr.SQL /o dbcomp.out
if not errorlevel 1 goto noerr5
type dbcomp.out
goto done
:noerr5
set worktab1=N
echo Reading schema of %4.%2
if not "%pswd2%"=="" goto cont7
echo Connecting to SQL Server %4
:cont7
set worktab2=Y
isql /U %username% /n /d %2 %pswd2% %srvr2% /i dbcompcr.SQL /o dbcomp.out
if not errorlevel 1 goto noerr6
type dbcomp.out
goto done
:noerr6
if not "%pswd2%"=="" goto cont8
echo Connecting to SQL Server %4
:cont8
isql /U %username% /n %pswd2% %srvr2% /i dbcompd1.SQL /o dbcomp.out
if not errorlevel 1 goto noerr7
type dbcomp.out
goto done
:noerr7
if not "%pswd2%"=="" goto cont9
echo Connecting to SQL Server %4
:cont9
bcp tempdb..dbcomp_obj1 in dbcomp1.bcp /c /U %username% %pswd2% %srvr2% /o dbcomp.out
if not errorlevel 1 goto noerr8
type dbcomp.out
goto done
:noerr8
if not "%pswd2%"=="" goto cont10
echo Connecting to SQL Server %4
:cont10
bcp tempdb..dbcomp_col1 in dbcomp2.bcp /c /U %username% %pswd2% %srvr2% /o dbcomp.out
if not errorlevel 1 goto noerr9
type dbcomp.out
goto done
:noerr9
if not "%pswd2%"=="" goto cont11
echo Connecting to SQL Server %4
:cont11
bcp tempdb..dbcomp_ind1 in dbcomp3.bcp /c /U %username% %pswd2% %srvr2% /o dbcomp.out
if not errorlevel 1 goto noerr10
type dbcomp.out
goto done
:noerr10
if not "%pswd2%"=="" goto cont11a
echo Connecting to SQL Server %4
:cont11a
bcp tempdb..dbcomp_key1 in dbcomp4.bcp /c /U %username% %pswd2% %srvr2% /o dbcomp.out
if not errorlevel 1 goto noerr10a
type dbcomp.out
goto done
:noerr10a
if "%ChkCode%"=="N" goto noerr10b
if not "%pswd2%"=="" goto cont12
echo Connecting to SQL Server %4
:cont12
bcp tempdb..dbcomp_com1 in dbcomp5.bcp /c /t ~`^/t /r ~`^/n /U %username% %pswd2% %srvr2% /o dbcomp.out
if not errorlevel 1 goto noerr10b
type dbcomp.out
goto done
:noerr10b
echo Comparing schemas, producing reports
if not "%pswd2%"=="" goto cont12a
echo Connecting to SQL Server %4
:cont12a
if not exist dbcompar.rpt goto cont16
del dbcompar.rpt
:cont16
echo ************************************************************** >dbcompar.rpt
echo *** dbCompare 1.10  (C) Copyright  AZ Databases, Inc. 1996 *** >>dbcompar.rpt
echo ************************************************************** >>dbcompar.rpt
echo Comparing %3.%1 (1st db) to %4.%2 (2nd db) >>dbcompar.rpt
isql /U %username% /n /d %2 /w 500 %pswd2% %srvr2% /i dbcomprp.SQL >>dbcompar.rpt
if not errorlevel 1 goto noerr11
echo ******************************** >dbcomp2.out
echo Database schema is NOT identical >>dbcomp2.out
echo ******************************** >>dbcomp2.out
goto cont15
:noerr11
echo ******************************** >dbcomp2.out
echo Database schema is identical     >>dbcomp2.out
echo ******************************** >>dbcomp2.out
:cont15
if not "%pswd2%"=="" goto cont14
echo Connecting to SQL Server %4
:cont14
set worktab2=N
isql /U %username% /n %pswd2% %srvr2% /i dbcompdr.SQL /o dbcomp.out
if not errorlevel 1 goto noerr12
set worktab2=Y
type dbcomp.out
:noerr12
type dbcomp2.out
if "%OutFile%"=="" goto NoFile
echo Saving dbCompare report in file %OutFile%
copy dbcompar.rpt %OutFile%
:NoFile
if "%OpenNote%"=="Y" goto openfile
goto done
:openfile
start notepad dbcompar.rpt
goto done
:instr
echo Usage: dbcompar db1 db2 srvr1 srvr2 pswd1 pswd2 [-n] [-s] [FILE]
echo pswd1 and pswd2 may be actual sa passwords or one of the following:
echo    - (dash) indicates that sa password is null,
echo    ? (question mark) causes dbCompare to prompt for sa password
echo      every time it needs to connect to the server.
echo -n suppresses opening report file in Notepad,
echo -s suppresses objects source code comparison (syscomments).
echo FILE specifies output file name. Default - dbcompar.rpt.
goto noerr99
:done
if not exist dbcomp1.bcp goto cont17
del dbcomp1.bcp
:cont17
if not exist dbcomp2.bcp goto cont18
del dbcomp2.bcp
:cont18
if not exist dbcomp3.bcp goto cont18a
del dbcomp3.bcp
:cont18a
if not exist dbcomp4.bcp goto cont19
del dbcomp4.bcp
:cont19
if not exist dbcomp5.bcp goto cont19a
del dbcomp5.bcp
:cont19a
if not exist dbcomp.out goto cont20
del dbcomp.out
:cont20
if not exist dbcomp2.out goto cont21
del dbcomp2.out
:cont21
if "%worktab1%"=="N" goto cont22
echo Connecting to SQL Server %3
isql /U %username% /n %pswd1% %srvr1% /i dbcompdr.SQL /o dbcomp.out
if not errorlevel 1 goto cont22
echo Working tables could not be dropped on server %3
type dbcomp.out
:cont22
if "%worktab2%"=="N" goto noerr99
echo Connecting to SQL Server %4
isql /U %username% /n %pswd2% %srvr2% /i dbcompdr.SQL /o dbcomp.out
if not errorlevel 1 goto noerr99
echo Working tables could not be dropped on server %4
type dbcomp.out
:noerr99
set srvr1=
set srvr2=
set pswd1=
set pswd2=
set username=
set worktab1=
set worktab2=
set OpenNote=
set ChkCode=
set OutFile=
