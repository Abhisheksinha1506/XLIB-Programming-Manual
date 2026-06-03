/* FILE NAME: server.c */
#include <stdio.h>
#include "arithmetic.h"               /* header created by the idl compiler */
#include "check_status.h"             /* header with the CHECK_STATUS macro */

main ()
{
   unsigned32           status;                   /* error status (nbase.h) */
   rpc_binding_vector_t *binding_vector; /*set of binding handles(rpcbase.h)*/
   unsigned_char_t      *entry_name; /*entry name for name service (lbase.h)*/
   char *getenv();

   rpc_server_register_if(     /* register interface with the RPC runtime */
      arithmetic_v0_0_s_ifspec,   /* interface specification (arithmetic.h) */
      NULL, 
      NULL,                     
      &status                                               /* error status */
   );
   CHECK_STATUS(status, "Can't register interface\n", ABORT);

   rpc_server_use_all_protseqs(             /* create binding information */
      rpc_c_protseq_max_reqs_default,   /* queue size for calls (rpcbase.h) */
      &status
   );
   CHECK_STATUS(status, "Can't create binding information\n", ABORT);

   rpc_server_inq_bindings(   /* obtain this server's binding information */
      &binding_vector,
      &status
   ); 
   CHECK_STATUS(status, "Can't get binding information\n", ABORT);

   entry_name = (unsigned_char_t *)getenv("ARITHMETIC_SERVER_ENTRY");
   rpc_ns_binding_export(       /* export entry to name service database  */
      rpc_c_ns_syntax_default,     /* syntax of the entry name  (rpcbase.h) */
      entry_name,                  /* entry name for name service           */
      arithmetic_v0_0_s_ifspec,    /* interface specification (arithmetic.h)*/
      binding_vector,              /* the set of server binding handles     */
      NULL,
      &status 
   );
   CHECK_STATUS(status, "Can't export to name service database\n", ABORT);

   rpc_ep_register(           /* register endpoints in local endpoint map */
      arithmetic_v0_0_s_ifspec,   /* interface specification (arithmetic.h) */
      binding_vector,             /* the set of server binding handles      */
      NULL,                     
      NULL,                       
      &status 
   );
   CHECK_STATUS(status, "Can't add address to the endpoint map\n", ABORT);
   
   rpc_binding_vector_free(         /* free set of server binding handles */
      &binding_vector,
      &status
   ); 
   CHECK_STATUS(status, "Can't free binding handles and vector\n", ABORT);

   puts("Listening for remote procedure calls...");
   rpc_server_listen(                         /* listen for remote calls  */
      rpc_c_listen_max_calls_default, /*concurrent calls to server (rpcbase.h)*/
      &status
   );
   CHECK_STATUS(status, "rpc listen failed\n", ABORT);
}   
