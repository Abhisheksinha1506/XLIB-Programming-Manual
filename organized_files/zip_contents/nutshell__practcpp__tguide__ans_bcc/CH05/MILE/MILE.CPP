/********************************************************
 * mile -- convert miles to kilometers.			*
 *							*
 * Programming problem: 5-3.				*
 *							*
 * Usage: 						*
 *	Run the program.				*
 *	type in the miles.				*
 *	get the kilometers.				*
 ********************************************************/
#include <iostream.h>

float miles;	// Miles entered
main()
{
    cout << "Enter number of miles ";
    cin >> miles;

    cout << miles << "Miles are " <<  (miles / 0.6213712) << " kilometers\n";
    return (0);
}
