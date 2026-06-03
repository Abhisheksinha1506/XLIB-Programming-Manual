/********************************************************
 * minute -- convert hours/minutes -> minutes.		*
 *							*
 * Programming problem: 5-5.				*
 *							*
 * Usage:						*
 *	Run the program					*
 *	Enter hours and minutes.			*
 *	Get the results.				*
 ********************************************************/
#include <iostream.h>

int hours;		// Hours from user
int minutes;		// Minutes from user

main()
{
    cout << "Enter hours and minutes separated by a space\n";
    cout << "Hours Minutes: ";
    cin >> hours >> minutes;

    cout << hours << ':' << minutes << " is " <<
	  ((hours * 60) + minutes) << " minutes\n";
    return (0);
}
