/*
 * Copyright Gradient Technologies, Inc. (1991, 1992, 1993, 1994)
 */
/*
 */
/*
 * 
 * 
 */
/* FILE NAME: do_string_binding.c */
/* Find a server binding handle from strings of binding information        */
/* including protocol sequence, host address, and server process endpoint. */
#include <stdio.h>
#include <dce/rpc.h>
#include "win.h"                /* contains the new ERROR_CHECK for windows*/
#include "chk_stat.h"

int do_string_binding(host, binding_h) /*return=0 if binding valid, else -1 */
char             host[];     /* server host name or network address input */
rpc_binding_handle_t *binding_h;    /* binding handle is output (rpcbase.h) */
{
   rpc_protseq_vector_t *protseq_vector;   /* protocol sequence list        */
   unsigned_char_t      *string_binding;   /* string of binding information */
   unsigned32           status;            /* error status                  */
   int                  i, result;

   rpc_network_inq_protseqs( /* obtain a list of valid protocol sequences */
      &protseq_vector,               /* list of protocol sequences obtained */ 
      &status
   );
   ERROR_CHECK(status, "Can't get protocol sequences:");

   /* loop through protocol sequences until a binding handle is obtained */
   for(i=0; i < protseq_vector->count; i++) {

      rpc_string_binding_compose(  /* make string binding from components */
         NULL,                           /* no object UUIDs are required    */
         protseq_vector->protseq[i],     /* protocol sequence               */
         (unsigned_char_t *)host,        /* host name or network address    */
         NULL,                           /* no endpoint is required         */
         NULL,                           /* no network options are required */
         &string_binding,                /* the constructed string binding  */
         &status
      );
      ERROR_CHECK(status, "Can't compose a string binding:");
   
      rpc_binding_from_string_binding(/* convert string to binding handle */
         string_binding,                 /* input string binding            */
         binding_h,                      /* binding handle is obtained here */
         &status
      );
      if(status != rpc_s_ok) {
         result = -1;
         ERROR_CHECK(status, "Can't get binding handle from string:");
      }
      else 
	 printf("got binding handle from string...");
         result = 0;

      rpc_string_free(                     /* free string binding created */
         &string_binding, 
         &status
      );
      ERROR_CHECK(status, "Can't free string binding:");
      if(result == 0)  break;                        /* got a valid binding */
   }

   rpc_protseq_vector_free(        /* free the list of protocol sequences */
      &protseq_vector, 
      &status
   );
   ERROR_CHECK(status, "Can't free protocol sequence vector:");
   return(result);
}
