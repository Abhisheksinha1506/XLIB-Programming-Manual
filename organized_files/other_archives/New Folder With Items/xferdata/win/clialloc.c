/*
 * Copyright Gradient Technologies, Inc. (1991, 1992, 1993, 1994)
 */
/*
 */
/*
 * 
 * 
 */
/* FILE NAME: client_alloc.c */
#include <stdio.h>
#include "x_data.h"
#include "pipe_sta.h"

#define BUFFER_SIZE 2000
idl_short_float client_buffer[BUFFER_SIZE];

void client_alloc(state, bsize, buf, bcount)     /* allocation for a pipe */
pipe_state          *state;           /* coordinates pipe procedure calls */
idl_ulong_int       bsize;            /* desired size of buffer in bytes  */
idl_short_float     **buf;            /* allocated buffer                 */
idl_ulong_int       *bcount;          /* allocated buffer size in bytes   */
{
    *buf = client_buffer;
    *bcount = BUFFER_SIZE;
    return;
}
