--DESCRIPTION
--Print a listing of users in the database.

SET FEEDBACK OFF
SET PAGESIZE 20
SET LINESIZE 77
SET HEADING ON

--Specify the column format.
COLUMN username FORMAT A12 HEADING 'User'

--Setup the page title. 
TTITLE LEFT 'User Listing' RIGHT 'Page ' FORMAT 999 SQL.PNO SKIP 2

--Run the report
SELECT username 
  FROM dba_users
ORDER BY username;

