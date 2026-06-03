/********************************************************
 * tarray -- test the array class			*
 *							*
 * Programming Problem: 24-2				*
 *							*
 * Usage:						*
 * 	Run the program, get the results (should get	*
 *	an exception.					*
 ********************************************************/
#include <iostream.h>

#include "array.h"

main()
{
    int i;			// General purpose index

    // An array to test
    bound_array<int> int_array(1,10);

    for (i = 1; i <= 10; ++i)
	int_array[i] = i;

    for (i = 1; i <= 10; ++i)
	cout << "Array[" << i << "]= " << int_array[i] << '\n';

    cout.flush();
    int_array[11] = 1;	// Generate exception
    return (0);
}



