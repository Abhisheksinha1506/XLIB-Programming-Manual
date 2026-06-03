## SQL statement to query an tnternal Oracle table of all
## "undocumented" INIT.ORA parameters.

SELECT ksppinm 
FROM   x$ksppi
WHERE  substr(ksppinm, 1, 1) = ‘_’;
