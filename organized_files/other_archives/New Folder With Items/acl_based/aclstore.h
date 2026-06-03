#ifndef _ACL_STORE_H
#define _ACL_STORE_H
/*
 * acl_store.h
 *
 * Backing store for ACLs.
 */
#include <dce/aclbase.h>

#define ACL_STORE_SIZE 500

typedef struct acl_table_entry_s {
	sec_acl_entry_t	acl_entry;
	int		ref_count;
} acl_table_entry_t;


#define MAX_ACLS_PER_OBJ 10

typedef struct {
	sec_acl_id_t	default_realm;
	int		num_entries;
	int		acl_indices[MAX_ACLS_PER_OBJ];
} compact_acl_t;


/*
 * Initialize the ACL store.
 */
extern void
acl_store_init (void);

/*
 * Read in an ACL.
 */
extern void
acl_store_read_acl (uuid_t		*acl_mgr_type,		/* IN */
		    compact_acl_t	*compact_acl,		/* IN */
		    sec_acl_t		**acl_p);		/* OUT */

/*
 * Write an ACL.
 */
extern void
acl_store_write_acl (sec_acl_t		*acl,			/* IN */
		     compact_acl_t	*compact_acl);		/* OUT */

/*
 * Delete an ACL.
 */
extern void
acl_store_delete_acl (compact_acl_t      *compact_acl);		/* IN */


/*
 * Free an ACL
 */
extern void
acl_store_free_acl (sec_acl_t           **acl_p);		/* IN/OUT */


/*
 * Copy an ACL list to stub allocated storage. The original ACL list
 * is then freed.
 */
extern void
acl_store_copy_acl_list_ss (sec_acl_list_t **IO_src_acl_list,	/* IN/OUT */
                            sec_acl_list_t **O_dst_acl_list);	/* OUT */


#endif /* _ACL_STORE_H */
