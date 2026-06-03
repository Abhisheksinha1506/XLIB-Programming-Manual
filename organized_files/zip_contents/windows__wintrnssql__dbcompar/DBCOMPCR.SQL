/*********************************************************/
/* dbCompare 1.10  (C) Copyright AZ Databases, Inc. 1996 */
/* Authors:      Katrin Zanevsky, Andrew Zanevsky        */
/* Contact Info: AZ Databases, Inc.                      */
/*********************************************************/
set nocount on  
if object_id( 'tempdb..dbcomp_obj2') is not null
    drop table tempdb..dbcomp_obj2
if object_id( 'tempdb..dbcomp_col2') is not null
    drop table tempdb..dbcomp_col2
if object_id( 'tempdb..dbcomp_ind2') is not null
    drop table tempdb..dbcomp_ind2
if object_id( 'tempdb..dbcomp_key2') is not null
    drop table tempdb..dbcomp_key2
go
create table tempdb..dbcomp_obj2 (
          obj_name        varchar(94),
          obj_id          int,
          obj_owner       varchar(30),
          deltrig_sp_name varchar(30),
          instrig_sp_name varchar(30),
          updtrig_sp_name varchar(30)
 )
go
create table tempdb..dbcomp_col2 (
          obj_id          int,
          col_id          tinyint,
          col_name        varchar(30),
          col_status      tinyint,
          col_type        tinyint,
          col_length      tinyint,
          col_prec        tinyint null,
          col_scale       tinyint null 
 )
go
create table tempdb..dbcomp_ind2 (
          obj_id          int,
          ind_name        varchar(92) null,
          ind_id          smallint,
          ind_status      smallint,
          keycnt          smallint
 )
go
create table tempdb..dbcomp_key2 (
          obj_id          int,
          ind_id          smallint,
          key_id          tinyint,
          col_name        varchar(30) null
 )
go
create table #obj_types ( type_code char(2), type_name varchar(99) )
insert #obj_types values ( 'C',  'CHECK constraint' )
insert #obj_types values ( 'D',  'Default or DEFAULT constraint' )
insert #obj_types values ( 'F',  'FOREIGN KEY constraint' )                       
insert #obj_types values ( 'K',  'PRIMARY KEY or UNIQUE constraint' )
insert #obj_types values ( 'L',  'Log' )
insert #obj_types values ( 'P',  'Stored procedure' )
insert #obj_types values ( 'R',  'Rule' )
insert #obj_types values ( 'RF', 'Stored procedure for replication' )
insert #obj_types values ( 'S',  'System table' )
insert #obj_types values ( 'TR', 'Trigger' )
insert #obj_types values ( 'U',  'User table' )
insert #obj_types values ( 'V',  'View' )
insert #obj_types values ( 'X',  'Extended stored procedure' )

insert tempdb..dbcomp_obj2
select 
   isnull( t.type_name, 'Unknown object' ) + ' ' + user_name (uid) + '.' + name,
   id,
   user_name (uid),
   isnull(object_name (deltrig),'-'),
   isnull(object_name (instrig),'-'),
   isnull(object_name (updtrig),'-')
from sysobjects, #obj_types t
where type *= t.type_code

declare @key smallint
select @key = max( keycnt ) from sysindexes
while @key > 0 begin
	insert tempdb..dbcomp_key2 
	select 	id,
		indid,
		@key,
		index_col( object_name( id ), indid, @key )
	from sysindexes
	where 	keycnt >= @key
	and	index_col( object_name( id ), indid, @key ) is not null
	select @key = @key - 1
end

insert tempdb..dbcomp_col2 
select    id ,             
          colid,
          name,
          status & 200,
          type,
          length,
          null,
          null
from syscolumns

insert tempdb..dbcomp_ind2
select a.id,
       b.obj_owner + '.' + object_name( a.id ) + '.' + a.name,
       a.indid,
       a.status & 6231,
       a.keycnt
from sysindexes a,
     tempdb..dbcomp_obj2 b
where a.id = b.obj_id
go
use tempdb
go
create unique clustered index dbcomp_obj2_01 on dbcomp_obj2 ( obj_name )
go
create unique clustered index dbcomp_col2_01 on dbcomp_col2 ( obj_id, col_name )
go
create unique clustered index dbcomp_ind2_01 on dbcomp_ind2 ( ind_name )
go
create unique clustered index dbcomp_key2_01 on dbcomp_key2 ( obj_id, ind_id, key_id )
go
