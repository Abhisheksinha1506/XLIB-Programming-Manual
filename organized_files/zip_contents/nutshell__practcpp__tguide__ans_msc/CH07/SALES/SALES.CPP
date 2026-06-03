/********************************************************
 * sales -- add on an 8% sales tax on a given amount.	*
 *							*
 * Programming Problem: 7-4				*
 *							*
 * Usage:						*
 *	Run the program.				*
 *	Type in the amount of the sale in pennies	*
 *	Get the result in pennies.			*
 *							*
 * Todo: Read the I/O chapter and format the output 	*
 *	with a decimal point.  After all who uses 198	*
 *	for $1.98.					*
 ********************************************************/
#include <iostream.h>

const float sales_tax = 0.08;	// Sales tax as a fraction

int price;			// Price of the item

main()
{
    cout << "Enter the price in pennies (no decimal): ";
    cin >> price;

    cout << "Sales tax on " << price << " is " <<
	int(float(price) * sales_tax + 0.5) << '\n';
    
    return (0);
}
