/* FILE NAME: client.c
 *
 * Example G-3: Client of the Grade Server Application
 * Copyright (c) 1993, Wei Hu
 */

#include <stdio.h>
#include "gpa.h"
#include "check_status.h"

#include <dce/binding.h>	/* binding to registry */
#include <dce/pgo.h>		/* registry i/f */
#include <dce/secidmap.h>	/* translate global name -> princ name */


/*
 *	main()
 *
 *	Get started, and main loop.
 */

int
main(
	int				argc,
	char				*argv[])
{

	rpc_binding_handle_t		binding_handle;
	unsigned32			status;
	rpc_ns_handle_t			import_context;
	unsigned_char_t			*student_name;
	gpa_t				gpa;
	sec_rgy_handle_t		rgy_handle;
	sec_rgy_name_t			princ_name;
	unsigned_char_t			*server_princ_name;
	boolean32			is_member;

	/* Get input args. */
	if (argc > 1)
		student_name = (unsigned_char_t *) argv[1];
	else
		student_name = (unsigned_char_t *) "";

	/*
	 * Get server binding from the name space.
	 */

	rpc_ns_binding_import_begin(rpc_c_ns_syntax_dce,
	    "/.:/grade", gpa_v1_0_c_ifspec,
	    NULL, &import_context, &status);
	CHECK_STATUS (status, "Import begin failed", ABORT);
	rpc_ns_binding_import_next(import_context,
	    &binding_handle, &status);
	CHECK_STATUS (status, "Import next failed", ABORT);
	rpc_ns_binding_import_done(&import_context, &status);
	CHECK_STATUS (status, "Import done failed", ABORT);

	/*
	 * Determine the server's principal name.
	 */
	rpc_ep_resolve_binding (binding_handle, gpa_v1_0_c_ifspec,
		&status);
	CHECK_STATUS (status, "resolve_binding failed", ABORT);

	rpc_mgmt_inq_server_princ_name (binding_handle,
	    rpc_c_authn_dce_secret, &server_princ_name, &status);
	CHECK_STATUS (status, "inq_princ_name failed", ABORT);

	/*
	 * Find out if the principal name that is returned by the
	 * server is a member of the grade_server group.
	 */

	/* Open a registry site for query */
	sec_rgy_site_open_query(NULL, &rgy_handle, &status);
	CHECK_STATUS (status, "rgy_site_open failed", ABORT);

        /* Ask the Security registry to translate the global principal
	   name into a simple principal name.  */
	sec_id_parse_name (rgy_handle, server_princ_name,
		NULL, NULL, princ_name, NULL, &status);
	CHECK_STATUS (status, "sec_id_parse_name failed", ABORT);

	/* The group membership check. */
	is_member = sec_rgy_pgo_is_member (rgy_handle,
		sec_rgy_domain_group, "grade_server",
		princ_name, &status);
	CHECK_STATUS (status, "is_member failed", ABORT);

	/* We are done with the registry; we can release the
	   rgy_handle now. */
	sec_rgy_site_close(rgy_handle, &status);
	CHECK_STATUS (status, "rgy_site_close failed", ABORT);

	/* Make sure that the server is a bona-fide Grade Server. */
	if (! is_member )
	{
	    fprintf (stderr, "got an imposter\n");
	    exit(1);
	}

	/*
	 * Annotate our binding handle for authentication.
	 */
	rpc_binding_set_auth_info(binding_handle,
	    server_princ_name, rpc_c_protect_level_default,
	    rpc_c_authn_dce_secret, NULL /*default login context*/,
	    rpc_c_authz_dce, &status);
	CHECK_STATUS (status, "binding_set_auth_info failed", ABORT);

	/*
	 * Make the actual remote procedure call.
	 */
	get_GPA (binding_handle, student_name, &gpa);
	fprintf (stderr, "GPA is: %f\n", gpa);
	exit (0);
}
