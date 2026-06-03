/********************************************************
 * rect -- compute the circumference of a rectangle and *
 *	its area.					*
 *							*
 * Programming Problem: 5-3.				*
 *							*
 * Usage:						*
 *	run the program.				*
 *	type in the width and height.			*
 *	get the answers.				*
 *							*
 * Derived for the program "ch04/rect/rect.cc".		*
 ********************************************************/
#include <iostream.h>

float width;	// Width of the rectangle
float height;	// Height of the rectangle

main()
{
   cout << "Enter width of the rectangle: ";
   cin >> width;

   cout << "Enter the height of the rectangle: ";
   cin >> height;

   cout << "Rectangle size " << width << 'x' << height << '\n';
   cout << "Circumference " << (width + height) * 2.0 << '\n';
   cout << "Area " << width * height << '\n';
   return (0);
}
