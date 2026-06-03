#include <stdio.h>
#ifdef __STDC__
#include <stdlib.h>	/* ANSI Standard only */
#else __STDC__
void exit();    /* lib routine */
#endif __STDC__

main()
{
    char            name[100];  /* name of the file to use  */
    FILE           *in_file;    /* file for input */

    (void) printf("Name? ");
    (void) fgets(name, sizeof(name), stdin);

    in_file = fopen(name, "r");
    if (in_file == NULL) {
        (void) fprintf(stderr, "Could not open file\n");
        exit(8);
    }
    (void) printf("File found\n");
    (void) fclose(in_file);
    return (0);
}
