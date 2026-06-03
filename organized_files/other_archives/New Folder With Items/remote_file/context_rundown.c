/* FILE NAME: context_rundown.c */
#include <stdio.h>
#include "remote_file.h"

void filehandle_rundown(remote_fh)  
filehandle remote_fh;               /* the context handle is passed in  */
{
   fprintf(stderr, "Server executing context rundown\n");
   if( (FILE *)remote_fh != stdout )
      fclose( (FILE *)remote_fh );  /* file is closed if client is gone */
   remote_fh = NULL;                /* must set context handle to NULL  */
   return;   
}
