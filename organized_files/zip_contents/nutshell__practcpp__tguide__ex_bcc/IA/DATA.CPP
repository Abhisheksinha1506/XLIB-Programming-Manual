#include <iostream.h>
#include <stdlib.h>

main()
{
    float   num;
    int     index;

    for (index = 0; index < 5000; ++index) {
	cout << (drand48() * 110.0 - 4.0) << '\n';
    }
}
