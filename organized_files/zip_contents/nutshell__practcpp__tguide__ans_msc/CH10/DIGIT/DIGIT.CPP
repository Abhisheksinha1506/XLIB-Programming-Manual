/********************************************************
 * digit -- check to see if a character is a digit	*
 *	or a hex digit.					*
 *							*
 * Programming Problem: 10-3				*
 ********************************************************/

/********************************************************
 * is_digit -- return true if a character is a digit	*
 ********************************************************/
#define is_digit(x)  (((x) >= '0') && ((x) <= '9'))

/********************************************************
 * is_hex -- return true if a character is a hex digit	*
 ********************************************************/
#define is_hex(x) (is_digit(x) || 			\
		   (((x) >= 'a') && ((x) <= 'f')) ||	\
		   (((x) >= 'A') && ((x) <= 'F')))

main() { return (0); } // Dummy main
