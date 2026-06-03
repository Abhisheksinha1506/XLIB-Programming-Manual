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

--Step 1: Recreate the sample database tables.
@@bld_tab

--Step 2: Populate the sample database tables w/data.
@@bld_ins

