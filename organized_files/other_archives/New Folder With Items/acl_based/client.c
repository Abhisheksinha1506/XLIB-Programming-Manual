/* FILE NAME: client.c
 *
 * Client of the Employee Database Application
 */

#include "emp_db.h"
#include "chk_stat.h"
#include <stdio.h>
#include <stdlib.h>

#include <dce/binding.h>
#include <dce/pgo.h>
#include <dce/secidmap.h>  

void print_status (unsigned  status);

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

	unsigned32			status;
	handle_t			binding_handle;
	rpc_ns_handle_t			import_context;
	emp_db_field_t			emp_name;
	emp_record_t			emp_record;
	char				command[5];
	sec_rgy_handle_t                rgy_handle;
	unsigned_char_t                 *server_princ_name;
	sec_rgy_name_t			princ_name;
	int				is_member;

	/* 
	 * Get server binding from the name space. 
	 */

	rpc_ns_binding_import_begin(rpc_c_ns_syntax_dce,
		"/.:/subsys/emp_db", emp_db_v1_0_c_ifspec,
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
	rpc_ep_resolve_binding (binding_handle, emp_db_v1_0_c_ifspec,
	        &status);
	CHECK_STATUS (status, "resolve_binding failed", ABORT);

	rpc_mgmt_inq_server_princ_name (binding_handle,
		rpc_c_authn_dce_secret,
		&server_princ_name, &status);
	CHECK_STATUS (status, "inq_princ_name failed", ABORT);

	/*
	 * Find out if the principal is a member of the emp_db_server
	 * group.
	 */

	/*
	 * Open a registry site for query.
	 */
	sec_rgy_site_open ("/.:", &rgy_handle, &status);
	CHECK_STATUS (status, "rgy_site_open failed", ABORT);

	/*
	 * Ask the Security registry to translate the global principal
	 * name into a simple principal name.
	 */
	sec_id_parse_name (rgy_handle, server_princ_name,
	        NULL, NULL, princ_name, NULL, &status);
	CHECK_STATUS (status, "sec_id_parse_name failed", ABORT);

	/*
	 * The group membership check.
	 */
	is_member = sec_rgy_pgo_is_member (rgy_handle,
	        sec_rgy_domain_group, "emp_db_server",
	        princ_name, &status);
	CHECK_STATUS (status, "is_member failed", ABORT);

	/*
	 * We are done with the registry; we can release the rgy_handle.
	 */
	sec_rgy_site_close(rgy_handle, &status);
	CHECK_STATUS (status, "rgy_site_close failed", ABORT);

	if (! is_member) {
		fprintf (stderr, "Got an imposter, please report this!\n");
		exit (1);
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
	 * Enter our command loop.
	 */
	while (1) {

		printf ("Ready> ");
		scanf ("%s", &command);

		switch (command[0]) {
			case 'q':	/* query */ 
				printf ("name:");
				scanf ("%s", (char *)emp_name);
				emp_db_query (binding_handle,
					emp_name, &emp_record, &status);
				if (status == emp_s_ok)
					printf ("mail stop: %s, phone: %s\n",
						emp_record.emp_mailstop,
						emp_record.emp_phone_number);
				else
					print_status (status);
				break;

			case 'i':
				printf ("name: ");
				scanf ("%s", emp_record.emp_name);
				printf ("mailstop: ");
				scanf ("%s", emp_record.emp_mailstop);
				printf ("phone: ");
				scanf ("%s", emp_record.emp_phone_number);
				emp_db_insert (binding_handle,
					emp_record, &status);
				print_status (status);
				break;

			case 'm':
	                        printf ("name: ");
	                        scanf ("%s", emp_record.emp_name);
	                        printf ("mailstop: ");
	                        scanf ("%s", emp_record.emp_mailstop);
	                        printf ("phone: ");
	                        scanf ("%s", emp_record.emp_phone_number);
	                        emp_db_modify (binding_handle,
	                                emp_record, &status);
				print_status (status);
	                        break;


			case 'd':
				printf ("name:");
				scanf ("%s", emp_name);
				emp_db_delete (binding_handle,
	                                emp_name, &status);
				print_status (status);
				break;

			case 'e':
				exit(0);
				break;

			default:
				fflush (stdin);

				printf ("\n");
				printf ("q - query emp_name\n");
				printf (
				  "i - insert emp_name mailstop phone_no\n");
				printf (
				  "m - modify emp_name mailstop phone_no\n");
				printf ("d - delete emp_name\n");
				printf ("e - exit\n");
				break;
					
		}
	}
}


void
print_status (unsigned	status)
{
	switch (status) {
		case emp_s_ok:
			printf ("Ok\n");
			break;
		case emp_s_not_found:
			printf ("Record not found\n");
			break;
		case emp_s_exists:
			printf ("Record already exists\n");
			break;
		case emp_s_nospace:
			printf ("Too many records\n");
			break;
		case emp_s_not_authorized:
			printf ("Not authorized for operation\n");
			break;
		case emp_s_unknown_name:
			printf ("Unknown name\n");
			break;
		default:
			printf ("Unknown return code\n");
			break;
	}
}

