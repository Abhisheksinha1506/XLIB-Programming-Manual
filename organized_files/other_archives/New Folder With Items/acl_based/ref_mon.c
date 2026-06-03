/*
 * FILE NAME: ref_mon.c
 *
 * Reference monitor for the employee database application.
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "emp_db.h"
#include "empstore.h"
#include "aclstore.h"
#include "chk_stat.h"

#include <dce/binding.h>        /* binding to registry */
#include <dce/pgo.h>            /* registry i/f */
#include <dce/secidmap.h>       /* translate global name -> princ name */

#include <dce/id_base.h>
#include <dce/daclmgr.h>

#include "ref_mon.h"


int
client_is_authorized (
	handle_t		handle,
	sec_acl_permset_t	desired_access,
	emp_db_field_t		emp_name)
{
	unsigned_char_t     *server_principal_name;
	sec_rgy_name_t      client_principal_name;
	sec_id_pac_t	    *pac;
	unsigned32          protection_level;
	unsigned32          authn_svc;
	unsigned32          authz_svc;
	unsigned32          status;
	boolean32           authorized;

	/*
	 * Check the authentication parameters that the client
	 * selected for this call.
	 */
	rpc_binding_inq_auth_client (handle,
		(rpc_authz_handle_t *) &pac,
		&server_principal_name, &protection_level, &authn_svc,
		&authz_svc, &status);
	CHECK_STATUS (status, "inq_auth_client failed", ABORT);

	/*
	 * Make sure that the caller has specified the required
	 * level of protection, authentication, and authorization.
	 */
	if (! ((protection_level == rpc_c_protect_level_pkt_integ) &&
	       (authn_svc == rpc_c_authn_dce_secret) &&
	       (authz_svc == rpc_c_authz_dce)))
		return 0;

	authorized = sec_acl_mgr_is_authorized (NULL, desired_access,
		pac, emp_name, NULL, NULL, NULL, &status);

	/*
	 * We can get sec_acl_object_not_found if the ACL is not found.
	 * This can happen since we call the reference monitor before we
	 * look up the entry in the emp_db.
	 */
	if ((status != rpc_s_ok) && (status != sec_acl_object_not_found))
		CHECK_STATUS (status, "sec_acl_mgr_is_authorized failed", ABORT);

	return authorized;

}

/* access_granted
 *
 * Private routine to compare an ACL entry permset against the desired
 * access permset, to determine if access should be granted
 */

boolean32
access_granted (
    sec_acl_entry_t     entry,
    sec_acl_permset_t   desired,
    sec_acl_permset_t   *granted)
{
    boolean32 grant_access = false;

    switch (entry.entry_info.entry_type) {
        case sec_acl_e_type_any_other:
        case sec_acl_e_type_user:
        case sec_acl_e_type_group:
        case sec_acl_e_type_other_obj:
        case sec_acl_e_type_foreign_other:
        case sec_acl_e_type_foreign_user:
        case sec_acl_e_type_foreign_group:
        case sec_acl_e_type_extended:
            *granted = entry.perms & desired;
            break;

        case sec_acl_e_type_group_obj:
        case sec_acl_e_type_user_obj:
        case sec_acl_e_type_mask_obj:
        case sec_acl_e_type_unauthenticated:
        default:
	    /*
	     * We do not support POSIX-compatibility or the
	     * UNAUTHENTICATED ACL entry types.
	     */
            *granted = (sec_acl_permset_t) 0;
    }
    if ( *granted == desired )
        grant_access = true;

    return grant_access;
}


/* s e c _ a c l _ m g r _ i s _ a u t h o r i z e d
 *
 *  The basic operation in the authorization package, this function will
 *  yield true if the principal (as described in the privilege attribute
 *  certificate referred to by "accessor_info") is authorized to perform
 *  the requested operation.  The dacl controlling this decision is
 *  not passed directly to this function, but is referred to via the
 *  sec_acl_key and the sec_acl_type parameters (Generally objects will
 *  only be protected by a dacl_type_object dacl, but specifying the
 *  sec_acl_type on the call will allow for future enhancement)
 *
 *  NOTE:
 *    We supply two implementations of this routine. The first one
 *    does all the access checks in-line. This is the version described
 *    in the book. It is useful for illustrating the access control
 *    algorithm.
 *    The second, simpler implementation uses sec_acl_mgr_get_access().
 *    You should use the second version because it allows you to
 *    isolate the ACL entry checks in a single routine.
 */

/* Compare default realm with accessor's realm */
#define default_realm_eq(entry) uuid_equal(&accessor_info->realm.uuid, \
                                        &sec_acl_p->default_realm.uuid, \
                                        &st)

/* Compare foreign realm with accessor's realm */
#define foreign_realm_eq(entry) uuid_equal(&accessor_info->realm.uuid, \
  &sec_acl_p->sec_acl_entries[entry].entry_info.tagged_union. \
  foreign_id.realm.uuid, &st)

#define ENTRY_NOT_FOUND -1
#define MAX_PERMISSIONS ~0


boolean32
sec_acl_mgr_is_authorized (
    sec_acl_mgr_handle_t    sec_acl_mgr,
    sec_acl_permset_t       desired_access,
    sec_id_pac_t            *accessor_info,
    sec_acl_key_t           sec_acl_key,
    uuid_t                  *manager_type_p,
    sec_id_t                *user_obj,
    sec_id_t                *group_obj,
    error_status_t          *st_p)
{
    sec_acl_list_t      *sec_acl_list;
    sec_acl_t           *sec_acl_p;
    int                 i;              /* For traversing entry list. */
    unsigned int        j;              /* For traversing entry list. */
    int                 user_entry,     /* For keeping track of entries... */
                        foreign_user_entry,
                        other_obj_entry,
                        foreign_other_entry,
                        any_other_entry;
    sec_id_t            *group_id, *realm_id;
    error_status_t      st;
    sec_acl_permset_t   granted, group_access;
    boolean32           chk_loc_groups = false, one_group_found = false;
    boolean32		acc_granted;

    /*
     * Retrieve the ACL for this key.
     */

    sec_acl_mgr_lookup(NULL, sec_acl_key, manager_type_p,
                        sec_acl_type_object, &sec_acl_list, st_p);
    if (*st_p != rpc_s_ok) {
        return false;
    }
    else
        sec_acl_p = sec_acl_list->sec_acls[0];

    /*
     * We will check for each of the following ACL types. Only
     * one entry of each will match the client.
     */
    user_entry = foreign_user_entry = other_obj_entry =
    foreign_other_entry = any_other_entry = ENTRY_NOT_FOUND;

    /*
     * Now find each type in the ACL, if it exists. Only one entry
     * in the ACL matches each type.
     */
    for (i = 0; i < sec_acl_p->num_entries; i++) {

        /*
         * Check for existence of each type of entry, and keep track
         * of where each type was found in the entry list.
         * Don't mark type as found if the associated realm id's
         * are not the same.
         */
        switch(sec_acl_p->sec_acl_entries[i].entry_info.entry_type) {

            case sec_acl_e_type_user:
                if ((uuid_equal(&accessor_info->principal.uuid,
                                &sec_acl_p->sec_acl_entries[i].entry_info.
                                 tagged_union.id.uuid,
                                &st)) && (default_realm_eq(i)))
                    user_entry = i;
                break;

            case sec_acl_e_type_foreign_user:
                if ((uuid_equal(&accessor_info->principal.uuid,
                                &sec_acl_p->sec_acl_entries[i].entry_info.
                                 tagged_union.foreign_id.id.uuid,
                                &st)) && (foreign_realm_eq(i)))
                    foreign_user_entry = i;
                break;

            case sec_acl_e_type_other_obj:
                if (default_realm_eq(i))
                    other_obj_entry = i;
                break;

            case sec_acl_e_type_foreign_other:
                if ( uuid_equal( &accessor_info->realm.uuid,
                        &sec_acl_p->sec_acl_entries[i].entry_info.
                         tagged_union.id.uuid, &st))
                   foreign_other_entry = i;
                break;

            case sec_acl_e_type_any_other:
                any_other_entry = i;
                break;

            default:
                break;
        }
    }

    /*
     * Now that we know which entries match the user described in the PAC,
     * check the permissions corresponding to each entry until access is
     * granted or denied by one of them.
     */

    /*
     * USER check
     */
    if (user_entry != ENTRY_NOT_FOUND) {
        /* check the permsets to see if access is granted */
        acc_granted = access_granted(sec_acl_p->sec_acl_entries[user_entry],
                               desired_access, &granted);
        acl_store_free_acl(&sec_acl_p);
        return acc_granted;
    }

    /*
     * FOREIGN_USER check
     */
    if (foreign_user_entry != ENTRY_NOT_FOUND) {
        /* check the permsets to see if access is granted */
        acc_granted = access_granted(sec_acl_p->sec_acl_entries[foreign_user_entry],
                               desired_access, &granted);
        acl_store_free_acl(&sec_acl_p);
        return acc_granted;
    }

    /*
     * GROUP checks
     */

    /*
     * Initialize mask where we will store all permissions that we find.
     */
    group_access = (sec_acl_permset_t) 0;

    for (i = 0; i < sec_acl_p->num_entries; i++) {

        switch(sec_acl_p->sec_acl_entries[i].entry_info.entry_type) {

            case sec_acl_e_type_group:
            case sec_acl_e_type_foreign_group:

                if (sec_acl_p->sec_acl_entries[i].entry_info.entry_type
                                                    == sec_acl_e_type_group) {
                    /*
                     * The PAC has 2 group lists: one for the local groups
                     * to which the client belongs and one for the foreign
                     * groups to which the client belongs. Figure out which
                     * one we need to search as follows:
                     *
                     * If the client belongs to this ACL's default (local)
                     * cell, then we need to look in the PAC's list of
                     * local groups for a match. Otherwise, look in the
                     * PAC's foreign group list.
                     */
                    chk_loc_groups = default_realm_eq(i);

                    /*
                     * The group that we want to match is stored in the
                     * ACL entry and the cell is the ACL's default cell.
                     */
                    group_id = &sec_acl_p->sec_acl_entries[i].entry_info.
                               tagged_union.id;
                    realm_id = &sec_acl_p->default_realm;

                } else {        /* sec_acl_e_type_foreign_group */

                    /*
                     * If the client belongs to the same cell as that
                     * specified by the ACL entry, then we need to
                     * look in the PAC's local group list. Otherwise,
                     * look in the PAC's foreign group list.
                     */
                    chk_loc_groups = foreign_realm_eq(i);
                    group_id = &sec_acl_p->sec_acl_entries[i].entry_info.
                               tagged_union.foreign_id.id;
                    realm_id = &sec_acl_p->sec_acl_entries[i].entry_info.
                               tagged_union.foreign_id.realm;
                }

                /*
                 * Check either the PAC's list of local groups or the
                 * PAC's list of foreign groups.
                 */
                if (chk_loc_groups) {

                    /*
                     * We are checking the PAC's local group list.
                     *
                     * First, check the primary group.
                     */
                    if (uuid_equal(&accessor_info->group.uuid,
                                    &group_id->uuid, &st) ) {

                        /* then check the perms to see if access is granted */
                        if (access_granted(sec_acl_p->sec_acl_entries[i],
                                            desired_access, &granted)) {
                            acl_store_free_acl(&sec_acl_p);
                            return true;
                        }
                        else {
                            one_group_found = true;
                            group_access = (group_access | granted);
			}
                    }

                    /*
                     * Check the secondary groups.
                     */
                    for (j = 0; j < accessor_info->num_groups; j++) {

                        if (uuid_equal(&accessor_info->groups[j].uuid,
                                        &group_id->uuid, &st) ) {

                            /* check the perms to see if access granted */
                            if (access_granted(sec_acl_p->sec_acl_entries[i],
                                                desired_access, &granted)) {
                                acl_store_free_acl(&sec_acl_p);
                                return true;
                            }
                            else {
                                one_group_found = true;
                                group_access = (group_access | granted);
                            }
                        }
                    }
                } else {

                    /*
                     * We are checking the PAC's foreign group list.
                     */
                    for (j = 0; j < accessor_info->num_foreign_groups; j++) {

                        if ((uuid_equal(&accessor_info->foreign_groups[j].id.uuid,
                                        &group_id->uuid, &st)) &&
                            (uuid_equal(&accessor_info->foreign_groups[j].realm.uuid,
                                        &realm_id->uuid, &st)) ) {

                            /* check the perms to see if access granted */
                            if (access_granted(sec_acl_p->sec_acl_entries[i],
                                                desired_access, &granted)) {
                                acl_store_free_acl(&sec_acl_p);
                                return true;
                            }
                            else {
                                one_group_found = true;
                                group_access = (group_access | granted);
                            }
                        }
                    }
                }
                break;

            default:
                break;

        } /* switch (entry type) */

        /* See if the union of multiple group entries granted access */
        if ((group_access & desired_access) == desired_access) {
            acl_store_free_acl(&sec_acl_p);
            return true;
        }

    } /* GROUP check */

    /*
     * At this point, we've gone through all the groups in the PAC without
     * having granted the client access. If we've gotten a matching group
     * entry, then deny any access.
     */
    if (one_group_found) {
        acl_store_free_acl(&sec_acl_p);
        return false;
    }

    /* OTHER_OBJ check */
    if (other_obj_entry != ENTRY_NOT_FOUND) {
        /* check the permsets to see if access is granted */
        acc_granted = access_granted(sec_acl_p->sec_acl_entries[other_obj_entry],
                               desired_access, &granted);
        acl_store_free_acl(&sec_acl_p);
        return acc_granted;
    }

    /* FOREIGN_OTHER check */
    if (foreign_other_entry != ENTRY_NOT_FOUND) {
        /* check the permsets to see if access is granted */
        acc_granted = access_granted(sec_acl_p->sec_acl_entries[foreign_other_entry],
                               desired_access, &granted);
        acl_store_free_acl(&sec_acl_p);
        return acc_granted;
    }

    /* ANY_OTHER check */
    if (any_other_entry != ENTRY_NOT_FOUND) {
        /* check the permsets to see if access is granted */
        acc_granted = access_granted(sec_acl_p->sec_acl_entries[any_other_entry],
                               desired_access, &granted);
        acl_store_free_acl(&sec_acl_p);
        return acc_granted;
    }

    /*
     * No matching ACL entries were found, deny access.
     */
    acl_store_free_acl(&sec_acl_p);
    return false;

}


/*
 * An alternative implementation of sec_acl_mgr_is_authorized that
 * uses sec_acl_mgr_get_access().
 */
boolean32
sec_acl_mgr_is_authorized_alternative (
    sec_acl_mgr_handle_t    sec_acl_mgr,
    sec_acl_permset_t       desired_access,
    sec_id_pac_t            *accessor_info,
    sec_acl_key_t           sec_acl_key,
    uuid_t                  *manager_type_p,
    sec_id_t                *user_obj,
    sec_id_t                *group_obj,
    error_status_t          *st_p)
{
    error_status_t      st;
    sec_acl_permset_t   access_granted;

    /*
     * First, find what kind of access our client has to the object.
     */
    sec_acl_mgr_get_access (
        sec_acl_mgr, accessor_info, sec_acl_key, manager_type_p,
        user_obj, group_obj, &access_granted, st_p);

    if (*st_p != rpc_s_ok)
        return false;

    /*
     * Now see if desired_access is in access_granted.
     */
    return ((access_granted & desired_access) == desired_access);
}


/*
 * Retrieve the ACL associated with the object named by sec_acl_key.
 */
void
sec_acl_mgr_lookup(
	sec_acl_mgr_handle_t	sec_acl_mgr,
	sec_acl_key_t		sec_acl_key,
	uuid_t			*manager_type,
	sec_acl_type_t		sec_acl_type,
	sec_acl_list_t		**sec_acl_list,
	error_status_t		*st)
{
	sec_acl_t		*acl_p;
	sec_acl_list_t		*acl_list;
	unsigned		i, found;

	if ((sec_acl_key == NULL) ||
	    (((char *)sec_acl_key)[0] == '\0')) {
		/*
		 * We are looking up the ACL for the database as a whole.
		 * It is stored in reserved location 0 of the emp_database[].
		 */
		acl_store_read_acl (manager_type,
				    &emp_database[0].compact_acl, &acl_p);
		found = 1;
	}
	else {
		/*
		 * We are looking up the ACL for a single database entry.
		 */
		found = 0;
		for (i=0; i < DATABASE_SIZE; i++) {
			if (strcmp (emp_database[i].emp_record.emp_name,
				    sec_acl_key) == 0) {

				acl_store_read_acl (manager_type,
					&emp_database[i].compact_acl, &acl_p);
				found = 1;
				break;
			}
		}

		if (! found) {
			*st = sec_acl_object_not_found;
			*sec_acl_list = NULL;
			return;
		}
	}
	acl_list = malloc (sizeof(sec_acl_list_t));
	acl_list->num_acls = 1;
	acl_list->sec_acls[0] = acl_p;

	*sec_acl_list = acl_list;

	*st = rpc_s_ok;
}


/*
 * access_granted_by_entry
 *
 * Private routine to return the permissions granted by an ACL entry.
 */

static sec_acl_permset_t
access_granted_by_entry (
    sec_acl_entry_t     entry)
{
    switch (entry.entry_info.entry_type) {
        case sec_acl_e_type_any_other:
        case sec_acl_e_type_user:
        case sec_acl_e_type_group:
        case sec_acl_e_type_other_obj:
        case sec_acl_e_type_foreign_other:
        case sec_acl_e_type_foreign_user:
        case sec_acl_e_type_foreign_group:
        case sec_acl_e_type_extended:
            return entry.perms;

        case sec_acl_e_type_group_obj:
        case sec_acl_e_type_user_obj:
        case sec_acl_e_type_mask_obj:
        case sec_acl_e_type_unauthenticated:
        default:
	    /*
	     * We do not support POSIX-compatibility or the
	     * UNAUTHENTICATED ACL entry types.
	     */
            return (sec_acl_permset_t) 0;
    }
}


/*
 * Determine the client's access to the specified object.
 */
void
sec_acl_mgr_get_access (
    sec_acl_mgr_handle_t    sec_acl_mgr,
    sec_id_pac_t            *accessor_info,
    sec_acl_key_t           sec_acl_key,
    uuid_t                  *manager_type_p,
    sec_id_t                *user_obj,
    sec_id_t                *group_obj,
    sec_acl_permset_t       *net_rights,
    error_status_t          *st_p)
{
    sec_acl_list_t      *sec_acl_list;
    sec_acl_t           *sec_acl_p;
    int                 i;              /* For traversing entry list. */
    unsigned int        j;              /* For traversing entry list. */
    int                 user_entry,     /* For keeping track of entries... */
                        foreign_user_entry,
                        other_obj_entry,
                        foreign_other_entry,
                        any_other_entry;
    sec_id_t            *group_id, *realm_id;
    error_status_t      st;
    sec_acl_permset_t   granted, group_access;
    boolean32           chk_loc_groups = false, one_group_found = false;

    /* Retrieve the sec_acl for this key */

    sec_acl_mgr_lookup(NULL, sec_acl_key, manager_type_p,
                        sec_acl_type_object, &sec_acl_list, st_p);
    if (*st_p != rpc_s_ok) {

        if (*st_p == emp_s_not_found)
                *st_p = emp_s_ok;
        *net_rights = (sec_acl_permset_t) 0;
	return;
    }
    else
        sec_acl_p = sec_acl_list->sec_acls[0];

    /*
     *  Only one of each type of entry could possibly match this
     *  principal id, so keep a running tab on if/where each
     *  type of entry is found in the list
     */
    user_entry = foreign_user_entry = other_obj_entry =
    foreign_other_entry = any_other_entry = ENTRY_NOT_FOUND;

    /* PRE-PROCESS the acl entries so we only have to loop
     * through once looking for specific types of entries
     *
     * Note, the accessor may be a member of multiple {foreign_}groups.
     * Therefore, the *group checks must be done below, in a separate
     * pass through the entry list.
     */
    for (i = 0; i < sec_acl_p->num_entries; i++) {

        /* Check for existence of each type of entry, and keep track
         * of where each type was found in the entry list.
         * Don't mark type as found if the associated realm id's
         * are not the same
         */
        switch(sec_acl_p->sec_acl_entries[i].entry_info.entry_type) {

            case sec_acl_e_type_user:
                if ((uuid_equal(&accessor_info->principal.uuid,
                                &sec_acl_p->sec_acl_entries[i].entry_info.
                                 tagged_union.id.uuid,
                                &st)) && (default_realm_eq(i)))
                    user_entry = i;
                break;

            case sec_acl_e_type_foreign_user:
                if ((uuid_equal(&accessor_info->principal.uuid,
                                &sec_acl_p->sec_acl_entries[i].entry_info.
                                 tagged_union.foreign_id.id.uuid,
                                &st)) && (foreign_realm_eq(i)))
                    foreign_user_entry = i;
                break;

            case sec_acl_e_type_other_obj:
                if (default_realm_eq(i))
                    other_obj_entry = i;
                break;

            case sec_acl_e_type_foreign_other:
                if ( uuid_equal( &accessor_info->realm.uuid,
                        &sec_acl_p->sec_acl_entries[i].entry_info.
                         tagged_union.id.uuid, &st))
                   foreign_other_entry = i;
                break;

            case sec_acl_e_type_any_other:
                any_other_entry = i;
                break;

            default:
                break;
        }
    }

    /* Now that we know which entries match the user described in the PAC,
     * check the permissions corresponding to each entry until access is
     * granted or denied by one of them.
     */

    /* USER check */
    if (user_entry != ENTRY_NOT_FOUND) {
        *net_rights = access_granted_by_entry(
		sec_acl_p->sec_acl_entries[user_entry]);
        acl_store_free_acl(&sec_acl_p);
        return;
    }

    /* FOREIGN_USER check */
    if (foreign_user_entry != ENTRY_NOT_FOUND) {
        *net_rights = access_granted_by_entry(
		sec_acl_p->sec_acl_entries[foreign_user_entry]);
        acl_store_free_acl(&sec_acl_p);
        return;
    }

    /* GROUP checks */
    group_access = (sec_acl_permset_t) 0;
    for (i = 0; i < sec_acl_p->num_entries; i++) {

        switch(sec_acl_p->sec_acl_entries[i].entry_info.entry_type) {

            case sec_acl_e_type_group:
            case sec_acl_e_type_foreign_group:

                if (sec_acl_p->sec_acl_entries[i].entry_info.entry_type
                                                    == sec_acl_e_type_group) {
                    /*
                     * The PAC has 2 group lists: one for the local groups
                     * to which the client belongs and one for the foreign
                     * groups to which the client belongs. Figure out which
                     * one we need to search:
                     *
                     * If the client belongs to this ACL's default (local)
                     * cell, then we need to look in the PAC's list of
                     * local groups for a match. Otherwise, look in the
                     * PAC's foreign group list.
                     */
                    chk_loc_groups = default_realm_eq(i);

                    /*
                     * The group that we want to match is stored in the
                     * ACL entry and the cell is the ACL's default cell.
                     */
                    group_id = &sec_acl_p->sec_acl_entries[i].entry_info.
                               tagged_union.id;
                    realm_id = &sec_acl_p->default_realm;

                } else {        /* sec_acl_e_type_foreign_group */

                    /*
                     * If the client belongs to the same cell as that
                     * specified by the ACL entry, then we need to
                     * look in the PAC's local group list. Otherwise,
                     * look in the PAC's foreign group list.
                     */
                    chk_loc_groups = foreign_realm_eq(i);
                    group_id = &sec_acl_p->sec_acl_entries[i].entry_info.
                               tagged_union.foreign_id.id;
                    realm_id = &sec_acl_p->sec_acl_entries[i].entry_info.
                               tagged_union.foreign_id.realm;
                }

                /*
                 * Check either the PAC's list of local groups or the
                 * PAC's list of foreign groups.
                 */
                if (chk_loc_groups) {

                    /*
                     * We are checking the PAC's local group list.
                     *
                     * First, check the primary group.
                     */
                    if (uuid_equal(&accessor_info->group.uuid,
                                    &group_id->uuid, &st) ) {

                        granted = access_granted_by_entry(
                                      sec_acl_p->sec_acl_entries[i]);
                        group_access = (group_access | granted);
                        one_group_found = true;
                    }

                    /*
                     * Check the secondary groups.
                     */
                    for (j = 0; j < accessor_info->num_groups; j++) {

                        if (uuid_equal(&accessor_info->groups[j].uuid,
                                        &group_id->uuid, &st) ) {

                            granted = access_granted_by_entry(
                                      sec_acl_p->sec_acl_entries[i]);
                            group_access = (group_access | granted);
                            one_group_found = true;
                        }
                    }
                } else {

                    /*
                     * We are checking the PAC's foreign group list.
                     */
                    for (j = 0; j < accessor_info->num_foreign_groups; j++) {

                        if ((uuid_equal(&accessor_info->foreign_groups[j].id.uuid,
                                        &group_id->uuid, &st)) &&
                            (uuid_equal(&accessor_info->foreign_groups[j].realm.uuid,
                                        &realm_id->uuid, &st)) ) {

                            granted = access_granted_by_entry(
                                      sec_acl_p->sec_acl_entries[i]);
                            group_access = (group_access | granted);
                            one_group_found = true;
                        }
                    }
                }
                break;

            default:
                break;

        } /* switch (entry type) */

    } /* GROUP check */

    /*
     * At this point, we've gone through all the groups in the PAC.
     * If we've gotten any matching group entres, then
     * group_access specifies the access granted.
     */
    if (one_group_found) {
        *net_rights = group_access;
        acl_store_free_acl(&sec_acl_p);
        return;
    }

    /* OTHER_OBJ check */
    if (other_obj_entry != ENTRY_NOT_FOUND) {
        *net_rights = access_granted_by_entry(
		sec_acl_p->sec_acl_entries[user_entry]);
        acl_store_free_acl(&sec_acl_p);
        return;
    }

    /* FOREIGN_OTHER check */
    if (foreign_other_entry != ENTRY_NOT_FOUND) {
        *net_rights = access_granted_by_entry(
		sec_acl_p->sec_acl_entries[user_entry]);
        acl_store_free_acl(&sec_acl_p);
        return;
    }

    /* ANY_OTHER check */
    if (any_other_entry != ENTRY_NOT_FOUND) {
        *net_rights = access_granted_by_entry(
		sec_acl_p->sec_acl_entries[user_entry]);
        acl_store_free_acl(&sec_acl_p);
        return;
    }

    /*
     * No matching ACL entries were found, no access.
     */
    acl_store_free_acl(&sec_acl_p);
    *net_rights = (sec_acl_permset_t) 0;

}
