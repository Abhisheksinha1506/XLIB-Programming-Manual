/* "more" clone by using DOS char output INT21H Func 2 */

#include <stdio.h>
#include <stdlib.h>
#include <dos.h>
#include <conio.h>
#define ROWS 20		/* 20 lines per screen */

main(int argc, char *argv[])
{
int ch, keych;
unsigned int lines =0;
int numlines = ROWS;
FILE *fpin;
char buf[512], *strptr;

        if(argc == 1)
        {
                printf("Usage: dtype filename [numlines]\n\n");
		printf("       where \"numlines\" is the number of text lines\n");
		printf("       of a screenful (default=20)\n");
                exit(1);
        }

	if(argc == 3)
	{
		numlines = atoi(argv[2]);
		if(numlines < 5) numlines = 5;
		numlines--;
	}
        if( (fpin = fopen(argv[1], "rb")) == NULL)
        {
                printf("Can't open file: %s\n", argv[1]);
                exit(1);
        }

	
        while( fgets(buf, 510, fpin) != NULL)
        {
		if((lines % numlines) == numlines-1)
		{
		    printf("[7m---MORE---[space to continue, or Q to quit] [m");
		    while( (ch = getch()) != ' ' && ch != 'q' && ch != 'Q');
		    if(ch == 'q') break;
		    printf("\r                                               \r");
		}
		lines++;
		strptr = buf;
		while( (ch = *strptr++) != '\0')
                    bdos(2, (unsigned)ch, 0);       /* DOS char output */
        } /* end of while() */

        fclose(fpin);

}

