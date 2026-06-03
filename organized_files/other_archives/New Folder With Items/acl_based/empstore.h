#ifndef _EMP_STORE_H
#define _EMP_STORE_H
/*
 * emp_store.h
 *
 * Backing store for the employee database application.
 */
#include <dce/aclbase.h>
#include "emp_db.h"
#include "aclstore.h"

/*
 * Internal definitions.
 */

typedef struct {
        emp_record_t    emp_record;
        compact_acl_t   compact_acl;
} emp_store_record_t;

#define DATABASE_SIZE 500
extern emp_store_record_t	emp_database[DATABASE_SIZE];

/*
 * Initialize the emp_db database from the backing store
 */
extern void
emp_store_init (emp_store_record_t	emp_database[],
		int			*initial_db);

/*
 * Write an emp_db record to the backing store.
 */
extern void
emp_store_write (unsigned       emp_index);

/*
 * Delete an emp_db record from the backing store.
 */
extern void
emp_store_delete (unsigned      emp_index);

#endif /* _EMP_STORE_H */
