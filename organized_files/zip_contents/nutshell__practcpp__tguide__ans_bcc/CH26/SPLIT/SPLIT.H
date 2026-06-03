/********************************************************
 * split -- figures out where to split long lines	*
 ********************************************************/
#ifndef _SPLIT_H_
#define _SPLIT_H_
/********************************************************
 * split -- returns a good split point in a line	*
 *	or -1 if the line is too short to split		*
 ********************************************************/
extern int split(
    const char line[],	// Line to split
    const int point	// Point at or before the break
);
#endif /* _SPLIT_H_ */
