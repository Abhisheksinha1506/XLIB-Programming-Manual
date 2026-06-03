/* FILE NAME: client_send.c */
/* Client for customized handle and input pipe test */
#include <stdio.h>
#include "transfer_data.h"
#include "pipe_state.h"    /* definition of state structure for pipe data */

main(argc, argv)
int argc;
char *argv[];
{
   file_spec  cust_binding_h;          /* customized binding handle  */
   pipe_state state;
   pipe_type  data;                      /* a pipe structure is allocated */
   char       local_source[100];
              /* procedures in other modules */
   void       client_alloc(), in_pull();
   void       send_floats();
 
   /* get user input */
   if(argc < 4) {
      printf("USAGE: %s  local_source  host  file\n", argv[0]);
      exit(0);
   }
   /* initialize customized binding handle structure */
   strcpy(local_source, argv[1]);
   strcpy(cust_binding_h.host, argv[2]); 
   strcpy(cust_binding_h.filename, argv[3]); 
 
   /* initialize pipe structure */
   state.filehandle = -1;
   state.filename = local_source;
   data.state = (rpc_ss_pipe_state_t)&state;     /* initialize pipe state */
   data.alloc = client_alloc;    /* initialize alloc procedure for a pipe */
   data.pull = in_pull;       /* Initialize pull procedure for input pipe */
   
   send_floats(cust_binding_h, data); /* remote procedure with input pipe */
}
