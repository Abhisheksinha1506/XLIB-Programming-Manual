/********************************************************
 * count -- count the number of positive and negative	*
 *		numbers in a series of numbers.		*
 *							*
 * Programming Problem: 7-6				*
 *							*
 * Usage:						*
 *	Run the program.				*
 *		Type in a number 			*
 *		Get results so far.			*
 *		Repeat until you're out of numbers.	*
 ********************************************************/
#include <iostream.h>

unsigned int negative_count = 0; // Numbers < 0
unsigned int positive_count = 0; // Numbers >= 0
char answer;		// More? answer
int number;		// Number we are looking at

main()
{
    while (1) {
	cout << "Next number? ";
	cin >> number;

	if (number < 0)
	    ++negative_count;
	else 
	    ++positive_count;
	
	cout << positive_count << " positive numbers\n";
	cout << negative_count << " negative numbers\n";
	cout << '\n';

	cout << "More [y/n]? ";
	cin >> answer;

	if ((answer == 'n') || (answer == 'N'))
	    break;
    }
    return (0);
}

