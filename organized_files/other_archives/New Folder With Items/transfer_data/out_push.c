/* FILE NAME: out_push.c */
#include <stdio.h>
#include <sys/file.h>
#include "transfer_data.h"
#include "pipe_state.h"    /* definition of a state structure for pipe data */

void out_push(state, buf, ecount)  /* output pipe needs a push procedure */
pipe_state      *state;            /* coordinates pipe procedure calls   */
idl_short_float *buf;              /* buffer of data pushed              */
idl_ulong_int   ecount;            /* number of elements for buffer      */
{
   /* for this application, open local target file if not open already */
   if(state->filehandle == -1) {
      if(ecount <= 0)   /* if first buffer is empty, don't do anything */
         return;
      state->filehandle = open(state->filename, 
                                  O_CREAT | O_TRUNC | O_WRONLY, 0777);
      if(state->filehandle == -1) {
         fprintf(stderr, "Cannot open file %s for write\n", state->filename);
         exit(0);
      }
   }
   /* To detect the end of data, push routine must test the count for 0. */
   if(ecount == 0)                      /* do application specific cleanup */
      close(state->filehandle); 
   else                                 /* process buffer for application  */
      write(state->filehandle, buf, (sizeof(float) * ecount));    
   return;
}
