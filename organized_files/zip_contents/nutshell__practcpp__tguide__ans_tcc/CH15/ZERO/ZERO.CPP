/********************************************************
 * zero -- tests a function to zero a section of memory	*
 *							*
 * Programming Problem: 15-1				*
 ********************************************************/
#include <iostream.h>

/********************************************************
 * zero -- zeros an area of memory			*
 *							*
 * Note: The standard function "memset" does a better	*
 *	job.						*
 ********************************************************/
void zero(
    char *pointer,	// Pointer to the memory
    unsigned int size	// Size of the data
)
{
    for (/* size set */; size > 0; --size) {
	*pointer = '\0';
	++pointer;
    }
}
