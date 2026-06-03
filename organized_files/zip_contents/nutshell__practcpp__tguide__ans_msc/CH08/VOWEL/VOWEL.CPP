/********************************************************
 * vowel -- write a program to tell if a letter is 	*
 *	a vowel or a consonant.				*
 *							*
 * Programming problem: 8-5.				*
 *							*
 * Usage:						*
 *	Run the program.				*
 *	Type in letters, it types back answers.		*
 ********************************************************/
#include <iostream.h>

char cur_char;	// Current character
main()
{
    while (1) {
	cout << "Enter a character (or / to exit): ";
	cin >> cur_char;

	if (cur_char == '/')
	    break;

	switch (cur_char) {
	    case 'a':
	    case 'A':
	    case 'e':
	    case 'E':
	    case 'i':
	    case 'I':
	    case 'o':
	    case 'O':
	    case 'u':
	    case 'U':
		cout << cur_char << " is a vowel\n";
		break;
	    case 'y':
	    case 'Y':
		cout << cur_char << " is special case\n";
		break;
	    default:
		if (((cur_char >= 'A') && (cur_char <= 'Z')) ||
		    ((cur_char >= 'a') && (cur_char <= 'z')))
		    cout << cur_char << " is a consonant\n";
		else
		    cout << cur_char << " is not a letter\n";
		break;
	}
    }
    return (0);
}

