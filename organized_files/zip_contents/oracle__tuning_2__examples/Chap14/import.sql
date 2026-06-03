##  UNIX - Compressed database Import


#! /bin/sh

/bin/rm /dsk1/usr1.pipe
/bin/mknod /dsk1/usr1.pipe  p
zcat /dsk9/usr1.dmp.Z > /dsk1/usr1.pipe &
imp usr1/pwd file=/dsk1/usr1.pipe buffer=1024000 ...... 2>&usr1.log
