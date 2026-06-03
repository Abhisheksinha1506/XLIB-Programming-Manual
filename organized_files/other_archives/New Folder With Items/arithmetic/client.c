/* FILE NAME: client.c */
/* This is the client module of the arithmetic example. */
#include <stdio.h>
#include "arithmetic.h"    /* header file created by IDL compiler */

long_array a ={100,200,345,23,67,65,0,0,0,0};
long_array b ={4,0,2,3,1,7,5,9,6,8};

main ()
{
   long_array    result; 
   int i;

   sum_arrays(a, b, result);           /* A Remote Procedure Call */
   puts("sums:");
   for(i = 0; i < ARRAY_SIZE; i++)
      printf("%ld\n", result[i]);
}
