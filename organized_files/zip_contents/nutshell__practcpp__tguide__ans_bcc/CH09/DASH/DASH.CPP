/********************************************************
 * dash -- replace all "-" with "_"			*
 *							*
 * Programming problem: 9-6				*
 *							*
 * Usage:						*
 *	Run the program.				*
 *	Type in a string and get the result.		*
 ********************************************************/
#include <iostream.h>

/********************************************************
 * dash -- turn all "-" to "_"				*
 ********************************************************/
void hash(
   char string[] // String to change
)
{
    int str_index;	// Current string character

    for (str_index = 0; string[str_index] != '\0'; ++str_index) {
       if (string[str_index] == '-')
	   string[str_index] = '_';
    }
}
	    
main()
{
    const int STRING_MAX = 100;	// Longest possible string
    char string[STRING_MAX];	// Test string

    cout << "Enter test string: ";
    cin.getline(string, sizeof(string));

    cout << "The new string is: " << string << '\n';
    return (0);
}

