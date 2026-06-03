/*
 * Copyright Gradient Technologies, Inc. (1991, 1992, 1993, 1994)
 */
/*
 */
/*
 * 
 * 
 */
/* FILE NAME: server.c */
#include <windows.h>             /* part of windows port */
#include <dce/rpc.h>             /* part of windows port */
#include "win.h"                 /* part of windows port
#include <stdio.h>                  not needed with windows*/
#include "arith.h"               /* header created by the idl compiler   */
//#include "chk_stat.h"            /* header with the ERROR_CHECK macro */

/*
main ()                     	  * not used with windows port, instead  *
				  * we enter this module from the new    *
				  * "clientw.c", and call to ServerListen*/
int ServerListen(
    char *server_name
)

{
   unsigned32           status;                   /* error status (nbase.h) */
   rpc_binding_vector_t *binding_vector; /*set of binding handles(rpcbase.h)*/
   unsigned_char_t      *entry_name; /*entry name for name service (lbase.h)*/
   char *getenv();

   printf("Registering server interface...\n");     /* added for windows */
   printf("");

   rpc_server_register_if(     /* register interface with the RPC runtime */
      arithmetic_v0_0_s_ifspec,   /* interface specification (arithmetic.h) */
      NULL, 
      NULL,                     
      &status                                               /* error status */
   );
   ERROR_CHECK(status, "Can't register interface\n");

   rpc_server_use_all_protseqs(             /* create binding information */
      rpc_c_protseq_max_reqs_default,   /* queue size for calls (rpcbase.h) */
      &status
   );
   ERROR_CHECK(status, "Can't create binding information\n");

   rpc_server_inq_bindings(   /* obtain this server's binding information */
      &binding_vector,
      &status
   ); 
   ERROR_CHECK(status, "Can't get binding information\n");

   /*
      entry_name = (unsigned_char_t *)getenv("ARITHMETIC_SERVER_ENTRY");
                    REMOVE above line, we have a windows way of doing
                    this    */
/*
      printf("Exporting server bindings into CDS namespace...\n");
*/                     
   rpc_ns_binding_export(       /* export entry to name service database  */
      rpc_c_ns_syntax_default,     /* syntax of the entry name  (rpcbase.h) */
      (unsigned_char_p_t) server_name, /* entry name for name service      */
      arithmetic_v0_0_s_ifspec,    /* interface specification (arithmetic.h)*/
      binding_vector,              /* the set of server binding handles     */
      NULL,
      &status 
   );
   ERROR_CHECK(status, "Can't export to name service database\n");

   rpc_ep_register(           /* register endpoints in local endpoint map */
      arithmetic_v0_0_s_ifspec,   /* interface specification (arithmetic.h) */
      binding_vector,             /* the set of server binding handles      */
      NULL,                     
      NULL,                       
      &status 
   );
   ERROR_CHECK(status, "Can't add address to the endpoint map\n");
   
   rpc_binding_vector_free(         /* free set of server binding handles */
      &binding_vector,
      &status
   ); 
   printf("Status:");
   printf("Listening for remote procedure calls...");
   ERROR_CHECK(status, "Can't free binding handles and vector\n");
   rpc_server_listen(                         /* listen for remote calls  */
      rpc_c_listen_max_calls_default, /*concurrent calls to server (rpcbase.h)*/
      &status
   );
   printf("rpc_server_listen() failed...");

   ERROR_CHECK(status, "rpc listen failed\n");

   EndDialog (hwndArithDlg,0);
   PostMessage (hwnd, WM_DESTROY, 0 ,0); 
}

