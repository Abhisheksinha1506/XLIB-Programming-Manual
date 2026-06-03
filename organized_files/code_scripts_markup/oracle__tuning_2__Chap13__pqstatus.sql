doc

    Name:    pqstatus.sql

    Author:  Mark Gurry

    The following query shows the status of the parallel query servers.

#

SELECT statistic, value 
    FROM v$pq_sysstat
/
