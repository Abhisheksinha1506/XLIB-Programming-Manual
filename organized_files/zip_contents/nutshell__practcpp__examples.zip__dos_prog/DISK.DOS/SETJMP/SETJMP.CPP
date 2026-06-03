#include <setjmp.h>
#include <iostream.h>

jmp_buf location;    // Place to store location data

class list {
    public:
	list(void)  { cout << "list::list() called\n"; }
	~list(void) { cout << "list::~list() called\n"; }
};

void subroutine(void)
{
    class list a_list;    

    // Here we detect an exception
    // and handle it by a "longjmp" out of the routine
    longjmp(location,5);

    // This code is never executed
    // Destructor for a_list never called
}

main()
{
    if (setjmp(location) == 0) {
        cout << "Normal execution\n";
        subroutine();
     } else {
         cout << "Exeception\n";
     }
     return (0);
}
