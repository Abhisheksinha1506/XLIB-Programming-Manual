/********************************************************
 * swap -- swap two integers				*
 *							*
 * Programming Problem: 10-4				*
 ********************************************************/

static int temp;	// Temporary integer for swapping
			// (See modular programming chapter for meaning
			// of the word "static" in this context)

/********************************************************
 * swap -- swap two integers				*
 ********************************************************/
#define swap(x,y) {	\
    temp = (x);		\
    (x) = (y);		\
    (y) = temp;		\
}

main() { return (0); }		// Dummy main
