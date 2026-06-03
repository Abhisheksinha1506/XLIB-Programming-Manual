/*
 * Copyright Gradient Technologies, Inc. (1991, 1992, 1993, 1994)
 */
/*
 */
/*
 * 
 * 
 */
/* FILE NAME: in_pull.c */
#include <stdio.h>
/*   #include <sys/file.h>     not available on the PC  */
#include "pc_file.h"		/* PC Substitute for above */
#include "x_data.h"
#include "pipe_sta.h"    /* definition of a state structure for pipe data */
#include "win.h"


void in_pull(state, buf, esize, ecount)/* input pipe uses a pull procedure*/
pipe_state      *state;               /* coordinates pipe procedure calls */
idl_short_float *buf;                 /* buffer of data pulled            */
idl_ulong_int   esize;                /* maximum element count in buffer  */
idl_ulong_int   *ecount;              /* actual element count in buffer   */
{
   /* for this application, open local source file if not open already */
   if(state->filehandle == -1) { 
      state->filehandle = _open(state->filename, O_RDONLY);
      if(state->filehandle == -1) {
         printf("Cannot open file %s for read\n", state->filename);
         return;
      }
      printf("Opened file %s for read\n", state->filename);
      printf("Sent file to server directory");
   }
   /* process buffer for your application */
   *ecount = _read(state->filehandle, buf, (sizeof(float)*esize)) /
                sizeof(float); 

   /* To signal the end of data, pull procedure must set the count to 0.  */
   if(*ecount == 0) {      /* end of data reached, do application cleanup */
      _close(state->filehandle);  
   }
   printf("completed...");
   return;
}
