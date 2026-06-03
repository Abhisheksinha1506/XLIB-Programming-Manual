##  DBA Command Post - DBA_Maint.sql



alter database backup controlfile to 'cntrl_backup.&day' reuse;

alter database backup controlfile to TRACE noresetlogs;

alter system check datafiles;

alter system switch logfile;



alter system flush shared_pool;

execute PER.special_package.LoadMe;
execute dbms_shared_pool.keep ('PER.special_package);
execute FIN.special_package.LoadMe;
execute dbms_shared_pool.keep ('FIN.special_package);
	