/*
 * acl_store.c
 *
 * Backing store for ACLs.
 */

#include <sys/types.h>
#include <dce/uuid.h>
#include <sys/stat.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>

#include <dce/rpc.h>
#include <dce/aclbase.h>
#include <dce/dce_cf.h>
#include <dce/binding.h>
#include <dce/secidmap.h>
#include <dce/idlbase.h>
#include "chk_stat.h"
#include "aclstore.h"


static acl_table_entry_t acl_table[ACL_STORE_SIZE];

#define ACL_DB_FILE "/usr/people/emp_db_server/acl_db_file"
static int acl_db_fd;


/*
 * Initialize the ACL store.
 */
void
acl_store_init (void)
{
	int			n, db_size, fd;

	db_size = ACL_STORE_SIZE*sizeof(acl_table_entry_t);

	/*
	 * If the file exists, read it in. Otherwise, create one.
	 */
	fd = open (ACL_DB_FILE, O_RDWR|O_SYNC);
	if (fd != -1) {
		/*
		 * File exists, read it in.
		 */
		n = read (fd, acl_table, db_size);
		if ((n == -1) || (n < db_size)) 
			PERROR_EXIT ("acl_store_init, open failed");
	}
	else if (errno == ENOENT) {
		/*
		 * File does not exist; create it.
		 */
		if ((fd = creat (ACL_DB_FILE, S_IRUSR|S_IWUSR)) == -1) 
			PERROR_EXIT ("acl_store_init, create failed");

		memset (acl_table, 0, db_size);
		n = write (fd, acl_table, db_size);
		if ((n == -1) || (n < db_size)) 
			PERROR_EXIT ("acl_store_init, write failed");
	}
	else {
		PERROR_EXIT ("acl_store_init, open failed");
	}

	/*
	 * Save the file descriptor for later use.
	 */
	acl_db_fd = fd;
}


/*
 * Read in an ACL.
 */
extern void
acl_store_read_acl (uuid_t		*acl_mgr_type,	/* IN */
		    compact_acl_t	*compact_acl,	/* IN */
		    sec_acl_t		**acl_p)	/* OUT */
{
	sec_acl_t	*acl;
	unsigned	i, acl_table_index, size;
	sec_acl_entry_t	*acl_entry_p;
	unsigned32	st;

	/*
	 * Allocate space for the ACL.
	 */
	acl = (sec_acl_t *) malloc(sizeof(sec_acl_t));
	memset (acl, 0, sizeof(sec_acl_t));

	/*
	 * Allocate space for the ACL entries.
	 */
	acl->num_entries = compact_acl->num_entries;
	size = compact_acl->num_entries * sizeof(sec_acl_entry_t);
	acl_entry_p = acl->sec_acl_entries =
		(sec_acl_entry_t *)malloc (size);
	memset (acl_entry_p, 0, size);
	
	/*
	 * Fill in the ACL entries with information from the ACL table.
	 */
	for (i=0; i < compact_acl->num_entries; i++) {
		acl_table_index = compact_acl->acl_indices[i];
		memcpy (&acl_entry_p[i], &acl_table[acl_table_index],
			sizeof(sec_acl_entry_t));
	}

	acl->default_realm = compact_acl->default_realm;
	if (acl_mgr_type)
		acl->sec_acl_manager_type = *acl_mgr_type;
	else
		uuid_create_nil (&acl->sec_acl_manager_type, &st);

	*acl_p = acl;
}


/*
 * Internal procedure to write an ACL entry and update the backing store.
 * This routine returns the ACL table index to which this ACL entry was
 * written.
 */
static void
acl_store_write_acl_entry (sec_acl_entry_t	*acl_entry,	/* IN */
			   int			*acl_index)	/* OUT */
{
	unsigned	i, found;
	int		n;

	/*
	 * See if entry is already in the table.
	 */
	found = 0;
	for (i=0; i < ACL_STORE_SIZE; i++) {
		if (memcmp (acl_entry, &acl_table[i].acl_entry,
			    sizeof(sec_acl_entry_t)) == 0) {
			/*
			 * It exists, just increment the reference count.
			 */
			acl_table[i].ref_count++;
			*acl_index = i;
			found = 1;
			break;
		}
	}

	if (! found) {
		/*
		 * This acl entry does not exist in the table; add it.
		 */
		for (i=0; i < ACL_STORE_SIZE; i++) {

			/*
			 * Free entries have reference counts of 0.
			 */
			if (acl_table[i].ref_count == 0) {
				memcpy (&acl_table[i].acl_entry, acl_entry,
				       sizeof(sec_acl_entry_t));
				acl_table[i].ref_count = 1;
				*acl_index = i;
				found = 1;
				break;
			}
		}

		if (! found)
			PERROR_EXIT (
			  "acl_store_write_acl_entry, no space in acl_table");
	}

	/*
	 * Write the acl entry to the backing store.
	 */
	if (lseek (acl_db_fd, i*sizeof(acl_table_entry_t), SEEK_SET) == -1)
		PERROR_EXIT ("acl_store_write_acl_entry, seek failed");

	n = write (acl_db_fd, &acl_table[i], sizeof(acl_table_entry_t));
	if ((n == -1) || (n < sizeof(acl_table_entry_t)))
		PERROR_EXIT ("acl_store_write_acl_entry, write failed");

}


/*
 * Write an ACL.
 */
extern void
acl_store_write_acl (sec_acl_t		*acl,		/* IN */	
                     compact_acl_t	*compact_acl)	/* OUT */
{
	unsigned         i;
	sec_acl_entry_t  *acl_entry_p;

	acl_entry_p = acl->sec_acl_entries;
	for (i=0; i < acl->num_entries; i++) {
		acl_store_write_acl_entry (&acl_entry_p[i],
			&compact_acl->acl_indices[i]);
	}
	compact_acl->num_entries = acl->num_entries;
	compact_acl->default_realm = acl->default_realm;
}



/*
 * Internal procedure to delete an ACL entry.
 */
static void
acl_store_delete_acl_entry (int		acl_index)	/* IN */
{
	int	n;

	/*
	 * Decrement the reference count. A reference count of 0
	 * implicitly frees this entry.
	 */
	acl_table[acl_index].ref_count--;
	if (acl_table[acl_index].ref_count == 0)
		memset (&acl_table[acl_index], 0, sizeof(acl_table_entry_t));

	/*
	 * Write the empty acl entry to the backing store.
	 */
	if (lseek (acl_db_fd, acl_index*sizeof(acl_table_entry_t), SEEK_SET)
	    == -1)
		PERROR_EXIT ("acl_store_delete_acl_entry, seek failed");

	n = write (acl_db_fd, &acl_table[acl_index], sizeof(acl_table_entry_t));
	if ((n == -1) || (n < sizeof(acl_table_entry_t)))
		PERROR_EXIT ("acl_store_delete_acl_entry, write failed");
	
}

/*
 * Delete an ACL.
 */
extern void
acl_store_delete_acl (compact_acl_t      *compact_acl)		/* IN */
{
	unsigned	i;

	for (i=0; i < compact_acl->num_entries; i++) {
		acl_store_delete_acl_entry (compact_acl->acl_indices[i]);
	}
	memset (compact_acl, 0, sizeof(compact_acl_t));
}

/*
 * Free an ACL
 */
extern void
acl_store_free_acl (sec_acl_t		**acl_p)		/* IN/OUT */
{
	sec_acl_t	*acl;
	unsigned	i, acl_table_index, size;
	sec_acl_entry_t	*acl_entry_p;
	unsigned32	st;

	free ((*acl_p)->sec_acl_entries);
	free (*acl_p);
	*acl_p = NULL;
}

/*
 * Copy an ACL to stub allocated storage. The source ACL is freed.
 */
static void
acl_store_copy_acl (sec_acl_t **IO_src_acl,		/* IN/OUT */
		    sec_acl_t **O_dst_acl)		/* OUT */
{
	sec_acl_t	*src_acl, *dst_acl;
	unsigned	num_entries;

	src_acl = *IO_src_acl;

	if (src_acl == NULL) {
		*O_dst_acl = NULL;
		return;
	}

	num_entries = src_acl->num_entries;

	/*
	 * Allocate the fixed part of the ACL header.
	 */
	dst_acl = (sec_acl_p_t) rpc_ss_allocate (sizeof(sec_acl_t));
	memcpy (dst_acl, src_acl, sizeof(sec_acl_t));

	/*
	 * Allocate the ACL entries.
	 */
	dst_acl->sec_acl_entries =
		(sec_acl_entry_t *) rpc_ss_allocate (
			num_entries * sizeof(sec_acl_entry_t));

	memcpy (dst_acl->sec_acl_entries, src_acl->sec_acl_entries,
	       num_entries * sizeof(sec_acl_entry_t));

	acl_store_free_acl (IO_src_acl);
	*O_dst_acl = dst_acl;
}

/*
 * Copy an ACL list to stub allocated storage. The original ACL list
 * is then freed.
 */
extern void
acl_store_copy_acl_list_ss (sec_acl_list_t **IO_src,	/* IN/OUT */
		            sec_acl_list_t **O_dst)   /* OUT */
{
	sec_acl_list_t	*src, *dst;
	unsigned	num_acls, i;
	sec_acl_p_t	acl_p;

	src = *IO_src;
	if (src == NULL) {
		*O_dst = NULL;
		return;
	}

	num_acls = src->num_acls;

	/*
	 * Allocate the list header.
	 */
	dst = (sec_acl_list_t *)rpc_ss_allocate (
			    sizeof(sec_acl_list_t) +
			    (num_acls - 1)*sizeof(sec_acl_p_t));
	dst->num_acls = num_acls;

	/*
	 * Allocate and copy the ACL entries. acl_store_copy_acl also frees
	 * the source ACLs.
	 */
	for (i=0; i < num_acls; i++) {
		acl_store_copy_acl (&src->sec_acls[i],
				    &dst->sec_acls[i]);
	}

	/*
	 * Free the source ACL list.
	 */
	free (src);
	*IO_src = NULL;

	*O_dst = dst;
}
