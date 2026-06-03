/*
 * Copyright Gradient Technologies, Inc. (1991, 1992, 1993, 1994)
 */
/*
 */
/*
 * 
 * 
 */
/* FILE NAME: r_procedures.c */
#include <stdio.h>
#include <string.h>
/*   #include <unistd.h>
                                */
#include <fcntl.h>                      /*  added for open()with PC-DCE  */
#include "r_file.h"


filehandle remote_open(binding_h, name, mode)  /**/
rpc_binding_handle_t binding_h;
idl_char             name[];
idl_char             mode[];
{
   FILE *FILEh;

   printf("Contacted by client");
   printf("Filename is:  %s", (char *)name);
   if(strlen((char *)name) == 0)                      /* no file name given */
      if(strcmp((char *)mode, "r") == 0)
         FILEh = NULL;                      /* cannot read nonexistent file */
      else FILEh = stdout;                             /* use server stdout */

 /*else if(access((char *)name, F_OK) == 0)    */            /* file exists */

  /*
   *  This is the PC-DCE substitute for access() above
   */
   else if(_lopen((char *)name, READ) != HFILE_ERROR)
      if(strcmp((char *)mode, "w") == 0)
         FILEh = NULL;                    /* do not overwrite existing file */
      else FILEh = fopen((char *)name, (char *)mode);   /* open read/append */

   else                                              /* file does not exist */
      if(strcmp((char *)mode, "r") == 0) 
         FILEh = NULL;                      /* cannot read nonexistent file */
      else FILEh = fopen((char *)name, (char *)mode);  /* open write/append */

   return( (filehandle)FILEh );       /* cast FILE handle to context handle */
}


idl_long_int remote_send(fh, buf, max)         /**/
filehandle fh;
buffer buf;
idl_long_int max;
{
   /* write data to the file (context), which is cast as a FILE pointer */
   return( fwrite(buf, sizeof(buffer), max, (FILE *)fh) );
}


void remote_close(fh)                          /**/
filehandle *fh;  /* the client stub needs the changed value upon return */
{
   if( (FILE *)(*fh) != stdout )
      fclose( (FILE *)(*fh) );
   (*fh) = NULL;        /* assign NULL to the context handle to free it */
   return;
}
