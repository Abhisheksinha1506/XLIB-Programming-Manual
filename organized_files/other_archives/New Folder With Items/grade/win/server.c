/*
 * Copyright Gradient Technologies, Inc. (1991, 1992, 1993, 1994)
 */
/*
 */
/*
 * 
 * 
 */
/* FILE NAME: server.c
 *
 * Example G-4 Server Initialization of the Grade Server Application
 *
 * server main program.
 *
 * Copyright (c) 1993, Wei Hu 
 */

/*
#include <stdio.h>          not needed with windows  */
#include <pthread.h>
#include <dce/keymgmt.h>
#include "gpa.h"
#include "win.h"

#define SERVER_PRINCIPAL_NAME "grade_server_1"
#define KEYTAB "/tmp/gradetab"    /* location of keytab file for the     *
                                   * server                              */
long    result;

void establish_identity();

/*
main (                            * not used with windows port, instead  *
    int   argc,                   * we enter this module from the new    *
    char  *argv[])                * "clientw.c", and call to ServerListen*/

int ServerListen(
    char *server_name
)

{
        unsigned_char_t                 *theserver_name;
        rpc_binding_vector_t            *bind_vector_p;
        unsigned32                      status;
        int                             i;


        /* Register interface with rpc runtime. */

        printf("Registering the server interface...");
        rpc_server_register_if(gpa_v1_0_s_ifspec, NULL,
            NULL, &status);
        ERROR_CHECK (status,"unable to register i/f\n");

        /* We want to use all supported protocol sequences. */
        rpc_server_use_all_protseqs(rpc_c_protseq_max_reqs_default, &status);
        ERROR_CHECK (status,"use_all_protseqs failed\n");

        /*
         * Establish this server's identity by setting up the
         * appropriate login context.
         */
	printf ("Establishing identity...");
        establish_identity (&status);
        ERROR_CHECK (status,"Cannot establish server identity\n");

        /* 
         * Register authentication info with RPC.
         */
        rpc_server_register_auth_info(SERVER_PRINCIPAL_NAME,
            rpc_c_authn_dce_secret, NULL /*default key retrieval function*/,
            KEYTAB, &status);
        ERROR_CHECK (status,"server_register_auth_info failed\n");

        /*
         * Continue with the normal initialization sequence.
         * Get our bindings...
         */
        rpc_server_inq_bindings(&bind_vector_p, &status);
        ERROR_CHECK (status,"server_inq_bindings failed\n");

        /* Register binding information with the endpoint map. */
        rpc_ep_register(gpa_v1_0_s_ifspec, bind_vector_p,
            NULL,
            (unsigned_char_t *)"GPA server, version 1.0", &status);
        ERROR_CHECK (status,"ep_register failed\n");

        /* 
         * Export binding information into the namespace. 
         */
	printf ("Export bindings to namespace...");
        rpc_ns_binding_export(rpc_c_ns_syntax_dce, "/.:/grade",
            gpa_v1_0_s_ifspec, bind_vector_p,
            NULL, &status);
        ERROR_CHECK (status,"export failed\n");

        /* Listen for remote calls. */
        printf ("Server ready.\n");
        rpc_server_listen(rpc_c_listen_max_calls_default, &status);
        ERROR_CHECK (status,"server_listen failed\n");

        /* We don't expect to return from the listen loop. */
        printf ("Unexpected return from rpc_server_listen\n");

                                        /* following two calls added for
                                         * windows, to close down the dialog
                                         * window when the server listen
                                         * either fails, or is terminated. */
        EndDialog (hwndGradeDlg,0);
        PostMessage (hwnd, WM_DESTROY, 0 ,0);
        return 0;
}

/*
 * establish_identity.
 *
 * Internal routine to establish this server as the grade_server_1
 * principal.
 */
#include <dce/seclgn.h>      

void establish_identity (o_status)
error_status_t *o_status;
{
    static sec_login_handle_t  login_context;
    sec_login_auth_src_t auth_src;
    void                *server_key;
    error_status_t      status;
    boolean32           identity_valid;
    boolean32           reset_passwd;
    pthread_t           key_mgmt_thread;
    void                key_mgmt_rtn ();

    /* Add this simple call before the server creates a network
       identity for itself.  With PC-DCE, this new identity
       will replace any existing context generated with a prior
       DCE_LOGIN                                                */

    DCERegisterServerName("Grade_Server_Context");


    /*
     * Set up the network identity for this server principal.
     * The network credentials obtained are seald and must be
     * unsealed with the server's secret key before they can
     * be used.
     */
    sec_login_setup_identity(SERVER_PRINCIPAL_NAME,
                             sec_login_no_flags,
                             &login_context, &status);
    ERROR_CHECK (status,"unable to set up identity\n");

    /* 
     * Retrieve the server's secret key from the private keytab
     * file. 
     */
    sec_key_mgmt_get_key(rpc_c_authn_dce_secret, KEYTAB,
                        SERVER_PRINCIPAL_NAME, 
                        0,  /* return most recent version */
                        &server_key, &status);
    ERROR_CHECK (status,"unable to retrive key\n");

    /* 
     * Unseal the network identity using the server's secret key. 
     */
    identity_valid = sec_login_validate_identity(login_context, 
                     server_key, &reset_passwd, &auth_src, &status);

    /*
     * Free the secret key as soon as we are done with it.
     */
    sec_key_mgmt_free_key (server_key, &status);
    ERROR_CHECK (status,"unable to free key\n");

    if (identity_valid)
    {
        /* 
         * Make sure that the server identity was validated by 
         * the network -
         * i.e., the security server, instead of local data. 
         */
        if (auth_src != sec_login_auth_src_network)
        {
            printf ("Server has no network credentials\n");
            return;
        }

        /* 
         * We make this login context the default for this process. 
         */
        sec_login_set_context(login_context, &status);
        ERROR_CHECK (status,"unable to set login context\n");

        /* 
         * Start up a thread to manage our secret key.
         */

        if (( pthread_create (&key_mgmt_thread, pthread_attr_default,
                              (pthread_startroutine_t) key_mgmt_rtn, 
                              (pthread_addr_t)NULL) ) == -1)
            return;
        *o_status = status;
    }
    else
    {
        error_status_t temp_status;

        ERROR_CHECK (status,"unable to validate network identity\n");

        /* Reclaim the storage */
        sec_login_purge_context (&login_context, &temp_status);
        ERROR_CHECK (temp_status,"unable to purge login context\n");

        *o_status = status;
        return;
    }
}

/*
 * A thread to periodically change the server's secret key.
 */
void key_mgmt_rtn ()
{
    error_status_t  status;

    printf ("key mgmt thread started up...");
    while (1)
    {
        sec_key_mgmt_manage_key (rpc_c_authn_dce_secret,
            KEYTAB, SERVER_PRINCIPAL_NAME, &status);
        ERROR_CHECK (status,"key mgmt failure\n");   
    }
    
}

