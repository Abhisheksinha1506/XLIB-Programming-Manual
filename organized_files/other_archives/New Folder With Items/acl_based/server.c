/* FILE NAME: server.c
 *
 * Server Initialization of the Grade Server Application
 * ACL version.
 *
 * server main program.
 *
 */

#include <stdio.h>
#include <pthread.h>
#include <string.h>
#include "emp_db.h"
#include "chk_stat.h"

extern void emp_db_init (void);
extern void establish_identity (error_status_t *o_status);

#include "rdaclif.h"

extern uuid_t   emp_db_acl_mgr_uuid;
extern uuid_t   emp_db_entry_acl_mgr_uuid;

int
main(
	int				argc,
	char				*argv[])
{
	unsigned_char_t			*server_name;
	rpc_binding_vector_t		*bind_vector_p;
	unsigned32			status;
	uuid_vector_t			*obj_uuids;

	establish_identity (&status);
	CHECK_STATUS (status, "cannot establish identity", ABORT);

	/* Initialize local state. */
	emp_db_init();


#define SERVER_PRINC_NAME "/.:/emp_db_server"
#define KEYTAB "/usr/people/emp_db_server/emp_db_keytab"

	/*
	 * Register authentication info with RPC.
	 */
	rpc_server_register_auth_info(SERVER_PRINC_NAME,
	    rpc_c_authn_dce_secret, NULL /*default key retrieval function*/,
	    KEYTAB, &status);
	CHECK_STATUS (status,"server_register_auth_info failed",ABORT);

	/* Register interface with rpc runtime. */

	rpc_server_register_if(emp_db_v1_0_s_ifspec, NULL, NULL, &status);
	CHECK_STATUS (status,"unable to register emp_db i/f",ABORT);


	/* Register the ACL manager interface. */

	rpc_server_register_if(rdaclif_v0_0_s_ifspec, NULL, NULL, &status);
	CHECK_STATUS (status,"unable to register rdacl i/f",ABORT);

	/* We want to use all supported protocol sequences. */

	rpc_server_use_all_protseqs(rpc_c_protseq_max_reqs_default, &status);
	CHECK_STATUS (status,"use_all_protseqs failed",ABORT);

	/* Get our bindings. */

	rpc_server_inq_bindings(&bind_vector_p, &status);
	CHECK_STATUS (status,"server_inq_bindings failed",ABORT);

	/* Register binding information with the endpoint map. */

	rpc_ep_register(emp_db_v1_0_s_ifspec, bind_vector_p,
	    NULL,
	    (unsigned_char_t *)"Employee database server, version 1.0",
	    &status);
	CHECK_STATUS (status,"ep_register failed",ABORT);

	/*
	 * Register an object UUID with our manager code.
	 */
	obj_uuids = (uuid_vector_t *) malloc (sizeof(uuid_vector_t));
	obj_uuids->count = 1;
	obj_uuids->uuid[0] = &emp_db_acl_mgr_uuid;
	rpc_ep_register(rdaclif_v0_0_s_ifspec,
	                bind_vector_p,
	                obj_uuids,
	                "emp_db ACL manager, version 1.0",
	                &status);
	CHECK_STATUS (status,"ep_register failed",ABORT);

	/* 
	 * Export binding information into the namespace. 
	 */
	rpc_ns_binding_export(rpc_c_ns_syntax_dce, "/.:/subsys/emp_db",
	    emp_db_v1_0_s_ifspec, bind_vector_p,
	    NULL, &status);
	CHECK_STATUS (status,"export failed",ABORT);

	/*
	 * Export the emp_db ACL manager interfaces.
	 */ 
	rpc_ns_binding_export(rpc_c_ns_syntax_dce, "/.:/subsys/emp_db",
	        rdaclif_v0_0_s_ifspec, bind_vector_p,
	        obj_uuids, &status);
	CHECK_STATUS (status, "export failed", ABORT);

	/* Listen for remote calls. */
	fprintf(stderr, "Server ready.\n");
	rpc_server_listen(rpc_c_listen_max_calls_default, &status);
	CHECK_STATUS (status,"server_listen failed",ABORT);

	/* We don't expect to return from the listen loop. */
	fprintf(stderr, "Unexpected return from rpc_server_listen");
	exit(1);
}
