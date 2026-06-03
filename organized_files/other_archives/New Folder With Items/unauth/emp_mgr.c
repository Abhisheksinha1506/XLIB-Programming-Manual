/*
 * FILE NAME: emp_mgr.c
 *
 * Manager routines for the employee database server.
 *
 * No authentication and no authorization.
 */

#include <stdio.h>
#include <string.h>
#include <bstring.h>
#include <pthread.h>

#include "emp_db.h"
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


void
emp_db_init (void)
{
	unsigned	i;

	pthread_mutex_init (&emp_db_mutex, pthread_mutexattr_default);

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
