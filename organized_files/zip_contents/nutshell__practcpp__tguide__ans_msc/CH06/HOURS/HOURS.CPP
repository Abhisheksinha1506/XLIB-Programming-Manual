/********************************************************
 * hours -- given the number of hours an employee worked*
 *		and his rate per hour, compute his pay.	*
 *							*
 * Programming Problem: 6-6				*
 *							*
 * Usage:						*
 *	Run the program.				*
 *	Enter the pay and the hours.			*
 *	Get the result.					*
 *							*
 * Warning: We use floating point for money.  That's	*
 *	not really a good idea.				*
 *							*
 * Limitations: The output does not use the traditional	*
 *	format for money (2 decimal places). 		*
 *	We need to read the I/O chapter before we can	*
 *	fix this problem.				*
 ********************************************************/
#include <iostream.h>

float pay;	// Pay rate (dollars/hour)
float hours;	// Hours worked
float overtime;	// Overtime hours

main()
{
    cout << "Enter pay rate as dollars per hour (xx.yy): ";
    cin >> pay;

    cout << "Enter hours worked: ";
    cin >> hours;

    if (hours > 40.0)  {
	overtime = hours - 40.0;
	hours = 40.0;
    } else
	overtime = 0.0;

    cout << hours << " regular hours at " << 
	    pay << " per hour: " <<
	    (hours * pay) << '\n';
    cout << overtime << " overtime hours at " <<
	    (pay * 1.5) << " per hour: " <<
	    (overtime * pay * 1.5) << '\n';
    cout << "Total: " << 
	    (hours * pay) +
	    (overtime * pay * 1.5) << '\n';
    return (0);
}
