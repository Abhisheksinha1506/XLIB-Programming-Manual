/********************************************************
 * swap -- swap two integers				*
 *	Without using a temporary variable declared 	*
 *	outside the macro.				*
 *							*
 * Programming Problem: 10-4				*
 ********************************************************/

/********************************************************
 * swap -- swap two integers				*
 ********************************************************/
#define swap(x,y) {				\
    int temp; 	/* Our temporary variable */	\
						\
    temp = (x);					\
    (x) = (y);					\
    (y) = temp;					\
}

main() { return (0); }		// Dummy main
