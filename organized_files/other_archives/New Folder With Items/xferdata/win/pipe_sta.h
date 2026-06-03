/*
 * Copyright Gradient Technologies, Inc. (1991, 1992, 1993, 1994)
 */
/*
 */
/*
 * 
 * 
 */
/* FILE NAME: pipe_state.h */
/* Definition of application-specific state structure of client pipe data.*/
typedef struct pipe_state { 
   int  filehandle;             /* handle of client data file */
   char *filename;              /* name of client data file   */
} pipe_state;
