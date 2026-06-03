SET VERIFY OFF

ACCEPT s_delete_confirm PROMPT 'Delete project hours data (Y/N)?'

SET HEADING OFF
SET PAGESIZE 0
SET FEEDBACK OFF
SELECT 'You must answer with a Y or N.'
  FROM DUAL
 WHERE '&&s_delete_confirm' NOT IN ('Y','N')
    OR '&&s_delete_confirm' IS NULL;
SET FEEDBACK ON
SET PAGESIZE 1
SET HEADING ON

DELETE 
  FROM project_hours
 WHERE UPPER('&&s_delete_confirm') = 'Y';
