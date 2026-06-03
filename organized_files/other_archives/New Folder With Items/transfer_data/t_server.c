/* FILE NAME: t_server.c */
#include <stdio.h>
#include "transfer_data.h"             /* header created by the idl compiler */
#include "check_status.h"              /* contains the CHECK_STATUS macro    */
main ()
{
   unsigned32             status;          /* error status (nbase.h)         */
   rpc_binding_vector_t   *binding_vector; /* binding handle list (rpcbase.h)*/

   rpc_server_register_if(       /* register interface with the RPC runtime */
      transfer_data_v1_0_s_ifspec, /* handle to interface specification     */
      NULL,                     
      NULL,                     
      &status                   /* error status */
   );
   CHECK_STATUS(status, "Can't register interface\n", ABORT);

   rpc_server_use_all_protseqs(            /* establish protocol sequences  */
      rpc_c_protseq_max_reqs_default,      /* queue length for remote calls */
      &status
   );
   CHECK_STATUS(status, "Can't establish protocol sequences\n", ABORT);

   rpc_server_inq_bindings(     /* get set of this server's binding handles */
      &binding_vector,
      &status
   ); 
   CHECK_STATUS(status, "Can't get binding handles\n", ABORT);

   rpc_ep_register(                   /* add endpoint to local endpoint map */
      transfer_data_v1_0_s_ifspec,    /* handle to interface specification  */
      binding_vector,                 /* vector of server binding handles   */
      NULL,                           /* no object UUIDs to register        */
      (unsigned_char_t *)"transfer_data server",              /* annotation */
      &status 
   );
   CHECK_STATUS(status, "Can't add endpoints to local endpoint map:", ABORT);

   puts("Listening for remote procedure calls...");
   TRY
      rpc_server_listen(                   /* listen for remote calls       */
         rpc_c_listen_max_calls_default,   /* number of threads             */
         &status
      );
      CHECK_STATUS(status, "rpc listen failed:", RESUME);
   FINALLY
      puts("Removing endpoints from local endpoint map.");
      rpc_ep_unregister(     /* remove endpoints from local endpoint map    */
         transfer_data_v1_0_s_ifspec, /* handle to interface specification  */
         binding_vector,             /* vector of server binding handles    */
         NULL,                       /* no object UUIDs to unregister       */
         &status 
      );
      CHECK_STATUS(status,"Can't remove endpoints from endpoint map:",RESUME);

      rpc_binding_vector_free(               /* free set of binding handles */
         &binding_vector,
         &status
      ); 
      CHECK_STATUS(status, "Can't free binding handles and vector\n", ABORT);
   ENDTRY
}
