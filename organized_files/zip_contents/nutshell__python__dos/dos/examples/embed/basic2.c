#include <Python.h>          /* standard API defs  */
#include <import.h>          /* PyImport functions */
#include <graminit.h>        /* parse-mode flags   */
#include <pythonrun.h>       /* PyRun interfaces   */

char *getprogramname() { return "basic2"; }

main() {
    char *cstr;
    PyObject *pstr, *pmod, *pdict;
    printf("%s\n", getprogramname());
    Py_Initialize();

    /* get string.uppercase */
    pmod  = PyImport_ImportModule("string");
    pdict = PyModule_GetDict(pmod);
    pstr  = PyRun_String("uppercase", eval_input, pdict, pdict);

    /* convert to C */
    PyArg_Parse(pstr, "s", &cstr);
    printf("%s\n", cstr);

    /* assign string.X */
    PyObject_SetAttrString(pmod, "X", pstr);

    /* print string.lower */
    (void) PyRun_String("print lower(X)", file_input, pdict, pdict);
    Py_DECREF(pmod);
    Py_DECREF(pstr);
}
