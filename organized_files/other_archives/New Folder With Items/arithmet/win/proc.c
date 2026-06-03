/*
 * Copyright Gradient Technologies, Inc. (1991, 1992, 1993, 1994)
 */
/*
 */
/*
 * 
 * 
 */
/* FILE NAME: procedure.c */
/* An implementation of the procedure defined in the arithmetic interface. */
#include <stdio.h>
#include "arith.h"           /* header file produced by IDL compiler */

void sum_arrays(a, b, c)    /* implementation of the sum_arrays procedure */
   long_array a;
   long_array b;
   long_array c;
   {
      int i;

      for(i = 0; i < ARRAY_SIZE; i++)
         c[i] = a[i] + b[i];    /* array elements are each added together */
   }
