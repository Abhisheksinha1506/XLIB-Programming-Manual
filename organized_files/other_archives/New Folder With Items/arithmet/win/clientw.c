/*
 * Copyright Gradient Technologies, Inc. (1991, 1992, 1993, 1994)
 */
/*
 */
/*
 * 
 * 
 */
/****************************************************************************

    PROGRAM: clientw.c

    PURPOSE: Basic Windows front end for a PC-DCE application.

    FUNCTIONS:

        WinMain() - calls initialization function, processes dialog box messages
        ArithDlgProc() - processes messages for the "arith" dialog box

   (C) Copyright Gradient Technologies, Inc.. 1994.  All rights reserved.

   You have a royalty-free right to use, modify, reproduce and
   distribute this Sample Application in any manner you see useful,
   provided that you agree that Gradient has no warranty obligations or
   liability for any files that are modified.

****************************************************************************/

#include "windows.h"                /* required for all Windows applications */
#include <string.h>
#include <errno.h>
#include <io.h>
                                    /* DCE include files                   */
#include <pthread.h>
#include <dce/rpc.h>
#include <dce/pcdce.h>
#include "win.h"                    /* includes application specific info  */
#include "dialogs.h"                /* include for the dialog box itself   */

HINSTANCE hinst;                    /* program instance handle             */
HWND hwnd;                          /* main window handle                  */
HWND hwndArithDlg;                  /* dialog window handle                */

char AppName[] = "Arithmetic Client";    /* name passed to DCETaskinit()   */

char server_name[MAX_STR];          /* CDS name of server                  */
BOOL BackgroundThread = FALSE;      /* RPC thread active flag              */
int OutLines;                       /* scroll control                      */

static char TaskName[MAX_STR];      /* used for DCETaskInit()              */

/****************************************************************************

    FUNCTION: WinMain(HANDLE, HANDLE, LPSTR, int)

    PURPOSE: calls initialization function

    COMMENTS:

        Windows recognizes this function by name as the initial entry point 
        for the program.

****************************************************************************/

/*
 * Main Windows procedure
 */
int PASCAL WinMain (
    HINSTANCE   hInstance,
    HINSTANCE   hPrevInstance,
    LPSTR       lpCmdLine,
    int         nCmdShow)
{

    hinst = hInstance;

    /*
     * Initialize DCE
     */
    wsprintf (TaskName, "%s Task %d", (LPSTR) AppName, GetCurrentTask ());
    if (DCETaskInit (TaskName, 0, NULL) == -1)
        return FALSE;

    DialogBox(hinst,ID_ARITH_CLIENT,(HWND) NULL,ArithDlgProc);
    DCETaskDestroy();
    return TRUE;
}


/*
 * Process messages for the Arithmetic dialog window.
 * Create a thread to perform the server name lookup and do the RPC.
 */
BOOL CALLBACK ArithDlgProc (
    HWND        hDlg,
    UINT        msg,
    WPARAM      wParam,
    LPARAM      lParam)
{

    switch (msg) {

        case WM_INITDIALOG:
            hwndArithDlg = hDlg;
            SetDlgItemText (hDlg, ID_STATUS, "");
            SetFocus (GetDlgItem(hDlg, ID_STATUS));
            return TRUE;

        case WM_COMMAND:
            switch (wParam) {
                case IDOK:

                    /*
                     * Prevent reentrancy
                     */
                    if (BackgroundThread)
                        return TRUE;

                    /*
                     * Clear the output window.
                     */
                    SendDlgItemMessage (hDlg, ID_STATUS, LB_RESETCONTENT,
                        0, 0);
                    OutLines = 0;

		    BackgroundThread = TRUE;
                    /*
                     * Call the original client.c module 
                     */
                    SendToServer();

                    return TRUE;

                case IDCANCEL:
                    EndDialog (hDlg, 0);
                    PostMessage (hwnd, WM_DESTROY, 0, 0);
                    return TRUE;

                default:
                    break;
            }
        default:
            break;
    }

    return FALSE;
}
