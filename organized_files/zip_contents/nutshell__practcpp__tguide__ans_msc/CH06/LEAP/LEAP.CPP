/********************************************************
 * leap -- tell if a year is a leap year.		*
 *							*
 * Programming Problem: 6-5.				*
 *							*
 * Usage:						*
 *	Run the program.				*
 *	Type in a year.					*
 *	Get the result.					*
 *							*
 * Warning: Does not work for years less than 1752.	*
 ********************************************************/
#include <iostream.h>

long int year;	// Year we are working on
main()
{
    cout << "Enter year: ";
    cin >> year;

    if ((year % 4) == 0) {
	if ((year % 100) == 0) {
	    if ((year % 400) == 0) 
		cout << "Leap year\n";
	    else
		cout << "Not a leap year\n";
	} else
	    cout << "Leap year\n";
    } else
	cout << "Not a leap year\n";
    
    return (0);
}
