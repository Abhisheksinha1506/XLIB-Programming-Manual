/*********************************************************/
/* dbCompare 1.10  (C) Copyright AZ Databases, Inc. 1996 */
/* Authors:      Katrin Zanevsky, Andrew Zanevsky        */
/* Contact Info: AZ Databases, Inc.                      */
/*********************************************************/
set nocount on
declare @ident int
select @ident = 0
print'=============================================================='
print'Objects from the 1st db that do not exist in the 2nd db:'
print''
select a.obj_name 
from tempdb..dbcomp_obj1 a
where not exists
      ( select b.obj_name
       from tempdb..dbcomp_obj2 b
       where a.obj_name = b.obj_name )
select @ident = @ident + @@rowcount

print'=============================================================='
print'Objects from the 2nd db that do not exist in the 1st db:'
print''
select b.obj_name 
from tempdb..dbcomp_obj2 b
where not exists
      ( select a.obj_name
       from tempdb..dbcomp_obj1 a
       where a.obj_name = b.obj_name )
select @ident = @ident + @@rowcount

print'=============================================================='
print'Objects that have differently named or missing triggers:'
print''
select a.obj_name, 
       a.deltrig_sp_name 'deltrig1',
       b.deltrig_sp_name 'deltrig2',
       a.instrig_sp_name 'instrig1',
       b.instrig_sp_name 'instrig2',
       a.updtrig_sp_name 'updtrig1',
       b.updtrig_sp_name 'updtrig2'
from tempdb..dbcomp_obj1 a,
     tempdb..dbcomp_obj2 b
where a.obj_name = b.obj_name
  and ( a.deltrig_sp_name != b.deltrig_sp_name or
        a.instrig_sp_name != b.instrig_sp_name or
        a.updtrig_sp_name != b.updtrig_sp_name )
select @ident = @ident + @@rowcount

print'=============================================================='
print'Columns/parameters of an object from the 1st db that do not exist in the 2nd db:'
print''

create table #obj_col (
          obj_name        varchar(94),
          col_name        varchar(30),
          obj_id          int
)

insert #obj_col
select a.obj_name,
       c.col_name,
       b.obj_id 
from tempdb..dbcomp_obj1 a, 
     tempdb..dbcomp_obj2 b,
     tempdb..dbcomp_col1 c
where a.obj_name = b.obj_name
  and a.obj_id = c.obj_id

delete #obj_col
from tempdb..dbcomp_col2 d
where  #obj_col.obj_id = d.obj_id 
  and  #obj_col.col_name = d.col_name

select obj_name,
       col_name 'col_or_param_name'       
from #obj_col
select @ident = @ident + @@rowcount

delete #obj_col

print'=============================================================='
print'Columns/parameters of an object from the 2nd db that do not exist in the 1st db:'
print''

insert #obj_col
select a.obj_name,
       c.col_name,
       b.obj_id 
from tempdb..dbcomp_obj2 a, 
     tempdb..dbcomp_obj1 b,
     tempdb..dbcomp_col2 c
where a.obj_name = b.obj_name
  and a.obj_id = c.obj_id

delete #obj_col
from tempdb..dbcomp_col1 d
where  #obj_col.obj_id = d.obj_id 
  and  #obj_col.col_name = d.col_name

select obj_name,
       col_name 'col_or_param_name'       
from #obj_col
select @ident = @ident + @@rowcount

drop table #obj_col

print'=============================================================='
print'Objects with different order of columns/parameters:'
print''
select a.obj_name,
       c.col_name,
       c.col_id 'col_id1',
       d.col_id 'col_id2'
from tempdb..dbcomp_obj1 a,
     tempdb..dbcomp_obj2 b,
     tempdb..dbcomp_col1 c,
     tempdb..dbcomp_col2 d  
where a.obj_name = b.obj_name
  and a.obj_id = c.obj_id
  and b.obj_id = d.obj_id
  and c.col_name = d.col_name
  and c.col_id != d.col_id
select @ident = @ident + @@rowcount

print'=============================================================='
print'Objects with different columns/parameters attributes:'
print ''

select a.obj_name,
       c.col_name,
       c.col_id,
       c.col_status 'col_status1',
       d.col_status 'col_status2',
       c.col_type 'col_type1',
       d.col_type 'col_type2', 
       c.col_length 'col_length1',
       d.col_length 'col_length2', 
       c.col_prec 'col_prec1',
       d.col_prec 'col_prec2',
       c.col_scale 'col_scale1',
       d.col_scale 'col_scale2' 
from tempdb..dbcomp_obj1 a,
     tempdb..dbcomp_obj2 b,
     tempdb..dbcomp_col1 c,
     tempdb..dbcomp_col2 d  
where a.obj_name = b.obj_name
  and a.obj_id = c.obj_id
  and b.obj_id = d.obj_id
  and c.col_name = d.col_name
  and c.col_id = d.col_id
  and ( ( c.col_status != d.col_status and 
          a.obj_name not like 'Stored procedure%' ) or
        c.col_type != d.col_type or
        c.col_length != d.col_length or
        isnull( c.col_prec, 0) != isnull( d.col_prec, 0) or
        isnull( c.col_scale, 0)!= isnull( d.col_scale, 0) )
select @ident = @ident + @@rowcount

print'=============================================================='
print'Indexes from the 1st db that do not exist in the 2nd db:'
print ''

create table #tables_in_both ( 
	obj_name varchar(30), 
	obj_id1 int, 
	obj_id2 int 
)

insert #tables_in_both 
select 	a.obj_name,
	a.obj_id,
	b.obj_id
from tempdb..dbcomp_obj1 a,
     tempdb..dbcomp_obj2 b
where a.obj_name = b.obj_name
and   a.obj_name like '% table %'

select a.ind_name 
from tempdb..dbcomp_ind1 a,
     #tables_in_both c
where a.obj_id = c.obj_id1
and   not exists
      ( select b.ind_name
       from tempdb..dbcomp_ind2 b
       where a.ind_name = b.ind_name )
select @ident = @ident + @@rowcount

print'=============================================================='
print'Indexes from the 2nd db that do not exist in the 1st db:'
print ''
select b.ind_name 
from tempdb..dbcomp_ind2 b,
     #tables_in_both c
where b.obj_id = c.obj_id2
and   not exists
      ( select a.ind_name
       from tempdb..dbcomp_ind1 a
       where a.ind_name = b.ind_name )
select @ident = @ident + @@rowcount

drop table #tables_in_both

print'=============================================================='
print'Indexes with different index keys or order of key columns:'
print ''
select a.ind_name
from tempdb..dbcomp_ind1 a,
     tempdb..dbcomp_ind2 b
where a.ind_name = b.ind_name
  and a.ind_name not like '%.syslogs' 
  and a.keycnt != b.keycnt
union
select a.ind_name
from tempdb..dbcomp_ind1 a,
     tempdb..dbcomp_ind2 b,
     tempdb..dbcomp_key1 c,
     tempdb..dbcomp_key2 d
where a.ind_name = b.ind_name
  and a.ind_name not like '%.syslogs' 
  and a.keycnt = b.keycnt
  and a.obj_id = c.obj_id
  and a.ind_id = c.ind_id
  and b.obj_id = d.obj_id
  and b.ind_id = d.ind_id
  and c.key_id = d.key_id
  and c.col_name != d.col_name
select @ident = @ident + @@rowcount

print'=============================================================='
print'Indexes with different types:'
print ''
select a.ind_name,
       a.ind_status 'ind_status1',
       b.ind_status 'ind_status2'
from tempdb..dbcomp_ind1 a,
     tempdb..dbcomp_ind2 b
where a.ind_name = b.ind_name 
  and a.ind_status != b.ind_status
select @ident = @ident + @@rowcount

print'====================================================================='
print'Indexes with different indid values in sysindexes table:'
print ''
select a.ind_name,
       a.ind_id 'ind_id1',
       b.ind_id 'ind_id2'
from tempdb..dbcomp_ind1 a,
     tempdb..dbcomp_ind2 b
where a.ind_name = b.ind_name 
  and a.ind_id != b.ind_id
select @ident = @ident + @@rowcount

print'====================================================================='
print'Objects with different source code:'
print ''

/* If tempdb..dbcomp_com1 is empty then do not compare syscomments */
declare @rowfound int
set rowcount 1
select @rowfound = id from tempdb..dbcomp_com1
select @rowfound = @@rowcount
set rowcount 0

if @rowfound = 0 begin
	print 'Objects source code comparison has been suppressed'
end /*@rowfound = 0*/
else begin

  create table #objlines1 ( 
	obj_name  varchar(94), 
	lines_cnt int 
  )

  create table #objlines2 ( 
	obj_name  varchar(94), 
	lines_cnt int 
  )

  create table #obj_names ( 
	obj_name  varchar(94) 
  )

  insert #objlines1
  select  a.obj_name,
          count(*)
  from tempdb..dbcomp_obj1 a,
       tempdb..dbcomp_com1 b
  where a.obj_id = b.id
  group by a.obj_name

  insert #objlines2
  select  a.obj_name,
          count(*)
  from tempdb..dbcomp_obj2 a,
       syscomments         b
  where a.obj_id = b.id
  group by a.obj_name

  insert #obj_names
  select distinct a.obj_name
  from tempdb..dbcomp_obj1 a,
       tempdb..dbcomp_obj2 b,
       tempdb..dbcomp_com1 c,
               syscomments d
  where a.obj_name = b.obj_name
    and a.obj_id = c.id
    and b.obj_id = d.id
    and c.number = d.number
    and c.colid = d.colid
    and c.texttype = d.texttype
    and c.text != d.text

  insert #obj_names
  select a.obj_name
  from  #objlines1 a,
        #objlines1 b
  where a.obj_name = b.obj_name
  and   a.lines_cnt != b.lines_cnt 

  select distinct obj_name
  from #obj_names

  select @ident = @ident + @@rowcount

  drop table #objlines1
  drop table #objlines2
  drop table #obj_names

end /*else*/

print'====================================================================='
exit(select @ident 'Total differences encountered')
go
