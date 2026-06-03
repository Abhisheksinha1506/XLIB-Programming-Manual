Doc

    Name:  sgastat.sql

    Author Mark Gurry

    This script shows a full breakdown of the SGA. 

#


ttitle ' SGA Storage Breakdown '

SELECT *
  FROM v$sgastat;