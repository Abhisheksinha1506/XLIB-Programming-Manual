## Examples of how to exploiting SLQ "aliases"


SELECT 'A', 'B', E.* FROM EMP E


SELECT 'A', 'B', *   FROM EMP


INSERT INTO EMP_AUDIT
SELECT USER, SYSDATE, A.*
FROM   EMP A
WHERE  EMP_NO = 123456;
