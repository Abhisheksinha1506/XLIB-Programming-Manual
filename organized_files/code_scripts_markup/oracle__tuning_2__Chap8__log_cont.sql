SELECT name, gets, misses, immediate_gets, immediate_misses
FROM   v$latch
WHERE  name in ('redo allocation', 'redo copy')  
