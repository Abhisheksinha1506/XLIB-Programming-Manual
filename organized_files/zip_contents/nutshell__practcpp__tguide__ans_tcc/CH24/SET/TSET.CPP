/********************************************************
 * tset -- test the set class				*
 *							*
 * Programming Problem: 24-3.				*
 *							*
 * Usage: 						*
 *	Run the program, get the results		*
 ********************************************************/
#include <iostream.h>
#include "set.h"

main()
{
    set_class<int> int_set;	// Set of integers

    int_set.set(1);
    int_set.set(2);
    int_set.set(3);

    int_set.clear(2);

    int i;	// Random index

    for (i = 0; i < 5; i++) {
        cout << "Test of " << i << " result= " << int_set.test(i) << '\n';
    }
    return (0);
}

