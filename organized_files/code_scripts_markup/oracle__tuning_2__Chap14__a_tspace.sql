##  DBA Command Post - alter_tablespace.sql


alter    tablespace &tspace
add datafile '&file_spec' size &size_in_Mg M
/
alter database backup controlfile to '&tspace._control.bkp' reuse
/
	