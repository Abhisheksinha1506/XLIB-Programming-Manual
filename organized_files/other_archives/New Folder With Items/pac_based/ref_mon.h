#ifndef _REF_MON_H
#define _REF_MON_H

typedef enum { OP_READ, OP_WRITE } access_type_t;

extern uuid_t emp_db_user_group_uuid;
extern uuid_t emp_db_admin_group_uuid;
extern sec_rgy_handle_t  emp_db_rgy_handle;

extern int client_is_authorized (
        handle_t        handle,
        access_type_t   operation,
        emp_db_field_t  emp_name);

#endif /* _REF_MON_H */
