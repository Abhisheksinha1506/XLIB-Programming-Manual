/*
 * Copyright Gradient Technologies, Inc. (1991, 1992, 1993, 1994)
 */
/*
 */
/*
 * 
 * 
 */
/* FILE NAME: client.c
 *
 * Example G-3: Client of the Grade Server Application
 * Copyright (c) 1993, Wei Hu
 */

#include "gpa.h"		/* IDL generated include file	      */
#include "win.h"		/* PC-DCE include with new error      */
				/* handler, ERROR_CHECK		      */
#include <dce/binding.h>        /* binding to registry */
#include <dce/pgo.h>            /* registry i/f */
#include <dce/secidmap.h>       /* translate global name -> princ name */


                                /* Have removed the "main() entry point
                                for windows, and now simply call this
                                module from the Added Windows front-end.
 *      main()
 *
 *      Get started, and main loop.

int
main(
        int                             argc,
        char                            *argv[])                      */

int     GetGradeFromServer(
        char    *student_name           /* New function to be called  */ 
)                                       /* from the Windows front-end */

{

    rpc_binding_handle_t            binding_handle;
    unsigned32                      status;
    rpc_ns_handle_t                 import_context;
                            /* Removed next line since we're
                             * getting the student name from the
                             * new Windows client dialog box 
    unsigned_char_t                 *student_name;    */
    gpa_t                           gpa;
    sec_rgy_handle_t                rgy_handle;
    sec_rgy_name_t                  princ_name;
    unsigned_char_t                 *server_princ_name;
    boolean32                       is_member;

    /*                      We've removed this as well since the
                            name is retrieved from the client
                            window. 
    if (argc > 1)
            student_name = (unsigned_char_t *) argv[1];
    else
            student_name = (unsigned_char_t *) "";		*/
                        
    /* 
     * Get server binding from the name space. 
     */

    printf("Locating the Server..."); 

    rpc_ns_binding_import_begin(rpc_c_ns_syntax_dce,
        "/.:/grade", gpa_v1_0_c_ifspec,
        NULL, &import_context, &status);
    ERROR_CHECK (status, "Import begin failed\n");
    rpc_ns_binding_import_next(import_context,
        &binding_handle, &status);
    ERROR_CHECK (status, "Import next failed\n");
    rpc_ns_binding_import_done(&import_context, &status);
    ERROR_CHECK (status, "Import done failed\n");

    /*
     * Determine the server's principal name.
     */
    rpc_ep_resolve_binding (binding_handle, gpa_v1_0_c_ifspec,
            &status);
    ERROR_CHECK (status, "resolve_binding failed\n");

    rpc_mgmt_inq_server_princ_name (binding_handle,
        rpc_c_authn_dce_secret, &server_princ_name, &status);
    ERROR_CHECK (status, "inq_princ_name failed\n");

    /* 
     * Find out if the principal name that is returned by the
     * server is a member of the grade_server group.
     */

    /* Open a registry site for query */
    sec_rgy_site_open_query(NULL, &rgy_handle, &status);
    ERROR_CHECK (status, "rgy_site_open failed\n");

    /* Ask the Security registry to translate the global principal 
       name into a simple principal name.  */
    printf("Query the Registry...");
    sec_id_parse_name (rgy_handle, server_princ_name,
            NULL, NULL, princ_name, NULL, &status);
    ERROR_CHECK (status, "sec_id_parse_name failed\n");

    /* The group membership check. */
    is_member = sec_rgy_pgo_is_member (rgy_handle,
            sec_rgy_domain_group, "grade_server",
            princ_name, &status);
    ERROR_CHECK (status, "is_member failed\n");

    /* We are done with the registry; we can release the
       rgy_handle now. */
    sec_rgy_site_close(rgy_handle, &status);
    ERROR_CHECK (status, "rgy_site_close failed\n");

    /* Make sure that the server is a bona-fide Grade Server. */
    if (! is_member )
    {
        printf ("got an imposter\n");
        return 0;
    }

    /* 
     * Annotate our binding handle for authentication.
     */
    printf ("Define authenticated RPC...");
    rpc_binding_set_auth_info(binding_handle,
        server_princ_name, rpc_c_protect_level_default,
        rpc_c_authn_dce_secret, NULL /*default login context*/,
        rpc_c_authz_dce, &status);
    ERROR_CHECK (status, "binding_set_auth_info failed\n");

    /*
     * Make the actual remote procedure call.
     */
    printf("Get the Grade");
    get_GPA (binding_handle, student_name, &gpa);
    printf ("GPA is: %f\n", gpa);
    /*
     * Turn off the RPC active flag set back in clientw.c
     */
    BackgroundThread = FALSE;
    return 0;
}



