/********************************************************
 * stest -- Test out the search open function		*
 ********************************************************/
#include <iostream.h>
#include <fstream.h>

#include "search.h"

const char *const file_list[] = {
   "file_a.txt",
   "file_b.txt",
   "file_c.txt",
   "file_d.txt",
   NULL
};

main()
{
    ifstream in_file;	// Input file

    cout << "Open status: " << search_open(in_file, file_list) << '\n';

    char line[100];

    in_file.getline(line, sizeof(line));
    cout << "First line:\n";
    cout << line << '\n';

    return (0);
}
