/* FILE NAME: server.c
 *
 * Server Initialization of the Grade Server Application
 *
 * server main program.
 *
 * This version establishes the server's own identity.
 */

#include <stdio.h>
#include <pthread.h>
#include <bstring.h>
#include <string.h>
#include "emp_db.h"
#include "chk_stat.h"

extern void emp_db_init (void);
extern void establish_identity (error_status_t *o_status);


int
main(
	int				argc,
	char				*argv[])
{
	unsigned_char_t			*server_name;
	rpc_binding_vector_t		*bind_vector_p;
	unsigned32			status;

	establish_identity (&status);
	CHECK_STATUS (status, "cannot establish identity", ABORT);

	/* Initialize local state. */
	emp_db_init();


#define SERVER_PRINC_NAME "emp_db_server"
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
	CHECK_STATUS (status,"unable to register i/f",ABORT);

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
	 * Export binding information into the namespace. 
	 */
	rpc_ns_binding_export(rpc_c_ns_syntax_dce, "/.:/subsys/emp_db",
	    emp_db_v1_0_s_ifspec, bind_vector_p,
	    NULL, &status);
	CHECK_STATUS (status,"export failed",ABORT);

	/* Listen for remote calls. */
	fprintf(stderr, "Server ready.\n");
	rpc_server_listen(rpc_c_listen_max_calls_default, &status);
	CHECK_STATUS (status,"server_listen failed",ABORT);

	/* We don't expect to return from the listen loop. */
	fprintf(stderr, "Unexpected return from rpc_server_listen");
	exit(1);
}
