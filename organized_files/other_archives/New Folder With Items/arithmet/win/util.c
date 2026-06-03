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
 * Utility routines used by the "arithmetic" program.
 */

#include <stdarg.h>
#include <windows.h>
#include <string.h>
#include <dialogs.h>
#include <dce/nbase.h>
#include <dce/dceerror.h>
#include "win.h"

/*
 * Used with the ERROR_CHECK macro to report DCE errors
 * to a Windows pop-up box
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
    result = wvsprintf (str, format, ap);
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
    SendDlgItemMessage (hwndArithDlg, ID_STATUS, LB_ADDSTRING,
                        0, (LPARAM) ((LPSTR) str));
    if (++OutLines >= 10) {
        hwndCtl = GetDlgItem (hwndArithDlg, ID_STATUS);
        SendMessage (hwndCtl, WM_VSCROLL, SB_BOTTOM, MAKELONG (0, hwndCtl));
    }

    return result;
}

