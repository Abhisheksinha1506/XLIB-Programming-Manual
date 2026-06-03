/********************************************************
 * hash -- compute a very primitive has code on a string*
 *							*
 * Programming problem: 9-4				*
 *							*
 * Usage:						*
 *	Run the program.				*
 *	Type in a string and get the result.		*
 ********************************************************/
#include <iostream.h>

/********************************************************
 * hash -- return a hash code for a string.		*
 *							*
 * Returns						*
 *	hash code (such as it is.)			*
 ********************************************************/
int hash(
   const char string[] // String to hash
)
{
    int str_index;	// Current string character
    int sum = 0;	// Hash sum

    for (str_index = 0; string[str_index] != '\0'; ++str_index) {
       sum += string[str_index];
    }
    return (sum);
}
	    
main()
{
    const int STRING_MAX = 100;	// Longest possible string
    char string[STRING_MAX];	// Test string

    cout << "Enter a string: ";
    cin.getline(string, sizeof(string));

    cout << "Hash code is " << hash(string) << '\n';
    return (0);
}

