/*
 * Copyright Gradient Technologies, Inc. (1991, 1992, 1993, 1994)
 */
/*
 */
/*
 * 
 * 
 */
/* FILE NAME: out_push.c */
#include <stdio.h>
/*  #include <sys/file.h>            not available on PC   */
#include "pc_file.h"		/* PC Substitute for above */
#include "x_data.h"
#include "pipe_sta.h"    /* definition of a state structure for pipe data */
#include "win.h"


void out_push(state, buf, ecount)  /* output pipe needs a push procedure */
pipe_state      *state;            /* coordinates pipe procedure calls   */
idl_short_float *buf;              /* buffer of data pushed              */
idl_ulong_int   ecount;            /* number of elements for buffer      */
{
   /* for this application, open local target file if not open already */
   if(state->filehandle == -1) {
      if(ecount <= 0)   /* if first buffer is empty, don't do anything */
         return;
      state->filehandle = _open(state->filename, 
                                  O_CREAT | O_TRUNC | O_WRONLY, 0777);
      if(state->filehandle == -1) {
 //        fprintf(stderr, "Cannot open file %s for write\n", state->filename);
         printf("Cannot open file %s for write\n", state->filename);
         exit(0);
      }
      printf("Opened file %s for write\n", state->filename);
   }
   /* To detect the end of data, push routine must test the count for 0. */
   if(ecount == 0)                      /* do application specific cleanup */
      _close(state->filehandle); 
   else                                 /* process buffer for application  */
      _write(state->filehandle, buf, (sizeof(float) * ecount));    
      printf("Completed...");
   return;
}
