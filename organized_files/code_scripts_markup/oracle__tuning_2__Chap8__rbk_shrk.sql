SELECT name, extents, waits, shrinks, extends, hwmsize,
FROM   v$rollstat S,
       v$rollname R
WHERE  S.usn = R.usn
