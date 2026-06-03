#ifndef _REF_MON_H
#define _REF_MON_H

typedef enum { OP_READ, OP_WRITE } access_type_t;

extern int client_is_authorized (
        handle_t        handle,
        access_type_t	operation,
        emp_db_field_t  emp_name);

#endif /* _REF_MON_H */
