/*
 * Copyright Gradient Technologies, Inc. (1991, 1992, 1993, 1994)
 */
/*
 */
/*
 * 
 * 
 */
/* FILE NAME: do_import_binding.c */
/* Get binding from name service database. */
#include <stdio.h>
#include "inven.h"
#include "chk_stat.h"

void do_import_binding(entry_name, binding_h) 
char                  entry_name[];       /* entry name to begin search     */
rpc_binding_handle_t  *binding_h;         /* a binding handle (rpcbase.h)   */
{
   unsigned32      status;                /* error status (nbase.h)         */
   rpc_ns_handle_t import_context;        /* required to import (rpcbase.h) */
   char            protseq[20];           /* protocol sequence              */

   rpc_ns_binding_import_begin(  /* set context to import binding handles */
      rpc_c_ns_syntax_default,       /* use default syntax                  */
      (unsigned_char_t *)entry_name, /* begin search with this name         */
      inventory_v1_0_c_ifspec,     /* interface specification (inventory.h) */
      NULL,                          /* no optional object UUID required    */
      &import_context,               /* import context obtained             */
      &status
   );
   CHECK_STATUS(status, "Can't begin import:", RESUME);

   while(1) {   
      rpc_ns_binding_import_next(              /* import a binding handle */
         import_context,        /* context from rpc_ns_binding_import_begin */
         binding_h,             /* a binding handle is obtained             */
         &status
      );
      if(status != rpc_s_ok) {
         CHECK_STATUS(status, "Can't import a binding handle:", RESUME);
         break;
      }

      /** application specific selection criteria (by protocol sequence) **/
      do_interpret_binding(*binding_h ,protseq); 
      if(strcmp(protseq, "ncacn_ip_tcp") == 0)  /*select connection protocol*/
         break;
      else {
         rpc_binding_free(       /* free binding information not selected */
            binding_h,
            &status
         );
         CHECK_STATUS(status, "Can't free binding information:", RESUME);
      }
   } /*end while */

   rpc_ns_binding_import_done(                /* done with import context */
      &import_context,         /* obtained from rpc_ns_binding_import_begin */
      &status
   );
   return;    
}
