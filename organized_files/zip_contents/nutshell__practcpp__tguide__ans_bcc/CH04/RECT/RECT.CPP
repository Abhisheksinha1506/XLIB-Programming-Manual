/********************************************************
 * rect -- compute the circumference of a rectangle and *
 *	its area.					*
 *	The rectangle is 3 by 5.			*
 *							*
 * Programming Problem: 4-3.				*
 *							*
 * Usage:						*
 *	run the program, get the result.		*
 *							*
 * Question for the student: What must be changed in	*
 * this program so it works on a 6.8 x 2.3 rectangle?	*
 ********************************************************/
#include <iostream.h>

int width = 5;	// Width of the rectangle
int height = 3;	// Height of the rectangle

main()
{
   cout << "Rectangle size " << width << 'x' << height << '\n';
   cout << "Circumference " << (width + height) * 2 << '\n';
   cout << "Area " << width * height << '\n';
   return (0);
}
