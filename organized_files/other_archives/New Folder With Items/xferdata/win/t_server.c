/*
 * Copyright Gradient Technologies, Inc. (1991, 1992, 1993, 1994)
 */
/*
 */
/*
 * 
 * 
 */
/* FILE NAME: t_server.c */
#include <stdio.h>
#include "x_data.h"             /* header created by the idl compiler */
#include "chk_stat.h"              /* contains the ERROR_CHECK macro    */
#include "win.h"

/*
main ()
                                     * we comment out the normal entry point
                                     * main(), and replace with the simple
                                     * function name called from our new
                                     * windows dialog box.                   */
int ServerListen()
{
   unsigned32             status;          /* error status (nbase.h)         */
   rpc_binding_vector_t   *binding_vector; /* binding handle list (rpcbase.h)*/

   printf ("Registering the interface");
   rpc_server_register_if(       /* register interface with the RPC runtime */
      transfer_data_v1_0_s_ifspec, /* handle to interface specification     */
      NULL,                     
      NULL,                     
      &status                   /* error status */
   );
   ERROR_CHECK(status, "Can't register interface\n");

   rpc_server_use_all_protseqs(            /* establish protocol sequences  */
      rpc_c_protseq_max_reqs_default,      /* queue length for remote calls */
      &status
   );
   ERROR_CHECK(status, "Can't establish protocol sequences\n");

   rpc_server_inq_bindings(     /* get set of this server's binding handles */
      &binding_vector,
      &status
   ); 
   ERROR_CHECK(status, "Can't get binding handles\n");

   printf ("Add the endpoint to the local map");
   rpc_ep_register(                   /* add endpoint to local endpoint map */
      transfer_data_v1_0_s_ifspec,    /* handle to interface specification  */
      binding_vector,                 /* vector of server binding handles   */
      NULL,                           /* no object UUIDs to register        */
      (unsigned_char_t *)"transfer_data server",              /* annotation */
      &status 
   );
   ERROR_CHECK(status, "Can't add endpoints to local endpoint map:");

   printf("Listening for remote procedure calls...");
   TRY
      rpc_server_listen(                   /* listen for remote calls       */
         rpc_c_listen_max_calls_default,   /* number of threads             */
         &status
      );
      ERROR_CHECK(status, "rpc listen failed:");
   FINALLY
      printf("Removing endpoints from local endpoint map.");
      rpc_ep_unregister(     /* remove endpoints from local endpoint map    */
         transfer_data_v1_0_s_ifspec, /* handle to interface specification  */
         binding_vector,             /* vector of server binding handles    */
         NULL,                       /* no object UUIDs to unregister       */
         &status 
      );
      ERROR_CHECK(status,"Can't remove endpoints from endpoint map:");

      rpc_binding_vector_free(               /* free set of binding handles */
         &binding_vector,
         &status
      ); 
      ERROR_CHECK(status, "Can't free binding handles and vector\n");
   ENDTRY

                                        /* following two calls added for
                                         * windows, to close down the dialog
                                         * window when the server listen
                                         * either fails, or is terminated. */
      EndDialog (hwndXferDlg,0);
      PostMessage (hwnd, WM_DESTROY, 0 ,0);

}
