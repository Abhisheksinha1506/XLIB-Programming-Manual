/********************************************************
 * words2 -- turn numbers into words			*
 *							*
 * Programming Problem: 8-7				*
 *							*
 * Usage:						*
 *	Run the program					*
 *	Type in a number.				*
 *	Get the text back.				*
 ********************************************************/
#include <iostream.h>

int number;	// The number
int digit1;	// First digit of the number
int digit2;	// Second digit of the number
main()
{
    cout << "Enter a number (0-100): ";
    cin >> number;

    switch (number) {
	case 0:
	    cout << "zero";
	    break;
	case 10:
	    cout << "ten";
	    break;
	case 11:
	    cout << "eleven";
	    break;
	case 12:
	    cout << "twelve";
	    break;
	case 13:
	    cout << "thirteen";
	    break;
	case 14:
	    cout << "fourteen";
	    break;
	case 15:
	    cout << "fifteen";
	    break;
	case 16:
	    cout << "sixteen";
	    break;
	case 17:
	    cout << "seventeen";
	    break;
	case 18:
	    cout << "eighteen";
	    break;
	case 19:
	    cout << "nineteen";
	    break;
	case 100:
	    cout << "one hundred";
	    break;
	default:
	    digit1 = number / 10;
	    digit2 = number % 10;

	    switch (digit1) {
		case 0:
		    // Do nothing
		    break;
		case 1:
		    cout << "Illegal value ";
		    break;
		case 2:
		    cout << "twenty";
		    break;
		case 3:
		    cout << "thirty";
		    break;
		case 4:
		    cout << "forty";
		    break;
		case 5:
		    cout << "fifty";
		    break;
		case 6:
		    cout << "sixty";
		    break;
		case 7:
		    cout << "seventy";
		    break;
		case 8:
		    cout << "eighty";
		    break;
		case 9:
		    cout << "ninety";
		    break;
		default:
		    cout << "illegal digit1\n";
		    break;
	    }
	    switch (digit2) {
		case 0:
		    // Do nothing
		    break;
		case 1:
		    cout << "-one";
		    break;
		case 2:
		    cout << "-two";
		    break;
		case 3:
		    cout << "-three";
		    break;
		case 4:
		    cout << "-four";
		    break;
		case 5:
		    cout << "-five";
		    break;
		case 6:
		    cout << "-six";
		    break;
		case 7:
		    cout << "-seven";
		    break;
		case 8:
		    cout << "-eight";
		    break;
		case 9:
		    cout << "-nine";
		    break;
		default:
		    cout << "Illegal digit2\n";
		    break;
	    }
	    break;
    }
    cout << '\n';
    return (0);
}
	

