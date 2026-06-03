/* FILE NAME: receive_floats.c */
#include <stdio.h>
#include <sys/file.h>
#include "transfer_data.h"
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
   file_h = open(c_b_h.filename, O_RDONLY); 
   nbytes = sizeof(idl_short_float) * MAX_ELEMENTS;

   if(file_h > 0) {
      while(true)  {
         /*****        application specific process of buffer        ******/
         element_count = read(file_h, buf, nbytes) / sizeof(idl_short_float);
         if(element_count == 0) break;

         out_data->push(     /* push routine is used for an output pipe   */
            out_data->state, /* the state is controlled by the stub         */
            buf,             /* the buffer of data to send                  */
            element_count    /* the number of data elements to send         */
         );
      }
      close(file_h);
   }

   out_data->push(out_data->state, buf, 0);    /* 0 indicates end of pipe */
   return;
}
