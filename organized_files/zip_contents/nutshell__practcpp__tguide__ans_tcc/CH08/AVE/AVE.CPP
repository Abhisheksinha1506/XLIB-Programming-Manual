/********************************************************
 * ave -- average a series of numbers.			*
 *	parallel resistors.				*
 *							*
 * Programming Problem: 8-3.				*
 *							*
 * Usage:						*
 *	Run the program.				*
 *	Type in the number of numbers.			*
 *	Type in each value.				*
 *	Get answer.					*
 ********************************************************/
#include <iostream.h>

float cur_value;	// Current number 
float sum = 0;		// Running sum

int n_numbers;		// Number of resistors
int number_count;	// Counter for current input resistor

main()
{
    cout << "Enter number of numbers to average: ";
    cin >> n_numbers;

    for (number_count = 0; number_count < n_numbers; ++number_count) {
	cout << "Enter number #" << number_count << ": ";
	cin >> cur_value;

	sum += cur_value;
    }
    cout << "Average is " << (sum / n_numbers) << '\n';
    return (0);
}
