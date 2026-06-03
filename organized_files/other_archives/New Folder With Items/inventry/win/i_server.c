/*
 * Copyright Gradient Technologies, Inc. (1991, 1992, 1993, 1994)
 */
/*
 */
/*
 * 
 * 
 */
/* FILE NAME: i_server.c */
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include "inven.h"              /* header created by the IDL compiler    */
#include "win.h"                /* contains the ERROR_CHECK macro        */
#include <dce/dce_cf.h>
#include <dce/pthreadx.h>
#define STRINGLEN 50

/*  main (argc, argv)
int argc;
char *argv[];
                                     * we comment out the normal entry point
                                     * main(), and replace with the simple
                                     * function name called from our new
                                     * windows dialog box.                */
int ServerListen(
    unsigned_char_t *prot_seq
)

{
   unsigned32           status;          /* error status (nbase.h)          */

                                         /* RPC vectors                     */
   rpc_binding_vector_t *binding_vector; /* binding handle list (rpcbase.h) */
   rpc_protseq_vector_t *protseq_vector; /*protocol sequence list(rpcbase.h)*/

   boolean32              valid_protseq; /* added for PC-DCE to check proto */
   char entry_name[STRINGLEN];           /* name service entry name         */
   char group_name[STRINGLEN];           /* name service group name         */
   char annotation[STRINGLEN];           /* annotation for endpoint map     */
   //char hostname[STRINGLEN]="dummy";  
   char * hostname;
   char * hname;
   char *strcpy(), *strcat();    

   /************************** REGISTER INTERFACE ***************************/
   rpc_server_register_if(
      inventory_v1_0_s_ifspec,     /* interface specification (inventory.h) */
      NULL,
      NULL,
      &status
   );
   ERROR_CHECK(status, "Can't register interface:");            /**/
  
   /****************** CREATING SERVER BINDING INFORMATION ****************/

/*   We're passing in the prot sequence from the main dialog box now
   if(argc > 1) {                           * removed this for PC-DCE    */

   if (strlen(prot_seq) != 0)          /* start of new block for PC-DCE  */
   {
     /*
      * before doing anything, see if the protocol sequence is a valid one
      */
      valid_protseq = rpc_network_is_protseq_valid (
        prot_seq,
        &status);
      {
         ERROR_CHECK (status, "*** Can't check protocol sequence\n"); 
      }

      if (!valid_protseq) {                      /* full block below was */
      static char message_text[100];             /* added for PC-DCE to  */
                                                 /* report on bad entry  */
      wsprintf ((LPSTR) message_text,            /* for protocol sequence*/
         (LPSTR) "*** Protocol sequence %s is not valid\n",
         (LPSTR) prot_seq);
 
      MessageBox(hwndInventoryDlg, message_text, "Inventory Server",
                        MB_OK | MB_ICONEXCLAMATION); 
         BackgroundThread = FALSE;
         return (FALSE);
      }
        /*
         * tell the server to use this protocol sequence 
         */
      rpc_server_use_protseq(            /* use a protocol sequence     */
        prot_seq,                        /*                              */
        rpc_c_protseq_max_calls_default, /* (rpcbase.h)                  */
        &status);    

      ERROR_CHECK(status, "Can't use this protocol sequence:");
      printf("Registered specific Prot Seq. with RPCD");

   }
   else {
/*   puts("You can invoke the server with a protocol sequence argument.");
                                                                          */

      rpc_server_use_all_protseqs(          /* use all protocol sequences */
         rpc_c_protseq_max_calls_default,   /* (rpcbase.h)                */
         &status
      );    
      ERROR_CHECK(status, "Can't register protocol sequences:");
      printf("Registered interface with local RPCD"); /* Added for PC-DCE */
   }

   rpc_server_inq_bindings(     /* get all binding information for server */
      &binding_vector,
      &status
   );
   ERROR_CHECK(status, "Can't get binding information:");

   /*************************** ADVERTISE SERVER ****************************/

   strcpy(entry_name, "/.:/inventory_");
/*   gethostname(hostname, STRINGLEN);          removed in favor of the  */
                                         /* standard dce_cf API below-rjc*/
   dce_cf_get_host_name ((char **)&hostname, &status);
   ERROR_CHECK(status, "Can't retrieve host name:");
   
   strcat(entry_name, strchr(hostname,'/')+1);
   rpc_ns_binding_export(          /* export to a name service database   */
      rpc_c_ns_syntax_default,     /* syntax of entry name (rpcbase.h)      */
      (unsigned_char_t *)entry_name, /* name of entry in name service       */
      inventory_v1_0_s_ifspec,     /* interface specification (inventory.h) */
      binding_vector,              /* binding information                   */
      NULL,                        /* no object UUIDs exported              */
      &status 
   );
   ERROR_CHECK(status, "Can't export to name service database:");
   printf("exported:  %s  into the namespace", entry_name);

   strcpy(group_name, "/.:/inventory_group");
   rpc_ns_group_mbr_add(           /* add as member of name service group */
      rpc_c_ns_syntax_default,         /* syntax of group name (rpcbase.h)  */
      (unsigned_char_t *)group_name,   /* name of group in name service     */
      rpc_c_ns_syntax_default,         /* syntax of member name (rpcbase.h) */
      (unsigned_char_t *)entry_name,   /* name of member in name service    */
      &status 
   );
   ERROR_CHECK(status, "Can't add member to name service group:");

   /*************************** MANAGE ENDPOINTS ****************************/
   strcpy(annotation, "Inventory interface");
   rpc_ep_register(                /* add endpoints to local endpoint map */
      inventory_v1_0_s_ifspec,     /* interface specification (inventory.h) */
      binding_vector,              /* vector of server binding handles      */
      NULL,                        /* no object UUIDs to register           */
      (unsigned_char_t *)annotation,  /* annotation supplied (not required) */
      &status 
   );
   ERROR_CHECK(status, "Can't add endpoints to local endpoint map:");

   rpc_binding_vector_free(                /* free server binding handles */
      &binding_vector,
      &status
   );
   ERROR_CHECK(status, "Can't free server binding handles:");

   open_inventory();                      /* application specific procedure */

   /******************* LISTEN FOR REMOTE PROCEDURE CALLS *******************/
   TRY                                 /* thread exception handling macro */
      rpc_server_listen(                                                /**/
         1,                  /* process one remote procedure call at a time */
         &status
      );
      ERROR_CHECK(status, "rpc listen failed:");

   FINALLY                                    /* error recovery and cleanup */
      close_inventory();                  /* application specific procedure */
      rpc_server_inq_bindings(                 /* get binding information */
         &binding_vector,
         &status
      );
      ERROR_CHECK(status, "Can't get binding information:");

      printf(" Removing endpoints registered with local RPCD...");
      rpc_ep_unregister(      /* remove endpoints from local endpoint map */
         inventory_v1_0_s_ifspec,  /* interface specification (inventory.h) */
         binding_vector,                /* vector of server binding handles */
         NULL,                                           /* no object UUIDs */
         &status 
      );
      ERROR_CHECK(status, "Can't remove endpoints from endpoint map:");


      rpc_binding_vector_free(             /* free server binding handles */
         &binding_vector,
         &status
      );  
      ERROR_CHECK(status, "Can't free server binding handles:");

      printf ("Server quit!");
      EndDialog (hwndInventoryDlg,0);
      PostMessage (hwnd, WM_DESTROY, 0 ,0);
      return 0;

   ENDTRY
}  /* END SERVER INITIALIZATION */
