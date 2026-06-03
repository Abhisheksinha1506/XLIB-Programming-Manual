/*
 * FILE NAME: ref_mon.c
 *
 * Reference monitor for the employee database application.
 * PAC-based authorization.
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <bstring.h>

#include "emp_db.h"
#include "chk_stat.h"

#include <dce/binding.h>        /* binding to registry */
#include <dce/pgo.h>            /* registry i/f */
#include <dce/secidmap.h>       /* translate global name -> princ name */

#include <dce/id_base.h>

#include "ref_mon.h"

extern int emp_db_present (char    *client_name);
extern char *emp_db_cell;


/*
 * See if group_uuid is among the local group list in the pac.
 */
int
is_member (sec_id_pac_t			*pac,
	   uuid_t			*group_uuid)
{
	int		i;
	sec_id_t	*group;
	unsigned32	status;

	group = pac->groups;
	for (i=0; i < pac->num_groups; i++) {
		if (uuid_equal (&group->uuid, group_uuid, &status))
			return 1;
		CHECK_STATUS (status, "uuid_equal failed", ABORT);
		group++;
	}
	return 0;
}


int
client_is_authorized (
	handle_t	handle,
	access_type_t	operation,
	emp_db_field_t	emp_name)
{
	unsigned_char_t     *server_principal_name;
	sec_rgy_name_t	    client_principal_name;
	sec_id_pac_format_v1_t	*pac;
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

	/*
	 * An administrator can read or write any record.
	 */
	if (is_member (pac, &emp_db_admin_group_uuid)) {
		return 1;
	}


	if (operation == OP_READ) {
		/*
		 * We allow read access to any client that is in the
		 * database.
		 */
		return (is_member (pac, &emp_db_user_group_uuid));
	}
	else {
		/*
		 * A client can also update its own record,
		 * provided that the client is already in the
		 * database.
		 */

		/*
		 * Convert the principal uuid into a name.
		 * Note that this call returns a cell-relative name.
		 */
		sec_rgy_pgo_id_to_name (emp_db_rgy_handle,
	                    sec_rgy_domain_person,
	                    &(pac->principal.uuid),
	                    client_principal_name,
	                    &status);
		CHECK_STATUS (status, "pgo_id_to_name failed", ABORT);

		return ((is_member (pac, &emp_db_user_group_uuid)) && 
			((strcmp (client_principal_name, emp_name)) == 0));
	}

}
