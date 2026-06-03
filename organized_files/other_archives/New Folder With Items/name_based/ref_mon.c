/*
 * FILE NAME: ref_mon.c
 *
 * Reference monitor for the employee database application.
 *
 * This version uses name-based authorization.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <bstring.h>

#include "emp_db.h"
#include "ref_mon.h"
#include "chk_stat.h"

extern int emp_db_present (char    *client_name);
extern char *emp_db_cell;


int
client_is_authorized (
	handle_t	handle,
	access_type_t	operation,
	emp_db_field_t	emp_name)
{
	unsigned_char_t     *server_principal_name;
	unsigned_char_t     *client_principal_name;
	unsigned32          protection_level;
	unsigned32          authn_svc;
	unsigned32          authz_svc;
	unsigned32	    status;
	char		    *client;

	/*
	 * Check the authentication parameters that the client
	 * selected for this call.
	 */
	rpc_binding_inq_auth_client (handle, 
	(rpc_authz_handle_t *) &client_principal_name,
		&server_principal_name, &protection_level, &authn_svc,
		&authz_svc, &status);
	CHECK_STATUS (status, "inq_auth_client failed", ABORT);

	/*
	 * Make sure that the caller has specified the required
	 * level of protection, authentication, and authorization.
	 */
	if (! ((protection_level == rpc_c_protect_level_pkt_integ) &&
	       (authn_svc == rpc_c_authn_dce_secret) &&
	       (authz_svc == rpc_c_authz_name)))
		return 0;

	/*
	 * Strip off the cell name from the client principal name
	 * if it matches the local cell name.
	 */
	if (strncmp (client_principal_name, emp_db_cell, strlen(emp_db_cell))
		== 0) {
		client = &client_principal_name[strlen(emp_db_cell)+1];
	}
	else
		return 0;

	/*
	 * The administrator can read or write any record.
	 */
	if (strcmp (client, "emp_db_administrator") == 0)
		return 1;

	if (operation == OP_READ) {
		/*
		 * We allow read access to any client that is in the
		 * database.
		 */
		return (emp_db_present (client));
	}
	else {
		/*
		 * A client can also update its own record,
		 * provided that the client is already in the
		 * database.
		 */
		return ((emp_db_present (client)) && 
			((strcmp (client, emp_name)) == 0));
	}

}
