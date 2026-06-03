## Compressed database export of a very LARGE database
## ie: "compressed" dump file cannot fit on a single disk
## partition.


#! /bin/sh

/bin/rm /dsk1/exp.pipe
/bin/rm /dsk1/disk.pipeaa /dsk1/disk.pipeab /dsk1/disk.pipeac

/bin/mknod /dsk1/exp.pipe p
/bin/mknod /dsk1/disk.pipeaa p
/bin/mknod /dsk1/disk.pipeab p
/bin/mknod /dsk1/disk.pipeac p

cat /dsk9/exp.pipe | compress | spilt -b 2000 /dsk1/disk.pipe &
cat /dsk1/disk.pipeaa > /dsk1/exp_aa.dmp.Z &
cat /dsk1/disk.pipeab > /dsk2/exp_ab.dmp.Z &
cat /dsk1/disk.pipeac > /dsk3/exp_ac.dmp.Z &
	
exp / file=/dsk9/exp.pipe buffer=1024000 2>& exp.log 

	