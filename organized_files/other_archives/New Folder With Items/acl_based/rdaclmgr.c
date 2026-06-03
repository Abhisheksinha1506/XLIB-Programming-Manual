/*
 * File: rdaclmgr.c
 *
 * Manager code for the rdaclif (remote ACL management)
 * interface.
 */
#include <pthread.h>
#include <dce/rdaclif.h>
#include <dce/secidmap.h>
#include <dce/daclmgr.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "aclstore.h"
#include "emp_db.h"
#include "empstore.h"
#include "ref_mon.h"
#include "chk_stat.h"


/* Declare the entrypoint vector for this interface. */
rdaclif_v0_0_epv_t rdaclif_v0_0_manager_epv = {
	rdacl_lookup,
	rdacl_replace,
	rdacl_get_access,
	rdacl_test_access,
	rdacl_test_access_on_behalf,
	rdacl_get_manager_types,
	rdacl_get_printstring,
	rdacl_get_referral,
	rdacl_get_mgr_types_semantics
};


/*
 * Mutex to serialize access to the database.
 */
extern pthread_mutex_t emp_db_mutex;

/*
 * Our ACL manager type UUIDs.
 */
extern uuid_t  emp_db_acl_mgr_uuid;
extern uuid_t  emp_db_entry_acl_mgr_uuid;


/* 
 * Retrieve the ACL associated with the specified object.
 */
void
rdacl_lookup(
	handle_t			binding_handle,
	sec_acl_component_name_t	component_name,
	uuid_t				*manager_type,
	sec_acl_type_t			sec_acl_type,
	sec_acl_result_t		*result) {

	sec_acl_list_t		*acl_list;

	pthread_mutex_lock (&emp_db_mutex);

	/* Find the ACL using the component_name as the lookup key. */
	sec_acl_mgr_lookup(NULL,
		(sec_acl_key_t) component_name,
		manager_type, 
		sec_acl_type,	/* e.g., sec_acl_type_object. */
		&acl_list, 
		&result->st);
	/*
	 * Copy the ACL to stub managed heap. This routine also
	 * frees acl_list.
	 */
	acl_store_copy_acl_list_ss (&acl_list,
				&result->tagged_union.sec_acl_list);

	pthread_mutex_unlock (&emp_db_mutex);
}

/*
 * Replace an ACL.
 *
 * ACLs are immutable.  To modify an ACL, an application must read 
 * the ACL and then replace it.
 */
void
rdacl_replace(
	handle_t			binding_handle,
	sec_acl_component_name_t	component_name,
	uuid_t				*manager_type,
	sec_acl_type_t			sec_acl_type,
	sec_acl_list_t			*sec_acl_list,
	error_status_t			*st) {

	int		i;
	boolean32	found;

	pthread_mutex_lock (&emp_db_mutex);

	if (uuid_equal(&emp_db_acl_mgr_uuid, manager_type, st)) {
		/*
		 * The ACL for the database is stored in reserved
		 * location 0 in the emp_db table.
		 */
		i = 0;
	}
	else if (uuid_equal(&emp_db_entry_acl_mgr_uuid, manager_type, st)) {

		/*
		 * We've got to look for the entry.
		 */
		found = false;

		for (i=1; i < DATABASE_SIZE; i++) {
			if (strcmp (emp_database[i].emp_record.emp_name,
			            component_name) == 0) {
				found = true;
				break;
			}
		}

		if (! found) {
			*st = sec_acl_object_not_found;
			pthread_mutex_unlock (&emp_db_mutex);
			return;
		}
	}
	else {
		*st = sec_acl_unknown_manager_type;

		pthread_mutex_unlock (&emp_db_mutex);
		return;
	}

	/*
	 * The caller must have control permission to replace an ACL.
	 */

	if (! client_is_authorized (binding_handle, OP_CONTROL, component_name)) {

		*st = sec_acl_not_authorized;

		pthread_mutex_unlock (&emp_db_mutex);
		return;
	}

	/*
	 * Delete the existing ACL & write the new one back.
	 */
	acl_store_delete_acl (&emp_database[i].compact_acl);

	acl_store_write_acl (sec_acl_list->sec_acls[0],
			     &emp_database[i].compact_acl);

	pthread_mutex_unlock (&emp_db_mutex);

	*st = rpc_s_ok;
}

/*
 * Determine's the caller's access to the specified object.
 */
void
rdacl_get_access(
	handle_t			binding_handle,
	sec_acl_component_name_t	component_name,
	uuid_t				*manager_type,
	sec_acl_permset_t		*net_rights,
	error_status_t			*st) {

	unsigned_char_t     *server_principal_name;
	sec_rgy_name_t      client_principal_name;
	sec_id_pac_t        *pac;
	unsigned32          protection_level;
	unsigned32          authn_svc;
	unsigned32          authz_svc;
	unsigned32          status;

	/*
	 * Get the client PAC.
	 */
	rpc_binding_inq_auth_client (binding_handle,
                (rpc_authz_handle_t *) &pac,
                &server_principal_name, &protection_level, &authn_svc,
                &authz_svc, &status);
        CHECK_STATUS (status, "rdacl_get_access/inq_auth_client failed", ABORT);

	sec_acl_mgr_get_access (NULL, pac, component_name, manager_type,
				NULL, NULL, net_rights, st);
}

/*
 * See if the caller has the requested access to the object.
 *
 * See if the ACL contains entries grating privileges to the
 * calling process matching those in desired_permset.
 */
boolean32
rdacl_test_access(
	handle_t			binding_handle,
	sec_acl_component_name_t	component_name,
	uuid_t				*manager_type,
	sec_acl_permset_t		desired_permset,
	error_status_t			*st) {

	boolean32	is_authorized;

	if (! uuid_equal(&emp_db_acl_mgr_uuid, manager_type, st) &&
	    ! uuid_equal(&emp_db_entry_acl_mgr_uuid, manager_type, st)) {
		*st = sec_acl_unknown_manager_type;
		return false;
	}

	pthread_mutex_lock (&emp_db_mutex);

	is_authorized = client_is_authorized (binding_handle, desired_permset,
		component_name);

	pthread_mutex_unlock (&emp_db_mutex);

	*st = rpc_s_ok;
	return is_authorized;
}


/* 
 * Determines whether a particular principal has the requested
 * access.  This routine returns true if both the principal and
 * the caller have the requested access to the object.
 */
boolean32
rdacl_test_access_on_behalf(
	handle_t			binding_handle,
	sec_acl_component_name_t	component_name,
	uuid_t				*manager_type,
	sec_id_pac_t			*subject,
	sec_acl_permset_t		desired_permset,
	error_status_t			*st) {

	boolean32	is_authorized;

	if (! uuid_equal(&emp_db_acl_mgr_uuid, manager_type, st) &&
	    ! uuid_equal(&emp_db_entry_acl_mgr_uuid, manager_type, st)) {
		*st = sec_acl_unknown_manager_type;
		return false;
	}

	pthread_mutex_lock (&emp_db_mutex);

	is_authorized = client_is_authorized (binding_handle, desired_permset,
					      component_name)
			&&
			sec_acl_mgr_is_authorized (NULL, desired_permset,
				subject,
				(sec_acl_key_t) component_name,
				manager_type, 
				NULL, NULL, st);

	pthread_mutex_unlock (&emp_db_mutex);

	*st = rpc_s_ok;

	return is_authorized;
}


/*
 * Return the types of ACLs protecting an object.
 * An ACL manager may put several different ACLs on the same object
 * and use each in a different manner. 
 * Each such ACL type would be identified by a different type UUID.
 */
void
rdacl_get_manager_types(
	handle_t			binding_handle,
	sec_acl_component_name_t	component_name,
	sec_acl_type_t			sec_acl_type,
	unsigned32			size_avail,
	unsigned32			*size_used,
	unsigned32			*num_types,
	uuid_t				manager_types[],
	error_status_t			*st) {

	*num_types = 1;
	if (size_avail < 1) {
		*size_used = 0;
	}
	else {
		*size_used = 1;
		if (component_name[0] == '\0')
			manager_types[0] = emp_db_acl_mgr_uuid;
		else
			manager_types[0] = emp_db_entry_acl_mgr_uuid;
	}
	*st = rpc_s_ok;
}


/*
 * Return the printable representations for the permission bits
 * that are supported.
 */

static sec_acl_printstring_t emp_db_printstrings[] = {
	{ "c",  "control",  sec_acl_perm_control    },
	{ "i",  "write",    sec_acl_perm_insert     }
};

static sec_acl_printstring_t emp_db_entry_printstrings[] = {
	{ "c",  "control",  sec_acl_perm_control    },
	{ "r",  "read",     sec_acl_perm_read       },
	{ "w",  "write",    sec_acl_perm_write      }
};

static sec_acl_printstring_t emp_db_info = {
	"emp_db", "emp_db Application.",
	(sec_acl_perm_control | sec_acl_perm_insert )
};

static sec_acl_printstring_t emp_db_entry_info = {
	"emp_db (entry)", "emp_db Application (entry).",
	(sec_acl_perm_control | sec_acl_perm_read | sec_acl_perm_write )
};

void
rdacl_get_printstring(
	handle_t		binding_handle,
	uuid_t			*manager_type,
	unsigned32		size_avail,
	uuid_t			*manager_type_chain,
	sec_acl_printstring_t	*manager_info,
	boolean32		*tokenize,
	unsigned32		*total_num_printstrings,
	unsigned32		*size_used,
	sec_acl_printstring_t	printstrings[],
	error_status_t		*st) {

	sec_acl_printstring_t	*printstring;
	int			i, num_printstrings;

	if (uuid_equal(&emp_db_acl_mgr_uuid, manager_type, st)) {
		printstring = emp_db_printstrings;
		num_printstrings = 2;
		*manager_info = emp_db_info;
	}
	else if (uuid_equal(&emp_db_entry_acl_mgr_uuid, manager_type, st)) {
		printstring = emp_db_entry_printstrings;
		num_printstrings = 3;
		*manager_info = emp_db_entry_info;
	}
	else {
		*st = sec_acl_unknown_manager_type;
		return;
	}

	*total_num_printstrings = num_printstrings;
	if (size_avail < num_printstrings)
		*size_used = size_avail;
	else
		*size_used = num_printstrings;


	/*
	 * This is the only ACL manager for this object.
	 */
	uuid_create_nil (manager_type_chain, st);

	/*
	 * Returned permission printstrings are unambiguous and
	 * therefore they do not need to be separated when printed.
	 */
	*tokenize = false;
	for (i=0; i < *size_used; i++)
		printstrings[i] = printstring[i];

	*st = rpc_s_ok;
}


/*
 * Return a referral to an update site.  This is only required when
 * we support read-only replicas.
 */
void
rdacl_get_referral(

	handle_t			binding_handle,
	sec_acl_component_name_t	component_name,
	uuid_t				*manager_type,
	sec_acl_type_t			sec_acl_type,
	sec_acl_tower_set_t		*towers,
	error_status_t			*st) {

	*st = sec_acl_not_implemented;
}


void
rdacl_get_mgr_types_semantics(
	handle_t			binding_handle,
	sec_acl_component_name_t	component_name,
	sec_acl_type_t			sec_acl_type,
	unsigned32			size_avail,
	unsigned32			*size_used,
	unsigned32			*num_types,
	uuid_t				manager_types[],
	sec_acl_posix_semantics_t	posix_semantics[],
	error_status_t			*st) {

	*num_types = 1;

	if (size_avail < 1) {
		*size_used = 0;
	}
	else {
		*size_used = 1;
		if (component_name[0] == '\0')
			manager_types[0] = emp_db_acl_mgr_uuid;
		else
			manager_types[0] = emp_db_entry_acl_mgr_uuid;

		posix_semantics[0] = sec_acl_posix_no_semantics;
	}

	*st = rpc_s_ok;
}

