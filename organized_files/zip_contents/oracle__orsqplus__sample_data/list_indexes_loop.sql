COLUMN index_name FORMAT A30 
COLUMN column_name FORMAT A30
BREAK ON index_name NODUPLICATES

SELECT index_name, column_name
  FROM user_ind_columns
 WHERE table_name = UPPER('&1');

--Ask the user if they want to do this again.
PROMPT
ACCEPT s_next_table PROMPT 'Next table >'

--Execute either list_indexes_loop.sql or empty.sql, 
--depending on the user's response.
COLUMN next_script NOPRINT NEW_VALUE s_next_script
SET TERMOUT OFF
SELECT DECODE ('&&s_next_table',
               '','empty.sql',
               'list_indexes_loop ' || UPPER('&&s_next_table')) next_script
  FROM dual;
SET TERMOUT ON 

@&&s_next_script
