/*
 * Copyright Gradient Technologies, Inc. (1991, 1992, 1993, 1994)
 */
/*
 */
/*
 * 
 * 
 */
/* FILE NAME: send_floats.c */
#include <stdio.h>
//#include <sys/file.h>			removed 3/11 - rjc
#include "pc_file.h"
#include "x_data.h"
#define MAX_ELEMENTS  1000

void send_floats(c_b_h, in_data) /* copy input data to a server file */
file_spec  c_b_h;                /* customized binding handle        */
pipe_type in_data;
{
   int             file_h;
   idl_short_float buf[MAX_ELEMENTS];        /* pipe data buffer          */
   idl_ulong_int   element_count;            /* number of elements pulled */

   /* open local file on server for write */
   file_h = _open(c_b_h.filename, O_CREAT | O_TRUNC | O_WRONLY, 0777);
   if(file_h < 0)      /* If can't open file, need to discard the pipe data */
      file_h = _open("/dev/null", O_WRONLY);

   while(true) {             /* entire pipe must be processed             */
      (in_data.pull)(        /* pull routine is used for an input pipe    */
         in_data.state,      /* state is controlled by the stub             */
         buf,                /* the buffer to be filled                     */
         MAX_ELEMENTS,       /* maximum number of data elements in buffer   */
         &element_count      /* actual number of elements in the buffer     */
      );
      if(element_count == 0) break;      /* 0 count signals pipe is empty */
      /****          application specific process of buffer        ****   */
      _write(file_h, buf, (sizeof(idl_short_float) * element_count));
   }

   _close(file_h);
   return;
}
