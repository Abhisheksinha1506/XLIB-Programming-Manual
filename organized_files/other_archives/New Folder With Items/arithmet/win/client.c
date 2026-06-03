/*
 * Copyright Gradient Technologies, Inc. (1991, 1992, 1993, 1994)
 */
/*
 */
/*
 * 
 * 
 */
/* FILE NAME: client.c */
/* This is the client module of the arithmetic example.      */
#include <stdio.h>
#include <windows.h>
#include <dce/rpc.h>
#include "win.h"      /* includes PC-DCE specific info       */

#include "arith.h"    /* header file created by IDL compiler */

long_array a ={100,200,345,23,67,65,0,0,0,0};
long_array b ={4,0,2,3,1,7,5,9,6,8};

/*
main ()                              * not used with windows  *
				     * have changed the entry *
				     * point to be the new    *
				     * SendToServer()	      */
int SendToServer()

{
   long_array    result; 
   int i;

   printf("entering the RPC");
   sum_arrays(a, b, result);           /* A Remote Procedure Call */
   printf("sums:");
   for(i = 0; i < ARRAY_SIZE; i++)
      printf("%ld\n", result[i]);
   printf("  ..Press CALL to run again");
   BackgroundThread = FALSE;       /* reset the RPC active   *
				    * flag to prevent re-    *
				    * entrancy with the DLL  */
   return 0;
}
