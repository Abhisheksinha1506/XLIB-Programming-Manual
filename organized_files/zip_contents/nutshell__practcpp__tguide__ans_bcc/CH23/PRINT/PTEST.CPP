/********************************************************
 * ptest -- test the print class.			*
 *							*
 * Programming Problem 23-1.				*
 *							*
 * Usage:						*
 *	Run the program, check ptest.out		*
 ********************************************************/
#include <iostream.h>
#include <fstream.h>
#include <stdio.h>

#include "print.h"

main()
{
    print a_printer;	// Printer class

    a_printer.open_file("ptest.out");
    a_printer.define_header("This is the title");

    int i;	// Ransom index
    char line[50];	// Line to print

    for (i = 1; i < 150; i++) {
	sprintf(line, "Line %d", i);
	a_printer.print_line(line);
    }

    a_printer.page();

    for (i = 150; i < 180; i++) {
	sprintf(line, "Line %d", i);
	a_printer.print_line(line);
    }

    a_printer.page();

    for (i = 180; i < 190; i++) {
	sprintf(line, "Line %d", i);
	a_printer.print_line(line);
    }
    return (0);
}

