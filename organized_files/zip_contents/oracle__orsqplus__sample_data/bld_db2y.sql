--Turn termout on because we come into this
--script with it off.
set termout on

--
--This script file is called from bld_db1y if the
--user says that he wants to delete the sample data
--before reloading it.
--

--Set the flag so that bld_db1y knows that
--this branch was taken.
define bld_db2_flag = 'y'

--Step 1: Drop existing tables.
PROMPT
PROMPT Dropping the sample tables...
DROP TABLE project_hours cascade constraints;
DROP TABLE project cascade constraints;
DROP TABLE employee cascade constraints;
DROP SYNONYM all_tables;
DROP SYNONYM all_indexes;
DROP SYNONYM all_constraints;

--Step 2: Recreate the sample database tables.
@@bld_tab

--Step 3: Populate the sample database tables w/data.
@@bld_ins

--Let the calling script know that we were successful.
define bld_db2_flag = 'Y'

