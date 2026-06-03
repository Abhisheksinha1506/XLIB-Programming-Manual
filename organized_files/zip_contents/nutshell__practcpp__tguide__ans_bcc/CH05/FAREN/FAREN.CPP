/********************************************************
 * faren -- convert Celsius to Fahrenheit.		*
 *							*
 * Programming problem: 5-1				*
 *							*
 * Usage:						*
 *	run the program.  				*
 *	type in a Celsius temperature.			*
 *	a Fahrenheit value is displayed			*
 ********************************************************/
#include <iostream.h>

float celsius;	// Celsius temperature
float faren;	// Fahrenheit value of the temperature.

main()
{
    cout << "Enter temperature in Celsius: ";
    cin >> celsius;

    faren = 9.0 / 5.0 * celsius + 32.0;

    cout << celsius << " degrees Celsius is\n";
    cout << faren << " degrees Fahrenheit\n";
    return (0);
}
