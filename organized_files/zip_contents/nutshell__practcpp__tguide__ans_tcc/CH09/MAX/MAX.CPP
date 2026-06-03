/********************************************************
 * max -- return the maximum of an array of numbers	*
 *							*
 * Programming Problem: 9-5.				*
 ********************************************************/
#include <iostream.h>
// Array to check
int array[10] = {1, 3, 5, 11, 99, 33, 80, 5, 7, 9};
//		 1  2  3  4   5   6   7   8  9  10

/********************************************************
 * max -- returns the maximum number in an array	*
 *							*
 * Returns: Biggest number				*
 ********************************************************/
int max(
    const int data[],		// The data to look at
    const unsigned int n_data	// Number of elements
)
{
    unsigned int index;		// Index into the data
    int result = data[0];		// Current maximum number

    for (index = 1; index < n_data; ++index) {
	if (data[index] > result)
	    result = data[index];
    }
    return (result);
}


main()
{
   cout << "The max is " << max(array, 10) << '\n';
   return(0);
}

