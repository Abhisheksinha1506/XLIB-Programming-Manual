/********************************************************
 * hours -- convert minutes into hours:minutes		*
 *							*
 * Programming problem: 5-6.				*
 *							*
 * Usage:						*
 *	Run the program					*
 *	Enter minutes.					*
 *	Get the results.				*
 ********************************************************/
#include <iostream.h>

int hours;		// Hours (computed)
int minutes;		// Minutes (computed)
int total_minutes;	// Minutes from the user

main()
{
    cout << "Enter minutes: ";
    cin >> total_minutes;

    hours   = total_minutes / 60;
    minutes = total_minutes % 60;

    cout << total_minutes << " is " << hours << ':' << minutes << '\n';
    return (0);
}
