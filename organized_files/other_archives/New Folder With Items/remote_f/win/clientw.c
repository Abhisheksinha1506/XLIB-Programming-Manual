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

    PURPOSE: Basic Windows front end for a PC-DCE application that uses
        a simple modeless Dialog Box for User input.

    FUNCTIONS:

        WinMain() - calls initialization function, processes dialog box
        messages
        RemoteDlgProc() - processes messages for the "Remote" dialog box

   (C) Copyright Gradient Technologies, Inc.. 1994.  All rights reserved.

   You have a royalty-free right to use, modify, reproduce and
   distribute this Sample Application in any manner you see useful,
   provided that you agree that Gradient has no warranty obligations or
   liability for any files that are modified.

*****************************************************************************/

#include "windows.h"                /* required for all Windows apps        */

#include <dce/rpc.h>                /* DCE RPC include file                 */
#include <dce/pcdce.h>              /* required for all PC-DCE apps         */
#include "win.h"                    /* definitions for this application     */
#include "dialogs.h"                /* definitions from the dialog editor   */

HINSTANCE hinst;                    /* program instance handle              */
HWND hwnd;                          /* main window handle                   */
HWND hwndRemoteDlg;                 /* dialog window handle                 */

char AppName[] = "Remote Client";   /* name passed to DCETaskinit()         */
char node_name[MAX_STR];            /* name of destination node             */
char local_name[MAX_STR];           /* name of the file to send             */
char remote_name[MAX_STR];          /* new remote name of the file          */

BOOL BackgroundThread = FALSE;      /* PC-DCE RPC active flag               */
int OutLines;                       /* scroll control in status             */
static char local_name_dflt[] = "in.txt";    /* default local file name     */

static char TaskName[MAX_STR];      /* used for DCETaskInit()               */

/****************************************************************************

    FUNCTION: WinMain(HANDLE, HANDLE, LPSTR, int)

    PURPOSE: calls initialization function

    COMMENTS:

   Windows recognizes this function by name as the initial entry point 
   for the program. It then executes a message retrieval and dispatch loop
   that is the top-level control structure for the remainder of execution.
   The loop is terminated when a WM_QUIT message is received.

****************************************************************************/

/*
 * Main Windows procedure
 */
int PASCAL WinMain (
    HINSTANCE   hInstance,                  /* current instance             */
    HINSTANCE   hPrevInstance,              /* previous instance            */
    LPSTR       lpCmdLine,                  /* command line                 */
    int         nCmdShow)                   /* show-window type (open/icon) */
{
    /* Save the instance handle in static variable, which will be used in   */
    /* many subsequence calls from this application to Windows.             */
    hinst = hInstance;

    /*
     * Initialize DCE with DCETaskInit()
     */
    wsprintf (TaskName, "%s Task %d", (LPSTR) AppName, GetCurrentTask ());
    if (DCETaskInit (TaskName, 0, NULL) == -1)
        return FALSE;

                                           /* Make the Dialog window visible*/
    DialogBox(hinst,ID_REMOTE_CLIENT,(HWND) NULL,RemoteDlgProc);
    DCETaskDestroy();                      /* Free the context created above*/
    return TRUE;                           /* Return "success"              */
}


/****************************************************************************

    FUNCTION: RemoteDlgProc(HWND, unsigned, WORD, LONG)

    PURPOSE:  Process messages for the Remote Client dialog window

    MESSAGES:

        WM_INITDIALOG - initialize dialog box
        WM_COMMAND    - Input received

    COMMENTS:

        Initialization is needed for this particular dialog box to update
        the input/output areas; also TRUE must be returned to Windows.

        Wait for user to click on "Ok" button.

*****************************************************************************/
BOOL CALLBACK RemoteDlgProc (
HWND        hDlg,                         /* window handle of the dialog box*/
UINT        msg,                          /* type of message                */
WPARAM      wParam,                       /* message-specific information   */
LPARAM      lParam)
{

    switch (msg) {

        case WM_INITDIALOG:               /* message: initialize dialog box */
                                          /* below, update the dialog box   */
            SetDlgItemText (hDlg, LOCAL_FILE_NAME, local_name_dflt);
            hwndRemoteDlg = hDlg;
            SetDlgItemText (hDlg, ID_STATUS, "");
            SetDlgItemText (hDlg, TARGET_NODE, "");
            SetDlgItemText (hDlg, TARGET_FILE_NAME, "");
            SetFocus (GetDlgItem(hDlg, LOCAL_FILE_NAME));
            return TRUE;

        case WM_COMMAND:                   /* message: received a command   */
            switch (wParam) {
                case IDOK:                 /*    "OK" box selected          */

                    /*
                     * Prevent reentrancy
                     */
                    if (BackgroundThread) /* if (RPC) is out, don't re-issue*/
                        return TRUE;      /* do nothing                     */
                                          /* Update variables w/user fields */
                    GetDlgItemText (hDlg, LOCAL_FILE_NAME, local_name, MAX_STR);
                    GetDlgItemText (hDlg, TARGET_FILE_NAME, remote_name, MAX_STR);
                    GetDlgItemText (hDlg, TARGET_NODE, node_name, MAX_STR);

                                          /* Clear the output window.       */
                    SendDlgItemMessage (hDlg, ID_STATUS, LB_RESETCONTENT,
                        0, 0);
                    OutLines = 0;
		    BackgroundThread = TRUE;
                                                           /* call client.c */
                    SendFileToServer(local_name, remote_name, node_name);

                    return TRUE;

                case IDCANCEL:
                    EndDialog(hDlg, TRUE);  /*   Exits the dialog box       */
                    PostMessage (hwnd, WM_DESTROY, 0, 0);
                    return TRUE;

                default:
                    break;
            }
        default:
            break;
    }

    return FALSE;                           /* Didn't process a message     */
}
