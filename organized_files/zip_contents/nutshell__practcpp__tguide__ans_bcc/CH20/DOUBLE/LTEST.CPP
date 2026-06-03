/********************************************************
 * ltest -- test deleting a single item of a linked	*
 *		list.					*
 *							*
 * Programming Problem: 20-3				*
 ********************************************************/
#include <iostream.h>
#include <iomanip.h>
#include "linked.h"

main()
{
    linked_list a_list;	// List to test

    a_list.add(1);
    a_list.add(2);
    a_list.add(3);
    a_list.add(4);
    a_list.add(5);

    a_list.print(cout);

    a_list.remove(3);
    a_list.print(cout);

    a_list.remove(1);
    a_list.print(cout);

    a_list.remove(5);
    a_list.print(cout);
    
    return (0);
}
