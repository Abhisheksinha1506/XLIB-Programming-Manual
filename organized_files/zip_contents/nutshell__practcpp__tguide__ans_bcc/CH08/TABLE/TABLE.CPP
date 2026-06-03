/********************************************************
 * table -- write out a 10x10 multiplication table	*
 *							*
 * Programming problem: 8-4				*
 *							*
 * Usage:						*
 *	Run the program, get the result.		*
 ********************************************************/
#include <iostream.h>

int row;		// Current row number
int col;		// Current column number
int result;		// Current multiplier

main()
{
    // Write out the top line
    cout << "X   ";
    for (col = 1; col <= 10; ++col) {
	cout << "  ";
        if (col < 10)
	    cout << ' ';
	cout << col;
    }
    cout << "\n";

    cout << "---+";
    for (col = 1; col <= 10; ++col) 
       cout << "----";
    cout << '\n';

    // Write out the multiplication table
    for (row = 1; row <= 10; ++row) {
        if (row < 10)
	    cout << ' ';
	cout << row;

	cout << " |";

	for (col = 1; col <= 10; col++) {
	    result = col * row;
	    cout << ' ';

	    // Output the number as 3 characters
	    if (result < 100)
		cout << ' ';
	    if (result < 10)
		cout << ' ';
	    cout << result;
	}
	cout << '\n';
    }
    return (0);
}

	    
	
    
