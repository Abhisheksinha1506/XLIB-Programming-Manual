#ifndef _REF_MON_H
#define _REF_MON_H

/*
 * FILE: ref_mon.h
 *
 * ACL based reference monitor.
 */
typedef enum { OP_READ, OP_WRITE } access_type_t;
#define OP_READ sec_acl_perm_read
#define OP_WRITE sec_acl_perm_write
#define OP_INSERT sec_acl_perm_insert
#define OP_CONTROL sec_acl_perm_control

extern int client_is_authorized (
        handle_t        	handle,
        sec_acl_permset_t	operation,
        emp_db_field_t  	emp_name);

#endif /* _REF_MON_H */
