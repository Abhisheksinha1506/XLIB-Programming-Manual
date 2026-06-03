doc

    Name:    mtsrunng.sql

    Author:  Mark Gurry

    This script shows how Multi-Threaded Server shared server processes
    are currently running.

#

SELECT COUNT(*) "MTS Shared Servers"
   FROM V$SHARED_SERVERS
 WHERE status != ‘QUIT’;