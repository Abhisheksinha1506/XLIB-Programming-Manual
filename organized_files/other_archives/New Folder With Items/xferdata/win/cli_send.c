/*
 * Copyright Gradient Technologies, Inc. (1991, 1992, 1993, 1994)
 */
/*
 */
/*
 * 
 * 
 */
/* FILE NAME: client_send.c */
/* Client for customized handle and input pipe test */
#include <stdio.h>
#include "x_data.h"
#include "pipe_sta.h"    /* definition of state structure for pipe data */
#include "win.h"

/*  PC-DCE summary ---
 *        Removed the main() entry point and simply converted this routine  *
 *  to the SendFileToServer() which is called from the windows front end    *
 *  when the user selects OK from the dialog box.                           *
          Additionally removed the call to get_args(), which only served to *
 *  retieve command line arguments.  Those variables are now easily taken   *
 *  from the dialog box and passed in with SendFileToServer().              */

                                /* Have removed the "main() entry point     *
                                 * for windows, and now simply call this    *
                                 * module from the Added Windows front-end. *
main(argc, argv)                                                            *
int argc;                                                                   *
char *argv[];                                                               */

int     SendFileToServer(
        char    *local_name,            /* New procedure to be called       */ 
        char    *r_name,                /* from the Windows front-end       */
        char    *node_name 
)

{
   file_spec  cust_binding_h;          /* customized binding handle  */
   pipe_state state;
   pipe_type  data;                      /* a pipe structure is allocated */
   char       local_source[100];
              /* procedures in other modules */
   void       client_alloc(), in_pull();
   void       send_floats();

 
/*      get user input 
   if(argc < 4) {
      printf("USAGE: %s  local_source  host  file\n", argv[0]);
      exit(0);
   }                                            removed for Windows       */

                        /* initialize customized binding handle structure */
/*   strcpy(local_source, argv[1]);
   strcpy(cust_binding_h.host, argv[2]); 
   strcpy(cust_binding_h.filename, argv[3]);   removed this in favor of
					       the statements below	  */

 /*
  *  With this PC-DCE application, we fill the normal command line
  * arguments with entries made on the dialog box, and passed
  * into this module
  */
   strcpy(local_source, local_name);
   strcpy(cust_binding_h.host, node_name);
   strcpy(cust_binding_h.filename, r_name);
 
   /* initialize pipe structure */
   state.filehandle = -1;
   state.filename = local_source;
   data.state = (rpc_ss_pipe_state_t)&state;     /* initialize pipe state */
   data.alloc = client_alloc;    /* initialize alloc procedure for a pipe */
   data.pull = in_pull;       /* Initialize pull procedure for input pipe */
   
   send_floats(cust_binding_h, data); /* remote procedure with input pipe */
   BackgroundThread = FALSE;
   return 0;
}
