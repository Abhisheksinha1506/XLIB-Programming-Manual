/*
 * Copyright Gradient Technologies, Inc. (1991, 1992, 1993, 1994)
 */
/*
 */
/*
 * 
 * 
 */
/* FILE NAME: binding.c */
#include "x_data.h"	        /* header created by the IDL compiler */
/*   #include "chk_stat.h"      /* contains the CHECK_STATUS macro    */
			  	/*	above replaced with	      */
#include "win.h"		/* includes ERROR_CHECK		      */


handle_t file_spec_bind(spec)  /* "bind" procedure for customized handle */
file_spec spec;
{
   rpc_binding_handle_t binding_h;
 
   if(do_string_binding(spec.host, &binding_h) < 0) {
 /*     fprintf(stderr, "Cannot get binding\n");	removed this   */
      printf("Cannot get binding\n");
 /*     exit(1);					removed this   */
      return 0;
   }
   return(binding_h);
}

void file_spec_unbind(spec, binding_h) /* "unbind" for customized handle */
file_spec spec;
handle_t binding_h;
{  
   unsigned32 status;  /* error status */

   rpc_binding_free(&binding_h, &status);
 /*  CHECK_STATUS(status, "Can't free binding handle:", RESUME);      */
   ERROR_CHECK(status, "Can't free binding handle:");
   return;
}
