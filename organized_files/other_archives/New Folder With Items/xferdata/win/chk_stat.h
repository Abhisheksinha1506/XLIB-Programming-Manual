/*
 * Copyright Gradient Technologies, Inc. (1991, 1992, 1993, 1994)
 */
/*
 */
/*
 * 
 * 
 */
/* FILE NAME: check_status.h */
#include <stdio.h>
#include <dce/dceerror.h> /* required to call dce_error_inq_text routine   */
#include <dce/pthreadx.h>   /* needed if application uses threads            */
#include <dce/rpcexc.h>    /* needed if application uses exception handlers */

#define RESUME 0
#define ABORT  1

#define CHECK_STATUS(input_status, comment, action) \
{ \
   if(input_status != rpc_s_ok) { \
      dce_error_inq_text(input_status, error_string, &error_stat); \
      fprintf(stderr, "%s %s\n", comment, error_string); \
      if(action == ABORT) \
         exit(1); \
   } \
}

static int            error_stat;
static unsigned char  error_string[dce_c_error_string_len];

void exit();
