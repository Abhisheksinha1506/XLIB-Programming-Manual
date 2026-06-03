/*
 * FILE NAME: emp_mgr.c
 *
 * Manager routines for the employee database server.
 * This version uses PAC-based authorization.
 *
 */

#include <stdio.h>
#include <string.h>
#include <bstring.h>
#include <pthread.h>
#include <dce/dce_cf.h>

#include "emp_db.h"
#include <dce/binding.h>
#include <dce/pgo.h>
#include <dce/secidmap.h>
#include "ref_mon.h"
#include "chk_stat.h"

/*
 * Make our database just an array of DATABASE_SIZE entries.
 */
#define DATABASE_SIZE 1000
emp_record_t	emp_database[DATABASE_SIZE];

/*
 * Some initial entries for the database.
 */
emp_record_t	init_db_entries[] = {
	{ "marty_hu", "7L-500", "3-1947" },
	{ "kevin_hu", "7L-802", "3-1322" },
	{ "kelly_king", "8U-100", "4-1123" },
	{ "anthony", "9U-200", "3-1522" },
	{ "", "", "" }
};

/*
 * Mutex to serialize access to the database.
 */
pthread_mutex_t emp_db_mutex;

/*
 * Cached copy of the cell name.
 */
char *emp_db_cell = NULL;

/*
 * Cached pointer to the Security Registry.
 */
sec_rgy_handle_t  emp_db_rgy_handle = NULL;

/*
 * uuid for the emp_db_admin and emp_db_user groups.
 */
uuid_t	emp_db_admin_group_uuid;
uuid_t	emp_db_user_group_uuid;


void
emp_db_init (void)
{
	unsigned	i;
	error_status_t	status;

	pthread_mutex_init (&emp_db_mutex, pthread_mutexattr_default);

	dce_cf_get_cell_name (&emp_db_cell, &status);
	CHECK_STATUS (status, "dce_cf_get_cell_name failure",ABORT);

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
		"emp_db_user_group",
		&emp_db_user_group_uuid,
		&status);
	CHECK_STATUS (status, "pgo_name_to_id failed", ABORT);

	sec_rgy_pgo_name_to_id (emp_db_rgy_handle,
	        sec_rgy_domain_group,
	        "emp_db_admin_group",
	        &emp_db_admin_group_uuid,
	        &status);
	CHECK_STATUS (status, "pgo_name_to_id failed", ABORT);


	bzero (emp_database, sizeof(emp_record_t) * DATABASE_SIZE);

	for (i=0; init_db_entries[i].emp_name[0] != '\0'; i++) {
		emp_database[i] = init_db_entries[i];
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

	if (! client_is_authorized (handle, OP_WRITE, emp_record.emp_name)) {
	        *emp_status = emp_s_not_authorized;
		pthread_mutex_unlock (&emp_db_mutex);
		return;
	}

	/*
	 * Make sure entry is not already in the database.
	 */
	for (i=0; i < DATABASE_SIZE; i++) {
		if (strcmp (emp_database[i].emp_name, 
			    emp_record.emp_name) == 0) {
			*emp_status = emp_s_exists;
			pthread_mutex_unlock (&emp_db_mutex);
			return;
		}
	}

	/*
	 * Now copy the record into the first empty entry.
	 */
	for (i=0; i < DATABASE_SIZE; i++) {
		if (emp_database[i].emp_name[0] == '\0') {
			emp_database[i] = emp_record;
			*emp_status = emp_s_ok;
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

	for (i=0; i < DATABASE_SIZE; i++) {
	        if (strcmp (emp_database[i].emp_name,
	                    emp_record.emp_name) == 0) {
	                emp_database[i] = emp_record;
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

	for (i=0; i < DATABASE_SIZE; i++) {
	        if (strcmp (emp_database[i].emp_name,
	                    emp_name) == 0) {
			bzero (&emp_database[i], sizeof(emp_record_t));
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
	        *emp_status = emp_s_not_authorized;
		pthread_mutex_unlock (&emp_db_mutex);
		return;
	}

	for (i=0; i < DATABASE_SIZE; i++) {
	        if (strcmp (emp_database[i].emp_name,
	                    emp_name) == 0) {
	                *emp_record = emp_database[i];
	                *emp_status = emp_s_ok;
			pthread_mutex_unlock (&emp_db_mutex);
			return;
	        }
	}

	*emp_status = emp_s_not_found;
	pthread_mutex_unlock (&emp_db_mutex);
	return;

}


/*
 * Local call, for use by reference monitor.
 * This assumes that the caller has the mutex locked.
 */
int
emp_db_present (char    *client_name)
{
	unsigned        i;

	/*
	 * Make sure entry is not already in the database.
	 */
	for (i=0; i < DATABASE_SIZE; i++) {
	        if (strncmp (emp_database[i].emp_name, client_name,
	                     EMP_DB_MAX_LEN) == 0)
	                return 1;
	}
	return 0;
}
