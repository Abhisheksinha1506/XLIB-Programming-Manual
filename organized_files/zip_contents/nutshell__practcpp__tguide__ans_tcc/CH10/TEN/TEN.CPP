/********************************************************
 * ten -- a macro that returns true (10 if the parameter*
 *	is divisible by 10, and false (0) otherwise.	*
 *							*
 * Programming Problem: 10-2				*
 ********************************************************/

/********************************************************
 * TEN(x) -- returns					*
 *	1 -- x is an even multiple of 10		*
 *	0 -- x is not an even multiple of 10		*
 ********************************************************/

#define TEN(x) (((x) % 10) == 0)

main() {return(0);} 	// Dummy main
