--Ask the user what report to print
PROMPT 
PROMPT A - List users
PROMPT B - List users and table privileges
PROMPT C - List users and system privileges
PROMPT                                            
ACCEPT s_report_choice PROMPT 'Enter your choice (A,B,C) >'

--DECODE the user's input.
SET TERMOUT OFF
COLUMN user_choice NOPRINT NEW_VALUE s_next_script
SELECT DECODE (UPPER('&s_report_choice'),
               'A','USER_SECURITY_1.SQL',
               'B','USER_SECURITY_2.SQL',
               'C','USER_SECURITY_3.SQL',
               'USER_SECURITY_4.SQL') user_choice
  FROM DUAL;
SET TERMOUT ON 

--Execute the appropriate report
@@&s_next_script

