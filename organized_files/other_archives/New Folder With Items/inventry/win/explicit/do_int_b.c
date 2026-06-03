/*
 * Copyright Gradient Technologies, Inc. (1991, 1992, 1993, 1994)
 */
/*
 */
/*
 * 
 * 
 */
/* FILE NAME: do_interpret_binding.c */
/* Interpret binding information and return the protocol sequence. */
#include <stdio.h>
#include <dce/rpc.h>
#include "chk_stat.h"

void do_interpret_binding(binding, protocol_seq)
rpc_binding_handle_t binding;    /* binding handle to interpret (rpcbase.h) */
char                 *protocol_seq;    /* protocol sequence to obtain       */
{
   unsigned32      status;             /* error status                      */
   unsigned_char_t *string_binding;    /* string of binding info. (lbase.h) */
   unsigned_char_t *protseq;           /* binding component of interest     */

   rpc_binding_to_string_binding(/* convert binding information to string */
      binding,                             /* the binding handle to convert */
      &string_binding,                     /* the string of binding data    */
      &status
   );
   CHECK_STATUS(status, "Can't get string binding:", RESUME);

   rpc_string_binding_parse(          /* get components of string binding */
      string_binding,           /* the string of binding data               */
      NULL,                     /* an object UUID string is not obtained    */ 
      &protseq,                 /* a protocol sequence string IS obtained   */
      NULL,                     /* a network address string is not obtained */
      NULL,                     /* an endpoint string is not obtained       */
      NULL,                     /* a network options string is not obtained */
      &status
   );
   CHECK_STATUS(status, "Can't parse string binding:", RESUME);

   strcpy(protocol_seq, (char *)protseq); 

   /* free all strings allocated by other runtime routines                */
   rpc_string_free(&string_binding,  &status);
   rpc_string_free(&protseq,         &status); 
   return;
}
