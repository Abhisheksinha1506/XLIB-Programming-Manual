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

        WinMain() - Will initialize DCE, create the simple dialog box
	only, and then relaim the DCE context.
        GradeDlgProc() - process messages for the "Grade" dialog box

   (C) Copyright Gradient Technologies, Inc.. 1994.  All rights reserved.

   You have a royalty-free right to use, modify, reproduce and
   distribute this Sample Application in any manner you see useful,
   provided that you agree that Gradient has no warranty obligations or
   liability for any files that are modified.

*****************************************************************************/

#include "windows.h"                /* required for all Windows apps        */

#include <dce/rpc.h>                /* DCE RPC include file                 */
#include <dce/pcdce.h>              /* required for all PC-DCE apps         */
#include <dce/pthreadx.h>           /* required for pthread_yield() 	    */
#include "win.h"                    /* definitions for this application     */
#include "dialogs.h"                /* definitions from the dialog editor   */

HINSTANCE hinst;                    /* program instance handle              */
HWND hwnd;                          /* main window handle                   */
HWND hwndGradeDlg;                  /* dialog window handle                 */

char AppName[] = "Grade Client";    /* name passed to DCETaskinit()         */
char student_name_req[MAX_STR];     /* Registry name for student            */

BOOL BackgroundThread = FALSE;      /* PC-DCE RPC active flag               */
int OutLines;                       /* scroll control in status             */
static char student_name_dflt[] = "student_1";    /* Default name           */

static char TaskName[MAX_STR];      /* used for DCETaskInit()               */

/****************************************************************************

    FUNCTION: WinMain(HANDLE, HANDLE, LPSTR, int)

    PURPOSE: calls initialization function

    COMMENTS:

   Windows recognizes this function by name as the initial entry point 
   for the program.  This simple program uses a modeless dialog box without
   a main window.  It does not need a windows message loop since there is
   one offered for all dialog boxes by default.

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
    DialogBox(hinst,ID_GRADE_CLIENT,(HWND) NULL,GradeDlgProc);
    /*
     *  Free the context created initially with DCETaskInit()
     */
    DCETaskDestroy();
    return TRUE;                           /* Return "success"              */
}


/****************************************************************************

    FUNCTION: GradeDlgProc(HWND, unsigned, WORD, LONG)

    PURPOSE:  Process messages for the Grade Client dialog window

    MESSAGES:

        WM_INITDIALOG - initialize dialog box
        WM_COMMAND    - Input received

    COMMENTS:

        Initialization is needed for this particular dialog box to update
        the input/output areas; also TRUE must be returned to Windows.

*****************************************************************************/
BOOL CALLBACK GradeDlgProc (
HWND        hDlg,                         /* window handle of the dialog box*/
UINT        msg,                          /* type of message                */
WPARAM      wParam,                       /* message-specific information   */
LPARAM      lParam)
{

    switch (msg) {

        case WM_INITDIALOG:               /* message: initialize dialog box */
                                          /* below, update the dialog box   */
            SetDlgItemText (hDlg, ID_STUDENT_NAME, student_name_dflt);
            hwndGradeDlg = hDlg;
            SetFocus (GetDlgItem(hDlg, ID_STUDENT_NAME)); /*position focus  */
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
                    GetDlgItemText (hDlg, ID_STUDENT_NAME, student_name_req, MAX_STR);
                                          /* Clear the output window.       */
                    SendDlgItemMessage (hDlg, ID_STATUS, LB_RESETCONTENT,
                        0, 0);
                    OutLines = 0;

		    BackgroundThread = TRUE;  /* Set flag for active RPC    */
                    GetGradeFromServer(student_name_req);  /* call client.c */

                    return TRUE;

                case IDCANCEL:
                    EndDialog(hDlg, TRUE);  /*   Exits the dialog box       */
                    PostMessage (hwnd, WM_DESTROY, 0, 0);
                    return TRUE;

                default:
                    break;
            }

    }

    return FALSE;                           /* Didn't process a message     */
}
