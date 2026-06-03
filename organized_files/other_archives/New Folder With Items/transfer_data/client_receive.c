/* FILE NAME: client_receive.c */
/* Client for customized handle and output pipe test */
#include <stdio.h>
#include "transfer_data.h"
#include "pipe_state.h"    /* definition of state structure for pipe data */

main(argc, argv)
int argc;
char *argv[];
{
   file_spec  cust_binding_h;            /* customized binding handle  */
   pipe_state state;
   pipe_type  data;                      /* a pipe structure is allocated */
   char       local_target[100];
              /* procedures in other modules */
   void       client_alloc(),out_push();
   void       receive_floats();
 
   /* get user input */
   if(argc < 4) {
      printf("USAGE: %s  local_target  host  file\n", argv[0]);
      exit(0);
   } 
   /* initialize customized binding handle structure */
   strcpy(local_target, argv[1]);
   strcpy(cust_binding_h.host, argv[2]);
   strcpy(cust_binding_h.filename, argv[3]);
 
   /* initialize pipe structure */
   state.filehandle = -1;
   state.filename = local_target;
   data.state = (rpc_ss_pipe_state_t)&state;     /* initialize pipe state */
   data.alloc = client_alloc;    /* initialize alloc procedure for a pipe */
   data.push = out_push;     /* Initialize push procedure for output pipe */
   
   receive_floats(cust_binding_h, &data);   /* procedure with output pipe */
}
