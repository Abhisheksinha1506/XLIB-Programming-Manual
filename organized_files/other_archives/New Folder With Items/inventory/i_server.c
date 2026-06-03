/* FILE NAME: i_server.c */
#include <stdio.h>
#include <ctype.h>
#include "inventory.h"              /* header created by the IDL compiler */
#include "check_status.h"           /* contains the CHECK_STATUS macro      */
#define STRINGLEN 50

main (argc, argv)
int argc;
char *argv[];
{
   unsigned32           status;          /* error status (nbase.h)        */
                                         /* RPC vectors                   */
   rpc_binding_vector_t *binding_vector; /* binding handle list (rpcbase.h) */
   rpc_protseq_vector_t *protseq_vector; /*protocol sequence list(rpcbase.h)*/

   char entry_name[STRINGLEN];           /* name service entry name         */
   char group_name[STRINGLEN];           /* name service group name         */
   char annotation[STRINGLEN];           /* annotation for endpoint map     */
   char hostname[STRINGLEN];  
   char *strcpy(), *strcat();    
   /************************** REGISTER INTERFACE ***************************/
   rpc_server_register_if(                                             /* */
      inventory_v1_0_s_ifspec,     /* interface specification (inventory.h) */
      NULL,
      NULL,
      &status
   );
   CHECK_STATUS(status, "Can't register interface:", ABORT);            /**/
  
   /****************** CREATING SERVER BINDING INFORMATION ******************/
   if(argc > 1) {
      rpc_server_use_protseq(              /* use a protocol sequence     */
         (unsigned_char_t *)argv[1],       /* the input protocol sequence   */
         rpc_c_protseq_max_calls_default,  /* (rpcbase.h)                   */
         &status
      );    
      CHECK_STATUS(status, "Can't use this protocol sequence:", ABORT);
   }
   else {
      puts("You can invoke the server with a protocol sequence argument.");
      rpc_server_use_all_protseqs(          /* use all protocol sequences */
         rpc_c_protseq_max_calls_default,   /* (rpcbase.h)                  */
         &status
      );    
      CHECK_STATUS(status, "Can't register protocol sequences:", ABORT);
   }

   rpc_server_inq_bindings(     /* get all binding information for server */
      &binding_vector,
      &status
   );
   CHECK_STATUS(status, "Can't get binding information:", ABORT);

   /*************************** ADVERTISE SERVER ****************************/

   strcpy(entry_name, "/.:/inventory_");
   gethostname(hostname, STRINGLEN);
   strcat(entry_name, hostname);
   rpc_ns_binding_export(          /* export to a name service database   */
      rpc_c_ns_syntax_default,     /* syntax of entry name (rpcbase.h)      */
      (unsigned_char_t *)entry_name, /* name of entry in name service       */
      inventory_v1_0_s_ifspec,     /* interface specification (inventory.h) */
      binding_vector,              /* binding information                   */
      NULL,                        /* no object UUIDs exported              */
      &status 
   );
   CHECK_STATUS(status, "Can't export to name service database:", RESUME);

   strcpy(group_name, "/.:/inventory_group");
   rpc_ns_group_mbr_add(           /* add as member of name service group */
      rpc_c_ns_syntax_default,         /* syntax of group name (rpcbase.h)  */
      (unsigned_char_t *)group_name,   /* name of group in name service     */
      rpc_c_ns_syntax_default,         /* syntax of member name (rpcbase.h) */
      (unsigned_char_t *)entry_name,   /* name of member in name service    */
      &status 
   );
   CHECK_STATUS(status, "Can't add member to name service group:", RESUME);

   /*************************** MANAGE ENDPOINTS ****************************/
   strcpy(annotation, "Inventory interface");
   rpc_ep_register(                /* add endpoints to local endpoint map */
      inventory_v1_0_s_ifspec,     /* interface specification (inventory.h) */
      binding_vector,              /* vector of server binding handles      */
      NULL,                        /* no object UUIDs to register           */
      (unsigned_char_t *)annotation,  /* annotation supplied (not required) */
      &status 
   );
   CHECK_STATUS(status, "Can't add endpoints to local endpoint map:", RESUME);

   rpc_binding_vector_free(                /* free server binding handles */
      &binding_vector,
      &status
   );
   CHECK_STATUS(status, "Can't free server binding handles:", RESUME);

   open_inventory();                      /* application specific procedure */

   /******************* LISTEN FOR REMOTE PROCEDURE CALLS *******************/
   TRY                                 /* thread exception handling macro */
      rpc_server_listen(                                                /**/
         1,                  /* process one remote procedure call at a time */
         &status
      );
      CHECK_STATUS(status, "rpc listen failed:", RESUME);

   FINALLY                                    /* error recovery and cleanup */
      close_inventory();                  /* application specific procedure */
      rpc_server_inq_bindings(                 /* get binding information */
         &binding_vector,
         &status
      );
      CHECK_STATUS(status, "Can't get binding information:", RESUME);

      rpc_ep_unregister(      /* remove endpoints from local endpoint map */
         inventory_v1_0_s_ifspec,  /* interface specification (inventory.h) */
         binding_vector,                /* vector of server binding handles */
         NULL,                                           /* no object UUIDs */
         &status 
      );
      CHECK_STATUS(status, "Can't remove endpoints from endpoint map:", RESUME);

      rpc_binding_vector_free(             /* free server binding handles */
         &binding_vector,
         &status
      );  
      CHECK_STATUS(status, "Can't free server binding handles:", RESUME);

      puts("\nServer quit!");
   ENDTRY
}  /* END SERVER INITIALIZATION */
