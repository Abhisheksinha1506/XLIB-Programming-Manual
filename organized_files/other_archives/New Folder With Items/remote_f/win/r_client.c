/*
 * Copyright Gradient Technologies, Inc. (1991, 1992, 1993, 1994)
 */
/*
 */
/*
 * 
 * 
 */
/* FILE NAME: r_client.c */
#include <stdio.h>
#include <string.h>
#include "r_file.h"
#include "win.h"                        /* added for PC-DCE                 */

#define MAX 200                         /* maximum line length for a file   */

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
   FILE         *local_fh;             /* file handle for client file input */
   char         host[100];        /* name or network address of remote host */
   idl_char     remote_name[100];                    /* name of remote file */
   rpc_binding_handle_t binding_h;                        /* binding handle */
   filehandle   remote_fh;                                /* context handle */
   buffer       *buf_ptr;                   /* buffer pointer for data sent */
   int          size;                                /* size of data buffer */
   void exit();
   char *malloc();            

                                        /* removed the call to get_args()   *
   get_args(argc, argv, &local_fh, host, (char *)remote_name);              */
                                        /* and replaced with straight use   */
                                        /* of strcpy() with strings passed  */
                                        /* in from windows dialog box       */
   strcpy(&local_fh, local_name);
   if( ( local_fh = fopen(local_name, "r")) == NULL ) {
      printf("Cannot open local file");
      return 0;
   }
   strcpy(host, node_name);
   strcpy((char *)remote_name, r_name);

        #ifndef LOCAL   
        if(do_string_binding(host, &binding_h) < 0) {                     /**/
           printf("Cannot get binding\n");
           return 0;
        }
        #endif
        remote_fh = remote_open(binding_h, remote_name, (idl_char *)"w"); /**/
        if(remote_fh == NULL) {
           printf("File already exists...");
           printf("Try another remote name");
           return 0;
        }
        printf("Sent file to default server directory"); 

        /* The buffer data type is a conformant array of bytes; */
        /* memory must be allocated for a conformant array.     */ 
        buf_ptr = (buffer *)malloc((MAX+1) * sizeof(buffer));

        while( fgets((char *)buf_ptr, MAX, local_fh) != NULL) {
           size = (int)strlen((char *)buf_ptr);      /* data sent w/out \0 */
           if( remote_send(remote_fh, (*buf_ptr), size) < 1) {           /**/
                printf("Cannot write to remote file\n");
                return 0;
           }
        BackgroundThread = FALSE;
        }
        remote_close(&remote_fh);                                        /**/
 return 0;  
}

