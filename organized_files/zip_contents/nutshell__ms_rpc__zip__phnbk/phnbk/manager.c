/*
**
**
** MODULE: manager.c
**
**
** PROGRAM: phnbk application
**
**
**          
**
**
*/      

#include <stdio.h>
#include <string.h>
#include <malloc.h>
#include <stdlib.h>

#include "phnbk.h"

#ifdef WIN32
#endif

extern FILE *filehandle;         /* Phonebook file filehandle */
extern short previous_operation; /* Keeps track of previous operation */
/*
**
** FUNCTION:  getfileline
**
** PURPOSE:
**      Retrieve Lines from input file
**
*/
int 
getfileline
           (
            line, 
            phone
           )
unsigned char * line;
FILE * phone;
{
    /*
    ** Each call of this routine returns a line of the 
    **    phonebook file.  On EOF, it returns -1.
    */
    char ch;

    while ((ch = fgetc(phone)) != '\n' && ch != EOF)
        {
        /*
        ** Tabs are unpredictable, so substitute
        **    three spaces if you run across a tab...
        */
        if (ch == '\t')
            {
            *line++ = ' ';
            *line++ = ' ';
            *line++ = ' ';
            }
        else        
            *line++ = ch;
        
        }

    *line++ = '\0';

    if (ch == EOF)
        return (END);
    else
        return (NORMAL);
}

/*
**
** FUNCTION:  lookup
**
** PURPOSE:
**      Look up entries in database
**
*/
short 
lookup 
      ( 
       op,
       stringin, 
       stringout 
      )
short op;
unsigned char stringin[LINESIZE];
unsigned char stringout[LINESIZE];
{
    unsigned char buf[LINESIZE];

    /*
    ** Switch on requested operation
    */ 
    switch (op)
        {
        case  RESET:
            /*
            **  Reset context
            */
            printf("Phonebook:\tRESET\n");

            rewind(filehandle);

            previous_operation = FIRSTMATCH;

            return(NORMAL);

            break;

        case  FIRSTMATCH:
            /*
            **  Look for first match of a string, starting at the
            **    beginning of the file...
            */
            printf("Phonebook:\tFIRSTMATCH\n");

            rewind(filehandle);

            break;


        case  NEXTMATCH:
            /*
            **  Nothing special here, fall out and continue search
            */
            printf("Phonebook:\tNEXTMATCH\n");
            break;


        case  BROWSE:
            /*
            **  A BROWSE operation just returns the next entry...
            **
            **  If the last operation was a BROWSE that got an EOF,
            **     then rewind and start cycling through again.
            */
            printf("Phonebook:\tBROWSE\n");

            if (previous_operation == BROWSE_RESET)
                rewind (filehandle);
           
            if ((getfileline(buf,filehandle)) != -1)
                {

                /*
                **  If not EOF, then just return next entry.
                */
                strcpy ((char *)stringout,(char *)buf);

                printf("Phonebook: \tFound %s\n", buf);

                previous_operation = BROWSE;

                return(NORMAL);
                }
            else
                {
                /* 
                **  This allows the client to flag "no more entries"
                **  before cycling through the file again on 
                **  another BROWSE request.
                */ 
                previous_operation = BROWSE_RESET;
        
                return(END);
                }
        }

    /*
    ** Keep track of previous operation in p_context
    */
    previous_operation = op; 

    /*
    **  Either return the line of the file that contains a string
    **  match, or return -1...
    */

    while ((getfileline(buf,filehandle)) != -1)
        {
        if ((strstr((char *)buf, (char *)stringin)) != (char *) NULL)
            {
            printf("Phonebook: \tFound %s\n", buf);
            strcpy ((char *)stringout,(char *)buf);
            return(NORMAL);
            }
        }

    return(END);
}
