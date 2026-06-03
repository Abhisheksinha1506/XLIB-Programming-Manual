/*
 * Copyright Gradient Technologies, Inc. (1991, 1992, 1993, 1994)
 */
/*
 */
/*
 * 
 * 
 */
/*
 * util.c
 *
 * Utility routines for the Windows Grade program.  This module
 * contains error handling code.  The caller invokes the macro
 * ERROR_CHECK, and if an error is encountered, calls "error_exit". See
 * the PC-DCE ADK for details here, as this is the same code used, and
 * documented with the "Greet" sample.
 * This additionally contains code for mapping "printf" to the listbox,
 * as well as code for scrolling through that box.
 */

#include <stdarg.h>			/* standard C include 		  */
#include <windows.h>			/* needed for all windows modules */
#include <string.h>			/* standard C include 		  */
#include <dialogs.h>			/* for symbols defined in dialog  */
#include <dce/nbase.h>			/* dce include			  */
#include <dce/dceerror.h>		/* dce include			  */
#include "win.h"			/* PC-DCE include for this applic */

/*
 * This function is used as part of the ERROR_CHECK macro
 * to report DCE errors to a Windows Message Box
 */
void error_exit (
    error_status_t status,
    char           *text)
{
    unsigned char message_text[100], error_text[100];
    int dummy;

    dce_error_inq_text (status, error_text, &dummy);

    wsprintf ((LPSTR) message_text,
              (LPSTR) "Error: %s - %s", 
              (LPSTR) text, 
              (LPSTR) error_text);

    MessageBox (GetFocus(), message_text, 
              AppName,
              MB_ICONASTERISK | MB_OK);

    DestroyWindow (hwnd);
}


void MsgBox (
    LPSTR       msg)
{
    MessageBox (hwnd, msg, AppName, MB_OK | MB_ICONINFORMATION);
}

/*
 * A simple printf() function that writes to a listbox.
 */
int printf (
    const char *format, ...)
{
    va_list ap;
    int     result;
    char    str[MAX_STR];
    char    *s;
    HWND    hwndCtl;

    /*
     * Build output string, and convert newlines to blanks.
     */
    va_start (ap, format);
    result = vsprintf (str, format, ap);
    va_end (ap);
    s = str;
    while (*s) {
        if (*s == '\n')
            *s = ' ';
        s++;
    }

    /*
     * Output the string and optionally scroll.
     */
    SendDlgItemMessage (hwndGradeDlg, ID_STATUS, LB_ADDSTRING,
                        0, (LPARAM) ((LPSTR) str));
    if (++OutLines >= 10) {
        hwndCtl = GetDlgItem (hwndGradeDlg, ID_STATUS);
        SendMessage (hwndCtl, WM_VSCROLL, SB_BOTTOM, MAKELONG (0, hwndCtl));
    }

    return result;
}

