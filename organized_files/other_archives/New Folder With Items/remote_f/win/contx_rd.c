/*
 * Copyright Gradient Technologies, Inc. (1991, 1992, 1993, 1994)
 */
/*
 */
/*
 * 
 * 
 */
/* FILE NAME: context_rundown.c */
#include <stdio.h>
#include "r_file.h"
#include "win.h"

void filehandle_rundown(remote_fh)  
filehandle remote_fh;               /* the context handle is passed in  */
{
   printf("Server executing context rundown\n");
   if( (FILE *)remote_fh != stdout )
      fclose( (FILE *)remote_fh );  /* file is closed if client is gone */
   remote_fh = NULL;                /* must set context handle to NULL  */
   return;   
}
