/*
 * Copyright Gradient Technologies, Inc. (1991, 1992, 1993, 1994)
 */
/*
 */
/*
 * 
 * 
 */
/* FILE NAME: receive_floats.c */
#include <stdio.h>
/*  #include <sys/file.h>   not available to the PC */
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <io.h>
#include "x_data.h"
#include "pc_file.h"
#define MAX_ELEMENTS  1000

void receive_floats(c_b_h, out_data)   /* copy server file data to a client */
file_spec c_b_h;          /* customized binding handle */
pipe_type *out_data;
{
   int             file_h;
   idl_short_float buf[MAX_ELEMENTS];       /* pipe data buffer          */
   idl_ulong_int   element_count;           /* number of elements pushed */
   int             nbytes;
   
   /* open local file on server for read */
   file_h = _open(c_b_h.filename, O_RDONLY); 
   nbytes = sizeof(idl_short_float) * MAX_ELEMENTS;

   if(file_h > 0) {
      while(true)  {
         /*****        application specific process of buffer        ******/
         element_count = _read(file_h, buf, nbytes) / sizeof(idl_short_float);
         if(element_count == 0) break;

         out_data->push(     /* push routine is used for an output pipe   */
            out_data->state, /* the state is controlled by the stub         */
            buf,             /* the buffer of data to send                  */
            element_count    /* the number of data elements to send         */
         );
      }
      _close(file_h);
   }

   out_data->push(out_data->state, buf, 0);    /* 0 indicates end of pipe */
   return;
}
