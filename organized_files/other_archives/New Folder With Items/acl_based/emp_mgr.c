/*
 * FILE NAME: emp_mgr.c
 *
 * Manager routines for the employee database server.
 *
 */

#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <dce/dce_cf.h>

#include <dce/binding.h>
#include <dce/pgo.h>
#include <dce/secidmap.h>

#include "emp_db.h"
#include "aclstore.h"
#include "empstore.h"
#include "ref_mon.h"
#include "chk_stat.h"

/*
 * The in-memory copy of the employee database.
 */
emp_store_record_t	emp_database[DATABASE_SIZE];

static unsigned32 create_default_entry_acl (char *db_entry_name,
	compact_acl_t *compact_acl);

static void create_default_db_acl (compact_acl_t *compact_acl);

/*
 * Mutex to serialize access to the database.
 */
pthread_mutex_t emp_db_mutex;

/*
 * Cached binding to the Security Registry.
 */
sec_rgy_handle_t  emp_db_rgy_handle = NULL;

/*
 * UUIDs for the emp_db_admin and emp_db_user groups.
 */
uuid_t  emp_db_admin_group_uuid;
uuid_t  emp_db_user_group_uuid;

#define EMP_DB_USER_GROUP "emp_db_user_group"
#define EMP_DB_ADMIN_GROUP "emp_db_admin_group"

/*
 * Our cell name and UUID.
 */
static char		*emp_db_cell_name;
static uuid_t		emp_db_cell_uuid;

/*
 * ACL manager type UUIDs for our ACL managers.
 */
static char emp_db_acl_mgr_uuid_str[] =
	"73c3d2fc-0966-11ce-9968-69076147ce07";
static char emp_db_entry_acl_mgr_uuid_str[] =
	"b5a7d9ac-0966-11ce-82e5-69076147ce07";
uuid_t	emp_db_acl_mgr_uuid;
uuid_t	emp_db_entry_acl_mgr_uuid;


void
emp_db_init (void)
{
	int		initial_db;
	error_status_t	status;

	pthread_mutex_init (&emp_db_mutex, pthread_mutexattr_default);

	/*
	 * Establish a binding to the registry interface of the
	 * Security Server.
	 */
	sec_rgy_site_open ("/.:", &emp_db_rgy_handle, &status);
	CHECK_STATUS (status, "rgy_site_open failed", ABORT);

	/*
	 * Convert the group names into UUIDs and save it for
	 * later use by the reference monitor.
	 */
	sec_rgy_pgo_name_to_id (emp_db_rgy_handle,
		sec_rgy_domain_group,
		EMP_DB_USER_GROUP,
		&emp_db_user_group_uuid,
		&status);
	CHECK_STATUS (status, "pgo_name_to_id failed", ABORT);

	sec_rgy_pgo_name_to_id (emp_db_rgy_handle,
	        sec_rgy_domain_group,
	        EMP_DB_ADMIN_GROUP,
	        &emp_db_admin_group_uuid,
	        &status);
	CHECK_STATUS (status, "pgo_name_to_id failed", ABORT);

	/*
	 * Initialize our cell name & UUID.
	 */
	dce_cf_get_cell_name (&emp_db_cell_name, &status);
	CHECK_STATUS (status, "dce_cf_get_cell_name failed", ABORT);

	sec_id_parse_name (emp_db_rgy_handle, emp_db_cell_name, NULL,
			   &emp_db_cell_uuid, NULL, NULL, &status);
	CHECK_STATUS (status, "sec_id_parse_name failed", ABORT);

	/*
	 * Read the ACLs in from the backing store.
	 */
	acl_store_init();

	/*
	 * Read the emp_db database itself in from the backing store
	 * into emp_database. If the database does not exist, zeroes
	 * the emp_database.
	 */
	emp_store_init(emp_database, &initial_db);

	/*
	 * Set up the ACL manager UUIDs.
	 */
	uuid_from_string (emp_db_acl_mgr_uuid_str,
		&emp_db_acl_mgr_uuid, &status);
	CHECK_STATUS (status, "uuid_from_string failed", ABORT);

	uuid_from_string (emp_db_entry_acl_mgr_uuid_str,
		&emp_db_entry_acl_mgr_uuid, &status);
	CHECK_STATUS (status, "uuid_from_string failed", ABORT);

	/*
	 * If this is a new database, create the default database ACL.
	 * We store the database ACL in reserved location 0 of the
	 * employee database.
	 */
	if (initial_db) {
		strcpy (emp_database[0].emp_record.emp_name, "emp_db_server");
		create_default_db_acl (&emp_database[0].compact_acl);
	}
}


void
emp_db_insert (
	handle_t handle,
	emp_record_t emp_record,
	unsigned32 *emp_status)
{
	unsigned	i;

	pthread_mutex_lock (&emp_db_mutex);

	/*
	 * Check the creation ACL on the database. We don't care which db
	 * entry gets created, so we pass in NULL for the entryname.
	 */
	if (! client_is_authorized (handle, OP_INSERT, NULL)) {
	        *emp_status = emp_s_not_authorized;
		pthread_mutex_unlock (&emp_db_mutex);
		return;
	}

	/*
	 * Make sure entry is not already in the database.
	 *
	 * Note how we start from index 1; index 0 is reserved for holding
	 * the creation ACL for the database as a whole.
	 */
	for (i=1; i < DATABASE_SIZE; i++) {
		if (strcmp (emp_database[i].emp_record.emp_name,
			    emp_record.emp_name) == 0) {
			*emp_status = emp_s_exists;
			pthread_mutex_unlock (&emp_db_mutex);
			return;
		}
	}

	/*
	 * Now copy the record into the first empty entry.
	 */
	for (i=1; i < DATABASE_SIZE; i++) {
		if (emp_database[i].emp_record.emp_name[0] == '\0') {
			/*
			 * Update the incore database.
			 */
			emp_database[i].emp_record = emp_record;
			*emp_status = create_default_entry_acl (
				emp_record.emp_name,
				&emp_database[i].compact_acl);

			if (*emp_status == emp_s_ok) {
				/*
				 * Write to the backing stores.
				 */
				emp_store_write (i);
			}
			pthread_mutex_unlock (&emp_db_mutex);
			return;
		}
	}

	*emp_status = emp_s_nospace;
	pthread_mutex_unlock (&emp_db_mutex);
	return;
}

void
emp_db_modify (
	handle_t handle,
	emp_record_t emp_record,
	unsigned32 *emp_status)
{
	unsigned        i;

	pthread_mutex_lock (&emp_db_mutex);

	if (! client_is_authorized (handle, OP_WRITE, emp_record.emp_name)) {
	        *emp_status = emp_s_not_authorized;
		pthread_mutex_unlock (&emp_db_mutex);
		return;
	}

	for (i=1; i < DATABASE_SIZE; i++) {
	        if (strcmp (emp_database[i].emp_record.emp_name,
	                    emp_record.emp_name) == 0) {

	                emp_database[i].emp_record = emp_record;
			emp_store_write (i);

			*emp_status = emp_s_ok;
			pthread_mutex_unlock (&emp_db_mutex);
			return;
	        }
	}

	*emp_status = emp_s_not_found;
	pthread_mutex_unlock (&emp_db_mutex);
	return;
}


void
emp_db_delete (
	handle_t handle,
	emp_db_field_t emp_name,
	unsigned32 *emp_status)
{
	unsigned	i;

	pthread_mutex_lock (&emp_db_mutex);

	if (! client_is_authorized (handle, OP_WRITE, emp_name)) {
	        *emp_status = emp_s_not_authorized;
		pthread_mutex_unlock (&emp_db_mutex);
		return;
	}

	for (i=1; i < DATABASE_SIZE; i++) {
	        if (strcmp (emp_database[i].emp_record.emp_name,
	                    emp_name) == 0) {

			/*
			 * Delete the ACL and the database entry.
			 */
			acl_store_delete_acl (&emp_database[i].compact_acl);
			emp_store_delete (i);
			memset (&emp_database[i], 0, sizeof(emp_record_t));

	                *emp_status = emp_s_ok;
			pthread_mutex_unlock (&emp_db_mutex);
			return;
		}
	}

	*emp_status = emp_s_not_found;
	pthread_mutex_unlock (&emp_db_mutex);
	return;
}


void
emp_db_query(
	handle_t handle,
	emp_db_field_t emp_name,
	emp_record_t *emp_record,
	unsigned32 *emp_status)
{
	unsigned	i;

	pthread_mutex_lock (&emp_db_mutex);

	if (! client_is_authorized (handle, OP_READ, emp_name)) {

		/*
		 * Explicitly clear the output argument for those
		 * cases where we have nothing to return.
		 */
		memset (emp_record, 0, sizeof(emp_record_t));
	        *emp_status = emp_s_not_authorized;
		pthread_mutex_unlock (&emp_db_mutex);
		return;
	}

	for (i=1; i < DATABASE_SIZE; i++) {
	        if (strcmp (emp_database[i].emp_record.emp_name,
	                    emp_name) == 0) {
	                *emp_record = emp_database[i].emp_record;
	                *emp_status = emp_s_ok;
			pthread_mutex_unlock (&emp_db_mutex);
			return;
	        }
	}

	memset (emp_record, 0, sizeof(emp_record_t));
	*emp_status = emp_s_not_found;
	pthread_mutex_unlock (&emp_db_mutex);
	return;

}


/*
 * Create the default ACL for an entry in the database. It allows:
 *   1. members of the emp_db_users group read access.
 *   2. members of the emp_db_admin group read+write+control access.
 *   3. the person named in this database entry read+write+control access.
 */
static unsigned32
create_default_entry_acl (char		*db_entry_name,
		    compact_acl_t	*compact_acl)
{
	sec_acl_t	acl;
	sec_acl_entry_t	*acl_entry_p;
	error_status_t	status;

	/*
	 * Initialize an ACL of 3 entries.
	 */
	acl.num_entries = 3;
	acl.sec_acl_entries = acl_entry_p =
		(sec_acl_entry_t *) malloc (
			acl.num_entries * sizeof(sec_acl_entry_t));

	/*
	 * Fill in the default realm.
	 */
	acl.default_realm.name = strdup (emp_db_cell_name);
	acl.default_realm.uuid = emp_db_cell_uuid;

	/*
	 * Allow "r" access to emp_db_users group.
	 */
	acl_entry_p->perms = sec_acl_perm_read;
	acl_entry_p->entry_info.entry_type = sec_acl_e_type_group;
	acl_entry_p->entry_info.tagged_union.id.uuid = emp_db_user_group_uuid;
	acl_entry_p->entry_info.tagged_union.id.name = (idl_char *) "";

	/*
	 * Allow "rwc" access to emp_db_admin group.
	 */
	acl_entry_p++;
	acl_entry_p->perms = sec_acl_perm_read | sec_acl_perm_write |
			     sec_acl_perm_control;
	acl_entry_p->entry_info.entry_type = sec_acl_e_type_group;
	acl_entry_p->entry_info.tagged_union.id.uuid = emp_db_admin_group_uuid;
	acl_entry_p->entry_info.tagged_union.id.name = (idl_char *) "";

	/*
	 * Allow the person named in the database entry "rwc" access.
	 */
	acl_entry_p++;
	acl_entry_p->perms = sec_acl_perm_read | sec_acl_perm_write |
			     sec_acl_perm_control;
	acl_entry_p->entry_info.entry_type = sec_acl_e_type_user;
	sec_rgy_pgo_name_to_id (emp_db_rgy_handle,
		sec_rgy_domain_person,
		db_entry_name,
		&acl_entry_p->entry_info.tagged_union.id.uuid,
		&status);
	if (status != rpc_s_ok)
		return emp_s_unknown_name;

	acl_entry_p->entry_info.tagged_union.id.name = (idl_char *) "";

	/*
	 * Write this ACL to the ACL table and backing store.
	 */
	acl_store_write_acl (&acl, compact_acl);

	/*
	 * Since we now have the compact_acl, we don't need the full ACL
	 * any more.
	 */
	free (acl.sec_acl_entries);

	return emp_s_ok;
}


/*
 * Create the default ACL for the database as a whole. It allows:
 *   1. members of the emp_db_users group "w" access.
 *   2. members of the emp_db_admin group "wc" access.
 */
static void
create_default_db_acl (compact_acl_t	*compact_acl)
{
	sec_acl_t	acl;
	sec_acl_entry_t	*acl_entry_p;
	error_status_t	status;

	/*
	 * Initialize an ACL of 2 entries.
	 */
	acl.num_entries = 2;
	acl.sec_acl_entries = acl_entry_p =
		(sec_acl_entry_t *) malloc (
			acl.num_entries * sizeof(sec_acl_entry_t));

	/*
	 * Fill in the default realm.
	 */
	acl.default_realm.name = strdup (emp_db_cell_name);
	acl.default_realm.uuid = emp_db_cell_uuid;

	/*
	 * Note that we do not bother to fill in the ACL manager UUID
	 * since we can infer it when we read the ACL back.
	 */

	/*
	 * Allow "i" access to emp_db_users group.
	 */
	acl_entry_p->perms = sec_acl_perm_insert;
	acl_entry_p->entry_info.entry_type = sec_acl_e_type_group;
	acl_entry_p->entry_info.tagged_union.id.uuid = emp_db_user_group_uuid;
	acl_entry_p->entry_info.tagged_union.id.name = (idl_char *) "";

	/*
	 * Allow "ic" access to emp_db_admin group.
	 */
	acl_entry_p++;
	acl_entry_p->perms = sec_acl_perm_insert | sec_acl_perm_control;
	acl_entry_p->entry_info.entry_type = sec_acl_e_type_group;
	acl_entry_p->entry_info.tagged_union.id.uuid = emp_db_admin_group_uuid;
	acl_entry_p->entry_info.tagged_union.id.name = (idl_char *) "";

	/*
	 * Write this ACL to the ACL table and backing store.
	 */
	acl_store_write_acl (&acl, compact_acl);

	/*
	 * Since we now have the compact_acl, we don't need the full ACL
	 * any more.
	 */
	free (acl.sec_acl_entries);
}
