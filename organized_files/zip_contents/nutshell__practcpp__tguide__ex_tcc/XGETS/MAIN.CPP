/********************************************************
 * program -- An interactive program			*
 *							*
 * Usage:						*
 *	program [options]				*
 *							*
 * Options:						*
 *	-S -- save all user input in the file		*
 *		"input.sav"				*
 ********************************************************/
#include <stdio.h>

FILE *save_file = NULL;	/* File for user input save */


main(argc, argv)
int argc;
char *argv[];
{
    while ((argc > 1) && (argv[1][0] == '-')) {
	switch (argv[1][1]) {
	    /*
	     * Other program switches
	     */
	    case 'S':
		save_file = fopen(SAVE_NAME, "w");
		if (save_file == NULL) {
		    (void)fprintf(stderr,"Unable to create %s\n", SAVE_NAME);
		    exit (8);
		break;



