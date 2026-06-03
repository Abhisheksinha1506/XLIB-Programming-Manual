#include <Python.h>
char *getprogramname() { return "basic1"; }

main() {
    printf("%s\n", getprogramname());
    Py_Initialize();
    PyRun_SimpleString("import string");
    PyRun_SimpleString("print string.uppercase"); 
    PyRun_SimpleString("x = string.uppercase"); 
    PyRun_SimpleString("print string.lower(x)"); 
}
