/*********************************************************/
/* dbCompare 1.10  (C) Copyright AZ Databases, Inc. 1996 */
/* Authors:      Katrin Zanevsky, Andrew Zanevsky        */
/* Contact Info: AZ Databases, Inc.                      */
/*********************************************************/
use tempdb
go
if object_id( 'dbcomp_obj1' ) is not null
    drop table dbcomp_obj1
go
create table dbcomp_obj1 (
          obj_name        varchar(94),
          obj_id          int,
          obj_owner       varchar(30),
          deltrig_sp_name varchar(30),
          instrig_sp_name varchar(30),
          updtrig_sp_name varchar(30)
 )
go
create unique clustered index dbcomp_obj1_01 on dbcomp_obj1 ( obj_name )
go
if object_id( 'dbcomp_col1' ) is not null
    drop table dbcomp_col1
go
create table dbcomp_col1 (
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
create unique clustered index dbcomp_col1_01 on dbcomp_col1 ( obj_id, col_name )
go
if object_id( 'dbcomp_ind1' ) is not null
    drop table dbcomp_ind1
go
create table dbcomp_ind1 (
          obj_id          int,
          ind_name        varchar(92) null,
          ind_id          smallint,
          ind_status      smallint,
          keycnt          smallint
 )
go
create unique clustered index dbcomp_ind1_01 on dbcomp_ind1 ( ind_name )
go
if object_id( 'dbcomp_key1' ) is not null
    drop table dbcomp_key1
go
create table dbcomp_key1 (
          obj_id          int,
          ind_id          smallint,
          key_id          tinyint,
          col_name        varchar(30) null
 )
go
create unique clustered index dbcomp_key1_01 on dbcomp_key1 ( obj_id, ind_id, key_id )
go

if object_id( 'dbcomp_com1' ) is not null
    drop table dbcomp_com1
go
create table dbcomp_com1 (
          id              int,
          number          smallint,
          colid           tinyint,
          texttype        smallint,
          language        smallint,
          text            varchar(255)
 )
go
create unique clustered index dbcomp_com1_01 on dbcomp_com1 ( id, number, colid, texttype )
go 

declare @err int

select	@err = 5 - count(*) 
from 	sysindexes 
where 	name in ( 
		'dbcomp_obj1_01', 
		'dbcomp_col1_01', 
		'dbcomp_ind1_01',
		'dbcomp_key1_01',
		'dbcomp_com1_01'
	)

select  @err = abs( sign( @err ) )

exit ( @err )
go
