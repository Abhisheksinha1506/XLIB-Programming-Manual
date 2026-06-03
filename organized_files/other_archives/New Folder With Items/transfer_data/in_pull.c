/* FILE NAME: in_pull.c */
#include <stdio.h>
#include <sys/file.h>
#include "transfer_data.h"
#include "pipe_state.h"    /* definition of a state structure for pipe data */

void in_pull(state, buf, esize, ecount)/* input pipe uses a pull procedure*/
pipe_state      *state;               /* coordinates pipe procedure calls */
idl_short_float *buf;                 /* buffer of data pulled            */
idl_ulong_int   esize;                /* maximum element count in buffer  */
idl_ulong_int   *ecount;              /* actual element count in buffer   */
{
   /* for this application, open local source file if not open already */
   if(state->filehandle == -1) { 
      state->filehandle = open(state->filename, O_RDONLY);
      if(state->filehandle == -1) {
         fprintf(stderr, "Cannot open file %s for read\n", state->filename);
         exit(0);
      }
   }
   /* process buffer for your application */
   *ecount = read(state->filehandle, buf, (sizeof(float)*esize)) /
                sizeof(float); 

   /* To signal the end of data, pull procedure must set the count to 0.  */
   if(*ecount == 0) {      /* end of data reached, do application cleanup */
      close(state->filehandle);  
   }
   return;
}
