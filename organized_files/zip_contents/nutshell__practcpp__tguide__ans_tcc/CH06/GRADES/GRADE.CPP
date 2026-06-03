/********************************************************
 * grade -- Give a student's grade (0-100) compute a 	*
 *	letter grade base on the following table:	*
 *		 0-60	F				*
 *		61-70	D				*
 *		71-80	C				*
 *		81-90	B				*
 *		90-100	A				*
 *		(anything over 100 is also an A)	*
 *		(anything less than 0 is an F)		*
 *							*
 * Programming Problem: 6-2.				*
 *							*
 * Usage:						*
 *	Run the program.				*
 *	Enter the numerical grade.			*
 *	Get the letter back.				*
 ********************************************************/
#include <iostream.h>

char letter_grade;	// Letter grade
int  number_grade;	// Numeric form of the grade

main()
{
    cout << "Enter grade number (0-100): ";
    cin >> number_grade;

    if (number_grade <= 60) 
	letter_grade = 'F';
    else if (number_grade <= 70)
	letter_grade = 'D';
    else if (number_grade <= 80)
	letter_grade = 'C';
    else if (number_grade <= 90)
	letter_grade = 'B';
    else 
	letter_grade = 'A';
    
    cout << number_grade << " translates to a letter grade of " << 
	    letter_grade << '\n';
    return (0);
}
