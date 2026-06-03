#include <Python.h>

main(argc, argv)
int argc;
char **argv;
{
    Py_Initialize();                                     /* initialize python */
    PyRun_SimpleString("print 'Hello embedded world!'"); /* run  python code */

    /* use our C extension module */
    PyRun_SimpleString("from environ import *"); 
    PyRun_SimpleString(
           "for i in range(5):\n"
                "\tputenv('USER', 'T.Howle the ' + `i`)\n"
                "\tprint getenv('USER')\n\n" );

    PyRun_SimpleString("print 'Bye embedded world!'");
}

char *getprogramname() { return "embed"; }    /* not always needed */
