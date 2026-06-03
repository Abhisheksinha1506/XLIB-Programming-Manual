/*********************************************************/
/* dbCompare 1.10  (C) Copyright AZ Databases, Inc. 1996 */
/* Authors:      Katrin Zanevsky, Andrew Zanevsky        */
/* Contact Info: AZ Databases, Inc.                      */
/*********************************************************/
use tempdb
go
if object_id( 'dbcomp_obj1' ) is not null
    drop table dbcomp_obj1
if object_id( 'dbcomp_col1' ) is not null
    drop table dbcomp_col1
if object_id( 'dbcomp_ind1' ) is not null
    drop table dbcomp_ind1
if object_id( 'dbcomp_key1' ) is not null
    drop table dbcomp_key1
if object_id( 'dbcomp_com1' ) is not null
    drop table dbcomp_com1
if object_id( 'dbcomp_obj2' ) is not null
    drop table dbcomp_obj2
if object_id( 'dbcomp_col2' ) is not null
    drop table dbcomp_col2
if object_id( 'dbcomp_ind2' ) is not null
    drop table dbcomp_ind2
if object_id( 'dbcomp_key2' ) is not null
    drop table dbcomp_key2
go
